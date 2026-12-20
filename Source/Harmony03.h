#pragma once
// Included inside hp. Weighted functional movement, modal colour and phrase shape.
inline int weighted(std::mt19937& rng,const std::array<int,7>& weights){int total=0;for(int n:weights)total+=std::max(0,n);unsigned pick=rng()%unsigned(std::max(1,total));for(int i=0;i<7;i++){int n=std::max(0,weights[i]);if(pick<unsigned(n))return i;pick-=unsigned(n);}return 0;}
inline bool noSeventh(int q){return q==0||q==1||q==2||q==6||q==7||q==8||q==9||q==10||q==11||q==12||q==19;}
inline Chord colouredChord(const Settings& s,int degree,std::mt19937& rng){
 auto c=diatonic(s,degree);int detail=s.complexity+(s.genre==5&&s.style==2?22:0)+(s.mood==5?12:0);
 if(s.style==1&&detail<48&&s.genre!=4&&(s.borrow>0||inScale(c.root+7,s))){c.quality=6;return c;}
 int third=intervals[c.quality][1],seventh=scales[s.mode][(degree+6)%7]+((degree+6)>=7?12:0)-scales[s.mode][degree];
 if(detail>25&&int(rng()%100)<detail){
  if(c.quality==19)c.quality=20;
  else if(c.quality==2)c.quality=seventh==10?16:17;
  else if(third==3)c.quality=seventh==11?18:4;
  else c.quality=seventh==11?5:3;
 }
 if(detail>60&&int(rng()%100)<detail-25){if(c.quality==3)c.quality=13;else if(c.quality==4)c.quality=14;else if(c.quality==5)c.quality=15;}
 if(s.mood==5||s.genre==3&&s.style==0||s.genre==5&&s.style==0){if(rng()%3==0)c.quality=third==3?10:9;else if(rng()%4==0)c.quality=rng()%2?7:8;}
 if(s.mood==4&&rng()%4==0)c.quality=8;
 if(detail<25)c.quality=diatonic(s,degree).quality;
 if((s.flags&NoSevenths)&&!noSeventh(c.quality))c.quality=diatonic(s,degree).quality;
 if(s.borrow==0){bool valid=true;for(int n:intervals[c.quality])if(!inScale(c.root+n,s))valid=false;if(!valid)c.quality=diatonic(s,degree).quality;}
 return c;
}
inline void harmony03(Song& song){
 auto& s=song.settings;sanitise(s);std::mt19937 rng(s.harmonySeed);
 const int rock[6][8]={{0,3,4,0,5,3,1,4},{0,6,3,4,0,5,3,4},{0,5,2,6,3,0,5,4},{0,2,5,3,0,5,1,4},{0,1,5,2,3,6,1,4},{0,3,5,2,0,5,3,4}};
 const int metal[6][8]={{0,5,6,4,0,3,5,4},{0,0,6,4,0,5,6,4},{0,6,0,3,0,5,3,4},{0,5,3,6,0,0,5,4},{0,1,5,2,6,3,1,4},{0,0,5,5,3,0,6,4}};
 int degrees[16]{};int previous=0;
 for(int b=0;b<s.bars;b++){
  int target=(s.style==1?metal[s.genre][b%8]:rock[s.genre][b%8]);
  std::array<int,7> weights={5,3,3,5,4,5,3};weights[target]+=15;weights[1]+=s.tension/12;weights[6]+=s.tension/10;weights[4]+=s.tension/15;
  if(previous==0){weights[3]+=7;weights[5]+=7;weights[1]+=3;}
  else if(previous==1||previous==3){weights[4]+=12;weights[6]+=5;}
  else if(previous==4||previous==6){weights[0]+=14;weights[5]+=5;}
  else{weights[1]+=5;weights[3]+=7;weights[4]+=4;}
  if(s.mood==1){weights[2]+=7;weights[3]+=5;}if(s.mood==2){weights[5]+=10;weights[1]+=4;}if(s.mood==3){weights[6]+=8;weights[5]+=6;}if(s.mood==4){weights[3]+=8;weights[4]+=6;}if(s.mood==5){weights[2]+=8;weights[3]+=8;}if(s.mood==6){weights[1]+=7;weights[6]+=8;}
  weights[previous]=std::max(1,weights[previous]/3);int degree=weighted(rng,weights);
  if(b==0)degree=0;
  if(b%4==3&&b!=s.bars-1)degree=(rng()%3==0?6:4);
  if(b==s.bars-1)degree=s.ending==1?0:s.ending==2?(rng()%2?3:5):4;
  if(s.flags&Pedal)degree=0;
  if(song.chords[b].locked)degree=song.chords[b].degree;
  degrees[b]=degree;previous=degree;
 }
 if(s.style==2){
  const int form[12]={0,0,0,0,3,3,0,0,4,3,0,4};
  for(int b=0;b<s.bars;b++)degrees[b]=form[b%12];
  if(s.genre==1||s.genre==3||rng()%2)for(int b=1;b<s.bars;b+=12)degrees[b]=3;
  if(s.genre==5)for(int b=0;b<s.bars;b++){if(b%12==8)degrees[b]=1;if(b%12==9)degrees[b]=4;if(b%12==11)degrees[b]=4;}
  if(s.ending==1)degrees[s.bars-1]=0;
 }
 if(s.flags&Pedal)for(int b=0;b<s.bars;b++)degrees[b]=0;
 for(int b=0;b<s.bars;b++)if(!song.chords[b].locked){
  auto c=colouredChord(s,degrees[b],rng);
  if(s.style==2){bool major=s.mode==1||s.mode==3||s.mode==5;c.root=pc(s.key+(degrees[b]==3?5:degrees[b]==4?7:degrees[b]==1?2:0));c.quality=major?3:(degrees[b]==4?3:4);if(s.genre==5&&s.complexity>=55)c.quality=degrees[b]==1?14:major?13:14;if(s.flags&NoSevenths)c.quality=major?0:degrees[b]==4?0:1;}
  song.chords[b]=c;
 }
 if(s.borrow>0&&!(s.flags&Pedal))for(int b=1;b<s.bars-1;b++)if(!song.chords[b].locked){
  if(int(rng()%100)<s.borrow*(s.tension+30)/180){auto& c=song.chords[b];
   if(s.mood==3||s.mode==6){c.root=pc(s.key+1);c.quality=s.complexity>60&&!(s.flags&NoSevenths)?5:0;}
   else if(rng()%2){c.root=pc(song.chords[b+1].root+7);c.quality=(s.flags&NoSevenths)?0:s.complexity>65?13:3;}
   else{c.root=pc(s.key+((s.mode==1||s.mode==5)?8:10));c.quality=s.complexity>60&&!(s.flags&NoSevenths)?5:0;}
  }
 }
 // Strict modal mode forbids chromatic colour even in a blues profile.
 if(s.borrow==0)for(int b=0;b<s.bars;b++)if(!song.chords[b].locked){bool valid=true;for(int n:intervals[song.chords[b].quality])if(!inScale(song.chords[b].root+n,s))valid=false;if(!valid)song.chords[b]=colouredChord(s,degrees[b],rng);}
}
inline std::vector<int> guitarVoicing(Chord c,int root){
 static const std::array<std::vector<int>,21> shapes={{{0,7,12,16,19},{0,7,12,15,19},{0,6,12,15,18},{0,7,10,16,19},{0,7,10,15,19},{0,7,11,16,19},{0,7,12},{0,7,12,14,19},{0,7,12,17,19},{0,7,16,19,26},{0,7,15,19,26},{0,7,16,21,24},{0,7,15,21,24},{0,10,16,19,26},{0,10,15,19,26},{0,11,16,19,26},{0,6,10,15,18},{0,6,9,15,18},{0,7,11,15,19},{0,8,12,16,20},{0,8,11,16,20}}};std::vector<int> notes;for(int x:shapes[c.quality])if(root+x<=127)notes.push_back(root+x);return notes;
}
inline void arrange03(Song& song){
 auto& s=song.settings;sanitise(s);for(int bar=0;bar<s.bars;bar++)if(song.chordShapes[bar].enabled&&!validChordShape(song.chordShapes[bar],song.chords[bar],s))song.chordShapes[bar]=ChordShape{};
 // Reuse the proven backing performance, then replace guitar/melody and adapt the groove.
 arrange02(song);song.notes.erase(std::remove_if(song.notes.begin(),song.notes.end(),[](auto n){return n.track==0||n.track==1;}),song.notes.end());
 std::mt19937 rhythm(s.harmonySeed^0x91f31u),rng(s.melodySeed);
 auto add=[&](int t,double at,double duration,int pitch,int velocity,int art=0,double sb=-1,double sd=0){if(at>=0&&at<s.bars*4.&&pitch>=0&&pitch<=127)song.notes.push_back({at,std::min(duration,s.bars*4.-at),pitch,std::clamp(velocity,1,127),t,art,sb,sd});};
 int lowest=*std::min_element(s.tuning.begin(),s.tuning.begin()+s.strings);int highest=*std::max_element(s.tuning.begin(),s.tuning.begin()+s.strings);
 for(int b=0;b<s.bars;b++){
  int root=lowest+pc(song.chords[b].root-lowest);while(root+26>110)root-=12;auto v=validChordShape(song.chordShapes[b],song.chords[b],s)?chordShapeNotes(song.chordShapes[b],s):guitarVoicing(song.chords[b],root);
  auto strum=[&](double beat,double length,int vel,bool up,bool muted){for(size_t i=0;i<v.size();i++)add(0,b*4+beat+i*(s.style==1?.005:.012),length,v[up?v.size()-1-i:i],vel-int(i)*2+int(rhythm()%7)-3,muted?1:0);};
  if(s.style==0){
   if(s.genre==3||s.genre==5){for(int i=0;i<8;i++){int idx=(i+(b%2?2:0))%int(v.size());add(0,b*4+i*.5,s.genre==5?1.1:.7,v[idx],76+int(rhythm()%14));}}
   else if(s.genre==1){for(int i=0;i<8;i++)strum(i*.5,.34,i%2?84:105,i%2, i%2==1);}
   else if(s.genre==4){for(double at:{0.,1.5,3.})strum(at,.7,101,false,false);}
   else if(s.genre==2){for(double at:{0.,.75,1.5,2.5,3.5})strum(at,.4,93,int(at*4)%2,false);}
   else{strum(0,1.35,104,false,false);strum(1.5,.32,80,true,false);strum(2,1.10,98,false,false);strum(3.5,.32,83,true,false);}
  }else if(s.style==1){
   if(s.genre==5){strum(0,2.6,112,false,false);strum(3,.8,99,false,false);}
   else{int steps=s.genre==1?16:8;double unit=4./steps;for(int i=0;i<steps;i++){
    if((s.genre==2||s.genre==3)&&(i==3||i==6))continue;
    if(s.genre==4&&(i==2||i==5))continue;
    bool open=i==0||i==steps/2;strum(i*unit,open?.38:unit*.55,open?112:87+int(rhythm()%9),i%2,!open);
   }}
  }else{
   if(s.genre==2){strum(0,1.6,90,false,false);strum(2,1.5,85,true,false);}
   else for(int i=0;i<4;i++){strum(i,.44,i%2?87:99,false,false);if(s.genre==1||s.genre==3)strum(i+2./3.,.20,75,true,true);}
  }
 }
 for(auto& n:song.notes){int bar=int(n.beat/4);double local=n.beat-bar*4.;
  if(n.track==2){int oldRoot=s.style==1?24+pc(song.chords[bar].root):28+pc(song.chords[bar].root-4);int guitarRoot=lowest+pc(song.chords[bar].root-lowest);n.pitch=std::clamp(n.pitch-oldRoot+std::max(0,guitarRoot-12),0,127);}
  if(n.track==2&&s.borrow==0&&!inScale(n.pitch,s)){for(int step=1;step<12;step++){if(n.pitch-step>=0&&inScale(n.pitch-step,s)){n.pitch-=step;break;}if(n.pitch+step<=127&&inScale(n.pitch+step,s)){n.pitch+=step;break;}}}
  if(n.track==3){if(s.style==1&&(s.genre==3||s.genre==5)&&n.pitch==38)n.velocity=(local>1.8&&local<2.3)?111:32;if(s.style==0&&s.genre==5)n.velocity=std::max(25,n.velocity-22);if(s.style==2&&s.genre==4)n.velocity=std::min(127,n.velocity+10);}
 }
 if(s.style==1&&(s.genre==3||s.genre==5))for(int b=0;b<s.bars;b++)add(3,b*4+2.01,.12,38,112);
 if(s.style==1&&s.genre==1)for(int b=0;b<s.bars;b++)for(double at:{.5,1.75,2.75,3.75})add(3,b*4+at,.1,36,96);
 if((s.style==1&&(s.genre==1||s.genre==2||s.genre==3||s.genre==5))||(s.style==0&&(s.genre==4||s.genre==5))||(s.style==2&&s.genre==2)){
  song.notes.erase(std::remove_if(song.notes.begin(),song.notes.end(),[](auto n){return n.track==2;}),song.notes.end());
  for(int b=0;b<s.bars;b++){int root=std::clamp(lowest+pc(song.chords[b].root-lowest)-12,0,115);auto bassHit=[&](double at,double length,int vel){add(2,b*4+at,length,root,vel);};
   if(s.style==1&&s.genre==1)for(int i=0;i<16;i++)bassHit(i*.25,.18,i%4==0?110:91);
   else if(s.style==1&&(s.genre==2||s.genre==3))for(double at:{0.,.5,1.,2.,2.5,3.5})bassHit(at,.30,at==0||at==2?112:91);
   else if(s.style==0&&s.genre==4)for(double at:{0.,1.5,3.})bassHit(at,.65,103);
   else{bassHit(0,1.8,102);bassHit(2,1.7,96);}
  }
 }
 int previous=std::clamp(s.key+60,0,127);std::array<int,8> motif{},gate{};for(int i=0;i<8;i++){motif[i]=int(rng()%7)-3;gate[i]=int(rng()%100);}
 int low=s.registerChoice==1?lowest:s.registerChoice==2?55:s.registerChoice==3?67:55;
 int high=s.registerChoice==1?lowest+19:s.registerChoice==2?highest+12:s.registerChoice==3?highest+s.maxFret:highest+18;
 for(int b=0;b<s.bars;b++)for(int slot=0;slot<8;){
  bool strong=slot==0||slot==4;int length=1;
  if(strong&&s.density<65)length=2;if(s.density<30&&slot==0)length=4;if(!strong&&rng()%5==0)length=2;length=std::min(length,8-slot);
  if(!strong&&gate[slot]>s.density+(b%4==2?12:0)){slot++;continue;}
  if(b==s.bars-1&&slot>=4){if(slot>4)break;length=4;}
  std::vector<int> candidates;
  auto collect=[&](bool bounded){for(int pitch=0;pitch<=127;pitch++){if(!playable(pitch,s)||(bounded&&(pitch<low||pitch>high)))continue;bool allowed=false;
   if(strong){for(int x:intervals[song.chords[b].quality])if(pc(pitch)==pc(song.chords[b].root+x))allowed=true;}else allowed=inScale(pitch,s);
   if(allowed)candidates.push_back(pitch);
  }};collect(true);if(candidates.empty())collect(false);if(candidates.empty()){slot+=length;continue;}
  int leap=s.motion==0?1:s.motion==1?2:4;int target=previous+motif[slot]*leap+(b%4==2?2:0);
  if(slot==0&&b%4==0)target=(low+high)/2+pc(s.key-((low+high)/2));
  int pitch=*std::min_element(candidates.begin(),candidates.end(),[&](int a,int z){return std::abs(a-target)<std::abs(z-target);});
  double score=b*4+slot*.5;bool swing=s.style==2&&s.genre!=4;double actual=score+(swing&&slot%2?1./6.:0.);double logical=length*.5;
  add(1,actual,logical*.86,pitch,strong?99:80+int(rng()%12),0,score,logical);previous=pitch;slot+=length;
 }
 std::stable_sort(song.notes.begin(),song.notes.end(),[](auto a,auto b){return a.beat<b.beat;});
 int last[4][128];for(auto& r:last)for(int& x:r)x=-1;for(int i=0;i<int(song.notes.size());i++){auto& n=song.notes[i];int& old=last[n.track][n.pitch];if(old>=0){auto& p=song.notes[old];p.duration=std::min(p.duration,std::max(.001,n.beat-p.beat-.001));}old=i;}
}
