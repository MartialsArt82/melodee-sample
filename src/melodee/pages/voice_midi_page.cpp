// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
// Verbal integration for Melodee by Kerem Kilic (Ellic Studio).
#include "melodee/pages/common.h"
#include "melodee/model/scales.h"
#include "melodee/pages/pages.h"
namespace melodee {
namespace {
using namespace ui;
void draw(Paint& p, const Snapshot& s) {
    const auto& v=s.ui.voice;auto c=colour_of(s);Header h=header_of(s);h.left.push_back(pill("VOICE MIDI",c));
    const char* rows[]={"TIMING","PITCH","INPUT"};
    SoftKeys keys{{v.phase?"CANCEL":"BACK",rows[v.row%3],v.phase==1?"STOP":v.phase==2?"ANALYSING":"RECORD"},v.phase==1?2:-1,c};
    frame(p,s,keys,h);
    p.text("VERBAL / MICROPHONE",8,36,304,16,plain(c,type::body,Weight::SemiBold));
    p.text("Track "+juce::String(int(s.ui.track)+1)+" / Pattern "+juce::String(int(s.track().pattern)+1),8,56,304,16,plain(colour::text,type::body));
    const char* status=v.phase==1?"SING NOW":v.phase==2?"CLEANING + QUANTIZING":"READY - HEADPHONES";
    p.text(status,8,82,304,20,plain(v.phase==1?juce::Colour(0xffff6060):colour::text,type::list,Weight::Bold));
    p.fill(8,111,304,8,colour::raised,3);
    p.fill(8,111,std::max(2.f,304*(v.phase==2?v.progress:v.level)/100.f),8,c,3);
    juce::String line=v.phase==2?juce::String(v.progress)+"%":v.note>=0?juce::String(note_name(v.note)):"Sing one note at a time";
    p.text(line,8,128,304,18,plain(colour::sec,type::body));
    p.text("Stop writes notes directly to this pattern",8,150,304,14,plain(colour::mid,type::small));
}
void soft(Context& c,int key){
    if(key==0){if(c.ui.voice.phase==1||c.ui.voice.phase==2)c.stop();c.voice_close();c.back();}
    if(key==1&&!c.ui.voice.phase)c.ui.voice.row=(c.ui.voice.row+1)%3;
    if(key==2)c.voice_record();
}
void wheel(Context& c,int n){if(!c.ui.voice.phase)c.ui.voice.row=(c.ui.voice.row+3+(n>0?1:2))%3;}
void push(Context&c){c.voice_record();}
}
const PageSpec voice_midi_page{draw,play_pad,wheel,push,soft,wheel};
}
