#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <vector>
#include <set>
#include <functional>
namespace hp {
constexpr double pi=3.14159265358979323846;
inline int pc(int n){return (n%12+12)%12;}
inline const std::array<std::string,12> names={"C","C#","D","Eb","E","F","F#","G","Ab","A","Bb","B"};
// Existing indices are kept for 0.2 projects.
inline const std::array<std::array<int,7>,9> scales={{{0,2,3,5,7,8,10},{0,2,4,5,7,9,11},{0,2,3,5,7,9,10},{0,2,4,5,7,9,10},{0,2,3,5,7,8,11},{0,2,4,6,7,9,11},{0,1,3,5,7,8,10},{0,1,3,5,6,8,10},{0,2,3,5,7,9,11}}};
inline const std::array<std::string,9> modeNames={"Минор","Мажор","Дорийский","Миксолидийский","Гармонический минор","Лидийский","Фригийский","Локрийский","Мелодический минор"};
inline const std::array<std::vector<int>,21> intervals={{{0,4,7},{0,3,7},{0,3,6},{0,4,7,10},{0,3,7,10},{0,4,7,11},{0,7,12},{0,2,7},{0,5,7},{0,4,7,14},{0,3,7,14},{0,4,7,9},{0,3,7,9},{0,4,7,10,14},{0,3,7,10,14},{0,4,7,11,14},{0,3,6,10},{0,3,6,9},{0,3,7,11},{0,4,8},{0,4,8,11}}};
inline const std::array<std::string,21> suffix={"","m","dim","7","m7","maj7","5","sus2","sus4","add9","madd9","6","m6","9","m9","maj9","m7b5","dim7","m(maj7)","aug","augmaj7"};
inline const std::array<std::array<std::string,6>,3> genreNames={{{"Classic Rock","Hard Rock","Alternative","Indie Rock","Progressive Rock","Post-rock"},{"Heavy Metal","Thrash Metal","Groove Metal","Metalcore","Progressive Metal","Doom Metal"},{"Chicago Blues","Texas Blues","Slow Blues","Shuffle Blues","Blues Rock","Jazz Blues"}}};
inline const std::array<std::string,7> moods={"Нейтрально","Светло","Меланхолично","Мрачно","Героически","Воздушно","Напряжённо"};
enum GenerationFlags {NoSevenths=1,Pedal=2};
struct Settings {
 int key=9,mode=0,style=0,bars=8,bpm=100,density=55,amp=-1,bass=-1,kit=-1;
 int algorithm=3,genre=0,mood=0,complexity=45,tension=35,borrow=20,ending=0,motion=1,registerChoice=0,flags=0;
 int strings=6,maxFret=24,neckPosition=0,openStrings=1;
 std::array<int,8> tuning{64,59,55,50,45,40,35,30}; // Physical string 1 first.
 uint32_t harmonySeed=1,melodySeed=2;
 bool operator==(const Settings&)const=default;
};
struct Chord {int root=9,quality=1,degree=0;bool locked=false;bool operator==(const Chord&)const=default;};
inline std::string chordName(Chord c){return names[pc(c.root)]+suffix[std::clamp(c.quality,0,int(suffix.size())-1)];}
inline Chord diatonic(const Settings& s,int degree){degree=std::clamp(degree,0,6);auto a=scales[std::clamp(s.mode,0,int(scales.size())-1)];auto at=[&](int i){return a[i%7]+12*(i/7);};int third=at(degree+2)-at(degree),fifth=at(degree+4)-at(degree);return {pc(s.key+a[degree]),fifth==6?2:fifth==8?19:(third==3?1:0),degree,false};}
struct Note {double beat=0,duration=1;int pitch=60,velocity=90,track=0,art=0;double scoreBeat=-1,scoreDuration=0;bool operator==(const Note&)const=default;};
struct ChordShape {
 std::array<int,8> frets{-1,-1,-1,-1,-1,-1,-1,-1},fingers{};bool enabled=false;int position=0;
 bool operator==(const ChordShape&)const=default;
};
struct Song {Settings settings;std::array<Chord,16> chords{};std::array<ChordShape,16> chordShapes{};std::vector<Note> notes;};
inline bool inScale(int pitch,const Settings& s){for(int n:scales[s.mode])if(pc(pitch)==pc(s.key+n))return true;return false;}
inline bool playable(int pitch,const Settings& s){for(int i=0;i<s.strings;i++){int fret=pitch-s.tuning[i];if(fret>=0&&fret<=s.maxFret&&(fret>0||s.openStrings))return true;}return false;}
inline void sanitise(Settings& s){
 s.key=std::clamp(s.key,0,11);s.mode=std::clamp(s.mode,0,8);s.style=std::clamp(s.style,0,2);s.bars=std::clamp(s.bars,1,16);s.bpm=std::clamp(s.bpm,40,240);s.density=std::clamp(s.density,10,95);s.amp=std::clamp(s.amp,-1,2);s.bass=std::clamp(s.bass,-1,1);s.kit=std::clamp(s.kit,-1,2);
 s.algorithm=s.algorithm==2?2:3;s.genre=std::clamp(s.genre,0,5);s.mood=std::clamp(s.mood,0,6);s.complexity=std::clamp(s.complexity,0,100);s.tension=std::clamp(s.tension,0,100);s.borrow=std::clamp(s.borrow,0,100);s.ending=std::clamp(s.ending,0,2);s.motion=std::clamp(s.motion,0,2);s.registerChoice=std::clamp(s.registerChoice,0,3);s.flags&=3;s.strings=std::clamp(s.strings,6,8);s.maxFret=std::clamp(s.maxFret,0,30);s.neckPosition=std::clamp(s.neckPosition,0,24);s.openStrings=s.openStrings?1:0;for(int& n:s.tuning)n=std::clamp(n,0,127);
}
inline std::vector<int> voicing(Chord c,int previousRoot){std::vector<int> best;double cost=1e9;for(int octave=3;octave<=5;octave++)for(size_t inv=0;inv<intervals[c.quality].size();inv++){std::vector<int> v;auto iv=intervals[c.quality];for(size_t n=0;n<iv.size();n++){int i=int((n+inv)%iv.size());v.push_back(pc(c.root)+12*octave+iv[i]+(n+inv>=iv.size()?12:0));}if(v.front()<45||v.back()>79)continue;double score=std::abs(v.front()-previousRoot)+.18*std::abs(v.back()-67);if(score<cost){best=v;cost=score;}}if(best.empty())for(int n:intervals[c.quality])best.push_back(48+pc(c.root)+n);return best;}
#include "ChordShapes.h"
#include "LegacyMusic02.h"
#include "Harmony03.h"
inline void harmony(Song& s){if(s.settings.algorithm==2)harmony02(s);else harmony03(s);}
inline void arrange(Song& s){if(s.settings.algorithm==2)arrange02(s);else arrange03(s);}
struct Event {double beat=0;int pitch=0,velocity=0,track=0,art=0;};
struct Timeline {std::vector<Event> events;int size=0;double beats=32;};
inline Timeline timelineNotes(const std::vector<Note>& notes,double beats){Timeline t;t.beats=beats;t.events.reserve(notes.size()*2);for(auto n:notes){t.events.push_back({n.beat,n.pitch,n.velocity,n.track,n.art});t.events.push_back({n.beat+n.duration,n.pitch,0,n.track,n.art});}std::sort(t.events.begin(),t.events.end(),[](auto a,auto b){return a.beat==b.beat?a.velocity<b.velocity:a.beat<b.beat;});t.size=int(t.events.size());return t;}
inline Timeline timeline(const Song& s){return timelineNotes(s.notes,s.settings.bars*4.);}
}
