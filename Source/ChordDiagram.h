#pragma once
#include "Language.h"
#include "Preferences.h"
#include "WorkstationTheme.h"

namespace hp {
struct ChordDiagramOptions {
 bool compact=false;
 juce::Colour accent=WorkstationColours::mint();
 bool showTuning=true;
};

// Draws the supplied fingering only. Labels, playback state, chord quality,
// selection, and whether a shape is applied are owned by the containing card.
// Physical string 1 is on the right, with the lowest physical string on the left.
inline void drawChordDiagram(juce::Graphics& g,juce::Rectangle<float> bounds,
                             const Settings& settings,const ChordShape& shape,
                             const ChordDiagramOptions& options={}) {
 if(bounds.getWidth()<32.f||bounds.getHeight()<36.f)return;
 juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(bounds.toNearestInt());
 using C=WorkstationColours;
 if(!shape.enabled){
  g.setColour(C::muted());g.setFont(juce::FontOptions(bounds.getHeight()<120.f?10.f:12.f));
  g.drawFittedText(bandUI::text("Нет аппликатуры"),bounds.reduced(5.f).toNearestInt(),juce::Justification::centred,2,.8f);
  return;
 }
 const int strings=std::clamp(settings.strings,6,8);
 const bool compact=options.compact||bounds.getWidth()<160.f||bounds.getHeight()<132.f;
 const bool tuning=options.showTuning&&!compact;
 const float leftPad=compact?19.f:24.f,rightPad=compact?7.f:13.f,topPad=compact?13.f:19.f;
 const float bottomPad=compact?3.f:tuning?35.f:19.f;
 const float left=bounds.getX()+leftPad,right=bounds.getRight()-rightPad,top=bounds.getY()+topPad;
 const float height=std::max(0.f,bounds.getHeight()-topPad-bottomPad);
 if(right<=left||height<12.f)return;
 const float step=(right-left)/float(strings-1),fretStep=height/4.f;
 const float dot=std::clamp(std::min(step*.70f,fretStep*.55f),5.5f,compact?11.f:14.f);
 int lowest=128,highest=0;
 for(int string=0;string<strings;string++)if(shape.frets[string]>0){lowest=std::min(lowest,shape.frets[string]);highest=std::max(highest,shape.frets[string]);}
 int base=std::max(1,shape.position);
 if(lowest<128&&(lowest<base||highest>base+3)&&highest-lowest<=3)base=std::max(1,lowest);

 for(int fret=0;fret<=4;fret++){
  const float y=top+float(fret)*fretStep;
  g.setColour(fret==0&&base==1?C::muted():C::border());
  g.drawLine(left,y,right,y,fret==0&&base==1?2.f:.8f);
  if(fret<4){
   g.setColour(C::muted());g.setFont(juce::FontOptions(compact?8.5f:9.f));
   g.drawFittedText(juce::String(base+fret),juce::Rectangle<float>(bounds.getX(),y+fretStep*.5f-7.f,leftPad-6.f,14.f).toNearestInt(),juce::Justification::centredRight,1,.85f);
  }
 }
 for(int visual=0;visual<strings;visual++){
  const int string=strings-1-visual;const float x=left+float(visual)*step;
  g.setColour(C::muted());g.drawLine(x,top,x,top+height,.75f+float(strings-1-visual)*.07f);
  const int fret=shape.frets[string];const float markY=top-(compact?7.f:9.f),radius=compact?2.5f:3.2f;
  g.setColour(fret==0?options.accent:C::muted());
  if(fret==0)g.drawEllipse(x-radius,markY-radius,radius*2.f,radius*2.f,compact?1.f:1.2f);
  else if(fret<0){
   g.drawLine(x-radius,markY-radius,x+radius,markY+radius,1.f);
   g.drawLine(x-radius,markY+radius,x+radius,markY-radius,1.f);
  }
  if(!compact){
   const float textWidth=std::max(10.f,std::min(25.f,step));
   g.setColour(C::muted());g.setFont(juce::FontOptions(8.5f));
   g.drawFittedText(juce::String(string+1),juce::Rectangle<float>(x-textWidth*.5f,top+height+3.f,textWidth,13.f).toNearestInt(),juce::Justification::centred,1,.85f);
   if(tuning){
    g.setFont(juce::FontOptions(std::min(9.f,std::max(8.f,step*.45f))));
    g.drawFittedText(juce::String(pitchName(settings.tuning[string])),juce::Rectangle<float>(x-textWidth*.5f,top+height+17.f,textWidth,13.f).toNearestInt(),juce::Justification::centred,1,.8f);
   }
  }
 }
 // Join repeated assignments of the same finger at the same fret. Separate
 // frets are never joined, even if a malformed shape reuses a finger number.
 for(int finger=1;finger<=4;finger++)for(int fret=base;fret<base+4;fret++){
  int first=strings,last=-1;
  for(int visual=0;visual<strings;visual++){
   const int string=strings-1-visual;
   if(shape.fingers[string]==finger&&shape.frets[string]==fret){first=std::min(first,visual);last=std::max(last,visual);}
  }
  if(last>first){
   const float y=top+(float(fret-base)+.5f)*fretStep;
   juce::Path barre;barre.startNewSubPath(left+float(first)*step,y);barre.lineTo(left+float(last)*step,y);
   g.setColour(options.accent);g.strokePath(barre,juce::PathStrokeType(dot*.68f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
  }
 }
 const bool fingers=dot>=10.f&&(!compact||step>=18.f);
 for(int visual=0;visual<strings;visual++){
  const int string=strings-1-visual,fret=shape.frets[string];
  if(fret<base||fret>=base+4)continue;
  const float x=left+float(visual)*step,y=top+(float(fret-base)+.5f)*fretStep;
  g.setColour(options.accent);g.fillEllipse(x-dot*.5f,y-dot*.5f,dot,dot);
  if(fingers&&shape.fingers[string]>0&&shape.fingers[string]<=4){
   g.setColour(options.accent.getPerceivedBrightness()>.55f?C::ink():C::text());
   g.setFont(juce::FontOptions(compact?8.f:9.f,juce::Font::bold));
   g.drawText(juce::String(shape.fingers[string]),juce::Rectangle<float>(x-dot*.5f-1.f,y-dot*.5f,dot+2.f,dot).toNearestInt(),juce::Justification::centred);
  }
 }
}
}
