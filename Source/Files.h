#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "AudioEngine.h"
namespace hp {
inline constexpr int channels[4]={1,2,3,10};
inline const std::array<juce::String,4> trackNames={"Rhythm Guitar","Melody","Bass","Drums"};
inline juce::var encode(const Song& song,const std::array<float,4>& gains,bool backing,bool follow){
 auto* o=new juce::DynamicObject;auto s=song.settings;
 o->setProperty("format","BandPilot");o->setProperty("version",2);
 o->setProperty("key",s.key);o->setProperty("mode",s.mode);o->setProperty("style",s.style);o->setProperty("bars",s.bars);o->setProperty("bpm",s.bpm);o->setProperty("density",s.density);o->setProperty("amp",s.amp);o->setProperty("bass",s.bass);o->setProperty("kit",s.kit);
 o->setProperty("harmonySeed",juce::int64(s.harmonySeed));o->setProperty("melodySeed",juce::int64(s.melodySeed));
 juce::Array<juce::var> chords,mix;
 for(auto c:song.chords){auto* a=new juce::DynamicObject;a->setProperty("root",c.root);a->setProperty("quality",c.quality);a->setProperty("degree",c.degree);a->setProperty("locked",c.locked);chords.add(juce::var(a));}
 for(auto g:gains)mix.add(g);
 o->setProperty("chords",chords);o->setProperty("gains",mix);o->setProperty("backing",backing);o->setProperty("follow",follow);return juce::var(o);
}
inline bool decode(const juce::var& v,Song& song,std::array<float,4>& gains,bool& backing,bool& follow){
 bool legacy=v["format"].toString()=="HarmonyPilot"&&int(v["version"])==1;
 if(!legacy&&(v["format"].toString()!="BandPilot"||int(v["version"])!=2))return false;
 const char* keys[]={"key","mode","style","bars","bpm","density","harmonySeed","melodySeed","chords","gains"};for(auto k:keys)if(!v.hasProperty(k))return false;
 Song result;auto& s=result.settings;s.key=int(v["key"]);s.mode=int(v["mode"]);s.style=int(v["style"]);s.bars=int(v["bars"]);s.bpm=int(v["bpm"]);s.density=int(v["density"]);
 if(s.key<0||s.key>11||s.mode<0||s.mode>4||s.style<0||s.style>2||s.bars<1||s.bars>16||s.bpm<40||s.bpm>240||s.density<10||s.density>95)return false;
 s.amp=v.hasProperty("amp")?int(v["amp"]):-1;s.bass=v.hasProperty("bass")?int(v["bass"]):-1;s.kit=v.hasProperty("kit")?int(v["kit"]):-1;
 if(s.amp < -1||s.amp>2||s.bass < -1||s.bass>1||s.kit < -1||s.kit>2)return false;
 s.harmonySeed=uint32_t(juce::int64(v["harmonySeed"]));s.melodySeed=uint32_t(juce::int64(v["melodySeed"]));
 auto* a=v["chords"].getArray();auto* m=v["gains"].getArray();if(!a||a->size()!=16||!m||m->size()!=4)return false;
 for(int i=0;i<16;i++){auto x=(*a)[i];if(!x.hasProperty("root")||!x.hasProperty("quality")||!x.hasProperty("degree"))return false;
  auto& c=result.chords[i];c.root=int(x["root"]);c.quality=int(x["quality"]);c.degree=int(x["degree"]);c.locked=bool(x["locked"]);
  if(c.root<0||c.root>11||c.quality<0||c.quality>6||c.degree<0||c.degree>6)return false;
 }
 std::array<float,4> mix;for(int i=0;i<4;i++){mix[i]=float((*m)[i]);if(!std::isfinite(mix[i])||mix[i]<0||mix[i]>1)return false;}
 arrange(result);song=std::move(result);gains=mix;backing=bool(v["backing"]);follow=bool(v["follow"]);return true;
}
inline bool writeMidi(const Song& song,const juce::File& file,int onlyTrack=-1){
 juce::MidiFile midi;midi.setTicksPerQuarterNote(480);juce::MidiMessageSequence meta;
 meta.addEvent(juce::MidiMessage::tempoMetaEvent(int(60000000./song.settings.bpm)),0);
 meta.addEvent(juce::MidiMessage::timeSignatureMetaEvent(4,4),0);
 for(int b=0;b<song.settings.bars;b++){auto name=juce::String(chordName(song.chords[b]));meta.addEvent(juce::MidiMessage::textMetaEvent(6,name),b*1920.);}
 meta.addEvent(juce::MidiMessage::endOfTrack(),song.settings.bars*1920.);midi.addTrack(meta);
 for(int t=0;t<4;t++){if(onlyTrack>=0&&t!=onlyTrack)continue;juce::MidiMessageSequence seq;
  seq.addEvent(juce::MidiMessage::textMetaEvent(3,trackNames[t]),0);
  if(t!=3)seq.addEvent(juce::MidiMessage::programChange(channels[t],t==0?(song.settings.style==1?30:29):t==1?27:33),0);
  for(auto n:song.notes)if(n.track==t){seq.addEvent(juce::MidiMessage::noteOn(channels[t],n.pitch,(juce::uint8)n.velocity),n.beat*480);seq.addEvent(juce::MidiMessage::noteOff(channels[t],n.pitch),(n.beat+n.duration)*480);}
  seq.addEvent(juce::MidiMessage::endOfTrack(),song.settings.bars*1920.);seq.updateMatchedPairs();midi.addTrack(seq);
 }
 auto stream=file.createOutputStream();if(!stream||!stream->openedOk())return false;stream->setPosition(0);stream->truncate();return midi.writeTo(*stream);
}
inline bool writeWav(const Song& song,const juce::File& file,std::array<float,4> gains){
 auto stream=file.createOutputStream();if(!stream||!stream->openedOk())return false;stream->setPosition(0);stream->truncate();juce::WavAudioFormat format;
 std::unique_ptr<juce::AudioFormatWriter> writer(format.createWriterFor(stream.get(),48000,2,24,{},0));if(!writer)return false;stream.release();
 auto t=timeline(song);Synth synth;if(!synth.ready())return false;synth.prepare(48000);synth.configure(song.settings);int next=0;const auto samples=juce::int64(std::llround(song.settings.bars*4.*60/song.settings.bpm*48000));juce::AudioBuffer<float> block(2,512);
 for(juce::int64 at=0;at<samples;at+=512){int len=int(std::min(juce::int64(512),samples-at));
  for(int i=0;i<len;i++){double beat=(at+i)/48000.*song.settings.bpm/60;while(next<t.size&&t.events[next].beat<=beat)synth.event(t.events[next++]);auto f=synth.frame(gains);float fade=float(std::min(1.,double(samples-at-i)/240.));block.setSample(0,i,f[0]*fade);block.setSample(1,i,f[1]*fade);}
  if(!writer->writeFromAudioSampleBuffer(block,0,len))return false;
 }
 return true;
}
}
