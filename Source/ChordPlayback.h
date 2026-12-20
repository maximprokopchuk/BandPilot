#pragma once
#include "Arrangement.h"
namespace hp {
struct ChordStep {ChordMark mark;int nextLoop=0;};
struct ChordWindow {std::array<ChordStep,3> steps;int index=-1;double progress=0;};
inline ChordWindow chordWindow(const Performance& performance,double beat){
 ChordWindow result;if(performance.chords.empty()||performance.timeline.beats<=0||!std::isfinite(beat))return result;
 double wrapped=std::fmod(beat,performance.timeline.beats);if(wrapped<0)wrapped+=performance.timeline.beats;
 auto it=std::upper_bound(performance.chords.begin(),performance.chords.end(),wrapped,[](double b,const ChordMark& mark){return b<mark.beat;});int index=std::max(0,int(it-performance.chords.begin())-1);result.index=index;int count=int(performance.chords.size());
 for(int i=0;i<3;i++){int at=index+i;result.steps[size_t(i)]={performance.chords[size_t(at%count)],at/count};}
 result.progress=std::clamp((wrapped-result.steps[0].mark.beat)/4.,0.,1.);return result;
}
inline Performance chordOverview(const Song& song){Performance p;p.timeline.beats=song.settings.bars*4.;for(int i=0;i<song.settings.bars;i++)p.chords.push_back({i*4.,song.chords[i],song.settings,song.chordShapes[i],i,-1,0,"Идея"});return p;}
inline std::string chordKind(Chord chord){switch(chord.quality){case 6:return "Пауэр · без терции";case 0:return "Мажорное трезвучие";case 1:return "Минорное трезвучие";case 2:return "Уменьшённое трезвучие";case 19:return "Увеличенное трезвучие";case 7:case 8:return "Sus · без терции";case 9:case 10:return "Аккорд с add9";case 11:case 12:return "Аккорд с добавленной 6";case 13:case 14:case 15:return "Нонаккорд";default:return "Септаккорд";}}
}
