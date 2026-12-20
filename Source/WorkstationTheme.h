#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace hp {
// Shared visual tokens for the native editor. Accent denotes the current selection;
// amber is reserved for playback, and red is reserved for removal/error actions.
struct WorkstationColours {
 static juce::Colour window() { return juce::Colour(0xff0d131b); }
 static juce::Colour panel() { return juce::Colour(0xff151f2b); }
 static juce::Colour well() { return juce::Colour(0xff101923); }
 static juce::Colour control() { return juce::Colour(0xff202d3c); }
 static juce::Colour border() { return juce::Colour(0xff34465a); }
 static juce::Colour text() { return juce::Colour(0xffedf4fa); }
 static juce::Colour muted() { return juce::Colour(0xffa4b5c8); }
 static juce::Colour mint() { return juce::Colour(0xff79e2be); }
 static juce::Colour selection() { return juce::Colour(0xff224d42); }
 static juce::Colour playback() { return juce::Colour(0xffefc27b); }
 static juce::Colour danger() { return juce::Colour(0xffef9690); }
 static juce::Colour ink() { return juce::Colour(0xff10231d); }
};

inline void workstationPanel(juce::Graphics& g,juce::Rectangle<float> area,bool inset=false) {
 g.setColour(inset?WorkstationColours::well():WorkstationColours::panel());
 g.fillRoundedRectangle(area,9.f);
 g.setColour(WorkstationColours::border().withAlpha(.55f));
 g.drawRoundedRectangle(area.reduced(.5f),9.f,1.f);
}

