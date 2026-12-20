#pragma once
#include "Music.h"
namespace hp {
struct TuningPreset {const char* name;int strings;std::array<int,8> notes;};
inline const std::array<TuningPreset,12> tuningPresets={{{"Standard E · 6",6,{64,59,55,50,45,40,35,30}},{"Drop D · 6",6,{64,59,55,50,45,38,35,30}},{"Drop C · 6",6,{62,57,53,48,43,36,35,30}},{"Drop B · 6",6,{61,56,52,47,42,35,30,28}},{"DADGAD · 6",6,{62,57,55,50,45,38,35,30}},{"Open G · 6",6,{62,59,55,50,43,38,35,30}},{"Open D · 6",6,{62,57,54,50,45,38,35,30}},{"Standard B · 7",7,{64,59,55,50,45,40,35,30}},{"Drop A · 7",7,{64,59,55,50,45,40,33,28}},{"Standard F# · 8",8,{64,59,55,50,45,40,35,30}},{"Drop E · 8",8,{64,59,55,50,45,40,35,28}},{"Standard D · 6",6,{62,57,53,48,43,38,33,28}}}};
inline std::string pitchName(int pitch){return names[pc(pitch)]+std::to_string(pitch/12-1);}
inline int parsePitch(std::string text){
 text.erase(std::remove_if(text.begin(),text.end(),[](char c){return c==' '||c=='\t';}),text.end());if(text.empty())return -1;
 if(text.find_first_not_of("0123456789")==std::string::npos){try{int n=std::stoi(text);return n<=127?n:-1;}catch(...){return -1;}}
 char letter=text[0];if(letter>='a'&&letter<='g')letter-=32;std::string letters="CDEFGAB";size_t pos=letters.find(letter);if(pos==std::string::npos)return -1;const int base[]={0,2,4,5,7,9,11};int semitone=base[pos];size_t at=1;
 if(at<text.size()&&(text[at]=='#'||text[at]=='b')){semitone+=text[at]=='#'?1:-1;at++;}if(at==text.size())return -1;
 try{size_t used=0;int octave=std::stoi(text.substr(at),&used);if(used!=text.size()-at)return -1;int n=(octave+1)*12+semitone;return n>=0&&n<=127?n:-1;}catch(...){return -1;}
}
}
