#pragma once
#include "Music.h"
namespace hp {
inline const std::array<std::string,8> sectionTypes={"Вступление","Куплет","Предприпев","Припев","Бридж","Соло","Концовка","Своя часть"};
struct Section {std::string name;int type=1,repeats=1;Song phrase;};
struct Arrangement {std::vector<Section> sections;};
inline int arrangementBars(const Arrangement& a){int bars=0;for(auto& part:a.sections)bars+=part.phrase.settings.bars*part.repeats;return bars;}
inline size_t sectionNameLength(const std::string& text){size_t count=0;for(unsigned char c:text)if((c&0xc0)!=0x80)count++;return count;}
inline bool validArrangement(const Arrangement& a){if(a.sections.size()>32)return false;for(auto& s:a.sections)if(s.type<0||s.type>7||s.name.empty()||sectionNameLength(s.name)>80||s.name.find_first_not_of(" \t\n\r")==std::string::npos||s.repeats<1||s.repeats>8||s.phrase.settings.bars<1||s.phrase.settings.bars>16)return false;return arrangementBars(a)<=256;}
inline bool addSection(Arrangement& a,const Song& phrase,int type,const std::string& name){if(type<0||type>7)return false;Section s{name.empty()?sectionTypes[type]:name,type,1,phrase};if(sectionNameLength(s.name)>80||s.name.find_first_not_of(" \t\n\r")==std::string::npos)return false;if(a.sections.size()>=32||arrangementBars(a)+phrase.settings.bars>256)return false;a.sections.push_back(std::move(s));return true;}
struct Region {double beat=0,end=0;Settings settings;int section=-1,repeat=0;std::string name;};
struct ChordMark {double beat=0;Chord chord;Settings settings;ChordShape shape;int bar=0,section=-1,repeat=0;std::string name;};
struct Performance {Timeline timeline;std::vector<Note> notes;std::vector<Region> regions;std::vector<ChordMark> chords;int bpm=100;};
inline Performance performance(const Song& idea,const Arrangement& arrangement,bool songMode){
 Performance p;p.bpm=idea.settings.bpm;double offset=0;
 auto append=[&](const Song& song,int section,int repeat,const std::string& name){double length=song.settings.bars*4.;p.regions.push_back({offset,offset+length,song.settings,section,repeat,name});for(auto note:song.notes){note.beat+=offset;if(note.scoreBeat>=0)note.scoreBeat+=offset;p.notes.push_back(note);}for(int i=0;i<song.settings.bars;i++)p.chords.push_back({offset+i*4.,song.chords[i],song.settings,song.chordShapes[i],i,section,repeat,name});offset+=length;};
 if(songMode&&!arrangement.sections.empty()){for(int i=0;i<int(arrangement.sections.size());i++){auto& s=arrangement.sections[size_t(i)];for(int repeat=0;repeat<s.repeats;repeat++)append(s.phrase,i,repeat,s.name);}}else append(idea,-1,0,"Идея");
 p.timeline=timelineNotes(p.notes,offset);return p;
}
inline int regionAt(const Performance& p,double beat){if(p.regions.empty())return -1;auto it=std::upper_bound(p.regions.begin(),p.regions.end(),beat,[](double b,const Region& r){return b<r.beat;});return std::max(0,int(it-p.regions.begin())-1);}
}
