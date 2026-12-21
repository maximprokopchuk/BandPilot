#pragma once
#include "Language.h"
#include "Preferences.h"
#include "WorkstationTheme.h"
namespace hp {
// Generation controls are a draft until the user applies them. There is deliberately
// no text prompt or keyword parser in the editor: every choice has a visible control.
class IdeaPane:public juce::Component {
 Song song;juce::ComboBox genre,mood,ending,motion,registerChoice;
 juce::Slider complexity,tension,borrow;juce::ToggleButton sevenths,pedal;juce::TextButton apply;
 static juce::String u(const char* s){return bandUI::text(s);}
 void label(juce::Graphics& g,const char* text,int x,int y,int width){g.setColour(WorkstationColours::muted());g.setFont(juce::FontOptions(12.f));g.drawText(u(text),x,y,width,17,juce::Justification::centredLeft);}
public:
 std::function<void(const Settings&)> onApply;
 IdeaPane(){
  for(auto* c:std::initializer_list<juce::Component*>{&genre,&mood,&ending,&motion,&registerChoice,&complexity,&tension,&borrow,&sevenths,&pedal,&apply})addAndMakeVisible(c);
  int id=1;for(auto& x:moods)mood.addItem(u(x.c_str()),id++);
  ending.addItemList({u("Круг к следующей тонике"),u("Разрешение в тонику"),u("Открытый финал")},1);
  motion.addItemList({u("Плавная"),u("Сбалансированная"),u("Со скачками")},1);
  registerChoice.addItemList({u("Авто"),u("Низкий"),u("Средний"),u("Высокий")},1);
  for(auto* s:{&complexity,&tension,&borrow}){s->setRange(0,100,1);s->setSliderStyle(juce::Slider::LinearHorizontal);s->setTextBoxStyle(juce::Slider::TextBoxRight,false,40,25);}
  genre.setTitle(u("Поджанр"));mood.setTitle(u("Настроение"));ending.setTitle(u("Окончание фразы"));motion.setTitle(u("Движение мелодии"));registerChoice.setTitle(u("Регистр мелодии"));
  complexity.setTitle(u("Сложность аккордов"));tension.setTitle(u("Напряжение"));borrow.setTitle(u("Заимствования"));
  complexity.setTooltip(u("Чем выше значение, тем чаще используются септаккорды и расширения. Закреплённые аккорды сохраняются."));
  tension.setTooltip(u("Меняет гармонические предпочтения и вероятность хроматического цвета при разрешённых заимствованиях."));
  borrow.setTooltip(u("0 — новые аккорды строго в выбранном ладу. Более высокие значения допускают модальные заимствования и вторичные доминанты."));
  genre.setTooltip(u("Поджанр меняет гармонические предпочтения и ритмику гитары, баса и барабанов."));
  registerChoice.setTooltip(u("Диапазон новой мелодии с учётом выбранного строя и доступных ладов."));
  sevenths.setButtonText(u("Без септаккордов"));pedal.setButtonText(u("Педаль на тонике"));
  sevenths.setTooltip(u("Исключить септаккорды из новой гармонии; закреплённые вручную аккорды сохраняются."));
  pedal.setTooltip(u("Оставлять корни новых аккордов на тонике."));
  apply.setButtonText(u("Создать по настройкам"));apply.getProperties().set("primary",true);
  apply.setTooltip(u("Создать новую гармонию и мелодию по этим настройкам. Добавленные в песню секции сохраняются."));
  apply.onClick=[this]{auto settings=editedSettings();song.settings=settings;if(onApply)onApply(settings);};
 }
 Settings editedSettings()const {
  auto s=song.settings;s.genre=std::max(0,genre.getSelectedId()-1);s.mood=std::max(0,mood.getSelectedId()-1);s.ending=std::max(0,ending.getSelectedId()-1);s.motion=std::max(0,motion.getSelectedId()-1);s.registerChoice=std::max(0,registerChoice.getSelectedId()-1);
  s.complexity=int(complexity.getValue());s.tension=int(tension.getValue());s.borrow=int(borrow.getValue());s.flags=(sevenths.getToggleState()?NoSevenths:0)|(pedal.getToggleState()?Pedal:0);s.algorithm=3;return s;
 }
 void update(const Song& s){
  song=s;genre.clear(juce::dontSendNotification);int id=1;for(auto& x:genreNames[s.settings.style])genre.addItem(u(x.c_str()),id++);
  genre.setSelectedId(s.settings.genre+1,juce::dontSendNotification);mood.setSelectedId(s.settings.mood+1,juce::dontSendNotification);ending.setSelectedId(s.settings.ending+1,juce::dontSendNotification);motion.setSelectedId(s.settings.motion+1,juce::dontSendNotification);registerChoice.setSelectedId(s.settings.registerChoice+1,juce::dontSendNotification);
  complexity.setValue(s.settings.complexity,juce::dontSendNotification);tension.setValue(s.settings.tension,juce::dontSendNotification);borrow.setValue(s.settings.borrow,juce::dontSendNotification);sevenths.setToggleState(s.settings.flags&NoSevenths,juce::dontSendNotification);pedal.setToggleState(s.settings.flags&Pedal,juce::dontSendNotification);repaint();
 }
 void resized()override {
  int x=16,w=juce::jmax(0,getWidth()-32),gap=12,half=(w-gap)/2;
  genre.setBounds(x,28,w,30);mood.setBounds(x,85,w,30);
  complexity.setBounds(x,145,w,27);tension.setBounds(x,193,w,27);borrow.setBounds(x,241,w,27);
  ending.setBounds(x,293,w,30);motion.setBounds(x,350,half,30);registerChoice.setBounds(x+half+gap,350,w-half-gap,30);
  sevenths.setBounds(x,391,w,24);pedal.setBounds(x,420,w,24);apply.setBounds(x,455,w,34);
 }
 void paint(juce::Graphics& g)override {
  workstationPanel(g,getLocalBounds().toFloat());int x=16,w=getWidth()-32,gap=12,half=(w-gap)/2;
  label(g,"Поджанр",x,8,w);label(g,"Настроение",x,65,w);label(g,"Сложность аккордов",x,126,w);label(g,"Напряжение",x,174,w);label(g,"Заимствования",x,222,w);
  label(g,"Окончание фразы",x,273,w);label(g,"Движение мелодии",x,330,half);label(g,"Регистр",x+half+gap,330,w-half-gap);
 }
};
}
