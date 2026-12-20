#pragma once
#include "Music.h"
#include "SampleBank.h"
namespace hp {
class Biquad {
 double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
public:
 void clear(){z1=z2=0;}
 void set(double sr,double hz,double q,int type,double db=0){
  hz=std::min(hz,sr*.43);double w=2*pi*hz/sr,c=std::cos(w),s=std::sin(w),alpha=s/(2*q),A=std::pow(10.,db/40),a0;
  if(type==0){b0=(1-c)/2;b1=1-c;b2=b0;a0=1+alpha;a1=-2*c;a2=1-alpha;}
  else if(type==1){b0=(1+c)/2;b1=-(1+c);b2=b0;a0=1+alpha;a1=-2*c;a2=1-alpha;}
  else{b0=1+alpha*A;b1=-2*c;b2=1-alpha*A;a0=1+alpha/A;a1=-2*c;a2=1-alpha/A;}
  b0/=a0;b1/=a0;b2/=a0;a1/=a0;a2/=a0;
 }
 float process(float x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return float(y);}
};
class GuitarAmp {
 Biquad high,pre,cab1,cab2,body,mid;float previous=0;int mode=1;
public:
 void configure(double sr,int setting){mode=std::clamp(setting,0,2);high.set(sr,mode==2?88:70,.707,1);pre.set(sr,7200,.707,0);cab1.set(sr,mode==0?5800:mode==1?4700:4100,.707,0);cab2.set(sr,mode==0?6500:mode==1?5300:4500,.707,0);body.set(sr,mode==2?115:190,.85,2,mode==2?3:1.5);mid.set(sr,mode==2?850:1100,.75,2,mode==2?-4:1.5);}
 void clear(){for(auto* f:{&high,&pre,&cab1,&cab2,&body,&mid})f->clear();previous=0;}
 float frame(float x){x=pre.process(high.process(x));float value=0;float drive=mode==0?1.7f:mode==1?5.8f:16.f;
  for(int i=1;i<=2;i++){float up=previous+(x-previous)*(i*.5f);float first=std::tanh(up*drive);float y=mode==0?first:std::tanh(first*(mode==1?1.6f:2.9f)+.04f)-std::tanh(.04f);value+=y*.5f;}
  previous=x;value=mid.process(body.process(cab2.process(cab1.process(value))));return value*(mode==0?.40f:mode==1?.23f:.22f);
 }
};
struct PlayerVoice {
 const Recording* sample=nullptr;double position=0,increment=1;
 float gain=0,pan=0,envelope=1,damp=0;int pitch=0,track=0,art=0,delay=0;bool held=false;
 float mutedState[2]{};
};
class Synth {
 std::shared_ptr<const SampleBank> bank;
 std::array<PlayerVoice,128> voices{};
 std::array<unsigned,4> rounds{};
 std::array<GuitarAmp,4> amps;
 std::array<Biquad,2> bassLow,bassHigh;
 std::array<std::vector<float>,8> room;
 std::array<int,8> roomAt{},roomLen{};
 std::array<float,8> roomDamp{};
 std::array<std::vector<float>,2> leadDelay;
 int delayAt=0,delayLen=10000,style=0,bassKind=2,drumKind=3;double rate=48000;
 float releaseCoeff=.99f,bassEnvelope=0,roomCoefficient=.3f;
 unsigned noise=0x5193a2;
 unsigned random(){noise^=noise<<13;noise^=noise>>17;noise^=noise<<5;return noise;}
 void start(const Recording* sample,Event e,float pan,float gain,int delay){
  if(!sample)return;auto* target=&voices[0];
  for(auto& v:voices){if(!v.sample){target=&v;break;}if(!v.held&&v.envelope<target->envelope)target=&v;else if(v.position>target->position)target=&v;}
  *target={};target->sample=sample;target->increment=sample->rate/rate*std::pow(2.,(e.pitch-sample->root)/12.);target->gain=gain;target->pan=pan;target->pitch=e.pitch;target->track=e.track;target->held=true;target->art=e.art;target->delay=delay;target->envelope=1;
  if(e.art==1&&e.track==0)target->damp=float(std::exp(-1./(.095*rate)));
 }
public:
 explicit Synth(std::shared_ptr<const SampleBank> recordings=SampleBank::shared()):bank(std::move(recordings)){for(auto& r:room)r.resize(16384);for(auto& d:leadDelay)d.resize(65536);}
 bool ready()const{return bank&&bank->ready;}
 void prepare(double sr){rate=sr;releaseCoeff=float(std::exp(-1./(.022*rate)));const double delays[]={.0297,.0371,.0411,.0437,.0307,.0361,.0423,.0451};for(int i=0;i<8;i++)roomLen[i]=std::clamp(int(delays[i]*rate),2,16383);delayLen=std::clamp(int(.23*rate),2,65535);configure(Settings{});reset();}
 void configure(const Settings& s){style=s.style;int setting=s.amp>=0?s.amp:s.style==0?1:s.style==1?2:0;
  for(auto& a:amps)a.configure(rate,setting);
  bassKind=(s.bass>=0?s.bass:(style==2?0:1))==0?1:2;drumKind=3+(s.kit>=0?s.kit:style);
  for(int c=0;c<2;c++){bassLow[c].set(rate,3600,.707,0);bassHigh[c].set(rate,32,.707,1);}
  roomCoefficient=float(1-std::exp(-2*pi*3800/rate));
 }
 void reset(){for(auto& v:voices)v={};for(auto& a:amps)a.clear();for(int c=0;c<2;c++){bassLow[c].clear();bassHigh[c].clear();std::fill(leadDelay[c].begin(),leadDelay[c].end(),0);}for(auto& r:room)std::fill(r.begin(),r.end(),0);roomAt.fill(0);roomDamp.fill(0);rounds.fill(0);noise=0x5193a2;delayAt=0;bassEnvelope=0;}
 void releaseHeld(){for(auto& v:voices)if(v.track!=3)v.held=false;}
 void event(Event e){
  if(e.velocity==0){if(e.track==3)return;for(auto& v:voices)if(v.sample&&v.pitch==e.pitch&&v.track==e.track&&v.held)v.held=false;return;}
  if(!ready()||e.track<0||e.track>3)return;
  unsigned rr=rounds[e.track]++;float dynamic=.45f+.55f*e.velocity/127.f;
  if(e.track==0){auto* a=bank->choose(0,e.pitch,e.velocity,rr);auto* b=bank->choose(0,e.pitch,e.velocity,rr+1);start(a,e,-.78f,.68f*dynamic,0);start(b,e,.78f,.68f*dynamic,int((.003+double(random()%500)/100000.)*rate));}
  else if(e.track==1)start(bank->choose(0,e.pitch,e.velocity,rr),e,.05f,.85f*dynamic,0);
  else if(e.track==2)start(bank->choose(bassKind,e.pitch,e.velocity,rr),e,0,.85f*dynamic,0);
  else{
   if(e.pitch==42||e.pitch==44)for(auto& v:voices)if(v.track==3&&(v.pitch==46))v.held=false;
   float pan=e.pitch==42?.22f:e.pitch==51?.40f:e.pitch==49?-.52f:e.pitch==57?.5f:e.pitch==50?-.35f:e.pitch==47?.1f:e.pitch==43?.35f:0;
   start(bank->choose(drumKind,e.pitch,e.velocity,rr),e,pan,.83f*std::pow(e.velocity/127.f,.72f),0);
  }
 }
 std::array<float,2> frame(const std::array<float,4>& levels){
  float bus[4][2]{};
  for(auto& v:voices)if(v.sample){
   if(v.delay>0){--v.delay;continue;}auto& s=*v.sample;int i=int(v.position);
   if(i+1>=s.frames||v.envelope<.00003f){v.sample=nullptr;continue;}
   float frac=float(v.position-i);float frame[2];
   for(int c=0;c<2;c++){int ch=s.channels==1?0:c;float a=s.pcm[size_t(i*s.channels+ch)],b=s.pcm[size_t((i+1)*s.channels+ch)];float value=a+(b-a)*frac;
    if(v.art==1&&v.track==0){v.mutedState[c]+=.16f*(value-v.mutedState[c]);value=.42f*value+.58f*v.mutedState[c];}
    frame[c]=value;
   }
   if(v.track!=3&&!v.held)v.envelope*=releaseCoeff;
   if(v.track==3&&!v.held&&(v.pitch==46))v.envelope*=float(std::exp(-1./(.025*rate)));
   if(v.damp>0)v.envelope*=v.damp;
   float gain=v.gain*v.envelope;float left=std::sqrt((1-v.pan)*.5f),right=std::sqrt((1+v.pan)*.5f);
   bus[v.track][0]+=frame[0]*gain*left;bus[v.track][1]+=frame[1]*gain*right;v.position+=v.increment;
  }
  float result[2]{};float dryRoom[2]{};
  for(int c=0;c<2;c++){
   float guitar=amps[c].frame(bus[0][c])*levels[0];float lead=amps[2+c].frame(bus[1][c])*levels[1];
   float delayed=leadDelay[c][delayAt];leadDelay[c][delayAt]=lead+delayed*.22f;lead+=delayed*.20f;
   float bass=bassLow[c].process(bassHigh[c].process(bus[2][c]));bass=std::tanh(bass*1.6f)*.78f*levels[2];
   float drums=bus[3][c]*levels[3]*1.90f;
   result[c]=guitar+lead+bass+drums;dryRoom[c]=guitar*.12f+lead*.18f+drums*.08f;
  }
  if(++delayAt>=delayLen)delayAt=0;
  for(int c=0;c<2;c++){
   float wet=0;for(int j=0;j<4;j++){int k=c*4+j;auto& slot=room[k][roomAt[k]];float value=slot;roomDamp[k]+=roomCoefficient*(value-roomDamp[k]);slot=dryRoom[c]+roomDamp[k]*.66f;wet+=value;if(++roomAt[k]>=roomLen[k])roomAt[k]=0;}
   result[c]=std::tanh((result[c]+wet*.12f)*.95f);
  }
  return {result[0],result[1]};
 }
};
}
