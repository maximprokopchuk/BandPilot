#pragma once
#include "Files.h"
namespace hp {
inline void xmlText(juce::XmlElement& parent,const char* tag,const juce::String& text){parent.createNewChildElement(tag)->addTextElement(text);}
inline void xmlPitch(juce::XmlElement& parent,int midi,const Settings& s){auto p=spell(midi,s);auto* pitch=parent.createNewChildElement("pitch");xmlText(*pitch,"step",juce::String::charToString(p.step));if(p.alter)xmlText(*pitch,"alter",juce::String(p.alter));xmlText(*pitch,"octave",juce::String(p.octave));}
inline std::unique_ptr<juce::XmlElement> musicXML(const Song& song){
 auto root=std::make_unique<juce::XmlElement>("score-partwise");root->setAttribute("version","4.0");auto* work=root->createNewChildElement("work");xmlText(*work,"work-title",juce::String::fromUTF8("Band Pilot — Melody & TAB"));auto* id=root->createNewChildElement("identification");auto* creator=id->createNewChildElement("creator");creator->setAttribute("type","composer");creator->addTextElement("Band Pilot");
 auto* list=root->createNewChildElement("part-list");auto* definition=list->createNewChildElement("score-part");definition->setAttribute("id","P1");xmlText(*definition,"part-name",juce::String::fromUTF8("Guitar — Melody & TAB"));auto* instrument=definition->createNewChildElement("score-instrument");instrument->setAttribute("id","I1");xmlText(*instrument,"instrument-name","Electric Guitar");auto* midi=definition->createNewChildElement("midi-instrument");midi->setAttribute("id","I1");xmlText(*midi,"midi-channel","1");xmlText(*midi,"midi-program","28");
 auto* part=root->createNewChildElement("part");part->setAttribute("id","P1");auto notes=melodyNotes(song);auto fingers=fingerings(song);auto items=scoreItems(song);auto s=song.settings;
 for(int bar=0;bar<s.bars;bar++){
  auto* measure=part->createNewChildElement("measure");measure->setAttribute("number",bar+1);
  if(bar==0){auto* a=measure->createNewChildElement("attributes");xmlText(*a,"divisions","480");auto* key=a->createNewChildElement("key");xmlText(*key,"fifths","0");auto* time=a->createNewChildElement("time");xmlText(*time,"beats","4");xmlText(*time,"beat-type","4");xmlText(*a,"staves","2");
   auto* clef=a->createNewChildElement("clef");clef->setAttribute("number",1);xmlText(*clef,"sign","G");xmlText(*clef,"line","2");xmlText(*clef,"clef-octave-change","-1");clef=a->createNewChildElement("clef");clef->setAttribute("number",2);xmlText(*clef,"sign","TAB");xmlText(*clef,"line",juce::String(s.strings-1));
   auto* details=a->createNewChildElement("staff-details");details->setAttribute("number",2);xmlText(*details,"staff-lines",juce::String(s.strings));
   for(int line=1;line<=s.strings;line++){auto p=spell(s.tuning[s.strings-line],s);auto* t=details->createNewChildElement("staff-tuning");t->setAttribute("line",line);xmlText(*t,"tuning-step",juce::String::charToString(p.step));if(p.alter)xmlText(*t,"tuning-alter",juce::String(p.alter));xmlText(*t,"tuning-octave",juce::String(p.octave));}
   // Pitch data is sounding pitch, as in the MusicXML guitar tablature tutorial.
   auto* direction=measure->createNewChildElement("direction");auto* dt=direction->createNewChildElement("direction-type");xmlText(*dt,"words",juce::String::fromUTF8((names[s.key]+" · "+modeNames[s.mode]+(s.style==2&&s.genre!=4?" · Swing 8ths":"")).c_str()));auto* sound=direction->createNewChildElement("sound");sound->setAttribute("tempo",s.bpm);
  }
  auto chord=song.chords[bar];auto spelling=spell(60+chord.root,s);auto* h=measure->createNewChildElement("harmony");auto* r=h->createNewChildElement("root");xmlText(*r,"root-step",juce::String::charToString(spelling.step));if(spelling.alter)xmlText(*r,"root-alter",juce::String(spelling.alter));
  const char* kinds[]={"major","minor","diminished","dominant","minor-seventh","major-seventh","power","suspended-second","suspended-fourth","major","minor","major-sixth","minor-sixth","dominant-ninth","minor-ninth","major-ninth","half-diminished","diminished-seventh","major-minor","augmented","augmented"};auto* kind=h->createNewChildElement("kind");kind->setAttribute("text",juce::String(suffix[chord.quality]));kind->addTextElement(kinds[chord.quality]);
  if(chord.quality==9||chord.quality==10||chord.quality==20){auto* degree=h->createNewChildElement("degree");xmlText(*degree,"degree-value",chord.quality==20?"7":"9");xmlText(*degree,"degree-alter","0");xmlText(*degree,"degree-type","add");}
  for(int staff=1;staff<=2;staff++){
   if(staff==2){auto* backup=measure->createNewChildElement("backup");xmlText(*backup,"duration","1920");}
   for(auto item:items)if(int(item.beat/4)==bar){auto* n=measure->createNewChildElement("note");if(item.rest)n->createNewChildElement("rest");else xmlPitch(*n,notes[size_t(item.note)].pitch,s);
    xmlText(*n,"duration",juce::String(int(std::llround(item.duration*480))));xmlText(*n,"voice",juce::String(staff));xmlText(*n,"type",juce::String(rhythmType(item.duration)));if(dotted(item.duration))n->createNewChildElement("dot");xmlText(*n,"staff",juce::String(staff));
    if(!item.rest){auto f=fingers[size_t(item.note)];auto* notation=n->createNewChildElement("notations");auto* tech=notation->createNewChildElement("technical");if(f.playable()){xmlText(*tech,"fingering",juce::String(f.finger));xmlText(*tech,"string",juce::String(f.string+1));xmlText(*tech,"fret",juce::String(f.fret));}}
   }
  }
 }
 return root;
}
inline bool writeMusicXML(const Song& song,const juce::File& file){for(int i=0;i<song.settings.strings;i++)if(song.settings.tuning[i]<12)return false;for(auto n:melodyNotes(song))if(n.pitch<12)return false;auto xml=musicXML(song);auto options=juce::XmlElement::TextFormat();return file.replaceWithText(xml->toString(options));}
}
