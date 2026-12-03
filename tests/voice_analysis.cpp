#include "melodee/voice/analysis.h"
#include <cassert>
#include <cstdio>
using namespace melodee::voice;
int main(){
    Settings s;s.quantize=0;s.cleanup=50;
    std::vector<float> audio(analysis_rate*3,0);
    for(size_t i=analysis_rate/4;i<analysis_rate*5/4;++i)audio[i]=.2f*std::sin(6.28318530718*220*i/analysis_rate);
    for(size_t i=analysis_rate*3/2;i<analysis_rate*5/2;++i)audio[i]=.2f*std::sin(6.28318530718*261.6256*i/analysis_rate);
    auto notes=analyse(audio,120,4*ppq,s);
    for(auto n:notes)std::printf("%d %u %u\n",n.key,n.tick,n.length);
    assert(notes.size()==2);assert(notes[0].key==57&&notes[1].key==60);
    assert(std::abs(int(notes[0].tick)-480)<60);assert(std::abs(int(notes[1].tick)-2880)<60);
    for(int q=1;q<=8;++q){s.quantize=q;notes=analyse(audio,120,4*ppq,s);for(auto n:notes){assert(n.tick%grid_ticks(q)==0);assert(n.length&&n.tick+n.length<=4*ppq);}}
    s.chord=1;notes=analyse(audio,120,4*ppq,s);assert(notes.size()==6);
    std::atomic<bool> cancel{true};assert(analyse(audio,120,4*ppq,s,nullptr,&cancel).empty());
    assert(analyse(std::vector<float>(8000),120,4*ppq,s).empty());
    s.chord=0;s.quantize=0;
    std::vector<float> held(16000);
    for(size_t i=1600;i<13600;i++){
        double t=double(i)/analysis_rate;
        double hz=(i>=6000&&i<6160)?440:220;
        held[i]=.2f*std::sin(6.28318530718*hz*t+.04*std::sin(6.28318530718*5*t));
    }
    auto held_notes=analyse(held,87,8*ppq,s);assert(held_notes.size()==1&&held_notes[0].key==57);
    std::vector<float> repeated(8000);
    for(size_t i=800;i<7200;i++)if(i<3920||i>=4080)repeated[i]=.2f*std::sin(6.28318530718*220*i/analysis_rate);
    s.quantize=3;auto repeated_notes=analyse(repeated,120,4*ppq,s);assert(repeated_notes.size()==2);
    assert(analyse(audio,0,4*ppq,s).empty());
    std::puts("Voice analysis: pitch, onset, all grids, chords, bounds, silence and cancellation passed");
}
