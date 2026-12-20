#include "../Source/Files.h"
#include <iostream>
#include <stdexcept>
using namespace juce;
AudioProcessor* JUCE_CALLTYPE createPluginFilter();
void check(bool b,const char* s){if(!b)throw std::runtime_error(s);}
struct Head:AudioPlayHead {double beat=0,bpm=100;bool playing=false;Optional<PositionInfo> getPosition()const override{PositionInfo p;p.setBpm(bpm);p.setPpqPosition(beat);p.setIsPlaying(playing);return p;}};
int main(int argc,char** argv){
 ScopedJuceInitialiser_GUI gui;
 try{
  auto dir=argc>1?File(String(argv[1])):File::getSpecialLocation(File::tempDirectory).getNonexistentChildFile("harmony-checks",{},false);dir.createDirectory();
  static_assert(sizeof(hp::Synth)<32768,"Engine state must fit normal Windows stack frames");
  auto bank=hp::SampleBank::shared();check(bank->ready,"sample banks unavailable");check(bank->count()==602,"unexpected recording count");
  check(bank->choose(0,40,100,0)!=bank->choose(0,40,100,1),"guitar round robin missing");
  check(bank->choose(1,23,85,0)&&bank->choose(1,23,85,0)->root==23,"bass octave mapping wrong");
  check(bank->choose(3,49,100,0)&&bank->choose(4,36,110,0)&&bank->choose(5,38,70,0),"drum kits incomplete");
  hp::Synth engine(bank);engine.prepare(48000);hp::Settings settings;engine.configure(settings);engine.event({0,49,110,3});double tail=0;for(int i=0;i<12000;i++)engine.frame({1,1,1,1});engine.releaseHeld();for(int i=0;i<12000;i++){auto f=engine.frame({1,1,1,1});tail+=f[0]*f[0];}check(tail>.01,"cymbal tail cut at loop");engine.reset();check(engine.frame({1,1,1,1})[0]==0,"reset must be silent");
  std::unique_ptr<AudioProcessor> p(createPluginFilter());MemoryBlock original;p->getStateInformation(original);
  auto v=JSON::parse(String::fromUTF8((const char*)original.getData(),int(original.getSize())));hp::Song s;std::array<float,4> levels;bool backing,follow;check(hp::decode(v,s,levels,backing,follow),"state decode");
  auto invalid=v.clone();invalid.getDynamicObject()->setProperty("bars",1000000);hp::Song rejected;check(!hp::decode(invalid,rejected,levels,backing,follow),"invalid state accepted");
  Head head;head.playing=true;p->setPlayHead(&head);p->setPlayConfigDetails(0,2,48000,257);p->prepareToPlay(48000,257);
  AudioBuffer<float> buffer(2,257);MidiBuffer midi;double energy=0;int ons=0,melody=0;int held[16][128]={};
  int loops=3;int blocks=int(std::ceil(s.settings.bars*4.*60/head.bpm*48000*loops/257));
  auto consume=[&]{for(auto e:midi){auto m=e.getMessage();if(m.isAllNotesOff()){for(int& n:held[m.getChannel()-1])n=0;}else if(m.isNoteOn()){held[m.getChannel()-1][m.getNoteNumber()]++;ons++;if(m.getChannel()==2)melody++;}else if(m.isNoteOff()){held[m.getChannel()-1][m.getNoteNumber()]--;check(held[m.getChannel()-1][m.getNoteNumber()]>=0,"unmatched runtime note off");}}};
  for(int b=0;b<blocks;b++){head.beat=b*257./48000*head.bpm/60;midi.clear();p->processBlock(buffer,midi);consume();for(int i=0;i<257;i++){auto a=buffer.getSample(0,i);check(std::isfinite(a)&&std::abs(a)<=1,"invalid audio sample");energy+=a*a;}}
  check(ons>500&&energy>50,"playback silent");check(melody==0,"backing contains melody");
  head.playing=false;midi.clear();p->processBlock(buffer,midi);consume();for(auto& row:held)for(int n:row)check(n==0,"stuck note at stop");check(buffer.getMagnitude(0,257)==0,"audio after stop");
  // Seek mid-note, change tempo, and cross a loop boundary.
  head.playing=true;head.beat=7.15;head.bpm=137;midi.clear();p->processBlock(buffer,midi);consume();head.beat=31.999;midi.clear();p->processBlock(buffer,midi);consume();
  head.playing=false;midi.clear();p->processBlock(buffer,midi);consume();for(auto& row:held)for(int n:row)check(n==0,"stuck note after seek");
  p->setStateInformation(original.getData(),int(original.getSize()));MemoryBlock restored;p->getStateInformation(restored);check(original==restored,"state roundtrip changed");
  for(int i=-1;i<4;i++){auto f=dir.getChildFile(i<0?"All.mid":hp::trackNames[i]+".mid");check(hp::writeMidi(s,f,i),"MIDI write failed");MidiFile mf;auto input=f.createInputStream();check(input&&mf.readFrom(*input),"MIDI unreadable");check(mf.getNumTracks()==(i<0?5:2),"MIDI track count");}
  check(hp::writeWav(s,dir.getChildFile("Backing.wav"),{.8f,0,.8f,.7f}),"WAV write failed");WavAudioFormat wav;auto input=dir.getChildFile("Backing.wav").createInputStream();std::unique_ptr<AudioFormatReader> reader(wav.createReaderFor(input.release(),true));check(reader&&reader->numChannels==2&&reader->bitsPerSample==24,"WAV invalid");check(reader->lengthInSamples==921600,"WAV length");
  for(int style=0;style<3;style++){
   hp::Song demo;demo.settings.style=style;demo.settings.key=style==1?4:9;demo.settings.mode=style==2?3:style==1?4:0;demo.settings.bars=style==2?12:8;demo.settings.bpm=style==2?92:style==1?132:100;demo.settings.harmonySeed=17+style;demo.settings.melodySeed=42+style;hp::harmony(demo);hp::arrange(demo);
   String name=style==0?"Rock":style==1?"Metal":"Blues";
   check(hp::writeWav(demo,dir.getChildFile(name+"-Backing.wav"),{.8f,0,.8f,.7f}),"demo backing write failed");
   check(hp::writeWav(demo,dir.getChildFile(name+"-Melody.wav"),{.8f,.75f,.8f,.7f}),"demo melody write failed");
   if(style==0){for(int track=0;track<4;track++){std::array<float,4> solo{};solo[track]=.8f;check(hp::writeWav(demo,dir.getChildFile("Stem-"+hp::trackNames[track]+".wav"),solo),"stem export failed");}}
   check(hp::writeMidi(demo,dir.getChildFile(name+".mid")),"demo MIDI write failed");
   check(dir.getChildFile(name+".bpilot").replaceWithText(JSON::toString(hp::encode(demo,{.8f,.75f,.8f,.7f},true,true))),"demo project write failed");
  }
  auto file=dir.getChildFile("First idea.bpilot");check(file.replaceWithText(JSON::toString(v)),"project write failed");
  std::unique_ptr<AudioProcessorEditor> editor(p->createEditor());check(editor&&editor->getWidth()==1060,"editor creation failed");
  int buttons=0;for(int i=0;i<editor->getNumChildComponents();i++)if(auto* b=dynamic_cast<TextButton*>(editor->getChildComponent(i)))if(b->getButtonText()==String::fromUTF8("Новая гармония")){b->onClick();buttons++;}
  check(buttons==1,"generate UI missing");MemoryBlock changed;p->getStateInformation(changed);check(changed!=original,"generate UI did not change state");
  auto img=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.5f);PNGImageFormat png;auto out=dir.getChildFile("Band-Pilot.png").createOutputStream();check(out&&png.writeImageToStream(img,*out),"snapshot failed");
  std::cout<<"PASS: 602 recordings, guitar round robin, concert-pitch bass, three drum kits, cymbal loop tail, plugin audio/MIDI, 3 loops, backing mute, stop, seek, tempo, state roundtrip, invalid project, 5 MIDI exports, WAV, generate button, native UI snapshot\n";
  if(argc>2){
   VST3PluginFormat format;OwnedArray<PluginDescription> descriptions;format.findAllTypesForFile(descriptions,String(argv[2]));check(descriptions.size()==1,"VST3 not discoverable");
   String error;auto vst=format.createInstanceFromDescription(*descriptions[0],48000,257,error);check(vst!=nullptr,"VST3 load failed");vst->enableAllBuses();head.beat=0;head.playing=true;vst->setPlayHead(&head);vst->prepareToPlay(48000,257);MidiBuffer output;vst->processBlock(buffer,output);check(buffer.getMagnitude(0,257)>.001,"loaded VST3 silent");vst->releaseResources();std::cout<<"PASS: built VST3 discovered, loaded, and rendered audio through JUCE host\n";
  }
  p->releaseResources();
 }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}
}
