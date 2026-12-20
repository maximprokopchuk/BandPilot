#pragma once
// Exact 0.2 generation retained for saved projects. Included inside namespace hp.
inline void harmony02(Song& song){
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
  auto c=diatonic(s,degree);if(c.quality==19)c.quality=0;
  if(s.style==2){c.root=pc(s.key+(degree==3?5:degree==4?7:0));c.quality=bright?3:(degree==4?3:4);}
  if(s.style==1)c.quality=6;
  song.chords[b]=c;
 }
}
inline void arrange02(Song& song){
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
