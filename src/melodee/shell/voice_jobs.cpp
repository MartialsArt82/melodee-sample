// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
// Host-side Verbal integration for Melodee by Kerem Kilic (Ellic Studio).
#include "melodee/shell/context.h"
#include "melodee/voice/recorder.h"
#include "melodee/engine/engine_host.h"
#include "melodee/shell/input_route.h"
#include <cmath>

namespace melodee {
namespace {
voice::Settings settings(const UiState& ui) {
    const auto& v=ui.voice.values;
    voice::Settings s;s.quantize=v[0];s.root=v[3];s.scale=v[4];s.chord=v[5];s.gain=v[6];s.gate=v[7];s.cleanup=v[8];return s;
}
}
void Context::voice_open() {
    if(host.following()||host.mtc_following()){notice("Voice MIDI: use internal clock");return;}
    if(host.playing()||ui.recording||ui.rec_armed){notice("Voice MIDI: stop transport first");return;}
    if(track().engine!=EngineKind::Plugin){notice("Voice MIDI: select an instrument track");return;}
    if(input&&!input->jack_out()){notice("Voice MIDI: connect headphones first");return;}
    if(autosample_source>=0||host.recorder().state()!=TakeRecorder::State::Idle||host.audio_take_track()>=0){notice("Voice MIDI: another capture is active");return;}
    if(frozen(ui.track)){notice("Voice MIDI: unfreeze this track first");return;}
    if(!input_free(InputSource::Mic))return;
    voice_close();
    voice_input=ui.settings.input;
    ui.settings.input.source=InputSource::Mic;ui.settings.input.monitor=Monitor::Off;ui.settings.input.fx=false;
    voice_target=ui.track;voice_pattern=track().pattern;voice_epoch=project_path;
    ui.voice.phase=0;ui.voice.note=-1;ui.voice.progress=0;
    voice_recorder=std::make_shared<voice::Recorder>(host.recall());
    voice_recorder->configure(settings(ui));
    send_knob_state();
    record_tick(now);
    voice_opened=now;
    open(PageId::VoiceMidi);notice("Voice MIDI: microphone, headphones");
}
void Context::voice_close() {
    if(!voice_recorder)return;
    for(int key:voice_live)note(unsigned(voice_target),key,0);
    voice_live.clear();
    // Cancel an enqueued Play too: the audio thread may not have consumed it yet.
    if(voice_saw_play||voice_waiting)stop();
    voice_waiting=voice_saw_play=false;
    voice_held=-1;voice_recorder->cancel();voice_recorder.reset();
    ui.settings.input=voice_input;send_knob_state();ui.voice.phase=0;ui.voice.note=-1;
}
void Context::voice_record() {
    if(!voice_recorder)return;
    if(voice_waiting){voice_close();notice("Voice MIDI: take cancelled");return;}
    if(ui.voice.phase==1){voice_recorder->stop(host.recall().written());stop();return;}
    if(ui.voice.phase==2)return;
    if(host.playing()){notice("Voice MIDI: stop first");return;}
    unsigned ticks=unsigned(ui.voice.values[1])*project.bar_ticks();
    double bpm=host.tempo_now()/10.;
    double seconds=ticks*60./(bpm*voice::ppq);
    if(seconds>120){notice("Voice MIDI: maximum 120 seconds");return;}
    if(host.record_source()!=unsigned(InputSource::Mic)||host.input_taken()){notice("Voice MIDI: microphone not ready");return;}
    voice_before=patterns.at[unsigned(voice_target)][unsigned(voice_pattern)];
    voice_plugin=project.tracks[unsigned(voice_target)].plugin;voice_kind=project.tracks[unsigned(voice_target)].engine;
    voice_tempo=host.tempo_now();voice_length=ticks;voice_waiting=true;voice_saw_play=false;
    ui.voice.phase=1;ui.voice.progress=0;play();
}
void Context::voice_tick() {
    if(!voice_recorder)return;
    if(input&&!input->jack_out()){voice_close();stop();notice("Voice MIDI: headphones disconnected");return;}
    if(ui.page!=PageId::VoiceMidi||project_path!=voice_epoch||ui.track!=voice_target){voice_close();return;}
    if(host.record_source()!=unsigned(InputSource::Mic)||host.input_taken()){if(now-voice_opened<1000)return;voice_close();notice("Voice MIDI: input changed");return;}
    if(voice_waiting){
        if(!host.playing())return;
        voice_saw_play=true;voice_waiting=false;
        const uint64_t written=host.recall().written();
        const int position=std::max(host.position_of(unsigned(voice_target)),0);
        uint64_t elapsed=uint64_t(position*60.*host.recall().rate()/(voice_tempo/10.*voice::ppq));
        uint64_t from=written>elapsed?written-elapsed:written;
        uint64_t frames=uint64_t(voice_length*60.*host.recall().rate()/(voice_tempo/10.*voice::ppq));
        voice_recorder->start(from,frames,voice_tempo/10.,voice_length,settings(ui));
    }
    auto& shown=ui.voice;
    shown.phase=voice_recorder->state.load();if(shown.phase==5)shown.phase=1;shown.progress=voice_recorder->progress.load();shown.note=voice_recorder->live_note.load();shown.level=voice_recorder->level.load();
    if(shown.phase==0)voice_recorder->configure(settings(ui));
    if(shown.phase==1 && voice_saw_play && !host.playing())voice_recorder->stop(host.recall().written());
    if(shown.phase==1 && host.tempo_now()!=voice_tempo){voice_close();stop();notice("Voice MIDI: tempo changed, take cancelled");return;}
    const int live=(shown.phase==0||shown.phase==1)?shown.note:-1;
    auto live_notes=live>=0?voice::chord_notes(live,ui.voice.values[5]):std::vector<int>{};
    if(live_notes!=voice_live){for(int key:voice_live)note(unsigned(voice_target),key,0);voice_live=std::move(live_notes);for(int key:voice_live)note(unsigned(voice_target),key,100);}
    if(shown.phase==2&&host.playing())stop();
    if(shown.phase==4){voice_close();stop();notice("Voice MIDI: capture interrupted");return;}
    if(shown.phase!=3)return;
    auto notes=voice_recorder->result();
    const unsigned t=unsigned(voice_target),p=unsigned(voice_pattern);auto& target=patterns.at[t][p];
    bool valid=project.tracks[t].engine==voice_kind&&project.tracks[t].plugin==voice_plugin&&project.tracks[t].pattern==p&&target.events==voice_before.events&&target.length==voice_before.length;
    if(!valid){voice_close();notice("Voice MIDI: target changed, take discarded");return;}
    if(notes.empty()){voice_close();notice("Voice MIDI: no stable notes");return;}
    const bool replace=ui.voice.values[2]!=0;
    edit_pattern(t,p,"Voice MIDI",[&]{
        if(replace)target.events.erase(std::remove_if(target.events.begin(),target.events.end(),[&](const Event&e){return e.tick<voice_length;}),target.events.end());
        target.length=std::max(target.length,voice_length);
        for(const auto& n:notes){Event e;e.tick=n.tick;e.length=n.length;e.key=n.key;e.velocity=n.velocity;target.events.push_back(e);}
        std::stable_sort(target.events.begin(),target.events.end(),[](const Event&a,const Event&b){return a.tick!=b.tick?a.tick<b.tick:a.key<b.key;});
        sync_pattern(t,p);
    });
    dirty=true;voice_close();stop();open(PageId::Roll);notice("Voice MIDI: "+std::to_string(notes.size())+" notes");
}
}
