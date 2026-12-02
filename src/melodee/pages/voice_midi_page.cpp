// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
// Native Verbal interface for Melodee by Kerem Kilic (Ellic Studio).
#include "melodee/pages/common.h"
#include "melodee/pages/voice_keyboard.h"
#include "melodee/pages/pages.h"
namespace melodee {
namespace {
using namespace ui;
void draw(Paint& p, const Snapshot& s) {
    const auto& v = s.ui.voice;
    auto c = colour_of(s);
    Header h = header_of(s);
    h.left.push_back(pill(Icon::Mic, "VOICE2MIDI", c));
    h.right.push_back(tag_of(s, s.ui.track));
    SoftKeys keys {{v.phase ? "CANCEL" : "SYNTH", v.phase == 2 ? "WAIT" : "NEXT PAGE",
                    v.phase == 1 ? "STOP" : v.phase == 2 ? "WAIT" : "RECORD"}, v.phase == 1 ? 2 : -1, c};
    frame(p, s, keys, h);
    const char* status = v.phase == 1 ? "RECORDING" : v.phase == 2 ? "ANALYSING TAKE" : v.active ? "READY TO SING" : "CONNECT HEADPHONES";
    p.text(status, 8, 48, 304, 21, plain(v.phase == 1 ? colour::rec : colour::text, type::list, Weight::SemiBold));
    p.text("Pattern " + juce::String(int(s.track().pattern)+1) + " / " + juce::String(v.values[1]) + " bars", 8, 73, 208, 16, plain(colour::sec, type::body));
    auto pitch = v.note >= 0 ? juce::String(note_name(v.note)) : juce::String("MIC");
    p.text(pitch, 234, 73, 78, 16, plain(c, type::body, Weight::SemiBold), juce::Justification::centredRight);
    p.fill(8, 95, 304, 5, colour::line, 2);
    const int value = std::clamp(v.phase == 2 ? v.progress : v.level, 0, 100);
    if (value) p.fill(8, 95, 304*value/100.f, 5, v.phase == 2 ? c : value > 90 ? colour::rec : value > 75 ? colour::amber : colour::play, 2);
    const auto hint = v.phase == 2 ? "Cleaning + quantizing  " + juce::String(v.progress) + "%"
                     : v.phase == 1 ? juce::String("STOP writes notes into this Grid") : juce::String("B3 record / encoder selects a page");
    p.text(hint, 8, 106, 304, 16, plain(colour::mid, type::small));
    const char* names[] = {"RECORD", "PITCH", "INPUT", "MIXER"};
    for (int n = 0; n < 4; ++n) {
        float x = 6 + n*78.f;
        p.fill(x, 129, 74, 20, n == v.row ? colour::raised : colour::panel, 4);
        p.text(names[n], x, 130, 74, 18, plain(n == v.row ? c : colour::mid, type::small, Weight::SemiBold), juce::Justification::centred);
    }
    verbal_keyboard(p, s, 154, 19);
}
void soft(Context& c, int key) {
    if (key == 0) {
        if (c.ui.voice.phase) { c.voice_close(); c.back(); }
        else c.voice_synth();
    }
    if (key == 1 && c.ui.voice.phase != 2) c.ui.voice.row = (c.ui.voice.row+1)%4;
    if (key == 2) c.voice_record();
}
void wheel(Context& c, int n) {
    if (c.ui.voice.phase != 2) c.ui.voice.row = (c.ui.voice.row+4+(n>0?1:3))%4;
}
void push(Context& c) { c.voice_record(); }
}
const PageSpec voice_midi_page {draw, play_pad, wheel, push, soft, wheel};
}
