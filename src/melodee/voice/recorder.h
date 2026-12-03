// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Paul Weigl
#pragma once
#include "melodee/voice/analysis.h"
#include "melodee/engine/recall_ring.h"
#include <chrono>
#include <mutex>
#include <thread>

namespace melodee::voice {
// No audio callback changes: consume the existing bounded Recall ring on our own worker.
class Recorder {
public:
    explicit Recorder(RecallRing& input) : ring(input), cursor(input.written()), rate(input.rate()), thread([this]{run();}) {}
    ~Recorder() { quit.store(true); cancelled.store(true); if(thread.joinable())thread.join(); }
    void configure(Settings s) { std::lock_guard<std::mutex> held(lock); settings=s; }
    bool start(uint64_t from, uint64_t frames, double bpm, unsigned ticks, Settings s) {
        std::lock_guard<std::mutex> held(lock);
        if(state.load()==1||state.load()==2||state.load()==5)return false;
        pending_from=from; pending_end=from+frames; tempo=bpm; length=ticks; settings=s; start_pending=true;
        cancelled.store(false); progress.store(0); state.store(5);return true;
    }
    void stop(uint64_t at) { std::lock_guard<std::mutex> held(lock);pending_end=std::min(pending_end,at); }
    void cancel() { cancelled.store(true); }
    std::vector<Note> result() { std::lock_guard<std::mutex> held(lock);return std::move(notes); }
    std::atomic<int> state{0}, progress{0}, live_note{-1}, level{0}; // 0 ready, 1 capture, 2 analysis, 3 done, 4 error
private:
    RecallRing& ring;
    uint64_t cursor=0,pending_from=0,pending_end=0,end=0;
    unsigned rate=0,length=0;
    double tempo=120,low1=0,low2=0;
    uint64_t sampled=0,live_at=0;
    Settings settings{},active{};
    std::vector<float> capture, live;
    std::vector<Note> notes;
    std::mutex lock;
    bool start_pending=false;
    std::atomic<bool> quit{false},cancelled{false};
    std::thread thread;
    void run() {
      try {
        std::array<float,4096> left{},right{};
        while(!quit.load()) {
            Settings s;
            { std::lock_guard<std::mutex> held(lock);s=settings;
              if(start_pending){cursor=pending_from;end=pending_end;capture.clear();capture.reserve(analysis_rate*120);active=s;sampled=live_at=0;low1=low2=0;live.clear();start_pending=false;state.store(1);}
              if(state.load()==1)end=pending_end;
            }
            if(cancelled.load()){live_note.store(-1);state.store(4);std::this_thread::sleep_for(std::chrono::milliseconds(5));continue;}
            if(ring.rate()!=rate){state.store(4);live_note.store(-1);std::this_thread::sleep_for(std::chrono::milliseconds(5));continue;}
            uint64_t written=ring.written();
            if(written<cursor){state.store(4);continue;}
            uint64_t until=state.load()==1?std::min(written,end):written;
            unsigned count=unsigned(std::min<uint64_t>(until-cursor,4096));
            if(count){
                if(!ring.copy(cursor,count,left.data(),right.data())){state.store(4);live_note.store(-1);cursor=written;continue;}
                const Settings use=state.load()==1?active:s;
                double alpha=1-std::exp(-6.28318530718*2200/rate),gain=std::pow(10.,use.gain/20.);
                for(unsigned i=0;i<count;++i){
                    double x=(left[i]+right[i])*.5*gain;if(!std::isfinite(x))x=0;
                    low1+=alpha*(x-low1);low2+=alpha*(low1-low2);
                    ++sampled;
                    if((sampled*analysis_rate)/rate>((sampled-1)*analysis_rate)/rate){
                        live.push_back(float(low2));
                        if(state.load()==1){if(capture.size()>=analysis_rate*120){state.store(4);break;}capture.push_back(float(low2));}
                    }
                }
                cursor+=count;
                if(live.size()>=window && sampled-live_at>=rate/50){
                    auto p=pitch(live,live.size()-window/2,use);live_note.store(p.note);level.store(std::clamp(int(p.rms*300),0,100));live_at=sampled;
                }
                if(live.size()>analysis_rate)live.erase(live.begin(),live.end()-window);
            }
            if(state.load()==1&&cursor>=end){
                state.store(2);live_note.store(-1);
                auto made=analyse(capture,tempo,length,active,&progress,&cancelled);
                {std::lock_guard<std::mutex> held(lock);notes=std::move(made);}
                state.store(cancelled.load()?4:3);
            }
            if(!count)std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
      } catch(...) { live_note.store(-1);state.store(4); }
    }
};
}
