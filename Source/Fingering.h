#pragma once
#include "Preferences.h"
namespace hp {
struct Fingering {int string=-1,fret=-1,finger=-1,position=0;bool playable()const{return string>=0;}bool operator==(const Fingering&)const=default;};
inline std::vector<Note> melodyNotes(const Song& song){std::vector<Note> result;for(auto n:song.notes)if(n.track==1)result.push_back(n);return result;}
inline std::vector<Fingering> fingerings(const Song& song){
 auto notes=melodyNotes(song);auto s=song.settings;std::vector<Fingering> out(notes.size());
 struct Candidate {Fingering f;double cost=0;int previous=-1;};std::vector<std::vector<Candidate>> graph(notes.size());
 for(size_t i=0;i<notes.size();i++){
  auto& layer=graph[i];for(int string=0;string<s.strings;string++){int fret=notes[i].pitch-s.tuning[string];if(fret<0||fret>s.maxFret||(!s.openStrings&&fret==0))continue;
   for(int pos=(fret==0?0:std::max(1,fret-3));pos<=(fret==0?0:fret);pos++){
   int finger=fret==0?0:std::clamp(fret-pos+1,1,4);double own=fret*.035+(fret==0?-.3:0)+string*.02;if(s.neckPosition>0)own+=std::abs(pos-s.neckPosition)*.9;
   Candidate c{{string,fret,finger,pos},own,-1};
   if(i>0&&!graph[i-1].empty()){c.cost=1e12;for(int j=0;j<int(graph[i-1].size());j++){auto& p=graph[i-1][j];double move=std::abs(pos-p.f.position)*1.25+std::abs(string-p.f.string)*.40+std::abs(fret-p.f.fret)*.08;
    if(notes[i].pitch==notes[i-1].pitch&&string==p.f.string)move-=.5;if(notes[i].beat-notes[i-1].beat>.99)move*=.65;double cost=p.cost+move+own;if(cost<c.cost){c.cost=cost;c.previous=j;}}
   }layer.push_back(c);
  }}
  if(layer.empty())layer.push_back({{},0,-1});
 }
 int chosen=-1;for(int i=int(graph.size())-1;i>=0;i--){auto& layer=graph[size_t(i)];if(chosen<0||chosen>=int(layer.size()))chosen=int(std::min_element(layer.begin(),layer.end(),[](auto a,auto b){return a.cost<b.cost;})-layer.begin());out[size_t(i)]=layer[size_t(chosen)].f;chosen=layer[size_t(chosen)].previous;}
 return out;
}
struct ScoreItem {int note=-1;double beat=0,duration=.5;bool rest=true;};
inline std::vector<ScoreItem> scoreItems(const Song& song){
 auto notes=melodyNotes(song);std::vector<ScoreItem> out;double cursor=0;
 auto rests=[&](double to){while(cursor<to-1e-6){double boundary=(std::floor(cursor/4)+1)*4;double length=std::min(to-cursor,boundary-cursor);double step=length>=4?4:length>=2?2:length>=1?1:.5;out.push_back({-1,cursor,step,true});cursor+=step;}};
 for(int i=0;i<int(notes.size());i++){auto n=notes[size_t(i)];double at=n.scoreBeat>=0?n.scoreBeat:std::round(n.beat*2)/2.;double duration=n.scoreDuration>0?n.scoreDuration:std::max(.5,std::round(n.duration*2)/2.);if(i+1<int(notes.size())){auto next=notes[size_t(i+1)];double nextAt=next.scoreBeat>=0?next.scoreBeat:std::round(next.beat*2)/2.;duration=std::min(duration,nextAt-at);}
  at=std::max(cursor,at);rests(at);duration=std::min(duration,song.settings.bars*4.-at);duration=std::min(duration,(std::floor(at/4)+1)*4-at);if(duration<=0)continue;out.push_back({i,at,duration,false});cursor=at+duration;}
 rests(song.settings.bars*4.);return out;
}
}
