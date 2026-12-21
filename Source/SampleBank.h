#pragma once
#include "Language.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <mutex>
#include <vector>
namespace hp {
struct Recording {
 int kind=0,root=60,art=0,low=1,high=127,round=0,rate=44100,frames=0,channels=1;
 std::vector<float> pcm;
};
class SampleBank {
 std::vector<Recording> samples;
 bool read(const juce::File& path){
  juce::FileInputStream in(path);if(!in.openedOk()||in.readInt()!=0x32425042||in.readInt()!=1)return false;
  int count=in.readInt();if(count<1||count>1500)return false;
  juce::FlacAudioFormat format;
  for(int i=0;i<count;i++){
   if(in.getNumBytesRemaining()<40)return false;Recording r;
   r.kind=in.readInt();r.root=in.readInt();r.art=in.readInt();r.low=in.readInt();r.high=in.readInt();r.round=in.readInt();r.rate=in.readInt();r.frames=in.readInt();r.channels=in.readInt();int bytes=in.readInt();
   if(r.kind<0||r.kind>5||r.root<0||r.root>127||r.art<0||r.art>8||r.low<1||r.high>127||r.low>r.high||r.round<0||r.round>15||r.rate!=44100||r.frames<2||r.frames>44100*8||(r.channels!=1&&r.channels!=2)||bytes<1||bytes>4000000||bytes>in.getNumBytesRemaining())return false;
   juce::MemoryBlock data;if(in.readIntoMemoryBlock(data,bytes)!=bytes)return false;
   std::unique_ptr<juce::AudioFormatReader> reader(format.createReaderFor(new juce::MemoryInputStream(data,false),true));
   if(!reader||reader->sampleRate!=r.rate||reader->numChannels!=unsigned(r.channels)||reader->lengthInSamples!=r.frames)return false;
   juce::AudioBuffer<float> buffer(r.channels,r.frames);if(!reader->read(&buffer,0,r.frames,0,true,true))return false;
   r.pcm.resize(size_t(r.frames*r.channels));
   for(int f=0;f<r.frames;f++)for(int c=0;c<r.channels;c++){float v=buffer.getSample(c,f);if(!std::isfinite(v))return false;r.pcm[size_t(f*r.channels+c)]=v;}
   samples.push_back(std::move(r));
  }
  return in.getNumBytesRemaining()==0;
 }
 static juce::File locate(){
  auto env=juce::SystemStats::getEnvironmentVariable("BANDPILOT_SOUND_DIR",{});if(env.isNotEmpty())return juce::File(env);
  std::vector<juce::File> dirs;
  #if JUCE_MAC
   dirs.emplace_back("/Library/Application Support/Band Pilot");
  #elif JUCE_WINDOWS
   dirs.push_back(juce::File::getSpecialLocation(juce::File::commonApplicationDataDirectory).getChildFile("Band Pilot"));
  #else
   dirs.emplace_back("/usr/share/band-pilot");
  #endif
  auto exe=juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory();
  for(int i=0;i<6;i++){dirs.push_back(exe.getChildFile("Sound"));dirs.push_back(exe.getChildFile("Resources/Sound"));exe=exe.getParentDirectory();}
  dirs.push_back(juce::File::getCurrentWorkingDirectory().getChildFile("Sound"));
  for(auto d:dirs)if(d.getChildFile("Guitar.bpb").existsAsFile())return d;
  return {};
 }
public:
 bool ready=false;juce::String error;juce::File directory;
 SampleBank(){directory=locate();if(directory==juce::File()){error=bandUI::text("Не найден звуковой банк. Установи полный пакет Band Pilot.");return;}
  for(auto name:{"Guitar.bpb","Bass.bpb","Drums.bpb"})if(!read(directory.getChildFile(name))){error="Invalid sound bank: "+juce::String(name);samples.clear();return;}
  std::array<int,6> counts{};for(auto& r:samples)counts[r.kind]++;ready=std::all_of(counts.begin(),counts.end(),[](int n){return n>0;});if(!ready)error="Incomplete sound bank";
 }
 static std::shared_ptr<const SampleBank> shared(){static auto bank=std::make_shared<const SampleBank>();return bank;}
 size_t count()const{return samples.size();}
 size_t pcmBytes()const{size_t n=0;for(auto& s:samples)n+=s.pcm.size()*sizeof(float);return n;}
 const Recording* choose(int kind,int pitch,int velocity,unsigned round)const noexcept{
  const Recording* options[16]{};int count=0,best=1000;
  for(auto& r:samples){if(r.kind!=kind||velocity<r.low||velocity>r.high)continue;int distance=std::abs(pitch-r.root);if(kind>=3&&distance!=0)continue;
   if(distance<best){best=distance;count=0;}if(distance==best&&count<16)options[count++]=&r;
  }
  return count?options[round%unsigned(count)]:nullptr;
 }
};
}
