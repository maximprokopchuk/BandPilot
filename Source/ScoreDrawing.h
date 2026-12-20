#pragma once
#include "MusicXML.h"
#include "BandAssets.h"
namespace hp {
struct Ink {juce::Path path;juce::Colour colour;};
struct NoteBox {int note=-1;juce::Rectangle<float> head,tab;};
struct ScoreDrawing {
 std::vector<Ink> ink;std::vector<NoteBox> boxes;float width=1000,height=100,rowHeight=270;int rowCount=0;
 void path(juce::Path p,juce::Colour c){ink.push_back({std::move(p),c});}
 void line(float x,float y,float endX,float endY,juce::Colour c,float thickness=1){juce::Path p,o;p.startNewSubPath(x,y);p.lineTo(endX,endY);juce::PathStrokeType(thickness).createStrokedPath(o,p);path(std::move(o),c);}
 void rect(juce::Rectangle<float> r,juce::Colour c){juce::Path p;p.addRectangle(r);path(std::move(p),c);}
 void ellipse(juce::Rectangle<float> r,juce::Colour c){juce::Path p;p.addEllipse(r);path(std::move(p),c);}
 void text(const juce::String& value,float x,float y,float w,float h,float size,juce::Colour colour,int justify=juce::Justification::centredLeft){juce::GlyphArrangement glyphs;glyphs.addFittedText(juce::Font(juce::FontOptions(size)),value,x,y,w,h,justify,1,.6f);juce::Path p;glyphs.createPath(p);path(std::move(p),colour);}
 void glyph(int code,float x,float y,float height,juce::Colour colour){static auto face=juce::Typeface::createSystemTypefaceFor(BandAssets::Bravura_otf,BandAssets::Bravura_otfSize);juce::GlyphArrangement glyphs;glyphs.addLineOfText(juce::Font(juce::FontOptions(face).withHeight(100)),juce::String::charToString(juce::juce_wchar(code)),0,0);juce::Path p;glyphs.createPath(p);auto b=p.getBounds();if(b.getHeight()>0){float scale=height/b.getHeight();p.applyTransform(juce::AffineTransform::translation(-b.getX(),-b.getY()).scaled(scale).translated(x,y));path(std::move(p),colour);}}
 void paint(juce::Graphics& g)const{for(auto& i:ink){g.setColour(i.colour);g.fillPath(i.path);}}
};
inline ScoreDrawing drawScore(const Song& song,float width=1000,bool paper=false,int startRow=0,int limitRows=999){
 ScoreDrawing d;d.width=width;auto notes=melodyNotes(song);auto fingers=fingerings(song);auto items=scoreItems(song);auto s=song.settings;
 int minDia=30,maxDia=38;for(auto n:notes){auto p=spell(n.pitch+12,s);minDia=std::min(minDia,p.diatonic());maxDia=std::max(maxDia,p.diatonic());}
 float bottom=std::max(100.f,45.f+(maxDia-30)*5.f),tab=bottom+std::max(42.f,30.f+(30-minDia)*5.f);d.rowHeight=tab+s.strings*12+40;d.rowCount=(s.bars+3)/4;
 int rows=std::min(limitRows,std::max(0,d.rowCount-startRow));d.height=75+rows*d.rowHeight+20;
 auto bg=juce::Colour(paper?0xffffffff:0xff1a212b),fg=juce::Colour(paper?0xff15202b:0xffe6edf4),soft=juce::Colour(paper?0xff5d6570:0xff8395a9),accent=juce::Colour(paper?0xff142e28:0xff73dfbd);
 d.rect({0,0,width,d.height},bg);d.text(juce::String::fromUTF8("BAND PILOT  ·  MELODY & TAB"),18,9,width-36,24,17,accent);
 auto title=names[s.key]+" · "+modeNames[s.mode]+" · "+genreNames[s.style][s.genre]+" · "+std::to_string(s.bpm)+" BPM"+(s.style==2&&s.genre!=4?" · Swing 8ths":"");d.text(juce::String::fromUTF8(title.c_str()),18,36,width-36,20,12,fg);
 float left=70,right=18,barWidth=(width-left-right)/4;
 for(int row=0;row<rows;row++){
  int realRow=startRow+row;float y=75+row*d.rowHeight;int first=realRow*4,count=std::min(4,s.bars-first);float end=left+barWidth*count;
  for(int line=0;line<5;line++)d.line(18,y+bottom-line*10,end,y+bottom-line*10,soft,.8f);
  d.glyph(0xe050,20,y+bottom-65,69,fg);d.text("8",29,y+bottom+4,18,16,11,fg,juce::Justification::centred);d.text("4",49,y+bottom-38,17,20,17,fg);d.text("4",49,y+bottom-18,17,20,17,fg);
  for(int line=0;line<s.strings;line++){d.line(left-8,y+tab+line*12,end,y+tab+line*12,soft,.8f);d.text(juce::String(pitchName(s.tuning[line])),18,y+tab+line*12-7,43,14,10,soft);}
  for(int b=first;b<first+count;b++){
   float bx=left+(b-first)*barWidth;d.text(juce::String(displayChord(song.chords[b],s)),bx+8,y+3,barWidth-16,23,17,accent);d.text(juce::String(b+1),bx+4,y+29,28,15,10,soft);
   d.line(bx,y+bottom-40,bx,y+bottom,soft);d.line(bx,y+tab,bx,y+tab+(s.strings-1)*12,soft);
   std::array<int,100> accidental{};accidental.fill(99);
   for(auto item:items)if(int(item.beat/4)==b){float nx=bx+18+float((item.beat-b*4)/4.)*(barWidth-27);
    if(item.rest){if(item.duration>=1.99)d.rect({nx,y+bottom-(item.duration>=3.99?30:25),12,5},fg);else d.glyph(item.duration>=.99?0xe4e5:0xe4e6,nx,y+bottom-36,item.duration>=.99?26:20,fg);continue;}
    auto note=notes[size_t(item.note)];auto p=spell(note.pitch+12,s);float ny=y+bottom-(p.diatonic()-30)*5;auto f=fingers[size_t(item.note)];
    if(p.diatonic()<30)for(int step=28;step>=p.diatonic();step-=2){float ly=y+bottom-(step-30)*5;d.line(nx-3,ly,nx+15,ly,fg,.9f);}else if(p.diatonic()>38)for(int step=40;step<=p.diatonic();step+=2){float ly=y+bottom-(step-30)*5;d.line(nx-3,ly,nx+15,ly,fg,.9f);}
    int ai=std::clamp(p.diatonic(),0,99);if(accidental[ai]!=p.alter&&(p.alter!=0||accidental[ai]!=99)){int code=p.alter==2?0xe263:p.alter==1?0xe262:p.alter==-1?0xe260:p.alter==-2?0xe264:0xe261;d.glyph(code,nx-12,ny-10,19,fg);}accidental[ai]=p.alter;
    juce::Path head;head.addEllipse(nx,ny-3.5f,11,7);head.applyTransform(juce::AffineTransform::rotation(-.22f,nx+5.5f,ny));d.path(head,fg);
    if(item.duration>=1.99){juce::Path hole;hole.addEllipse(nx+2,ny-1.6f,7,3.2f);hole.applyTransform(juce::AffineTransform::rotation(-.22f,nx+5.5f,ny));d.path(hole,bg);}
    if(item.duration<3.99){bool up=p.diatonic()<34;float stemX=up?nx+10:nx+1;float stemEnd=ny+(up?-30:30);d.line(stemX,ny,stemX,stemEnd,fg,1.3f);if(item.duration<.99)d.glyph(up?0xe240:0xe241,stemX,up?stemEnd:stemEnd-17,19,fg);}
    if(dotted(item.duration))d.ellipse({nx+15,ny-2,3,3},fg);
    juce::Rectangle<float> tr;float labelY=y+tab+s.strings*12+4;
    if(f.playable()){float ty=y+tab+f.string*12;tr={nx-1,ty-8,20,16};d.rect(tr,bg);d.text(juce::String(f.fret),nx-2,ty-8,23,16,13,fg,juce::Justification::centred);d.text(juce::String(f.finger),nx-2,labelY,23,14,10,soft,juce::Justification::centred);}else{d.text(juce::String::fromUTF8("—"),nx-2,labelY-23,24,17,13,soft);}
    d.boxes.push_back({item.note,{nx-4,ny-10,22,20},tr});
   }
  }
  d.line(end,y+bottom-40,end,y+bottom,fg);d.line(end,y+tab,end,y+tab+(s.strings-1)*12,fg);
 }
 return d;
}
inline juce::String pdfNumber(float value){return juce::String(value,3);}
inline juce::String pdfPath(const juce::Path& path){juce::String text;juce::Path::Iterator it(path);float x=0,y=0;while(it.next())switch(it.elementType){case juce::Path::Iterator::startNewSubPath:x=it.x1;y=it.y1;text+=pdfNumber(x)+" "+pdfNumber(y)+" m\n";break;case juce::Path::Iterator::lineTo:x=it.x1;y=it.y1;text+=pdfNumber(x)+" "+pdfNumber(y)+" l\n";break;case juce::Path::Iterator::quadraticTo:{float c1x=x+(it.x1-x)*2/3,c1y=y+(it.y1-y)*2/3,c2x=it.x2+(it.x1-it.x2)*2/3,c2y=it.y2+(it.y1-it.y2)*2/3;text+=pdfNumber(c1x)+" "+pdfNumber(c1y)+" "+pdfNumber(c2x)+" "+pdfNumber(c2y)+" "+pdfNumber(it.x2)+" "+pdfNumber(it.y2)+" c\n";x=it.x2;y=it.y2;break;}case juce::Path::Iterator::cubicTo:text+=pdfNumber(it.x1)+" "+pdfNumber(it.y1)+" "+pdfNumber(it.x2)+" "+pdfNumber(it.y2)+" "+pdfNumber(it.x3)+" "+pdfNumber(it.y3)+" c\n";x=it.x3;y=it.y3;break;case juce::Path::Iterator::closePath:text+="h\n";break;}return text;}
inline bool writeScorePDF(const Song& song,const juce::File& file){
 auto initial=drawScore(song,1000,true);int perPage=std::max(1,int((1414-110)/initial.rowHeight)),pages=(initial.rowCount+perPage-1)/perPage;
 std::vector<juce::String> objects;objects.push_back("<< /Type /Catalog /Pages 2 0 R >>");juce::String kids;for(int page=0;page<pages;page++)kids+=juce::String(3+page*2)+" 0 R ";objects.push_back("<< /Type /Pages /Count "+juce::String(pages)+" /Kids ["+kids+"] >>");
 for(int page=0;page<pages;page++){auto d=drawScore(song,1000,true,page*perPage,perPage);d.text(juce::String(page+1)+" / "+juce::String(pages),18,1385,964,17,11,juce::Colour(0xff5d6570),juce::Justification::centredRight);juce::String content="q\n0.565 0 0 -0.565 15 825 cm\n";for(auto& op:d.ink){auto c=op.colour;content+=pdfNumber(c.getFloatRed())+" "+pdfNumber(c.getFloatGreen())+" "+pdfNumber(c.getFloatBlue())+" rg\n"+pdfPath(op.path)+"f\n";}content+="Q\n";int stream=4+page*2;objects.push_back("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Resources << >> /Contents "+juce::String(stream)+" 0 R >>");objects.push_back("<< /Length "+juce::String(content.getNumBytesAsUTF8())+" >>\nstream\n"+content+"endstream");}
 juce::MemoryOutputStream out;out.writeText("%PDF-1.4\n",false,false,nullptr);std::vector<juce::int64> offsets{0};for(size_t i=0;i<objects.size();i++){offsets.push_back(out.getPosition());out.writeText(juce::String(i+1)+" 0 obj\n"+objects[i]+"\nendobj\n",false,false,nullptr);}auto xref=out.getPosition();out.writeText("xref\n0 "+juce::String(objects.size()+1)+"\n0000000000 65535 f \n",false,false,nullptr);for(size_t i=1;i<offsets.size();i++)out.writeText(juce::String(offsets[i]).paddedLeft('0',10)+" 00000 n \n",false,false,nullptr);out.writeText("trailer\n<< /Size "+juce::String(objects.size()+1)+" /Root 1 0 R >>\nstartxref\n"+juce::String(xref)+"\n%%EOF\n",false,false,nullptr);return file.replaceWithData(out.getData(),out.getDataSize());
}
}
