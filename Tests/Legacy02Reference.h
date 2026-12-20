// Frozen v0.2.0 reference for project compatibility. Do not edit.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>
namespace hp02 {
constexpr double pi=3.14159265358979323846;
inline int pc(int n){return (n%12+12)%12;}
inline const std::array<std::string,12> names={"C","C#","D","Eb","E","F","F#","G","Ab","A","Bb","B"};
inline const std::array<std::array<int,7>,5> scales={{{0,2,3,5,7,8,10},{0,2,4,5,7,9,11},{0,2,3,5,7,9,10},{0,2,4,5,7,9,10},{0,2,3,5,7,8,11}}};
struct Settings {int key=9,mode=0,style=0,bars=8,bpm=100,density=55,amp=-1,bass=-1,kit=-1; uint32_t harmonySeed=1,melodySeed=2;};
struct Chord {int root=9,quality=1,degree=0;bool locked=false;bool operator==(const Chord&)const=default;};
// major, minor, diminished, dominant seventh, minor seventh, major seventh, power fifth
inline const std::array<std::vector<int>,7> intervals={{{0,4,7},{0,3,7},{0,3,6},{0,4,7,10},{0,3,7,10},{0,4,7,11},{0,7,12}}};
inline const std::array<std::string,7> suffix={"","m","dim","7","m7","maj7","5"};
inline std::string chordName(Chord c){return names[pc(c.root)]+suffix[std::clamp(c.quality,0,6)];}
inline Chord diatonic(const Settings& s,int degree){
 degree=std::clamp(degree,0,6);auto a=scales[std::clamp(s.mode,0,4)];
 auto at=[&](int i){return a[i%7]+12*(i/7);};
 int third=at(degree+2)-at(degree),fifth=at(degree+4)-at(degree);
 return {pc(s.key+a[degree]),fifth==6?2:(third==3?1:0),degree,false};
}
struct Note {double beat=0,duration=1;int pitch=60,velocity=90,track=0,art=0;bool operator==(const Note&)const=default;};
struct Song {Settings settings;std::array<Chord,16> chords{};std::vector<Note> notes;};
inline void sanitise(Settings& s){s.key=std::clamp(s.key,0,11);s.mode=std::clamp(s.mode,0,4);s.style=std::clamp(s.style,0,2);s.bars=std::clamp(s.bars,1,16);s.bpm=std::clamp(s.bpm,40,240);s.density=std::clamp(s.density,10,95);s.amp=std::clamp(s.amp,-1,2);s.bass=std::clamp(s.bass,-1,1);s.kit=std::clamp(s.kit,-1,2);}
inline void harmony(Song& song){
 auto& s=song.settings;sanitise(s);std::mt19937 rng(s.harmonySeed);
 const int minor[6][8]={{0,5,2,6,0,5,3,4},{0,3,5,4,0,6,5,4},{0,6,5,6,0,3,5,4},{0,2,6,3,0,5,3,4},{0,5,3,6,0,5,4,4},{0,3,0,6,5,3,4,4}};
 const int major[6][8]={{0,4,5,3,0,4,3,4},{0,5,3,4,0,5,1,4},{0,3,4,0,5,3,1,4},{0,1,3,4,0,5,3,4},{0,5,1,4,0,3,4,4},{0,3,0,4,5,3,1,4}};
 int choice=int(rng()%6);bool bright=s.mode==1||s.mode==3;
 const int blues[12]={0,0,0,0,3,3,0,0,4,3,0,4};
 for(int b=0;b<s.bars;b++)if(!song.chords[b].locked){
  int degree=s.style==2?blues[b%12]:(bright?major[choice][b%8]:minor[choice][b%8]);
  if(s.style!=2&&b>0&&b%4!=3&&rng()%4==0){
   switch(degree){case 0:degree=5;break;case 5:degree=rng()%2?0:3;break;case 2:degree=5;break;case 3:degree=1;break;case 6:degree=4;break;default:break;}
  }
  if(b==s.bars-1&&s.style!=2)degree=4;
  auto c=diatonic(s,degree);
  if(s.style==2){c.root=pc(s.key+(degree==3?5:degree==4?7:0));c.quality=bright?3:(degree==4?3:4);}
  if(s.style==1)c.quality=6;
  song.chords[b]=c;
 }
}
inline std::vector<int> voicing(Chord c,int previousRoot){
 std::vector<int> best;double cost=1e9;
 for(int octave=3;octave<=5;octave++)for(size_t inv=0;inv<intervals[c.quality].size();inv++){
  std::vector<int> v;auto iv=intervals[c.quality];
  for(size_t n=0;n<iv.size();n++){int i=int((n+inv)%iv.size());v.push_back(pc(c.root)+12*octave+iv[i]+(n+inv>=iv.size()?12:0));}
  if(v.front()<45||v.back()>79)continue;
  double score=std::abs(v.front()-previousRoot)+.18*std::abs(v.back()-67);
  if(score<cost){best=v;cost=score;}
 }
 if(best.empty())for(int n:intervals[c.quality])best.push_back(48+pc(c.root)+n);
 return best;
}
inline void arrange(Song& song){
 auto s=song.settings;sanitise(s);song.settings=s;song.notes.clear();std::mt19937 rng(s.melodySeed);
 auto add=[&](int t,double b,double d,int n,int v,int art=0){if(b>=0&&b<s.bars*4.)song.notes.push_back({b,std::min(d,s.bars*4.-b),std::clamp(n,0,127),std::clamp(v,1,127),t,art});};
 int prev=53,melodyPrev=69;std::array<int,8> motif{},gate{};
 for(int i=0;i<8;i++){motif[i]=int(rng()%5)-2;gate[i]=int(rng()%100);}
 for(int b=0;b<s.bars;b++){
  auto c=song.chords[b];
  int guitarRoot=(s.style==1?36:40)+pc(c.root-(s.style==1?0:4));
  std::vector<int> v;
  if(c.quality==6)v={guitarRoot,guitarRoot+7,guitarRoot+12};
  else {
   int third=(c.quality==1||c.quality==2||c.quality==4)?3:4;
   int fifth=c.quality==2?6:7;
   v={guitarRoot,guitarRoot+fifth,guitarRoot+12,guitarRoot+12+third,guitarRoot+12+fifth};
   if(c.quality==3||c.quality==4)v[2]=guitarRoot+10;
   if(c.quality==5)v[2]=guitarRoot+11;
  }
  auto jitter=[&](double amount){return (double(rng()%1001)/1000.-.5)*amount;};
  auto strum=[&](double at,double length,int velocity,bool up,int art){
   for(size_t i=0;i<v.size();i++){
    int n=v[up?v.size()-1-i:i];double delay=i*(s.style==1?.005:.012);
    add(0,b*4+at+delay,length,n,velocity-int(i*2)+int(rng()%7)-3,art);
   }
  };
  if(s.style==0){
   int pattern=int((s.harmonySeed+b/4)%3);
   if(pattern==0){strum(0,1.34,104,false,0);strum(1.5,.32,78,true,0);strum(2,1.12,99,false,0);strum(3.5,.32,82,true,0);}
   else if(pattern==1){strum(0,.84,103,false,0);strum(1.5,.30,82,true,0);strum(2,.78,98,false,0);strum(3,.30,87,false,0);strum(3.5,.31,80,true,0);}
   else{strum(0,1.75,100,false,0);strum(2,1.32,97,false,0);strum(3.5,.31,81,true,0);}
  }
  if(s.style==1){
   for(int step=0;step<8;step++){
    if(step==3&&b%4==1)continue;
    bool open=step==0||step==4||(b%4==3&&step==7);
    strum(step*.5,open?.36:.18,open?112:91,false,open?0:1);
    if(b%4==2&&(step==2||step==6))strum(step*.5+.25,.13,82,true,1);
   }
  }
  if(s.style==2){
   for(int beat=0;beat<4;beat++)strum(beat+(beat%2?.014:0),.43,beat%2?88:98,false,0);
   if(b%2==1)strum(3+2./3.,.21,75,true,1);
  }
  int bass=s.style==1?24+pc(c.root):28+pc(c.root-4);
  if(s.style==2){
   int walking[4]={0,c.quality==4?3:4,7,9};
   for(int i=0;i<4;i++)add(2,b*4+i+std::max(0.,jitter(.008)),.91,bass+walking[i],94+int(rng()%10)-5);
   if(b%4==3)add(2,b*4+3+2./3.,.24,bass+11,80);
  }else if(s.style==1){
   for(int i=0;i<8;i++)if(!(i==3&&b%4==1))add(2,b*4+i*.5,.34,bass,i%4==0?111:91+int(rng()%8));
  }else{
   for(double at:{0.,1.5,2.,3.,3.5})add(2,b*4+at,.40,bass+(at==3?7:0),at==0||at==2?103:88+int(rng()%8));
  }
  int hat=(s.style==1&&b%4>=2)?51:42;
  for(int i=0;i<8;i++){
   double swing=(s.style==2&&i%2)?1./6.:0.;double at=i*.5+swing;
   int vel=(i%2?59:82)+int(rng()%13)-6;
   add(3,b*4+at+std::max(0.,jitter(.009)),.08,hat,vel);
   if(i==2||i==6)add(3,b*4+at+(s.style==2?.025:.010),.12,38,103+int(rng()%10)-5);
  }
  if(s.style==0){for(double at:{0.,2.})add(3,b*4+at,.12,36,110+int(rng()%8)-4);if(b%2==1)add(3,b*4+2.75,.12,36,92);else add(3,b*4+1.5,.12,36,95);}
  if(s.style==1){for(double at:{0.,.75,1.5,2.,2.5,3.25,3.5})add(3,b*4+at,.10,36,at==0||at==2?116:99+int(rng()%10));}
  if(s.style==2){for(double at:{0.,2.})add(3,b*4+at,.12,36,101);if(b%2==1)add(3,b*4+3+2./3.,.08,38,43);}
  if(b%4==0)add(3,b*4,.1,49,s.style==2?79:105);
  if(b%4==3){
   if(s.style==1){add(3,b*4+3,.1,50,100);add(3,b*4+3.25,.1,47,94);add(3,b*4+3.5,.1,43,107);add(3,b*4+3.75,.1,38,111);}
   else {add(3,b*4+3.5,.1,38,64);add(3,b*4+(s.style==2?3+2./3.:3.75),.1,s.style==2?38:47,84);}
  }
  for(int i=0;i<8;i++){
   bool strong=i==0||i==4;bool ending=b==s.bars-1&&i>=4;
   if(ending&&i!=4)continue;
   if(!strong&&gate[i]>s.density+(b%4==2?12:0))continue;
   std::vector<int> candidates;
   for(int pitch=60;pitch<=83;pitch++){
    bool allowed=false;
    if(strong){for(int x:intervals[c.quality])if(pc(pitch)==pc(c.root+x))allowed=true;}
    else if(s.style==2){const int bluesScale[]={0,3,5,6,7,10};for(int x:bluesScale)if(pc(pitch)==pc(s.key+x))allowed=true;}
    else for(int x:scales[s.mode])if(pc(pitch)==pc(s.key+x))allowed=true;
    if(allowed)candidates.push_back(pitch);
   }
   int target=melodyPrev+motif[i]+(b%4==2?2:0);
   if(i==0&&b%4==0)target=69+pc(c.root-9);
   if(ending)target=60+pc(s.key);
   int pitch=*std::min_element(candidates.begin(),candidates.end(),[&](int a,int z){return std::abs(a-target)<std::abs(z-target);});
   double duration=ending?1.8:(strong?.8:.4);
   double t=i*.5+(s.style==2&&i%2?1./6.:0.);
   add(1,b*4+t,duration,pitch,strong?98:78+int(rng()%13));melodyPrev=pitch;
  }
 }
 std::stable_sort(song.notes.begin(),song.notes.end(),[](auto a,auto b){return a.beat<b.beat;});
 int last[4][128];for(auto& row:last)for(int& n:row)n=-1;
 for(int i=0;i<int(song.notes.size());i++){auto& n=song.notes[i];int& old=last[n.track][n.pitch];
  if(old>=0){auto& p=song.notes[old];p.duration=std::min(p.duration,std::max(.001,n.beat-p.beat-.001));}old=i;
 }
}
struct Event {double beat=0;int pitch=0,velocity=0,track=0,art=0;};
struct Timeline {std::array<Event,8192> events{};int size=0;double beats=32;};
inline Timeline timeline(const Song& s){
 Timeline t;t.beats=s.settings.bars*4.;
 for(auto n:s.notes){if(t.size+2>int(t.events.size()))break;t.events[t.size++]={n.beat,n.pitch,n.velocity,n.track,n.art};t.events[t.size++]={n.beat+n.duration,n.pitch,0,n.track,n.art};}
 std::sort(t.events.begin(),t.events.begin()+t.size,[](auto a,auto b){return a.beat==b.beat?a.velocity<b.velocity:a.beat<b.beat;});return t;
}
}