class WorkstationTheme:public juce::LookAndFeel_V4 {
 static bool primary(juce::Button& b) { return bool(b.getProperties().getWithDefault("primary",false)); }
 static bool selected(juce::Button& b) { return b.getToggleState()||bool(b.getProperties().getWithDefault("selected",false)); }
 static bool danger(juce::Button& b) { return bool(b.getProperties().getWithDefault("danger",false)); }
public:
 WorkstationTheme() {
  using C=WorkstationColours;
  setColour(juce::ResizableWindow::backgroundColourId,C::window());
  setColour(juce::TextButton::buttonColourId,C::control());
  setColour(juce::TextButton::buttonOnColourId,C::selection());
  setColour(juce::TextButton::textColourOffId,C::text());
  setColour(juce::TextButton::textColourOnId,C::mint());
  setColour(juce::ComboBox::backgroundColourId,C::well());
  setColour(juce::ComboBox::outlineColourId,C::border());
  setColour(juce::ComboBox::textColourId,C::text());
  setColour(juce::ComboBox::arrowColourId,C::mint());
  setColour(juce::ComboBox::focusedOutlineColourId,C::mint());
  setColour(juce::TextEditor::backgroundColourId,C::well());
  setColour(juce::TextEditor::textColourId,C::text());
  setColour(juce::TextEditor::highlightColourId,C::selection());
  setColour(juce::TextEditor::highlightedTextColourId,C::text());
  setColour(juce::TextEditor::outlineColourId,C::border());
  setColour(juce::TextEditor::focusedOutlineColourId,C::mint());
  setColour(juce::Label::textColourId,C::text());
  setColour(juce::PopupMenu::backgroundColourId,C::panel());
  setColour(juce::PopupMenu::textColourId,C::text());
  setColour(juce::PopupMenu::highlightedBackgroundColourId,C::selection());
  setColour(juce::PopupMenu::highlightedTextColourId,C::text());
  setColour(juce::Slider::thumbColourId,C::mint());
  setColour(juce::Slider::trackColourId,C::mint());
  setColour(juce::Slider::backgroundColourId,C::border());
  setColour(juce::Slider::textBoxTextColourId,C::text());
  setColour(juce::Slider::textBoxBackgroundColourId,C::well());
  setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
  setColour(juce::ToggleButton::textColourId,C::text());
  setColour(juce::ToggleButton::tickColourId,C::mint());
  setColour(juce::ToggleButton::tickDisabledColourId,C::muted());
  setColour(juce::ScrollBar::thumbColourId,C::border().brighter(.25f));
  setColour(juce::ScrollBar::backgroundColourId,juce::Colours::transparentBlack);
  setColour(juce::ListBox::backgroundColourId,C::well());
  setColour(juce::ListBox::textColourId,C::text());
  setColour(juce::ListBox::outlineColourId,C::border());
  setColour(juce::TooltipWindow::backgroundColourId,C::control());
  setColour(juce::TooltipWindow::textColourId,C::text());
  setColour(juce::TooltipWindow::outlineColourId,C::border());
 }
 juce::Font getTextButtonFont(juce::TextButton&,int height)override {
  return juce::Font(juce::FontOptions(height<28?11.5f:14.f,juce::Font::bold));
 }
 void drawButtonBackground(juce::Graphics& g,juce::Button& button,const juce::Colour& background,bool over,bool down)override {
  using C=WorkstationColours;
  auto area=button.getLocalBounds().toFloat().reduced(.6f);
  auto colour=primary(button)?C::mint():selected(button)?C::selection():background;
  if(danger(button))colour=C::control();
  if(over)colour=colour.brighter(.10f);
  if(down)colour=colour.darker(.14f);
  if(!button.isEnabled())colour=colour.withMultipliedAlpha(.40f);
  g.setColour(colour);g.fillRoundedRectangle(area,6.f);
  auto edge=primary(button)?colour:selected(button)?C::mint().withAlpha(.6f):C::border();
  if(danger(button))edge=C::danger().withAlpha(over?.8f:.4f);
  if(button.hasKeyboardFocus(true))edge=C::mint();
  g.setColour(edge.withMultipliedAlpha(button.isEnabled()?1.f:.35f));
  g.drawRoundedRectangle(area,6.f,button.hasKeyboardFocus(true)?1.8f:1.f);
 }
 void drawButtonText(juce::Graphics& g,juce::TextButton& button,bool,bool)override {
  using C=WorkstationColours;
  auto colour=primary(button)?C::ink():danger(button)?C::danger():selected(button)?C::mint():button.findColour(juce::TextButton::textColourOffId);
  g.setColour(colour.withMultipliedAlpha(button.isEnabled()?1.f:.42f));
  if(bool(button.getProperties().getWithDefault("locked",false))){g.setColour((selected(button)?C::mint():C::muted()).withMultipliedAlpha(button.isEnabled()?1.f:.42f));g.fillEllipse(float(button.getWidth()-11),7.f,4.f,4.f);}
  auto caption=button.getProperties().getWithDefault("caption",juce::String()).toString();
  if(caption.isNotEmpty()){
   auto bounds=button.getLocalBounds().reduced(6,4);auto top=bounds.removeFromTop(13);
   g.setColour((selected(button)?C::mint():C::muted()).withMultipliedAlpha(button.isEnabled()?1.f:.42f));g.setFont(juce::FontOptions(10.5f));g.drawText(caption,top,juce::Justification::centredLeft);
   g.setColour(colour.withMultipliedAlpha(button.isEnabled()?1.f:.42f));g.setFont(juce::FontOptions(14.f,juce::Font::bold));g.drawFittedText(button.getButtonText(),bounds,juce::Justification::centred,1,.78f);
  }else{
   g.setFont(getTextButtonFont(button,button.getHeight()));
   g.drawFittedText(button.getButtonText(),button.getLocalBounds().reduced(8,2),juce::Justification::centred,1,.78f);
  }
 }
 juce::Font getComboBoxFont(juce::ComboBox&)override { return juce::Font(juce::FontOptions(14.f)); }
 void positionComboBoxText(juce::ComboBox& box,juce::Label& label)override {
  label.setBounds(11,1,juce::jmax(0,box.getWidth()-39),juce::jmax(0,box.getHeight()-2));
  label.setFont(getComboBoxFont(box));label.setJustificationType(juce::Justification::centredLeft);
 }
 void drawComboBox(juce::Graphics& g,int width,int height,bool down,int,int,int,int,juce::ComboBox& box)override {
  auto area=juce::Rectangle<float>(0,0,float(width),float(height)).reduced(.6f);
  g.setColour(box.findColour(juce::ComboBox::backgroundColourId).withMultipliedAlpha(box.isEnabled()?1.f:.45f));g.fillRoundedRectangle(area,6.f);
  g.setColour(box.findColour(box.hasKeyboardFocus(true)||down?juce::ComboBox::focusedOutlineColourId:juce::ComboBox::outlineColourId));g.drawRoundedRectangle(area,6.f,1.f);
  auto x=float(width-19),y=float(height)*.5f;juce::Path arrow;arrow.startNewSubPath(x-4,y-2);arrow.lineTo(x,y+2);arrow.lineTo(x+4,y-2);
  g.setColour(box.findColour(juce::ComboBox::arrowColourId).withMultipliedAlpha(box.isEnabled()?1.f:.4f));g.strokePath(arrow,juce::PathStrokeType(1.7f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
 }
 void drawLinearSlider(juce::Graphics& g,int x,int y,int width,int height,float position,float minPosition,float maxPosition,juce::Slider::SliderStyle style,juce::Slider& slider)override {
  if(style!=juce::Slider::LinearHorizontal){juce::LookAndFeel_V4::drawLinearSlider(g,x,y,width,height,position,minPosition,maxPosition,style,slider);return;}
  float middle=float(y)+float(height)*.5f,left=float(x),end=float(x+width),thumb=juce::jlimit(left,end,position);
  auto alpha=slider.isEnabled()?1.f:.4f;
  g.setColour(slider.findColour(juce::Slider::backgroundColourId).withMultipliedAlpha(alpha));g.fillRoundedRectangle(left,middle-2.f,float(width),4.f,2.f);
  g.setColour(slider.findColour(juce::Slider::trackColourId).withMultipliedAlpha(alpha));g.fillRoundedRectangle(left,middle-2.f,juce::jmax(0.f,thumb-left),4.f,2.f);
  if(slider.isMouseOverOrDragging()){g.setColour(WorkstationColours::mint().withAlpha(.14f));g.fillEllipse(thumb-11,middle-11,22,22);}
  g.setColour(slider.findColour(juce::Slider::thumbColourId).withMultipliedAlpha(alpha));g.fillEllipse(thumb-6,middle-6,12,12);
 }
 void drawToggleButton(juce::Graphics& g,juce::ToggleButton& button,bool over,bool down)override {
  using C=WorkstationColours;float alpha=button.isEnabled()?1.f:.42f;auto area=juce::Rectangle<float>(1.f,float(button.getHeight())*.5f-8.f,16.f,16.f);
  g.setColour((button.getToggleState()?C::selection():C::well()).withMultipliedAlpha(alpha));g.fillRoundedRectangle(area,4.f);
  g.setColour((button.getToggleState()||over||down?C::mint():C::border()).withMultipliedAlpha(alpha));g.drawRoundedRectangle(area,4.f,1.2f);
  if(button.getToggleState()){juce::Path tick;tick.startNewSubPath(area.getX()+3.5f,area.getY()+8.f);tick.lineTo(area.getX()+6.6f,area.getY()+11.2f);tick.lineTo(area.getX()+12.5f,area.getY()+4.6f);g.strokePath(tick,juce::PathStrokeType(1.8f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));}
  g.setColour(button.findColour(juce::ToggleButton::textColourId).withMultipliedAlpha(alpha));g.setFont(juce::FontOptions(13.f));
  g.drawFittedText(button.getButtonText(),22,0,juce::jmax(0,button.getWidth()-24),button.getHeight(),juce::Justification::centredLeft,1,.8f);
 }
 int getDefaultScrollbarWidth()override { return 9; }
};
}
