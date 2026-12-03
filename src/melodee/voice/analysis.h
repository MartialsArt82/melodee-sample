// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Paul Weigl
// Portable voice analysis for the Melodee fork by Kerem Kilic (Ellic Studio).
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <vector>
#include <stdexcept>

namespace melodee::voice {
constexpr unsigned analysis_rate = 8000, hop = 80, window = 400;
constexpr unsigned ppq = 960;
inline const char* quantize_name(int n) {
    static const char* names[] = {"OFF", "1/8", "1/8T", "1/16", "1/16T", "1/32", "1/32T", "1/64", "1/64T"};
    return names[std::clamp(n, 0, 8)];
}
inline unsigned grid_ticks(int n) {
    static constexpr unsigned ticks[] = {0, 480, 320, 240, 160, 120, 80, 60, 40};
    return ticks[std::clamp(n, 0, 8)];
}
struct Settings {
    int quantize = 3, root = 0, scale = 0, chord = 0;
    int gain = 0, gate = -48, cleanup = 60;
};
struct Note { unsigned tick = 0, length = 1; uint8_t key = 60, velocity = 100; };
inline std::vector<int> chord_notes(int root, int chord) {
    static constexpr int shapes[][3] = {{0,0,0},{4,7,0},{3,7,0},{7,0,0},{12,0,0},{4,7,11},{3,7,10}};
    std::vector<int> notes {root};
    if(chord>0)for(int delta:shapes[std::clamp(chord,1,6)])if(delta&&root+delta<=127)notes.push_back(root+delta);
    return notes;
}
struct Pitch { int note = -1; float rms = 0, confidence = 0; };
inline int corrected(int note, const Settings& s) {
    if (!s.scale) return std::clamp(note, 0, 127);
    const unsigned mask = s.scale == 1 ? 0xab5 : 0x5ad;
    for (int delta = 0; delta <= 12; ++delta)
        for (int sign : {1, -1}) {
            int n = note + sign * delta;
            if (n >= 0 && n <= 127 && (mask & (1u << ((n - s.root + 120) % 12)))) return n;
        }
    return std::clamp(note, 0, 127);
}
// Centred YIN window; local energy gates the time at its centre so lookahead does not advance note onsets.
inline Pitch pitch(const std::vector<float>& audio, size_t at, const Settings& s) {
    Pitch result;
    if (audio.empty()) return result;
    double energy = 0; unsigned count = 0;
    for (size_t i = at; i < std::min(audio.size(), at + hop); ++i) { energy += audio[i] * audio[i]; ++count; }
    result.rms = float(std::sqrt(energy / std::max(count, 1u)));
    if (result.rms < std::pow(10.f, s.gate / 20.f)) return result;
    std::array<double, 135> d {};
    auto sample = [&](int64_t n) { return n < 0 || uint64_t(n) >= audio.size() ? 0.f : audio[size_t(n)]; };
    for (int lag = 1; lag <= 134; ++lag)
        for (int i = 0; i < int(window) - 134; ++i) {
            double x = sample(int64_t(at) - window / 2 + i) - sample(int64_t(at) - window / 2 + i + lag);
            d[size_t(lag)] += x * x;
        }
    double sum = 0;
    for (unsigned lag = 1; lag < d.size(); ++lag) { sum += d[lag]; d[lag] = sum > 1e-12 ? d[lag] * lag / sum : 1; }
    int best = 0;
    for (int lag = 8; lag < 133; ++lag) if (d[size_t(lag)] < .16) {
        while (lag < 133 && d[size_t(lag + 1)] < d[size_t(lag)]) ++lag;
        best = lag; break;
    }
    if (!best) return result;
    double a = d[size_t(best - 1)], b = d[size_t(best)], c = d[size_t(best + 1)], den = a - 2*b + c;
    double period = best + (std::fabs(den) > 1e-12 ? std::clamp(.5 * (a-c)/den, -.5, .5) : 0);
    result.confidence = float(1 - b);
    result.note = corrected(int(std::lround(69 + 12 * std::log2(analysis_rate / period / 440.))), s);
    return result;
}
inline std::vector<float> resample(const float* l, const float* r, unsigned n, unsigned rate, const Settings& settings) {
    if (!l || !rate) return {};
    const size_t size = size_t(uint64_t(n) * analysis_rate / rate);
    std::vector<float> out(size);
    // Two-pole low-pass before downsampling. Keep upper fundamentals without admitting high-frequency aliases.
    const double alpha = 1 - std::exp(-6.28318530718 * 2200 / rate);
    double low1 = 0, low2 = 0, gain = std::pow(10., settings.gain / 20.);
    size_t written = 0;
    for (unsigned i = 0; i < n; ++i) {
        double x = ((l[i] + (r ? r[i] : l[i])) * .5) * gain;
        if (!std::isfinite(x)) x = 0;
        low1 += alpha * (x-low1); low2 += alpha * (low1-low2);
        while (written < size && uint64_t(written) * rate <= uint64_t(i) * analysis_rate) out[written++] = float(low2);
    }
    return out;
}
inline std::vector<Note> analyse(const std::vector<float>& audio, double bpm, unsigned limit, const Settings& s,
                                 std::atomic<int>* progress = nullptr, const std::atomic<bool>* cancel = nullptr) {
    if (!std::isfinite(bpm) || bpm <= 0 || !limit) return {};
    std::vector<Pitch> frames;
    for (size_t at = 0; at < audio.size(); at += hop) {
        if (cancel && cancel->load()) return {};
        frames.push_back(pitch(audio, at, s));
        if (progress) progress->store(int(90 * at / std::max<size_t>(audio.size(), 1)));
    }
    // Median of voiced neighbours rejects short pitch attacks and octave errors without delaying stored events.
    auto clean = frames;
    for (size_t i = 0; i < frames.size(); ++i) if (frames[i].note >= 0) {
        std::vector<int> nearby;
        for (int d = -2; d <= 2; ++d) {
            int64_t at = int64_t(i) + d;
            if (at >= 0 && uint64_t(at) < frames.size() && frames[size_t(at)].note >= 0) nearby.push_back(frames[size_t(at)].note);
        }
        if (!nearby.empty()) { std::sort(nearby.begin(), nearby.end()); clean[i].note = nearby[nearby.size()/2]; }
    }
    struct Span { int note; size_t from, to; float rms; };
    std::vector<Span> spans;
    for (size_t i = 0; i < clean.size();) {
        if (clean[i].note < 0) { ++i; continue; }
        size_t end = i+1; float rms = clean[i].rms;
        while (end < clean.size() && clean[end].note == clean[i].note) { rms = std::max(rms, clean[end].rms); ++end; }
        spans.push_back({clean[i].note, i, end, rms}); i = end;
    }
    // Bridge brief detector dropouts only when energy stayed voiced. Preserve real syllable gaps.
    const float gate=std::pow(10.f,s.gate/20.f);
    for(size_t i=0;i+1<spans.size();) {
        auto& a=spans[i];const auto b=spans[i+1];
        bool voiced=a.note==b.note && (b.from-a.to)*10<=unsigned(s.cleanup);
        for(size_t f=a.to;voiced&&f<b.from;++f)voiced=frames[f].rms>=gate;
        if(voiced){a.to=b.to;a.rms=std::max(a.rms,b.rms);spans.erase(spans.begin()+int(i)+1);}
        else ++i;
    }
    for (size_t i = 0; i + 2 < spans.size(); ++i) {
        auto& a = spans[i]; auto& b = spans[i+1]; auto& c = spans[i+2];
        if (a.note == c.note && (b.to-b.from)*10 < unsigned(s.cleanup) && b.from <= a.to+2 && c.from <= b.to+2) {
            a.to = c.to; a.rms = std::max(a.rms,c.rms); spans.erase(spans.begin()+int(i)+1, spans.begin()+int(i)+3); if (i) --i;
        }
    }
    const double ticks_per_frame = bpm * ppq / 60. / analysis_rate;
    const unsigned q = grid_ticks(s.quantize);
    auto snap = [q](double at) { return unsigned(std::max(0., q ? std::round(at/q)*q : std::round(at))); };
    std::vector<Note> notes;
    for (const auto& span : spans) {
        if ((span.to-span.from)*10 < unsigned(s.cleanup)) continue;
        unsigned start = snap(span.from*hop*ticks_per_frame), end = snap(std::min(audio.size(),span.to*hop)*ticks_per_frame);
        if (start >= limit) continue;
        end = std::min(limit,std::max(start+1,end));
        if (q && end <= start+1) end = std::min(limit,start+q);
        for (int key:chord_notes(span.note,s.chord)) {
            if(notes.size()>=2048)throw std::length_error("voice note limit");
            notes.push_back({start,std::max(1u,end-start),uint8_t(key),uint8_t(std::clamp(int(span.rms*650),35,127))});
        }
    }
    std::sort(notes.begin(),notes.end(),[](const Note&a,const Note&b){return a.tick!=b.tick?a.tick<b.tick:a.key<b.key;});
    // Snap can collapse adjacent runs to the same start. Merge their ends instead of duplicating note-ons.
    std::vector<Note> merged;
    std::array<int,128> last;last.fill(-1);
    for (auto n:notes) {
        int index=last[n.key];
        if(index>=0 && (n.tick==merged[size_t(index)].tick || n.tick<merged[size_t(index)].tick+merged[size_t(index)].length))
            merged[size_t(index)].length=std::max(merged[size_t(index)].length,n.tick+n.length-merged[size_t(index)].tick);
        else {last[n.key]=int(merged.size());merged.push_back(n);}
    }
    std::sort(merged.begin(),merged.end(),[](const Note&a,const Note&b){return a.tick!=b.tick?a.tick<b.tick:a.key<b.key;});
    if(progress)progress->store(100);
    return merged;
}
}
