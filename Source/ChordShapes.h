#pragma once
// Included within hp, after the phrase model. Every returned shape contains every chord pitch class.
inline bool assignChordFingers(ChordShape& shape,int strings){
 shape.fingers.fill(0);std::vector<int> fretted;int low=99,high=0;
 for(int s=0;s<strings;s++)if(shape.frets[s]>0){fretted.push_back(s);low=std::min(low,shape.frets[s]);high=std::max(high,shape.frets[s]);}
 shape.position=fretted.empty()?0:low;if(high-low>3&&!fretted.empty())return false;
 std::sort(fretted.begin(),fretted.end(),[&](int a,int b){return shape.frets[a]==shape.frets[b]?a>b:shape.frets[a]<shape.frets[b];});
 if(fretted.size()<=4){int finger=1;for(int s:fretted)shape.fingers[s]=finger++;return true;}
 int finger=0;
 for(int s:fretted)if(shape.fingers[s]==0){if(++finger>4)return false;int fret=shape.frets[s];shape.fingers[s]=finger;
  for(int other:fretted)if(shape.frets[other]==fret&&shape.fingers[other]==0){bool clear=true;for(int i=std::min(s,other);i<=std::max(s,other);i++)if(shape.frets[i]>=0&&shape.frets[i]<fret)clear=false;if(clear)shape.fingers[other]=finger;}
 }
 return true;
}
inline int chordMask(Chord chord){int mask=0;for(int n:intervals[chord.quality])mask|=1<<pc(chord.root+n);return mask;}
inline bool validChordShape(const ChordShape& shape,Chord chord,const Settings& settings){
 if(!shape.enabled)return false;int mask=0,count=0;auto copy=shape;
 for(int s=0;s<8;s++){int fret=shape.frets[s];if(s>=settings.strings){if(fret!=-1)return false;continue;}if(fret< -1||fret>settings.maxFret||fret==0&&!settings.openStrings)return false;if(fret>=0){int pitch=settings.tuning[s]+fret;if(pitch>127)return false;mask|=1<<pc(pitch);count++;}}
 return count>=2&&mask==chordMask(chord)&&assignChordFingers(copy,settings.strings);
}
inline std::vector<int> chordShapeNotes(const ChordShape& shape,const Settings& settings){std::vector<int> notes;for(int s=settings.strings-1;s>=0;s--)if(shape.frets[s]>=0)notes.push_back(settings.tuning[s]+shape.frets[s]);std::sort(notes.begin(),notes.end());return notes;}
inline std::vector<ChordShape> chordShapes(Chord chord,const Settings& settings){
 struct Entry {ChordShape shape;double cost;};std::vector<Entry> found;std::set<std::array<int,8>> seen;int required=chordMask(chord);
 for(int base=1;base<=std::max(1,settings.maxFret);base++){
  std::array<std::vector<int>,8> options;int possible[9]{};
  for(int s=0;s<settings.strings;s++){options[s].push_back(-1);if(settings.openStrings&&(required&(1<<pc(settings.tuning[s]))))options[s].push_back(0);for(int fret=base;fret<=std::min(base+3,settings.maxFret);fret++)if(settings.tuning[s]+fret<=127&&(required&(1<<pc(settings.tuning[s]+fret))))options[s].push_back(fret);}
  for(int s=settings.strings-1;s>=0;s--){possible[s]=possible[s+1];for(int fret:options[s])if(fret>=0)possible[s]|=1<<pc(settings.tuning[s]+fret);}
  ChordShape shape;shape.enabled=true;int visited=0;
  auto search=[&](auto&& self,int string,int mask,int count)->void{
   if(++visited>60000||(mask|possible[string])!=required)return;
   if(string==settings.strings){if(mask!=required||count<2||!seen.insert(shape.frets).second)return;auto candidate=shape;if(!assignChordFingers(candidate,settings.strings))return;
    int minPitch=128,first=8,last=-1,holes=0,opens=0;for(int i=0;i<settings.strings;i++)if(candidate.frets[i]>=0){minPitch=std::min(minPitch,settings.tuning[i]+candidate.frets[i]);first=std::min(first,i);last=i;opens+=candidate.frets[i]==0;}
    for(int i=first;i<=last;i++)holes+=candidate.frets[i]<0;
    double cost=candidate.position*.45+holes*3.+(pc(minPitch)==chord.root?0:4.)-count*.32-opens*.22;
    if(settings.neckPosition>0)cost+=std::abs(candidate.position-settings.neckPosition)*.8;
    found.push_back({candidate,cost});return;
   }
   for(int fret:options[string]){shape.frets[string]=fret;self(self,string+1,mask|(fret>=0?1<<pc(settings.tuning[string]+fret):0),count+(fret>=0));}shape.frets[string]=-1;
  };search(search,0,0,0);
 }
 std::stable_sort(found.begin(),found.end(),[](const auto& a,const auto& b){return a.cost<b.cost;});std::vector<ChordShape> result;for(auto& x:found){result.push_back(x.shape);if(result.size()==36)break;}return result;
}
inline void applyChordShape(Song& song,int bar,const ChordShape& shape){
 if(bar<0||bar>=song.settings.bars||!validChordShape(shape,song.chords[bar],song.settings))return;
 auto pitches=chordShapeNotes(shape,song.settings);std::vector<Note> source,other;
 for(auto n:song.notes){if(n.track==0&&int(n.beat/4)==bar)source.push_back(n);else other.push_back(n);}
 // Preserve each existing strum/arpeggio onset while replacing its pitches.
 for(size_t i=0;i<source.size();){size_t end=i+1;while(end<source.size()&&source[end].beat-source[end-1].beat<=.025)end++;auto first=source[i];bool up=end-i>1&&source[i+1].pitch<source[i].pitch;
  if(end-i==1){first.pitch=pitches[i%pitches.size()];other.push_back(first);}else for(size_t p=0;p<pitches.size();p++){auto note=first;note.beat=first.beat+p*(song.settings.style==1?.005:.012);note.duration=std::min(note.duration,song.settings.bars*4.-note.beat);note.pitch=pitches[up?pitches.size()-1-p:p];note.velocity=std::max(1,first.velocity-int(p)*2);if(note.duration>0)other.push_back(note);}i=end;
 }
 song.notes=std::move(other);std::stable_sort(song.notes.begin(),song.notes.end(),[](auto a,auto b){return a.beat<b.beat;});song.chordShapes[bar]=shape;
 // A new voicing may map different strings onto the same pitch; balance note lifetimes.
 int last[128];std::fill(std::begin(last),std::end(last),-1);for(int i=0;i<int(song.notes.size());i++){auto& n=song.notes[i];if(n.track!=0)continue;int& prev=last[n.pitch];if(prev>=0)song.notes[prev].duration=std::min(song.notes[prev].duration,std::max(.001,n.beat-song.notes[prev].beat-.001));prev=i;}
}
