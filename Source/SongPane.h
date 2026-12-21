#pragma once
#include "Language.h"
#include "Arrangement.h"
#include "NotationData.h"
#include "WorkstationTheme.h"
namespace hp {
class SongPane:public juce::Component,private juce::ListBoxModel {
 Arrangement arrangement;int selected=-1,playing=-1;double playbackBeat=0;bool updating=false,editing=false;
 juce::ListBox list;juce::TextEditor name;juce::ComboBox repeats;
 juce::TextButton add,load,listen,replace,duplicate,remove,up,down;
 static juce::String u(const char* text){return bandUI::text(text);}
 bool hasSelection()const{return selected>=0&&selected<int(arrangement.sections.size());}
 int sectionStart(int index)const{int start=0;for(int i=0;i<index&&i<int(arrangement.sections.size());i++)start+=arrangement.sections[size_t(i)].phrase.settings.bars*arrangement.sections[size_t(i)].repeats;return start;}
 juce::String tuningName(const Settings& s)const{
  for(auto& preset:tuningPresets){bool match=preset.strings==s.strings;for(int i=0;i<s.strings&&match;i++)match=preset.notes[i]==s.tuning[i];if(match)return u(preset.name);}
  return u("Свой строй · ")+juce::String(s.strings);
 }
 void dispatch(const std::function<void(int)>& action){if(hasSelection()&&action)action(selected);}
 void commitName(){if(updating||!hasSelection())return;auto text=name.getText().trim();auto current=juce::String::fromUTF8(arrangement.sections[size_t(selected)].name.c_str());if(text.isEmpty()){name.setText(current,false);return;}if(text!=current&&onRename)onRename(selected,text.toStdString());}
 void refreshDetails(){
  bool valid=hasSelection();for(auto* c:std::initializer_list<juce::Component*>{&name,&repeats,&load,&listen,&replace,&duplicate,&remove}){c->setEnabled(valid);c->setVisible(valid);}
  up.setEnabled(valid&&selected>0);down.setEnabled(valid&&selected+1<int(arrangement.sections.size()));
  if(valid){auto& part=arrangement.sections[size_t(selected)];name.setText(juce::String::fromUTF8(part.name.c_str()),false);repeats.setSelectedId(part.repeats,juce::dontSendNotification);}else{name.clear();repeats.setSelectedId(0,juce::dontSendNotification);}
  repaint();
 }
 int getNumRows()override{return int(arrangement.sections.size());}
 void paintListBoxItem(int row,juce::Graphics& g,int width,int height,bool rowSelected)override{
  if(row<0||row>=int(arrangement.sections.size()))return;
  using C=WorkstationColours;auto& part=arrangement.sections[size_t(row)];auto& s=part.phrase.settings;
  auto bounds=juce::Rectangle<float>(2,3,float(width-4),float(height-6));g.setColour(rowSelected?C::selection():C::panel());g.fillRoundedRectangle(bounds,7.f);
  if(rowSelected){g.setColour(C::mint());g.fillRoundedRectangle(2,12,3,float(height-24),1.5f);}
  if(row==playing){g.setColour(C::playback());g.drawRoundedRectangle(bounds.reduced(.5f),7.f,1.3f);g.fillEllipse(12,14,5,5);}
  g.setColour(rowSelected?C::mint():C::muted());g.setFont(juce::FontOptions(13.f,juce::Font::bold));g.drawText(juce::String(row+1).paddedLeft('0',2),15,23,29,20,juce::Justification::centredLeft);
  g.setColour(C::text());g.setFont(juce::FontOptions(15.f,juce::Font::bold));g.drawText(juce::String::fromUTF8(part.name.c_str()),56,11,width-235,22,juce::Justification::centredLeft,true);
  auto meta=u(sectionTypes[size_t(part.type)].c_str())+" · "+juce::String(s.bars)+u(" такт. × ")+juce::String(part.repeats)+" · "+u(names[s.key].c_str());
  g.setColour(C::muted());g.setFont(juce::FontOptions(11.5f));g.drawText(meta,56,36,width-235,17,juce::Justification::centredLeft,true);
  int first=sectionStart(row)+1,last=first+s.bars*part.repeats-1;
  g.setColour(row==playing?C::playback():C::muted());g.setFont(juce::FontOptions(11.5f));g.drawText(u("Такты ")+juce::String(first)+u("–")+juce::String(last),width-168,12,149,20,juce::Justification::centredRight);
  if(row==playing){int at=juce::jlimit(1,s.bars*part.repeats,int(std::floor(playbackBeat/4))-first+2);g.drawText(u("Играет · ")+juce::String(at)+" / "+juce::String(s.bars*part.repeats),width-168,35,149,17,juce::Justification::centredRight);}
 }
 void selectedRowsChanged(int row)override{if(updating)return;selected=row;refreshDetails();if(hasSelection()&&onSelect)onSelect(selected);}
 void listBoxItemDoubleClicked(int row,const juce::MouseEvent&)override{if(row>=0&&row<int(arrangement.sections.size())&&onLoad)onLoad(row);}
 void deleteKeyPressed(int row)override{if(row>=0&&row<int(arrangement.sections.size())&&onRemove)onRemove(row);}
 void label(juce::Graphics& g,const char* text,int x,int y,int width){g.setColour(WorkstationColours::muted());g.setFont(juce::FontOptions(12.f));g.drawText(u(text),x,y,width,18,juce::Justification::centredLeft);}
 int leftWidth()const{return juce::jlimit(380,640,int(getWidth()*.55f));}
public:
 std::function<void(int)> onSelect,onLoad,onRemove,onDuplicate,onMoveUp,onMoveDown,onListen,onReplace;
 std::function<void(int,int)> onRepeats;
 std::function<void(int,const std::string&)> onRename;
 std::function<void()> onAdd;
 SongPane():list("Song sections",this){
  for(auto* c:std::initializer_list<juce::Component*>{&list,&name,&repeats,&add,&load,&listen,&replace,&duplicate,&remove,&up,&down})addAndMakeVisible(c);
  list.setRowHeight(68);list.setMultipleSelectionEnabled(false);list.setOutlineThickness(0);list.setColour(juce::ListBox::backgroundColourId,juce::Colours::transparentBlack);
  name.setInputRestrictions(80);name.setTitle(u("Название секции"));name.setFont(juce::FontOptions(14.f));name.setSelectAllWhenFocused(true);name.onReturnKey=[this]{commitName();};name.onFocusLost=[this]{commitName();};
  for(int n=1;n<=8;n++)repeats.addItem(u("× ")+juce::String(n),n);repeats.setTitle(u("Повторения секции"));repeats.onChange=[this]{if(!updating&&hasSelection()&&repeats.getSelectedId()>0&&onRepeats)onRepeats(selected,repeats.getSelectedId());};
  add.setButtonText(u("Добавить текущую идею…"));add.getProperties().set("primary",true);add.onClick=[this]{if(onAdd)onAdd();};
  load.setButtonText(u("Открыть в редакторе"));load.onClick=[this]{dispatch(onLoad);};
  listen.setButtonText(u("Играть отсюда"));listen.onClick=[this]{dispatch(onListen);};
  replace.setButtonText(u("Обновить секцию из идеи"));replace.onClick=[this]{dispatch(onReplace);};
  duplicate.setButtonText(u("Сделать копию"));duplicate.onClick=[this]{dispatch(onDuplicate);};
  remove.setButtonText(u("Удалить"));remove.getProperties().set("danger",true);remove.onClick=[this]{dispatch(onRemove);};
  up.setButtonText(u("Вверх"));up.onClick=[this]{dispatch(onMoveUp);};down.setButtonText(u("Вниз"));down.onClick=[this]{dispatch(onMoveDown);};
  load.setTooltip(u("Открыть сохранённую секцию как текущую идею. Музыка в песне изменится только после «Обновить секцию из идеи»."));
  replace.setTooltip(u("Заменить музыку выбранной секции текущей идеей, сохранив её место, название и повторения."));
  add.setTooltip(u("Сохранить текущую идею отдельной частью песни: вступлением, куплетом, припевом и т. д."));
  listen.setTooltip(u("Начать проигрывание песни с выбранной секции."));
  refreshDetails();
 }
 void update(const Arrangement& value,int selection,bool isEditing){
  updating=true;arrangement=value;selected=selection>=0&&selection<int(arrangement.sections.size())?selection:-1;editing=isEditing;
  list.updateContent();if(selected>=0)list.selectRow(selected);else list.deselectAllRows();refreshDetails();updating=false;
  bool canAdd=arrangement.sections.size()<32&&arrangementBars(arrangement)<256;add.setEnabled(canAdd);add.setTooltip(u(canAdd?"Сохранить текущую идею отдельной частью песни: вступлением, куплетом, припевом и т. д.":"Достигнут предел: 32 секции или 256 тактов. Удали секцию или уменьши число повторений."));list.repaint();
 }
 // Position is the global song beat, including completed sections and repeats.
 void tick(int section,double position){if(playing==section&&int(playbackBeat/4)==int(position/4))return;playing=section;playbackBeat=position;list.repaint();repaint();}
 void resized()override{
  int left=leftWidth(),right=left+16,w=getWidth()-right,x=right+16,inside=juce::jmax(0,w-32);
  up.setBounds(left-166,4,78,30);down.setBounds(left-78,4,78,30);list.setBounds(0,67,left,getHeight()-119);add.setBounds(0,getHeight()-38,left,36);
  name.setBounds(x,68,inside,30);repeats.setBounds(x,126,87,28);
  int listenWidth=juce::jmax(0,int(inside*.40f));listen.setBounds(x,330,listenWidth,32);load.setBounds(x+listenWidth+10,330,juce::jmax(0,inside-listenWidth-10),32);
  replace.setBounds(x,372,inside,32);duplicate.setBounds(x,414,(inside-10)/2,32);remove.setBounds(x+(inside-10)/2+10,414,juce::jmax(0,(inside-10)/2),32);
 }
 void paint(juce::Graphics& g)override{
  using C=WorkstationColours;int left=leftWidth(),right=left+16,w=getWidth()-right,x=right+16,inside=w-32;
  g.setColour(C::text());g.setFont(juce::FontOptions(18.f,juce::Font::bold));g.drawText(u("Порядок секций"),0,1,left-180,28,juce::Justification::centredLeft);
  g.setColour(C::muted());g.setFont(juce::FontOptions(12.f));auto count=juce::String(int(arrangement.sections.size()))+u(" / 32 секций · ")+juce::String(arrangementBars(arrangement))+u(" / 256 тактов");g.drawText(count,0,36,left,20,juce::Justification::centredLeft);
  workstationPanel(g,{float(right),0,float(w),float(getHeight())});
  if(arrangement.sections.empty()){
   g.setColour(C::muted());g.setFont(juce::FontOptions(16.f));g.drawFittedText(u("Здесь будет твоя песня"),30,150,left-60,35,juce::Justification::centred,1);
   g.setFont(juce::FontOptions(13.f));g.drawFittedText(u("Создай фразу на вкладке «Создать»\nи добавь её как куплет, вступление или припев."),30,195,left-60,70,juce::Justification::centred,3);
  }
  if(!hasSelection()){
   g.setColour(C::text());g.setFont(juce::FontOptions(18.f,juce::Font::bold));g.drawText(u("Сохранённая секция"),x,16,inside,28,juce::Justification::centredLeft);
   g.setColour(C::muted());g.setFont(juce::FontOptions(13.f));g.drawFittedText(u("Выбери часть слева, чтобы изменить её название, повторения или открыть музыку в редакторе."),x,184,inside,82,juce::Justification::centred,4);
   return;
  }
  auto& part=arrangement.sections[size_t(selected)];auto& s=part.phrase.settings;
  g.setColour(C::text());g.setFont(juce::FontOptions(18.f,juce::Font::bold));g.drawText(u("Секция ")+juce::String(selected+1)+" · "+u(sectionTypes[size_t(part.type)].c_str()),x,12,inside,27,juce::Justification::centredLeft,true);
  label(g,"Название секции",x,48,inside);label(g,"Повторения",x,106,100);
  g.setColour(editing?C::mint():C::muted());g.setFont(juce::FontOptions(11.f));g.drawText(u(editing?"Открыта в редакторе":"Сохранённая копия"),x+110,126,inside-110,28,juce::Justification::centredRight,true);
  g.setColour(C::text());g.setFont(juce::FontOptions(13.f));g.drawText(u(names[s.key].c_str())+" · "+u(modeNames[s.mode].c_str()),x,166,inside,20,juce::Justification::centredLeft,true);
  g.setColour(C::muted());g.setFont(juce::FontOptions(12.f));g.drawText(u(genreNames[s.style][s.genre].c_str())+" · "+tuningName(s),x,188,inside,20,juce::Justification::centredLeft,true);
  auto sound=u("Звуки секции сохранены · ")+juce::String(s.bars)+u(" такт. × ")+juce::String(part.repeats);g.drawText(sound,x,210,inside,18,juce::Justification::centredLeft,true);
  int columns=4;float cellWidth=float(inside)/columns;
  for(int bar=0;bar<s.bars;bar++){
   float bx=float(x)+float(bar%columns)*cellWidth,by=238+float(bar/columns)*20.f;
   g.setColour(C::well());g.fillRoundedRectangle(bx,by,cellWidth-5,17,3.f);g.setColour(C::muted());g.setFont(juce::FontOptions(9.5f));g.drawText(juce::String(bar+1),int(bx+4),int(by),18,17,juce::Justification::centredLeft);
   g.setColour(C::text());g.setFont(juce::FontOptions(11.5f,juce::Font::bold));g.drawFittedText(u(displayChord(part.phrase.chords[bar],s).c_str()),int(bx+22),int(by),int(cellWidth-31),17,juce::Justification::centredLeft,1,.8f);
  }
  g.setColour(C::muted());g.setFont(juce::FontOptions(11.5f));g.drawFittedText(u("Новая генерация меняет только текущую идею.\nСекции песни сохраняются до явного обновления."),x,458,inside,35,juce::Justification::centredLeft,2);
 }
};
}
