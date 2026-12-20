#include "../Source/Fingering.h"
#include "Legacy02Reference.h"
#include <iostream>
#include <set>
#include <stdexcept>
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(){try{
 int cases=0;
 for(int key=0;key<12;key++)for(int mode=0;mode<9;mode++)for(int style=0;style<3;style++)for(int genre=0;genre<6;genre++){
  hp::Song song;auto& s=song.settings;s.key=key;s.mode=mode;s.style=style;s.genre=genre;s.borrow=0;s.complexity=(cases%4)*30;s.harmonySeed=17+cases;s.melodySeed=42+cases;s.bars=cases%2?8:12;
  hp::harmony(song);auto copy=song;hp::harmony(copy);check(copy.chords==song.chords,"non-deterministic harmony");
  for(int b=0;b<s.bars;b++)for(int x:hp::intervals[song.chords[b].quality])check(hp::inScale(song.chords[b].root+x,s),"strict modal chord outside mode");
  hp::arrange(song);copy=song;hp::arrange(copy);check(copy.notes==song.notes,"non-deterministic arrangement");
  auto melody=hp::melodyNotes(song);check(!melody.empty(),"empty melody");for(auto n:melody)check(hp::playable(n.pitch,s),"unplayable generated melody");
  auto items=hp::scoreItems(song);double cursor=0;for(auto item:items){check(std::abs(item.beat-cursor)<1e-7,"gap in score coverage");check(item.duration>0,"invalid score duration");check(item.beat+item.duration<=4*(int(item.beat/4)+1)+1e-7,"note crosses unnotated barline");cursor+=item.duration;}check(std::abs(cursor-s.bars*4.)<1e-7,"incomplete score");
  auto t=hp::timeline(song);check(t.size==int(song.notes.size()*2),"timeline truncated");int held[4][128]={};for(int i=0;i<t.size;i++){auto e=t.events[i];held[e.track][e.pitch]+=e.velocity?1:-1;check(held[e.track][e.pitch]>=0,"unmatched note off");}for(auto& row:held)for(int n:row)check(n==0,"stuck note");
  s.flags=hp::NoSevenths|hp::Pedal;s.borrow=100;s.complexity=100;hp::harmony(song);for(int b=0;b<s.bars;b++){check(song.chords[b].root==s.key,"pedal root changed");check(hp::noSeventh(song.chords[b].quality),"seventh excluded but generated");}
  s.flags=0;s.ending=1;hp::harmony(song);check(song.chords[s.bars-1].root==s.key,"tonic ending failed");song.chords[1].locked=true;auto locked=song.chords[1];s.harmonySeed++;hp::harmony(song);check(song.chords[1]==locked,"locked chord changed");cases++;
 }
 for(auto preset:hp::tuningPresets)for(int mode=0;mode<9;mode++)for(int opens=0;opens<2;opens++){
  hp::Song song;auto& s=song.settings;s.tuning=preset.notes;s.strings=preset.strings;s.openStrings=opens;s.mode=mode;s.neckPosition=7;hp::harmony(song);hp::arrange(song);auto notes=hp::melodyNotes(song);auto fingers=hp::fingerings(song);check(fingers.size()==notes.size(),"fingering length");
  for(size_t i=0;i<notes.size();i++){auto f=fingers[i];check(f.playable(),"missing fingering");check(f.string<s.strings&&s.tuning[f.string]+f.fret==notes[i].pitch,"TAB pitch mismatch");check(f.fret<=s.maxFret&&f.fret>=(opens?0:1),"fret constraint");check(f.finger==(f.fret==0?0:f.fret-f.position+1)&&f.finger<=4,"invalid finger");}
 }
 hp::Song custom;custom.settings.strings=8;custom.settings.tuning={79,52,61,40,47,30,35,28};custom.settings.maxFret=12;hp::harmony(custom);hp::arrange(custom);for(auto f:hp::fingerings(custom))check(f.playable(),"arbitrary tuning failed");
 custom.notes={{0,1,0,90,1}};check(!hp::fingerings(custom)[0].playable(),"impossible note given fictitious fret");
 std::set<std::string> progressions;for(int seed=0;seed<100;seed++){hp::Song song;song.settings.harmonySeed=seed;song.settings.complexity=90;song.settings.borrow=60;hp::harmony(song);std::string value;for(int b=0;b<8;b++)value+=hp::chordName(song.chords[b])+",";progressions.insert(value);}check(progressions.size()>85,"insufficient harmony variation");
 for(auto [text,pitch]:std::initializer_list<std::pair<const char*,int>>{{"D2",38},{"F#1",30},{"Db3",49},{"E4",64},{"127",127},{"C-1",0},{"bad",-1},{"128",-1},{"E4x",-1}})check(hp::parsePitch(text)==pitch,"pitch parser");
 hp::Settings wish;hp::applyWishes(wish,"миксолидийский блюз без септаккордов, педаль, плавно");check(wish.mode==3&&wish.style==2&&(wish.flags&3)==3&&wish.motion==0,"Russian wishes");hp::applyWishes(wish,"melodic minor metalcore sparse resolve");check(wish.mode==8&&wish.genre==3&&wish.style==1&&wish.density==25&&wish.ending==1,"English wishes");
 for(auto field:{&hp::Settings::genre,&hp::Settings::mood,&hp::Settings::complexity,&hp::Settings::tension,&hp::Settings::borrow,&hp::Settings::motion,&hp::Settings::registerChoice,&hp::Settings::density}){
  int changed=0;for(int seed=1;seed<=12;seed++){hp::Song a;a.settings.harmonySeed=seed;hp::harmony(a);hp::arrange(a);auto b=a;b.settings.*field=field==&hp::Settings::genre?5:field==&hp::Settings::mood?3:field==&hp::Settings::motion?2:field==&hp::Settings::registerChoice?1:90;hp::harmony(b);hp::arrange(b);if(a.chords!=b.chords||a.notes!=b.notes)changed++;}check(changed>=4,"setting has no musical effect");
 }
 int legacy=0;for(int key=0;key<12;key++)for(int mode=0;mode<5;mode++)for(int style=0;style<3;style++)for(int bars:{4,8,12,16}){
  hp::Song now;hp02::Song old;now.settings.algorithm=2;now.settings.key=old.settings.key=key;now.settings.mode=old.settings.mode=mode;now.settings.style=old.settings.style=style;now.settings.bars=old.settings.bars=bars;hp::harmony(now);hp::arrange(now);hp02::harmony(old);hp02::arrange(old);for(int b=0;b<bars;b++)check(now.chords[b].root==old.chords[b].root&&now.chords[b].quality==old.chords[b].quality,"legacy chords changed");check(now.notes.size()==old.notes.size(),"legacy note count changed");for(size_t i=0;i<old.notes.size();i++){auto a=now.notes[i];auto b=old.notes[i];check(a.beat==b.beat&&a.duration==b.duration&&a.pitch==b.pitch&&a.velocity==b.velocity&&a.track==b.track&&a.art==b.art,"legacy arrangement changed");}legacy++;
 }
 std::cout<<"PASS: "<<cases<<" modal/profile cases, 216 tuning/mode/open-string cases, exact pitch/fret/finger mapping, arbitrary tuning, wishes, diverse harmony, "<<legacy<<" frozen 0.2 compatibility cases\n";
}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}}
