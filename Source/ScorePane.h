#pragma once
#include "ScoreDrawing.h"
namespace hp {
class ScoreCanvas:public juce::Component {
 ScoreDrawing drawing;
public:
 int selected=-1,playing=-1;std::function<void(int,bool)> onSelect;
 void update(const Song& song,int width){drawing=drawScore(song,float(width));setSize(width,int(drawing.height));repaint();}
 juce::Rectangle<float> noteBounds(int index)const{for(auto b:drawing.boxes)if(b.note==index)return b.head;return {};}
 void paint(juce::Graphics& g)override{drawing.paint(g);for(auto b:drawing.boxes)if(b.note==selected||b.note==playing){g.setColour(juce::Colour(b.note==playing?0xfff0c77e:0xff73dfbd));g.drawEllipse(b.head.expanded(2),2);if(!b.tab.isEmpty())g.drawRoundedRectangle(b.tab.expanded(2),3,1.5f);}}
 void mouseDown(const juce::MouseEvent& e)override{int best=-1;float distance=1e9;for(auto b:drawing.boxes){auto center=b.head.getCentre();float d=center.getDistanceFrom(e.position);if(!b.tab.isEmpty())d=std::min(d,b.tab.getCentre().getDistanceFrom(e.position));if(d<distance){distance=d;best=b.note;}}if(best>=0&&onSelect)onSelect(best,false);}
 void mouseDoubleClick(const juce::MouseEvent&)override{if(selected>=0&&onSelect)onSelect(selected,true);}
};
class Fretboard:public juce::Component {
 Song song;std::vector<Fingering> fingering;std::vector<Note> notes;int selected=-1;
public:
 void update(const Song& s,int index){song=s;notes=melodyNotes(s);fingering=fingerings(s);selected=index;repaint();}
 void paint(juce::Graphics& g)override{
  g.fillAll(juce::Colour(0xff151b23));g.setFont(juce::FontOptions(13));g.setColour(juce::Colour(0xffdce7f1));
  if(selected<0||selected>=int(notes.size())){g.drawText(juce::String::fromUTF8("Выбери ноту в партитуре. Двойной щелчок — прослушать."),12,6,getWidth()-24,24,juce::Justification::centredLeft);return;}
  auto n=notes[size_t(selected)];auto f=fingering[size_t(selected)];auto text=juce::String(spelledName(n.pitch,song.settings))+" · MIDI "+juce::String(n.pitch);
  if(f.playable())text+=juce::String::fromUTF8(" · струна ")+juce::String(f.string+1)+juce::String::fromUTF8(" · лад ")+juce::String(f.fret)+juce::String::fromUTF8(" · палец ")+juce::String(f.finger);else text+=juce::String::fromUTF8(" · вне выбранного строя / диапазона");g.drawText(text,12,3,getWidth()-24,23,juce::Justification::centredLeft);
  int first=f.playable()&&f.fret>10?std::max(1,f.position-1):0;float left=50,top=45,step=(getWidth()-left-18)/12.f;int strings=song.settings.strings;float spacing=std::min(12.f,(getHeight()-top-12)/float(strings-1));
  for(int fret=0;fret<=12;fret++){float x=left+fret*step;g.setColour(juce::Colour(fret==0?0xffa4b2c2:0xff536478));g.drawLine(x,top,x,top+(strings-1)*spacing,fret==0?2:1);g.setColour(juce::Colour(0xff93a2b3));g.drawText(juce::String(first+fret),int(x),26,int(step),15,juce::Justification::centred);}
  for(int string=0;string<strings;string++){float y=top+string*spacing;g.setColour(juce::Colour(0xff718399));g.drawLine(left,y,getWidth()-18.f,y,1+string*.10f);g.setFont(juce::FontOptions(10));g.drawText(juce::String(string+1)+" "+juce::String(pitchName(song.settings.tuning[string])),3,int(y-7),43,14,juce::Justification::centredLeft);
   for(int fret=first;fret<first+12;fret++)if(song.settings.tuning[string]+fret==n.pitch){float x=left+(fret-first+.5f)*step;bool best=f.playable()&&f.string==string&&f.fret==fret;g.setColour(juce::Colour(best?0xff73dfbd:0xff4a5d6e));g.fillEllipse(x-7,y-7,14,14);if(best){g.setColour(juce::Colour(0xff11221c));g.drawText(juce::String(f.finger),int(x-7),int(y-7),14,14,juce::Justification::centred);}}
  }
 }
};
class ScorePane:public juce::Component {
 Song song;std::vector<Note> notes;bool updating=false;int current=-1;bool following=true;
 juce::ComboBox preset,strings;juce::Slider maxFret,position;juce::ToggleButton open,follow;
 std::array<juce::TextEditor,8> tuning;juce::TextButton apply,preview,xml,pdf,previous,next;juce::Label hint;
 juce::Viewport viewport;ScoreCanvas canvas;Fretboard fret;
 void applyTuning(){if(updating)return;auto s=song.settings;s.strings=strings.getSelectedId()+5;s.maxFret=int(maxFret.getValue());s.neckPosition=int(position.getValue());s.openStrings=open.getToggleState();for(int i=0;i<s.strings;i++){int p=parsePitch(tuning[i].getText().toStdString());if(p<0){hint.setText(juce::String::fromUTF8("Нота: E4, D2, F#1 или MIDI 0–127."),juce::dontSendNotification);return;}s.tuning[i]=p;}if(onSettings)onSettings(s);}
 void select(int note,bool play){if(note<0||note>=int(notes.size()))return;canvas.selected=note;fret.update(song,note);canvas.repaint();if(play&&onPreview)onPreview(notes[size_t(note)].pitch);}
 void label(juce::Graphics& g,const char* text,int x,int y,int w){g.setColour(juce::Colour(0xff93a2b3));g.setFont(juce::FontOptions(11));g.drawText(juce::String::fromUTF8(text),x,y,w,17,juce::Justification::centredLeft);}
public:
 std::function<void(const Settings&)> onSettings;std::function<void(int)> onPreview;std::function<void(bool)> onExport;
 ScorePane(){auto u=[](const char* s){return juce::String::fromUTF8(s);};for(auto* c:std::initializer_list<juce::Component*>{&preset,&strings,&maxFret,&position,&open,&follow,&apply,&preview,&xml,&pdf,&previous,&next,&hint,&viewport,&fret})addAndMakeVisible(c);
  int id=1;for(auto& p:tuningPresets)preset.addItem(u(p.name),id++);preset.setText(u("Пресеты строя"),juce::dontSendNotification);for(int n=6;n<=8;n++)strings.addItem(juce::String(n),n-5);
  for(int i=0;i<8;i++){addAndMakeVisible(tuning[i]);tuning[i].setJustification(juce::Justification::centred);tuning[i].onReturnKey=[this]{applyTuning();};}
  strings.onChange=[this]{for(int i=0;i<8;i++)tuning[i].setVisible(i<strings.getSelectedId()+5);repaint();};
  maxFret.setRange(0,30,1);position.setRange(0,24,1);for(auto* s:{&maxFret,&position}){s->setSliderStyle(juce::Slider::IncDecButtons);s->setTextBoxStyle(juce::Slider::TextBoxLeft,false,42,25);}
  open.setButtonText(u("Открытые струны"));follow.setButtonText(u("Следить за игрой"));follow.setToggleState(true,juce::dontSendNotification);follow.onClick=[this]{following=follow.getToggleState();};
  apply.setButtonText(u("Применить строй"));preview.setButtonText(u("Послушать ноту"));xml.setButtonText("MusicXML");pdf.setButtonText("PDF");previous.setButtonText(u("←"));next.setButtonText(u("→"));
  apply.onClick=[this]{applyTuning();};preview.onClick=[this]{select(canvas.selected,true);};previous.onClick=[this]{select(std::max(0,canvas.selected-1),true);};next.onClick=[this]{select(std::min(int(notes.size())-1,canvas.selected+1),true);};xml.onClick=[this]{if(onExport)onExport(false);};pdf.onClick=[this]{if(onExport)onExport(true);};
  preset.onChange=[this]{if(updating)return;int i=preset.getSelectedId()-1;if(i<0||i>=int(tuningPresets.size()))return;auto s=song.settings;s.strings=tuningPresets[i].strings;s.tuning=tuningPresets[i].notes;if(onSettings)onSettings(s);};
  viewport.setViewedComponent(&canvas,false);viewport.setScrollBarsShown(true,false);canvas.onSelect=[this](int n,bool play){select(n,play);};hint.setFont(juce::FontOptions(10));hint.setText(u("Свои ноты: от 1-й струны.\nСтрой меняет TAB. Новая мелодия\nучитывает доступные лады."),juce::dontSendNotification);
 }
 void update(const Song& s){updating=true;song=s;notes=melodyNotes(s);int presetId=0;for(int i=0;i<int(tuningPresets.size());i++){auto& t=tuningPresets[size_t(i)];if(t.strings==s.settings.strings&&std::equal(t.notes.begin(),t.notes.begin()+t.strings,s.settings.tuning.begin())){presetId=i+1;break;}}preset.setSelectedId(presetId,juce::dontSendNotification);if(!presetId)preset.setText(juce::String::fromUTF8("Свой строй"),juce::dontSendNotification);strings.setSelectedId(s.settings.strings-5,juce::dontSendNotification);maxFret.setValue(s.settings.maxFret,juce::dontSendNotification);position.setValue(s.settings.neckPosition,juce::dontSendNotification);open.setToggleState(s.settings.openStrings,juce::dontSendNotification);for(int i=0;i<8;i++){tuning[i].setText(juce::String(pitchName(s.settings.tuning[i])),false);tuning[i].setVisible(i<s.settings.strings);}updating=false;canvas.update(s,std::max(600,viewport.getWidth()-18));if(canvas.selected<0)viewport.setViewPosition(0,75);if(canvas.selected>=int(notes.size()))canvas.selected=-1;if(canvas.selected<0&&!notes.empty())canvas.selected=0;fret.update(song,canvas.selected);repaint();}
 void tick(double beat,bool playing){int index=-1;if(playing)for(int i=0;i<int(notes.size());i++)if(beat>=notes[size_t(i)].beat&&beat<notes[size_t(i)].beat+notes[size_t(i)].duration)index=i;if(index!=current){current=index;canvas.playing=index;if(index>=0){fret.update(song,index);if(following){auto r=canvas.noteBounds(index);int y=viewport.getViewPositionY();if(r.getY()<y||r.getBottom()>y+viewport.getHeight())viewport.setViewPosition(0,std::max(0,int(r.getY())-45));}}canvas.repaint();}}
 void resized()override{int left=210;preset.setBounds(0,20,195,28);strings.setBounds(0,69,55,26);maxFret.setBounds(65,69,60,26);position.setBounds(135,69,60,26);for(int i=0;i<8;i++)tuning[i].setBounds(18+(i%2)*98,119+(i/2)*34,76,27);open.setBounds(0,259,195,24);apply.setBounds(0,291,195,30);previous.setBounds(0,330,40,28);preview.setBounds(48,330,105,28);next.setBounds(160,330,35,28);xml.setBounds(0,367,94,30);pdf.setBounds(102,367,93,30);hint.setBounds(0,405,201,48);follow.setBounds(left,0,getWidth()-left,23);viewport.setBounds(left,27,getWidth()-left,getHeight()-27-146);fret.setBounds(left,getHeight()-141,getWidth()-left,141);canvas.update(song,std::max(600,viewport.getWidth()-18));}
 void paint(juce::Graphics& g)override{label(g,"СТРОЙ · пресеты или свои ноты",0,0,205);label(g,"СТРУН",0,50,60);label(g,"МАКС. ЛАД",65,50,70);label(g,"ПОЗИЦИЯ",135,50,70);for(int i=0;i<strings.getSelectedId()+5;i++)label(g,(std::to_string(i+1)+":").c_str(),(i%2)*98,124+(i/2)*34,18);label(g,"НОТЫ + TAB · палец указан под табулатурой",210,getHeight()-168,getWidth()-210);}
};
}
