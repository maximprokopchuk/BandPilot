#include "Files.h"
#include "BandAssets.h"
#include "ScorePane.h"
#include "IdeaPane.h"
#include "WorkstationTheme.h"
using namespace juce;
class BandEditor;
class BandProcessor:public AudioProcessor {
 SpinLock guard;hp::Song state;hp::Arrangement arrangement;
 std::shared_ptr<const hp::Performance> published,playing;std::vector<std::shared_ptr<const hp::Performance>> retired;uint64_t revision=1,seen=0;
 hp::Synth synth,audition;int previewRemaining=0,region=0;double sampleRateHz=48000,phase=0,expected=0;int next=0;bool wasPlaying=false;std::array<bool,4> oldEnabled{true,true,true,true};
 MidiBuffer out;SpinLock previewGuard;std::array<int,8> previewPitches{};int previewCount=0;hp::Settings previewSettings;bool previewPending=false;std::atomic<bool> resetTransport{false};
 void panic(int sample){synth.reset();for(int ch:hp::channels)out.addEvent(MidiMessage::allNotesOff(ch),sample);}
 void replacePerformance(std::shared_ptr<const hp::Performance> value){if(published)retired.push_back(published);published=std::move(value);++revision;}
 void collect(){retired.erase(std::remove_if(retired.begin(),retired.end(),[](auto& value){return value.use_count()==1;}),retired.end());}
 void rebuild(){hp::Song idea;hp::Arrangement parts;{SpinLock::ScopedLockType lock(guard);idea=state;parts=arrangement;}auto value=std::make_shared<hp::Performance>(hp::performance(idea,parts,songMode));{SpinLock::ScopedLockType lock(guard);replacePerformance(std::move(value));}collect();}
public:
 std::atomic<int> previewNote{-1},playingSection{-1};std::atomic<double> jumpBeat{-1},regionStart{0};
 std::atomic<bool> run{false},follow{true},backing{true},active{false},songMode{false};std::atomic<double> position{0},liveBpm{100};std::atomic<uint64_t> uiRevision{0},restoreRevision{0};
 std::array<std::atomic<float>,4> gains{{.8f,.75f,.8f,.7f}};
 BandProcessor():AudioProcessor(BusesProperties().withOutput("Output",AudioChannelSet::stereo(),true)){hp::harmony(state);hp::arrange(state);published=std::make_shared<hp::Performance>(hp::performance(state,{},false));}
 hp::Song snapshot(){SpinLock::ScopedLockType lock(guard);return state;}
 hp::Arrangement snapshotArrangement(){SpinLock::ScopedLockType lock(guard);return arrangement;}
 std::shared_ptr<const hp::Performance> viewPerformance(){SpinLock::ScopedLockType lock(guard);return published;}
 hp::Performance snapshotPerformance(){SpinLock::ScopedLockType lock(guard);return *published;}
 void publish(hp::Song song,bool regenerate=true,bool notifyAudio=true){if(regenerate)hp::arrange(song);{SpinLock::ScopedLockType lock(guard);state=std::move(song);}if(notifyAudio)rebuild();++uiRevision;}
 bool publishArrangement(hp::Arrangement value){if(!hp::validArrangement(value))return false;{SpinLock::ScopedLockType lock(guard);arrangement=std::move(value);if(arrangement.sections.empty())songMode=false;}rebuild();++uiRevision;return true;}
 bool setSongMode(bool value){if(value&&snapshotArrangement().sections.empty())return false;songMode=value;resetTransport=true;rebuild();++uiRevision;return true;}
 void previewChord(const std::vector<int>& pitches,const hp::Settings& settings){SpinLock::ScopedLockType lock(previewGuard);previewSettings=settings;previewCount=std::min(8,int(pitches.size()));for(int i=0;i<previewCount;i++)previewPitches[i]=pitches[size_t(i)];previewPending=true;}
 std::array<float,4> mix()const{std::array<float,4> a;for(int i=0;i<4;i++)a[i]=gains[i].load();if(backing)a[1]=0;return a;}
 var project(){hp::Song idea;hp::Arrangement parts;{SpinLock::ScopedLockType lock(guard);idea=state;parts=arrangement;}std::array<float,4> g;for(int i=0;i<4;i++)g[i]=gains[i];return hp::encodeProject(idea,parts,songMode,g,backing,follow);}
 bool restore(var v){hp::Song s;hp::Arrangement a;std::array<float,4> g;bool b,f,mode;if(!hp::decodeProject(v,s,a,mode,g,b,f))return false;auto value=std::make_shared<hp::Performance>(hp::performance(s,a,mode));for(int i=0;i<4;i++)gains[i]=g[i];backing=b;follow=f;run=false;songMode=mode;{SpinLock::ScopedLockType lock(guard);state=std::move(s);arrangement=std::move(a);replacePerformance(std::move(value));}collect();resetTransport=true;++restoreRevision;++uiRevision;return true;}
 const String getName()const override{return "Band Pilot";}bool acceptsMidi()const override{return false;}bool producesMidi()const override{return true;}double getTailLengthSeconds()const override{return 2;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const String getProgramName(int)override{return "Session";}void changeProgramName(int,const String&)override{}
 bool hasEditor()const override{return true;}AudioProcessorEditor* createEditor()override;
 bool isBusesLayoutSupported(const BusesLayout& l)const override{return l.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void getStateInformation(MemoryBlock& b)override{auto text=JSON::toString(project());b.replaceAll(text.toRawUTF8(),text.getNumBytesAsUTF8());}
 void setStateInformation(const void* data,int bytes)override{if(bytes>0&&bytes<32000000)restore(JSON::parse(String::fromUTF8(static_cast<const char*>(data),bytes)));}
 void prepareToPlay(double rate,int block)override{sampleRateHz=rate;synth.prepare(rate);audition.prepare(rate);previewRemaining=0;phase=0;expected=0;seen=0;wasPlaying=false;out.ensureSize(size_t(std::max(65536,block*64)));}
 void releaseResources()override{}
 void renderPreview(AudioBuffer<float>& audio){if(previewRemaining<=0)return;for(int i=0;i<audio.getNumSamples()&&previewRemaining>0;i++,previewRemaining--){if(previewRemaining==int(sampleRateHz*.15))audition.releaseHeld();auto f=audition.frame({.75f,.75f,0,0});float fade=float(std::min(1.,previewRemaining/(sampleRateHz*.005)));for(int ch=0;ch<2;ch++)audio.setSample(ch,i,jlimit(-.999f,.999f,audio.getSample(ch,i)+f[ch]*fade));}if(previewRemaining==0)audition.reset();}
 void processBlock(AudioBuffer<float>& audio,MidiBuffer& midi)override{
  ScopedNoDenormals no;audio.clear();out.clear();bool changed=false;
  {SpinLock::ScopedTryLockType lock(guard);if(lock.isLocked()&&seen!=revision){playing=published;seen=revision;changed=true;}}
  if(!playing)return;auto& perf=*playing;auto& timeline=perf.timeline;double bpm=perf.bpm;bool isPlaying=run.load(),synced=false;double hostBeat=0;
  if(follow)if(auto* head=getPlayHead())if(auto pos=head->getPosition())if(auto ppq=pos->getPpqPosition()){synced=true;isPlaying=pos->getIsPlaying();hostBeat=*ppq;bpm=pos->getBpm().orFallback(bpm);}
  if(changed&&!perf.regions.empty())audition.configure(perf.regions.front().settings);
  if(int note=previewNote.exchange(-1);note>=0){audition.reset();audition.event({0,note,100,1});previewRemaining=int(sampleRateHz*.65);}
  {SpinLock::ScopedTryLockType lock(previewGuard);if(lock.isLocked()&&previewPending){audition.configure(previewSettings);audition.reset();for(int i=0;i<previewCount;i++)audition.event({0,previewPitches[i],96,0});previewRemaining=int(sampleRateHz*.8);previewPending=false;}}
  bpm=jlimit(1.,999.,bpm);liveBpm=bpm;double length=timeline.beats,delta=bpm/(60*sampleRateHz);auto wrap=[&](double beat){double x=std::fmod(beat,length);return x<0?x+length:x;};
  bool reset=resetTransport.exchange(false);double jump=jumpBeat.exchange(-1);if(!synced&&(reset||jump>=0))phase=jump>=0?jump:0;double start=synced?wrap(hostBeat):wrap(phase);bool seek=synced&&std::abs(start-expected)>std::max(.0001,delta*2);
  auto levels=mix();std::array<bool,4> enabled;bool mixChanged=false;for(int i=0;i<4;i++){enabled[i]=levels[i]>0;mixChanged|=enabled[i]!=oldEnabled[i];}oldEnabled=enabled;
  bool restart=changed||seek||mixChanged||reset||jump>=0||isPlaying!=wasPlaying;
  if(restart){panic(0);phase=start;next=0;region=std::max(0,hp::regionAt(perf,phase));if(!perf.regions.empty())synth.configure(perf.regions[size_t(region)].settings);
   if(isPlaying){int held[4][128]={};while(next<timeline.size&&timeline.events[size_t(next)].beat<phase-1e-8){auto e=timeline.events[size_t(next++)];held[e.track][e.pitch]=e.velocity;}for(int t=0;t<4;t++)if(enabled[t]&&t!=3)for(int n=0;n<128;n++)if(held[t][n]){synth.event({phase,n,held[t][n],t});out.addEvent(MidiMessage::noteOn(hp::channels[t],n,(uint8)held[t][n]),0);}}
  }
  if(!isPlaying){if(!synced&&jump<0)phase=0;active=false;position=phase;playingSection=-1;midi.swapWith(out);wasPlaying=false;expected=phase;renderPreview(audio);return;}
  phase=start;
  for(int i=0;i<audio.getNumSamples();i++){
   if(region+1<int(perf.regions.size())&&phase>=perf.regions[size_t(region)].end){region++;synth.configure(perf.regions[size_t(region)].settings);}
   while(next<timeline.size&&timeline.events[size_t(next)].beat<=phase+1e-8){auto e=timeline.events[size_t(next++)];if(enabled[e.track]){synth.event(e);out.addEvent(e.velocity?MidiMessage::noteOn(hp::channels[e.track],e.pitch,(uint8)e.velocity):MidiMessage::noteOff(hp::channels[e.track],e.pitch),i);}}
   auto frame=synth.frame(levels);audio.setSample(0,i,frame[0]);audio.setSample(1,i,frame[1]);phase+=delta;
   if(phase>=length){phase-=length;synth.releaseHeld();for(int ch:hp::channels)out.addEvent(MidiMessage::allNotesOff(ch),i);next=0;region=0;synth.configure(perf.regions[0].settings);}
  }
  active=true;position=phase;playingSection=perf.regions[size_t(region)].section;regionStart=perf.regions[size_t(region)].beat;expected=phase;wasPlaying=true;midi.swapWith(out);renderPreview(audio);
 }
};
#include "Editor.h"
AudioProcessorEditor* BandProcessor::createEditor(){return new BandEditor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new BandProcessor;}
