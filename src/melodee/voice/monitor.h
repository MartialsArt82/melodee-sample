// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Paul Weigl
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>

namespace melodee::voice {
// Headphone-only dry monitoring, after the host mix. Never fed back to Recall,
// the detector, recorded notes or USB stems. Audio-thread state is separate.
class Monitor {
public:
    std::atomic<float> gain {0};
    void process(const int32_t* input, int32_t* output, unsigned frames, float volume) {
        const float target = std::clamp(gain.load(std::memory_order_relaxed), 0.f, 16.f) * volume;
        if (!input || !output) return;
        const float step = (target - current) / std::max(frames, 1u);
        for (unsigned i = 0; i < frames; ++i) {
            current += step;
            const double mic = (double(input[2*i]) + input[2*i+1]) * .5 * current;
            for (unsigned c = 0; c < 2; ++c)
                output[2*i+c] = int32_t(std::clamp(double(output[2*i+c]) + mic, -2147483648., 2147483647.));
        }
        current = target;
    }
private:
    float current = 0;
};
}
