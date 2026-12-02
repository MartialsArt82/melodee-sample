// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
#include "melodee/shell/shell.h"
#include "melodee/voice/analysis.h"
#include "melodee/model/project_file.h"
#include <chrono>
#include <thread>
#include <cstdio>
#include <stdexcept>

namespace melodee {
int verbal_host_test() {
    try {
        auto check=[](bool ok,const char*what){if(!ok)throw std::runtime_error(what);};
        auto host=std::make_unique<EngineHost>();
        auto shell=std::make_unique<Shell>(*host);
        auto& c=shell->context();auto& project=shell->project();auto& patterns=shell->patterns();
        project.tracks[0].engine=EngineKind::Plugin;project.tracks[0].plugin=0;project.tracks[0].pattern=0;
        patterns.at[0][0].events.clear();patterns.at[0][0].length=3840;
        shell->load_engine();
        c.ui.track=0;c.ui.voice.values[1]=1;c.ui.voice.values[0]=3;c.now=100;
        std::array<int32_t,256> out{},in{};
        for(int i=0;i<8;i++)host->render(out.data(),128,1.f,in.data());
        c.voice_open();check(bool(c.voice_recorder),"voice page did not open");
        for(int i=0;i<8;i++){host->render(out.data(),128,1.f,in.data());c.now+=3;c.record_tick(c.now);}
        c.voice_record();
        for(int b=0;b<1800&&c.ui.page!=PageId::Roll;b++){
            for(int i=0;i<128;i++){
                double seconds=(b*128+i)/44100.;
                double hz=seconds<1?220:261.6256;
                double amp=(seconds>.15&&seconds<.85)||(seconds>1.15&&seconds<1.85)?.18:0;
                in[2*i]=in[2*i+1]=int32_t(amp*std::sin(6.28318530718*hz*seconds)*2147483647.);
            }
            host->render(out.data(),128,1.f,in.data());c.now+=3;c.voice_tick();c.record_tick(c.now);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        if(c.ui.page!=PageId::Roll)std::fprintf(stderr,"voice debug page=%d phase=%d worker=%d source=%u playing=%d events=%zu\n",int(c.ui.page),c.ui.voice.phase,c.voice_recorder?1:0,host->record_source(),host->playing(),patterns.at[0][0].events.size());
        if(c.ui.page!=PageId::Roll)std::fprintf(stderr,"notice: %s\n",c.ui.notice);
        check(c.ui.page==PageId::Roll,"analysis did not open Grid");
        const auto recorded=patterns.at[0][0].events;
        check(recorded.size()==2,"expected two recorded notes");
        check(recorded[0].key==57&&recorded[1].key==60,"wrong captured pitches");
        for(auto&e:recorded)check(e.tick%240==0&&e.length&&e.tick+e.length<=3840,"bad quantized bounds");
        c.undo();check(patterns.at[0][0].events.empty(),"undo did not remove take");
        c.redo();check(patterns.at[0][0].events==recorded,"redo did not restore take");
        auto bytes=save_project(project,patterns);
        auto reload_project=std::make_unique<Project>();auto reload_patterns=std::make_unique<PatternBank>();
        check(load_project(bytes,*reload_project,*reload_patterns).empty(),"project reload failed");
        check(reload_patterns->at[0][0].events==recorded,"notes lost on save/reload");
        c.voice_open();check(bool(c.voice_recorder),"second take failed to open");
        c.voice_record();c.voice_close();
        host->render(out.data(),128,1.f,in.data());
        check(!c.voice_recorder&&!host->playing(),"cancel before Play was consumed left transport running");
        check(patterns.at[0][0].events==recorded,"cancel changed pattern");
        std::puts("VERBAL HOST TEST PASSED: mic frames -> capture -> offline analysis -> quantized Grid -> undo/redo -> save/reload -> cancel");
        return 0;
    } catch(const std::exception&e){std::fprintf(stderr,"Verbal host test: %s\n",e.what());return 1;}
}
}
