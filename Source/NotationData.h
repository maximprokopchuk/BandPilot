#pragma once
#include "Fingering.h"
namespace hp {
struct Spelling {char step='C';int alter=0,octave=4;int diatonic()const{std::string letters="CDEFGAB";return octave*7+int(letters.find(step));}};
inline Spelling spell(int pitch,const Settings& s){
 constexpr int natural[7]={0,2,4,5,7,9,11},tonicLetters[12]={0,0,1,2,2,3,3,4,5,5,6,6};const char* letters="CDEFGAB";
 for(int degree=0;degree<7;degree++)if(pc(pitch)==pc(s.key+scales[s.mode][degree])){int letter=(tonicLetters[s.key]+degree)%7;int alter=pc(pitch)-natural[letter];if(alter>6)alter-=12;if(alter< -6)alter+=12;return {letters[letter],alter,(pitch-natural[letter]-alter)/12-1};}
 const int letter[12]={0,0,1,2,2,3,3,4,5,5,6,6},alter[12]={0,1,0,-1,0,0,1,0,-1,0,-1,0};int n=pc(pitch);return {letters[letter[n]],alter[n],pitch/12-1};
}
inline std::string spelledName(int pitch,const Settings& s){auto p=spell(pitch,s);return std::string(1,p.step)+(p.alter==2?"##":p.alter==1?"#":p.alter==-1?"b":p.alter==-2?"bb":"")+std::to_string(p.octave);}
inline std::string displayChord(Chord c,const Settings& s){auto p=spell(60+c.root,s);return std::string(1,p.step)+(p.alter==2?"##":p.alter==1?"#":p.alter==-1?"b":p.alter==-2?"bb":"")+suffix[c.quality];}
inline std::string rhythmType(double duration){if(duration>=3.99)return "whole";if(duration>=1.99)return "half";if(duration>=.99)return "quarter";return "eighth";}
inline bool dotted(double duration){return std::abs(duration-1.5)<.001||std::abs(duration-3)<.001||std::abs(duration-.75)<.001;}
}
