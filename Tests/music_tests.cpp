#include "../Source/Music.h"
#include <iostream>
#include <stdexcept>
void check(bool v,const char* msg){if(!v)throw std::runtime_error(msg);}
int main(){
 int cases=0;
 for(int key=0;key<12;key++)for(int mode=0;mode<5;mode++)for(int style=0;style<3;style++)for(int bars:{4,8,12,16}){
  hp::Song song;song.settings.algorithm=2;song.settings.key=key;song.settings.mode=mode;song.settings.style=style;song.settings.bars=bars;
  hp::harmony(song);hp::arrange(song);check(!song.notes.empty(),"empty song");auto copy=song;hp::arrange(copy);check(copy.notes==song.notes,"not deterministic");
  auto locked=song.chords[1];song.chords[1].locked=true;locked.locked=true;song.settings.harmonySeed+=50;hp::harmony(song);check(song.chords[1]==locked,"locked chord changed");
  auto timeline=hp::timeline(song);check(timeline.size==int(song.notes.size()*2),"timeline overflow");
  int active[4][128]={};double prev=-1;
  for(int j=0;j<timeline.size;j++){auto e=timeline.events[j];check(e.beat>=prev,"unsorted event");prev=e.beat;check(e.beat<=bars*4.,"event outside loop");if(e.velocity)active[e.track][e.pitch]++;else active[e.track][e.pitch]--;check(active[e.track][e.pitch]>=0,"unmatched note off");}
  for(auto& row:active)for(int n:row)check(n==0,"stuck note");
  for(auto n:song.notes){check(n.duration>0,"bad duration");if(n.track==1&&std::fmod(n.beat,2.)<.001){auto c=copy.chords[int(n.beat/4)];bool tone=false;for(int x:hp::intervals[c.quality])if(hp::pc(n.pitch)==hp::pc(c.root+x))tone=true;check(tone,"strong beat outside chord");}}
  if(style==1)for(int bar=0;bar<bars;bar++){
   auto first=std::find_if(copy.notes.begin(),copy.notes.end(),[&](auto n){return n.track==2&&std::abs(n.beat-bar*4.)<.001;});
   check(first!=copy.notes.end()&&first->pitch==24+hp::pc(copy.chords[bar].root),"metal bass must stay one octave below guitar, including drop C/D");
  }
  ++cases;
 }
 std::cout<<"PASS: "<<cases<<" key/mode/style/length combinations; determinism, locked chords, note lifetime, melody targets\n";
}
