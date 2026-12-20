#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "AudioEngine.h"
#include "NotationData.h"
#include "Arrangement.h"
namespace hp {
inline constexpr int channels[4]={1,2,3,10};
inline const std::array<juce::String,4> trackNames={"Rhythm Guitar","Melody","Bass","Drums"};
struct Parameter {const char* name;int Settings::* value;int low,high;};
inline const std::vector<Parameter> parameters={
 {"key",&Settings::key,0,11},{"mode",&Settings::mode,0,8},{"style",&Settings::style,0,2},{"bars",&Settings::bars,1,16},{"bpm",&Settings::bpm,40,240},{"density",&Settings::density,10,95},
 {"amp",&Settings::amp,-1,2},{"bass",&Settings::bass,-1,1},{"kit",&Settings::kit,-1,2},{"algorithm",&Settings::algorithm,2,3},{"genre",&Settings::genre,0,5},{"mood",&Settings::mood,0,6},
 {"complexity",&Settings::complexity,0,100},{"tension",&Settings::tension,0,100},{"borrow",&Settings::borrow,0,100},{"ending",&Settings::ending,0,2},{"motion",&Settings::motion,0,2},{"register",&Settings::registerChoice,0,3},{"flags",&Settings::flags,0,3},
 {"strings",&Settings::strings,6,8},{"maxFret",&Settings::maxFret,0,30},{"neckPosition",&Settings::neckPosition,0,24},{"openStrings",&Settings::openStrings,0,1}};
inline juce::var encode(const Song& song,const std::array<float,4>& gains,bool backing,bool follow){
 auto* o=new juce::DynamicObject;auto s=song.settings;o->setProperty("format","BandPilot");o->setProperty("version",3);
 for(auto p:parameters)o->setProperty(p.name,s.*(p.value));o->setProperty("harmonySeed",juce::int64(s.harmonySeed));o->setProperty("melodySeed",juce::int64(s.melodySeed));
 juce::Array<juce::var> chords,mix,tuning,notes,shapes;for(auto shape:song.chordShapes){juce::Array<juce::var> frets;for(int f:shape.frets)frets.add(f);auto* object=new juce::DynamicObject;object->setProperty("enabled",shape.enabled);object->setProperty("frets",frets);shapes.add(juce::var(object));}o->setProperty("chordShapes",shapes);for(auto c:song.chords){auto* a=new juce::DynamicObject;a->setProperty("root",c.root);a->setProperty("quality",c.quality);a->setProperty("degree",c.degree);a->setProperty("locked",c.locked);chords.add(juce::var(a));}
 for(auto n:song.notes){auto* a=new juce::DynamicObject;a->setProperty("beat",n.beat);a->setProperty("duration",n.duration);a->setProperty("pitch",n.pitch);a->setProperty("velocity",n.velocity);a->setProperty("track",n.track);a->setProperty("art",n.art);a->setProperty("scoreBeat",n.scoreBeat);a->setProperty("scoreDuration",n.scoreDuration);notes.add(juce::var(a));}o->setProperty("notes",notes);
 for(auto g:gains)mix.add(g);for(int n:s.tuning)tuning.add(n);o->setProperty("chords",chords);o->setProperty("gains",mix);o->setProperty("tuning",tuning);o->setProperty("backing",backing);o->setProperty("follow",follow);return juce::var(o);
}
inline bool decode(const juce::var& v,Song& song,std::array<float,4>& gains,bool& backing,bool& follow){
 int version=int(v["version"]);bool old=v["format"].toString()=="HarmonyPilot"&&version==1;bool band=v["format"].toString()=="BandPilot"&&(version==2||version==3||version==4);if(!old&&!band)return false;bool modern=band&&version>=3;
 const char* required[]={"key","mode","style","bars","bpm","density","harmonySeed","melodySeed","chords","gains"};for(auto k:required)if(!v.hasProperty(k))return false;
 Song result;auto& s=result.settings;
 for(auto p:parameters){if(modern&&!v.hasProperty(p.name))return false;if(v.hasProperty(p.name)){auto value=v[p.name];if(!value.isInt()&&!value.isInt64())return false;auto n=juce::int64(value);if(n<p.low||n>p.high)return false;s.*(p.value)=int(n);}}
 if(!modern){if(s.mode>4)return false;s.algorithm=2;}
 for(auto key:{"harmonySeed","melodySeed"}){auto value=v[key];if(!value.isInt()&&!value.isInt64())return false;auto n=juce::int64(value);if(n<0||n>4294967295LL)return false;}
 s.harmonySeed=uint32_t(juce::int64(v["harmonySeed"]));s.melodySeed=uint32_t(juce::int64(v["melodySeed"]));
 if(modern){auto* t=v["tuning"].getArray();if(!t||t->size()!=8)return false;for(int i=0;i<8;i++){if(!(*t)[i].isInt()&&!(*t)[i].isInt64())return false;int n=int((*t)[i]);if(n<0||n>127)return false;s.tuning[i]=n;}}
 auto* a=v["chords"].getArray();auto* m=v["gains"].getArray();if(!a||a->size()!=16||!m||m->size()!=4)return false;
 for(int i=0;i<16;i++){auto x=(*a)[i];for(auto k:{"root","quality","degree"})if(!x.hasProperty(k)||(!x[k].isInt()&&!x[k].isInt64()))return false;auto& c=result.chords[i];c.root=int(x["root"]);c.quality=int(x["quality"]);c.degree=int(x["degree"]);c.locked=bool(x["locked"]);if(c.root<0||c.root>11||c.quality<0||c.quality>(modern?20:6)||c.degree<0||c.degree>6)return false;}
 if(modern&&v.hasProperty("chordShapes")){auto* shapes=v["chordShapes"].getArray();if(!shapes||shapes->size()!=16)return false;for(int i=0;i<16;i++){auto value=(*shapes)[i];auto* frets=value["frets"].getArray();if(!frets||frets->size()!=8||!value["enabled"].isBool())return false;auto& shape=result.chordShapes[i];shape.enabled=bool(value["enabled"]);for(int string=0;string<8;string++){auto f=(*frets)[string];if((!f.isInt()&&!f.isInt64())||juce::int64(f)< -1||juce::int64(f)>30)return false;shape.frets[string]=int(f);}if(shape.enabled&&(!validChordShape(shape,result.chords[i],s)||!assignChordFingers(shape,result.chords[i],s)))return false;}}
 std::array<float,4> mix;for(int i=0;i<4;i++){mix[i]=float((*m)[i]);if(!std::isfinite(mix[i])||mix[i]<0||mix[i]>1)return false;}
 if(modern){auto* list=v["notes"].getArray();if(!list||list->size()>4096)return false;double total=s.bars*4.;
  for(auto value:*list){for(auto key:{"beat","duration","pitch","velocity","track","art","scoreBeat","scoreDuration"})if(!value.hasProperty(key))return false;
   for(auto key:{"pitch","velocity","track","art"}){auto x=value[key];if((!x.isInt()&&!x.isInt64())||juce::int64(x)<0||juce::int64(x)>127)return false;}
   for(auto key:{"beat","duration","scoreBeat","scoreDuration"}){auto x=value[key];if(!x.isInt()&&!x.isInt64()&&!x.isDouble())return false;}
   Note n;n.beat=double(value["beat"]);n.duration=double(value["duration"]);n.pitch=int(value["pitch"]);n.velocity=int(value["velocity"]);n.track=int(value["track"]);n.art=int(value["art"]);n.scoreBeat=double(value["scoreBeat"]);n.scoreDuration=double(value["scoreDuration"]);
   if(!std::isfinite(n.beat)||!std::isfinite(n.duration)||!std::isfinite(n.scoreBeat)||!std::isfinite(n.scoreDuration)||n.beat<0||n.beat>=total||n.duration<=0||n.beat+n.duration>total+1e-8||n.pitch<0||n.pitch>127||n.velocity<1||n.velocity>127||n.track<0||n.track>3||n.art<0||n.art>8||n.scoreBeat< -1||n.scoreBeat>=total||n.scoreDuration<0||n.scoreDuration>4||n.scoreBeat>=0&&n.scoreBeat+n.scoreDuration>total+1e-8)return false;
   if(n.scoreBeat>=0&&(std::abs(n.scoreBeat*2-std::round(n.scoreBeat*2))>1e-8||n.scoreDuration<.5||std::abs(n.scoreDuration*2-std::round(n.scoreDuration*2))>1e-8))return false;
   result.notes.push_back(n);
  }
  std::stable_sort(result.notes.begin(),result.notes.end(),[](auto a,auto b){return a.beat<b.beat;});
 }else arrange(result);song=std::move(result);gains=mix;backing=bool(v["backing"]);follow=bool(v["follow"]);return true;
}
inline juce::var encodeProject(const Song& song,const Arrangement& arrangement,bool songMode,const std::array<float,4>& gains,bool backing,bool follow){
 auto v=encode(song,gains,backing,follow);auto* o=v.getDynamicObject();o->setProperty("version",4);o->setProperty("songMode",songMode);juce::Array<juce::var> sections;for(auto& section:arrangement.sections){auto* part=new juce::DynamicObject;part->setProperty("name",juce::String::fromUTF8(section.name.c_str()));part->setProperty("type",section.type);part->setProperty("repeats",section.repeats);part->setProperty("phrase",encode(section.phrase,gains,backing,follow));sections.add(juce::var(part));}o->setProperty("sections",sections);return v;
}
inline bool decodeProject(const juce::var& v,Song& song,Arrangement& arrangement,bool& songMode,std::array<float,4>& gains,bool& backing,bool& follow){
 Song idea;std::array<float,4> mix;bool b,f;if(!decode(v,idea,mix,b,f))return false;Arrangement a;bool mode=false;
 if(int(v["version"])==4){auto* sections=v["sections"].getArray();if(!sections||sections->size()>32||!v["songMode"].isBool())return false;mode=bool(v["songMode"]);for(auto value:*sections){Section part;auto name=value["name"];if(!name.isString()||name.toString().trim().isEmpty()||name.toString().length()>80)return false;part.name=name.toString().toStdString();for(auto key:{"type","repeats"})if(!value[key].isInt()&&!value[key].isInt64())return false;auto type=juce::int64(value["type"]),repeats=juce::int64(value["repeats"]);if(type<0||type>7||repeats<1||repeats>8)return false;part.type=int(type);part.repeats=int(repeats);auto phrase=value["phrase"];if(int(phrase["version"])!=3||phrase.hasProperty("sections"))return false;std::array<float,4> unused;bool u,w;if(!decode(phrase,part.phrase,unused,u,w))return false;a.sections.push_back(std::move(part));}if(!validArrangement(a)||(mode&&a.sections.empty()))return false;}
 song=std::move(idea);arrangement=std::move(a);songMode=mode;gains=mix;backing=b;follow=f;return true;
}
inline bool writeMidi(const Performance& song,const juce::File& file,int onlyTrack=-1){
 juce::MidiFile midi;midi.setTicksPerQuarterNote(480);juce::MidiMessageSequence meta;meta.addEvent(juce::MidiMessage::tempoMetaEvent(int(60000000./song.bpm)),0);meta.addEvent(juce::MidiMessage::timeSignatureMetaEvent(4,4),0);
 for(auto& region:song.regions)meta.addEvent(juce::MidiMessage::textMetaEvent(6,juce::String::fromUTF8(region.name.c_str())+" #"+juce::String(region.repeat+1)),region.beat*480);
 for(auto& mark:song.chords)meta.addEvent(juce::MidiMessage::textMetaEvent(6,juce::String(displayChord(mark.chord,mark.settings))),mark.beat*480);
 double end=song.timeline.beats*480;meta.addEvent(juce::MidiMessage::endOfTrack(),end);midi.addTrack(meta);
 for(int t=0;t<4;t++){if(onlyTrack>=0&&t!=onlyTrack)continue;juce::MidiMessageSequence seq;seq.addEvent(juce::MidiMessage::textMetaEvent(3,trackNames[t]),0);
  if(t!=3)for(auto& region:song.regions)seq.addEvent(juce::MidiMessage::programChange(channels[t],t==0?(region.settings.style==1?30:29):t==1?27:33),region.beat*480);
  for(auto n:song.notes)if(n.track==t){seq.addEvent(juce::MidiMessage::noteOn(channels[t],n.pitch,(juce::uint8)n.velocity),n.beat*480);seq.addEvent(juce::MidiMessage::noteOff(channels[t],n.pitch),(n.beat+n.duration)*480);}
  seq.addEvent(juce::MidiMessage::endOfTrack(),end);seq.updateMatchedPairs();midi.addTrack(seq);
 }auto stream=file.createOutputStream();if(!stream||!stream->openedOk())return false;stream->setPosition(0);stream->truncate();return midi.writeTo(*stream);
}
inline bool writeMidi(const Song& song,const juce::File& file,int onlyTrack=-1){return writeMidi(performance(song,{},false),file,onlyTrack);}
inline bool writeWav(const Performance& song,const juce::File& file,std::array<float,4> gains,std::atomic<bool>* cancel=nullptr){
 auto stream=file.createOutputStream();if(!stream||!stream->openedOk())return false;stream->setPosition(0);stream->truncate();juce::WavAudioFormat format;std::unique_ptr<juce::AudioFormatWriter> writer(format.createWriterFor(stream.get(),48000,2,24,{},0));if(!writer)return false;stream.release();
 const auto& t=song.timeline;Synth synth;if(!synth.ready())return false;synth.prepare(48000);int next=0,region=-1;const auto samples=juce::int64(std::llround(t.beats*60/song.bpm*48000));juce::AudioBuffer<float> block(2,512);
 for(juce::int64 at=0;at<samples;at+=512){if(cancel&&cancel->load())return false;int len=int(std::min(juce::int64(512),samples-at));for(int i=0;i<len;i++){double beat=(at+i)/48000.*song.bpm/60;int current=regionAt(song,beat);if(current!=region){region=current;if(region>=0)synth.configure(song.regions[size_t(region)].settings);}while(next<t.size&&t.events[size_t(next)].beat<=beat)synth.event(t.events[size_t(next++)]);auto f=synth.frame(gains);float fade=float(std::min(1.,double(samples-at-i)/240.));block.setSample(0,i,f[0]*fade);block.setSample(1,i,f[1]*fade);}if(!writer->writeFromAudioSampleBuffer(block,0,len))return false;}return true;
}
inline bool writeWav(const Song& song,const juce::File& file,std::array<float,4> gains){return writeWav(performance(song,{},false),file,gains);}
}
