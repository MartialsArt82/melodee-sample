// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
#pragma once
#include "melodee/pages/common.h"
#include "melodee/model/scales.h"
#include "melodee/voice/analysis.h"
#include <bitset>

namespace melodee {
inline std::bitset<128> verbal_keys(const Snapshot& s) {
    std::bitset<128> keys;
    if (s.ui.voice.active && s.ui.voice.note >= 0)
        for (int n : voice::chord_notes(s.ui.voice.note, s.ui.voice.values[5])) keys.set(unsigned(n));
    for (int n : s.held_keys) if (n >= 0 && n < 128) keys.set(unsigned(n));
    if (s.playing) for (const auto& e : s.pattern.events)
        if (e.tick <= s.position && s.position < e.tick + e.length) keys.set(e.key);
    return keys;
}
inline void verbal_keyboard(ui::Paint& p, const Snapshot& s, float y, float height) {
    using namespace ui;
    const auto keys = verbal_keys(s);
    constexpr int white[] = {0,2,4,5,7,9,11}, black[] = {1,3,6,8,10}, after[] = {0,1,3,4,5};
    constexpr float x = 6, width = 308, kw = width / 56.f;
    for (int octave = 0; octave < 8; ++octave) {
        for (int k = 0; k < 7; ++k) {
            int n = 12 + octave*12 + white[k];
            p.fill(x + (octave*7+k)*kw, y, kw-.5f, height, keys[n] ? colour_of(s) : colour::text, .4f);
        }
        for (int k = 0; k < 5; ++k) {
            int n = 12 + octave*12 + black[k];
            p.fill(x + (octave*7+after[k]+1)*kw - kw*.29f, y, kw*.58f, height*.62f,
                   keys[n] ? colour_of(s) : colour::bg, .3f);
        }
        const auto label = juce::String(note_name(12 + octave*12));
        p.text(label, x + octave*7*kw, y+height+1, 7*kw, 13, plain(colour::mid, type::small));
    }
}
}
