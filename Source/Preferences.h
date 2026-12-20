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
struct WishResult {std::vector<std::string> applied;};
// Input is lowercased as UTF-8 by the interface. This is a transparent local keyword parser.
inline WishResult applyWishes(Settings& s,const std::string& text){
 WishResult result;auto has=[&](const char* word){return text.find(word)!=std::string::npos;};auto mark=[&](std::string tag){result.applied.push_back(std::move(tag));};
 if(has("метал")||has("metal")){s.style=1;mark("Метал");}else if(has("блюз")||has("blues")){s.style=2;mark("Блюз");}else if(has("рок")||has("rock")){s.style=0;mark("Рок");}
 if(has("прог")||has("prog")){s.genre=4;mark("Progressive");}else if(has("thrash")||has("трэш")){s.style=1;s.genre=1;mark("Thrash");}else if(has("metalcore")||has("металкор")){s.style=1;s.genre=3;mark("Metalcore");}else if(has("doom")||has("дум")){s.style=1;s.genre=5;mark("Doom");}else if(has("groove")||has("грув")){s.style=1;s.genre=2;mark("Groove");}else if(has("инди")||has("indie")){s.style=0;s.genre=3;mark("Indie");}else if(has("пост-рок")||has("post-rock")){s.style=0;s.genre=5;mark("Post-rock");}else if(has("джаз")||has("jazz")){s.style=2;s.genre=5;mark("Jazz blues");}else if(has("техас")||has("texas")){s.style=2;s.genre=1;mark("Texas");}
 if(has("мрач")||has("dark")){s.mood=3;mark("Мрачно");}else if(has("меланх")||has("sad")){s.mood=2;mark("Меланхолично");}else if(has("светл")||has("bright")){s.mood=1;mark("Светло");}else if(has("эпич")||has("геро")||has("heroic")){s.mood=4;mark("Героически");}else if(has("воздуш")||has("dream")||has("атмосфер")){s.mood=5;mark("Воздушно");}else if(has("напряж")||has("tense")){s.mood=6;s.tension=80;mark("Напряжённо");}
 if(has("миксолид")||has("mixolydian")){s.mode=3;mark("Миксолидийский");}else if(has("дорий")||has("dorian")){s.mode=2;mark("Дорийский");}else if(has("гармоническ")||has("harmonic minor")){s.mode=4;mark("Гармонический минор");}else if(has("лидий")||has("lydian")){s.mode=5;mark("Лидийский");}else if(has("фриг")||has("phryg")){s.mode=6;mark("Фригийский");}else if(has("локр")||has("locrian")){s.mode=7;mark("Локрийский");}else if(has("мелодическ")||has("melodic minor")){s.mode=8;mark("Мелодический минор");}else if(has("минор")||has("minor")){s.mode=0;mark("Минор");}else if(has("мажор")||has("major")){s.mode=1;mark("Мажор");}
 if(has("без сеп")||has("no seventh")){s.flags|=NoSevenths;mark("Без септаккордов");}if((has("септаккорд")&&!has("без сеп"))||has("extended")){s.complexity=80;mark("Расширенные аккорды");}
 if(has("add9")){s.complexity=75;s.mood=5;mark("Цвет add9");}
 if(has("проще")||has("простая")||has("simple")){s.complexity=15;mark("Простая гармония");}else if(has("сложнее")||has("complex")){s.complexity=85;s.borrow=45;mark("Сложная гармония");}
 if(has("без заим")||has("строгий лад")||has("diatonic")){s.borrow=0;mark("Строго в ладу");}if(has("педаль")||has("pedal")){s.flags|=Pedal;mark("Тоническая педаль");}
 if(has("плавн")||has("smooth")){s.motion=0;mark("Плавная мелодия");}else if(has("скачк")||has("leap")){s.motion=2;mark("Скачки");}
 if(has("больше пауз")||has("sparse")){s.density=25;mark("Больше пауз");}else if(has("плотн")||has("busy")){s.density=85;mark("Плотная мелодия");}
 if(has("разреш")||has("resolve")){s.ending=1;mark("Разрешение в тонику");}sanitise(s);s.algorithm=3;return result;
}
}
