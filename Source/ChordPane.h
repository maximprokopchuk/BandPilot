#pragma once
#include "Files.h"
#include "WorkstationTheme.h"
namespace hp {
class ChordDiagram:public juce::Component {
 Song song;ChordShape shape;bool chosen=false,applied=false;int number=0;
public:
 std::function<void()> onChoose;
 void update(const Song& s,const ChordShape& f,int index,bool selected,bool used){song=s;shape=f;number=index;chosen=selected;applied=used;repaint();}
 void mouseDown(const juce::MouseEvent&)override{if(onChoose)onChoose();}
 void paint(juce::Graphics& g)override{
  using C=WorkstationColours;workstationPanel(g,getLocalBounds().toFloat());if(chosen){g.setColour(C::mint());g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),8,2);}
  g.setColour(chosen?C::mint():C::text());g.setFont(juce::FontOptions(16,juce::Font::bold));g.drawText(juce::String::fromUTF8("Вариант ")+juce::String(number+1),16,12,getWidth()-32,24,juce::Justification::centredLeft);
  if(applied){g.setFont(juce::FontOptions(11));g.setColour(C::mint());g.drawText(juce::String::fromUTF8("Используется"),getWidth()-145,15,129,20,juce::Justification::centredRight);}
  int count=song.settings.strings;float left=32,right=getWidth()-25.f,top=86,height=std::min(190.f,getHeight()-153.f),step=(right-left)/float(count-1),fretStep=height/4;int base=std::max(1,shape.position);
  for(int s=0;s<count;s++){int string=count-1-s;float x=left+s*step;g.setColour(C::muted());g.drawLine(x,top,x,top+height,1.f+(count-1-s)*.12f);g.setFont(juce::FontOptions(11));g.drawText(juce::String(string+1),int(x-14),int(top+height+6),28,16,juce::Justification::centred);g.drawText(juce::String(pitchName(song.settings.tuning[string])),int(x-20),int(top+height+25),40,16,juce::Justification::centred);int fret=shape.frets[string];g.setColour(fret==0?C::mint():C::muted());g.setFont(juce::FontOptions(17));if(fret<=0)g.drawText(fret==0?"o":"x",int(x-10),int(top-28),20,22,juce::Justification::centred);}
  for(int fret=0;fret<=4;fret++){float y=top+fret*fretStep;g.setColour(C::border());g.drawLine(left,y,right,y,fret==0&&base==1?3.f:1.f);if(fret<4){g.setColour(C::muted());g.setFont(juce::FontOptions(10));g.drawText(juce::String(base+fret),3,int(y+fretStep/2-8),23,16,juce::Justification::centred);}}
  for(int finger=1;finger<=4;finger++){int first=count,last=-1;for(int s=0;s<count;s++)if(shape.fingers[count-1-s]==finger){first=std::min(first,s);last=std::max(last,s);}if(last>first){int fret=shape.frets[count-1-first];float y=top+(fret-base+.5f)*fretStep;g.setColour(C::mint());g.drawLine(left+first*step,y,left+last*step,y,12);}}
  for(int s=0;s<count;s++){int string=count-1-s,fret=shape.frets[string];if(fret<=0)continue;float x=left+s*step,y=top+(fret-base+.5f)*fretStep;g.setColour(C::mint());g.fillEllipse(x-10,y-10,20,20);g.setColour(C::ink());g.setFont(juce::FontOptions(12,juce::Font::bold));g.drawText(juce::String(shape.fingers[string]),int(x-10),int(y-10),20,20,juce::Justification::centred);}
  g.setColour(C::muted());g.setFont(juce::FontOptions(11));g.drawFittedText(juce::String::fromUTF8("o — открытая · x — заглушить"),12,getHeight()-29,getWidth()-24,18,juce::Justification::centred,1);
 }
};
class ChordPane:public juce::Component {
 Song song;int bar=0,chosen=0,page=0;std::vector<ChordShape> variants;juce::ComboBox bars;juce::TextButton previous,next,apply,listen;std::array<ChordDiagram,3> diagrams;juce::Label detail;
 static juce::String u(const char* x){return juce::String::fromUTF8(x);}
 void show(){for(int i=0;i<3;i++){int index=page*3+i;diagrams[i].setVisible(index<int(variants.size()));if(index<int(variants.size()))diagrams[i].update(song,variants[size_t(index)],index,index==chosen,song.chordShapes[bar].enabled&&song.chordShapes[bar].frets==variants[size_t(index)].frets);}previous.setEnabled(page>0);next.setEnabled((page+1)*3<int(variants.size()));apply.setEnabled(!variants.empty());listen.setEnabled(!variants.empty());bool applied=!variants.empty()&&song.chordShapes[bar].enabled&&song.chordShapes[bar].frets==variants[size_t(chosen)].frets;detail.setText(variants.empty()?u("Полного аккорда в этом строе и диапазоне нет. Увеличь максимальный лад или измени строй."):applied?u("Этот вариант применяется к ритм-гитаре и сохраняется в проекте."):u("Выбери удобный вариант и нажми «Применить к гитаре»."),juce::dontSendNotification);repaint();}
public:
 std::function<void(int)> onBar;std::function<void(int,const ChordShape&)> onApply;std::function<void(const std::vector<int>&)> onPreview;
 ChordPane(){for(auto* c:std::initializer_list<juce::Component*>{&bars,&previous,&next,&apply,&listen,&detail})addAndMakeVisible(c);for(int i=0;i<3;i++){addAndMakeVisible(diagrams[i]);diagrams[i].onChoose=[this,i]{chosen=page*3+i;show();};}bars.onChange=[this]{if(onBar)onBar(bars.getSelectedId()-1);};previous.setButtonText(u("← Варианты"));next.setButtonText(u("Варианты →"));apply.setButtonText(u("Применить к гитаре"));apply.getProperties().set("primary",true);listen.setButtonText(u("Прослушать вариант"));previous.onClick=[this]{page=std::max(0,page-1);chosen=page*3;show();};next.onClick=[this]{page++;chosen=page*3;show();};listen.onClick=[this]{if(onPreview&&!variants.empty())onPreview(chordShapeNotes(variants[size_t(chosen)],song.settings));};apply.onClick=[this]{if(onApply&&!variants.empty())onApply(bar,variants[size_t(chosen)]);};detail.setColour(juce::Label::textColourId,WorkstationColours::muted());detail.setFont(juce::FontOptions(12));}
 void update(const Song& value,int selectedBar){song=value;bar=std::clamp(selectedBar,0,song.settings.bars-1);bars.clear(juce::dontSendNotification);for(int i=0;i<song.settings.bars;i++)bars.addItem(u("Такт ")+juce::String(i+1)+"  "+juce::String(displayChord(song.chords[i],song.settings)),i+1);bars.setSelectedId(bar+1,juce::dontSendNotification);variants=chordShapes(song.chords[bar],song.settings);if(validChordShape(song.chordShapes[bar],song.chords[bar],song.settings)&&std::none_of(variants.begin(),variants.end(),[&](auto& v){return v.frets==song.chordShapes[bar].frets;}))variants.insert(variants.begin(),song.chordShapes[bar]);chosen=0;for(int i=0;i<int(variants.size());i++)if(variants[size_t(i)].frets==song.chordShapes[bar].frets)chosen=i;page=chosen/3;show();}
 void resized()override{bars.setBounds(0,0,295,31);previous.setBounds(310,0,140,31);next.setBounds(460,0,140,31);int w=(getWidth()-28)/3;for(int i=0;i<3;i++)diagrams[i].setBounds(i*(w+14),48,w,getHeight()-105);apply.setBounds(0,getHeight()-44,210,34);listen.setBounds(222,getHeight()-44,200,34);detail.setBounds(438,getHeight()-51,getWidth()-438,48);}
 void paint(juce::Graphics& g)override{g.setColour(WorkstationColours::muted());g.setFont(juce::FontOptions(12));g.drawText(u("Все ноты аккорда · пальцы 1–4 · баррэ отмечено линией"),620,4,getWidth()-620,23,juce::Justification::centredRight);}
};
}
