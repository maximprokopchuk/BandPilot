#include "Files.h"
#include "BandAssets.h"
#include "ScorePane.h"
#include "IdeaPane.h"
using namespace juce;
class BandEditor;
class BandProcessor:public AudioProcessor {
 SpinLock guard;hp::Song state;hp::Timeline published,playingTimeline;uint64_t revision=1,seen=0;
 hp::Synth synth,audition;int previewRemaining=0;double sampleRateHz=48000,phase=0,expected=0;int next=0;bool wasPlaying=false,oldBacking=false;std::array<bool,4> oldEnabled{true,true,true,true};
 MidiBuffer out;hp::Settings audioSettings;
 void panic(int sample){synth.reset();for(int ch:hp::channels)out.addEvent(MidiMessage::allNotesOff(ch),sample);}
public:
 std::atomic<int> previewNote{-1};
 std::atomic<bool> run{false},follow{true},backing{true},active{false};
 std::atomic<double> position{0},liveBpm{100};std::atomic<uint64_t> uiRevision{0};
 std::array<std::atomic<float>,4> gains{{.8f,.75f,.8f,.7f}};
 BandProcessor():AudioProcessor(BusesProperties().withOutput("Output",AudioChannelSet::stereo(),true)){
  hp::harmony(state);hp::arrange(state);published=hp::timeline(state);
 }
 hp::Song snapshot(){SpinLock::ScopedLockType lock(guard);return state;}
 void publish(hp::Song song,bool regenerate=true,bool notifyAudio=true){if(regenerate)hp::arrange(song);auto t=hp::timeline(song);{SpinLock::ScopedLockType lock(guard);state=std::move(song);if(notifyAudio){published=t;++revision;}}++uiRevision;}
 std::array<float,4> mix()const{std::array<float,4> a;for(int i=0;i<4;i++)a[i]=gains[i].load();if(backing)a[1]=0;return a;}
 var project(){auto a=snapshot();std::array<float,4> g;for(int i=0;i<4;i++)g[i]=gains[i].load();return hp::encode(a,g,backing,follow);}
 bool restore(var v){hp::Song s;std::array<float,4> g;bool b,f;if(!hp::decode(v,s,g,b,f))return false;for(int i=0;i<4;i++)gains[i]=g[i];backing=b;follow=f;run=false;publish(s,false);return true;}
 const String getName()const override{return "Band Pilot";}
 bool acceptsMidi()const override{return false;}bool producesMidi()const override{return true;}
 double getTailLengthSeconds()const override{return 2;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}
 const String getProgramName(int)override{return "Session";}void changeProgramName(int,const String&)override{}
 bool hasEditor()const override{return true;}AudioProcessorEditor* createEditor()override;
 bool isBusesLayoutSupported(const BusesLayout& l)const override{return l.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void getStateInformation(MemoryBlock& b)override{auto text=JSON::toString(project());b.replaceAll(text.toRawUTF8(),text.getNumBytesAsUTF8());}
 void setStateInformation(const void* data,int bytes)override{if(bytes>0&&bytes<4000000)restore(JSON::parse(String::fromUTF8(static_cast<const char*>(data),bytes)));}
 void prepareToPlay(double rate,int block)override{sampleRateHz=rate;synth.prepare(rate);audition.prepare(rate);previewRemaining=0;phase=0;expected=0;seen=0;wasPlaying=false;out.ensureSize(size_t(std::max(65536,block*64)));}
 void releaseResources()override{}
 void renderPreview(AudioBuffer<float>& audio){if(previewRemaining<=0)return;for(int i=0;i<audio.getNumSamples()&&previewRemaining>0;i++,previewRemaining--){auto f=audition.frame({0,.75f,0,0});for(int ch=0;ch<2;ch++)audio.setSample(ch,i,jlimit(-.999f,.999f,audio.getSample(ch,i)+f[ch]));}if(previewRemaining==0)audition.reset();}
 void processBlock(AudioBuffer<float>& audio,MidiBuffer& midi)override{
  ScopedNoDenormals no;audio.clear();out.clear();bool changed=false;double bpm=liveBpm.load();
  {SpinLock::ScopedTryLockType lock(guard);if(lock.isLocked()){bpm=state.settings.bpm;if(seen!=revision){playingTimeline=published;audioSettings=state.settings;seen=revision;changed=true;}}}
  bool playing=run.load(),synced=false;double hostBeat=0;
  if(follow.load())if(auto* head=getPlayHead())if(auto pos=head->getPosition()){
   if(auto ppq=pos->getPpqPosition()){synced=true;playing=pos->getIsPlaying();hostBeat=*ppq;bpm=pos->getBpm().orFallback(bpm);}
  }
  if(changed){synth.configure(audioSettings);audition.configure(audioSettings);}if(int note=previewNote.exchange(-1);note>=0){audition.reset();audition.event({0,note,100,1});previewRemaining=int(sampleRateHz*.65);}bpm=jlimit(1.,999.,bpm);liveBpm=bpm;double length=playingTimeline.beats;double delta=bpm/(60*sampleRateHz);
  auto wrap=[&](double beat){double x=std::fmod(beat,length);return x<0?x+length:x;};
  double start=synced?wrap(hostBeat):wrap(phase);bool seek=synced&&std::abs(start-expected)>std::max(.0001,delta*2);
  auto levels=mix();std::array<bool,4> enabled;bool mixChanged=false;for(int i=0;i<4;i++){enabled[i]=levels[i]>0;mixChanged|=enabled[i]!=oldEnabled[i];}oldEnabled=enabled;
  bool restart=changed||seek||mixChanged||playing!=wasPlaying;
  if(restart){panic(0);phase=start;next=0;
   if(playing){int held[4][128]={};while(next<playingTimeline.size&&playingTimeline.events[next].beat<phase-1e-8){auto e=playingTimeline.events[next++];held[e.track][e.pitch]=e.velocity;}
    for(int t=0;t<4;t++)if(enabled[t]&&t!=3)for(int n=0;n<128;n++)if(held[t][n]){hp::Event e{phase,n,held[t][n],t};synth.event(e);out.addEvent(MidiMessage::noteOn(hp::channels[t],n,(uint8)e.velocity),0);}
   }
  }
  if(!playing){if(!synced)phase=0;active=false;position=phase;midi.swapWith(out);wasPlaying=false;expected=phase;renderPreview(audio);return;}
  phase=start;
  for(int i=0;i<audio.getNumSamples();i++){
   while(next<playingTimeline.size&&playingTimeline.events[next].beat<=phase+1e-8){auto e=playingTimeline.events[next++];if(enabled[e.track]){synth.event(e);out.addEvent(e.velocity?MidiMessage::noteOn(hp::channels[e.track],e.pitch,(uint8)e.velocity):MidiMessage::noteOff(hp::channels[e.track],e.pitch),i);}}
   auto frame=synth.frame(levels);audio.setSample(0,i,frame[0]);audio.setSample(1,i,frame[1]);phase+=delta;
   if(phase>=length){phase-=length;synth.releaseHeld();for(int ch:hp::channels)out.addEvent(MidiMessage::allNotesOff(ch),i);next=0;}
  }
  active=true;position=phase;expected=phase;wasPlaying=true;midi.swapWith(out);renderPreview(audio);
 }
};

class Theme:public LookAndFeel_V4 {
public:
 Theme(){setColour(ResizableWindow::backgroundColourId,Colour(0xff11151b));setColour(TextButton::buttonColourId,Colour(0xff29323f));setColour(TextButton::textColourOffId,Colour(0xffe6edf4));setColour(ComboBox::backgroundColourId,Colour(0xff202733));setColour(ComboBox::outlineColourId,Colour(0xff3a4655));setColour(ComboBox::textColourId,Colour(0xffe6edf4));setColour(TextEditor::backgroundColourId,Colour(0xff202733));setColour(TextEditor::textColourId,Colour(0xffe6edf4));setColour(TextEditor::outlineColourId,Colour(0xff3a4655));setColour(TextEditor::focusedOutlineColourId,Colour(0xff73dfbd));setColour(PopupMenu::backgroundColourId,Colour(0xff202733));setColour(Slider::thumbColourId,Colour(0xff73dfbd));setColour(Slider::trackColourId,Colour(0xff73dfbd));setColour(Slider::textBoxTextColourId,Colours::white);setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);setColour(ToggleButton::textColourId,Colours::white);setColour(ToggleButton::tickColourId,Colour(0xff73dfbd));}
 Font getTextButtonFont(TextButton&,int h)override{return Font(FontOptions(float(jmin(16,h/2))));}
};
class BandEditor:public AudioProcessorEditor,private Timer {
 BandProcessor& p;Theme theme;hp::IdeaPane idea;hp::ScorePane score;std::array<TextButton,3> navigation;int page=0;hp::Song song;bool updating=false;int selected=0;uint64_t revision=0;
 ComboBox key,mode,style,bars,root,quality;Slider bpm,density;std::array<Slider,4> mix;
 std::array<TextButton,16> cards;TextButton sounds{String::fromUTF8("Звук группы…")},generate{String::fromUTF8("Новая гармония")},melody{String::fromUTF8("Новая мелодия")},play{String::fromUTF8("Пуск")},stop{String::fromUTF8("Стоп")},save{String::fromUTF8("Сохранить")},load{String::fromUTF8("Открыть")},wav{String::fromUTF8("Сохранить WAV")},midi{String::fromUTF8("Экспорт MIDI")};
 ToggleButton backing{String::fromUTF8("Бэкинг для соло")},sync{String::fromUTF8("Темп и пуск из DAW")},lock{String::fromUTF8("Закрепить аккорд")};
 Image logo;Label status;std::unique_ptr<FileChooser> chooser;bool rendering=false;std::thread exportWorker;std::atomic<int> renderResult{0};
 void addButton(Button& b){addAndMakeVisible(b);}
 void addCombo(ComboBox& b,const StringArray& items){addAndMakeVisible(b);b.addItemList(items,1);}
 void commit(bool regenerate=true){if(updating)return;p.publish(song,regenerate);refresh();}
 void prepareIdea(){if(page==1){song.settings=idea.editedSettings();song.wishes=idea.wishes();}}
 void setPage(int value){if(page==1&&value!=1){prepareIdea();p.publish(song,false,false);refresh();}page=value;applyPage();}
 void applyPage(){for(auto* c:std::initializer_list<Component*>{&root,&quality,&lock,&sounds})c->setVisible(page==0);for(auto& c:cards)c.setVisible(page==0&&int(&c-&cards[0])<song.settings.bars);for(auto& c:mix)c.setVisible(page==0);idea.setVisible(page==1);score.setVisible(page==2);for(int i=0;i<3;i++)navigation[i].setColour(TextButton::buttonColourId,Colour(i==page?0xff345b52:0xff252d38));repaint();}
 void changeSettings(bool newHarmony){if(updating)return;auto old=song.settings;auto& s=song.settings;s.key=key.getSelectedId()-1;s.mode=mode.getSelectedId()-1;s.style=style.getSelectedId()-1;s.bars=bars.getText().getIntValue();s.bpm=int(bpm.getValue());s.density=int(density.getValue());
  // Locked chords retain their identity when changing style; transpose with key.
  if(s.key!=old.key)for(auto& c:song.chords)c.root=hp::pc(c.root+s.key-old.key);
  bool regenerate=newHarmony||s.density!=old.density;if(regenerate)s.algorithm=3;if(newHarmony)hp::harmony(song);selected=jmin(selected,s.bars-1);commit(regenerate);}
 void choose(bool saving,const String& title,const String& extension,std::function<void(File)> done){
  chooser=std::make_unique<FileChooser>(title,File::getSpecialLocation(File::userDocumentsDirectory).getChildFile("Band Pilot"+extension),(extension==".bpilot"&&!saving)?"*.bpilot;*.hpilot":"*"+extension);
  int flags=saving?(FileBrowserComponent::saveMode|FileBrowserComponent::canSelectFiles|FileBrowserComponent::warnAboutOverwriting):(FileBrowserComponent::openMode|FileBrowserComponent::canSelectFiles);
  chooser->launchAsync(flags,[safe=Component::SafePointer<BandEditor>(this),done](const FileChooser& fc){auto f=fc.getResult();if(safe&&f!=File())done(f);});
 }
 void exportMidi(){PopupMenu menu;menu.addItem(1,String::fromUTF8("Все партии (4 дорожки)"));for(int i=0;i<4;i++)menu.addItem(i+2,hp::trackNames[i]);menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&midi),[safe=Component::SafePointer<BandEditor>(this)](int id){if(!safe||!id)return;int t=id-2;safe->choose(true,String::fromUTF8("Сохранить MIDI"),".mid",[safe,t](File f){if(safe){bool ok=hp::writeMidi(safe->p.snapshot(),f.withFileExtension("mid"),t);safe->status.setText(ok?String::fromUTF8("MIDI сохранён. Каждый инструмент на отдельном канале."):String::fromUTF8("Не удалось сохранить MIDI."),dontSendNotification);}});});}
 void exportWav(){if(rendering)return;choose(true,String::fromUTF8("Сохранить бэкинг — один полный круг"),".wav",[safe=Component::SafePointer<BandEditor>(this)](File f){if(!safe)return;safe->rendering=true;safe->wav.setEnabled(false);safe->status.setText(String::fromUTF8("Записываю WAV…"),dontSendNotification);auto s=safe->p.snapshot();auto levels=safe->p.mix();
   if(safe->exportWorker.joinable())safe->exportWorker.join();safe->exportWorker=std::thread([owner=safe.getComponent(),s,levels,f]{bool ok=hp::writeWav(s,f.withFileExtension("wav"),levels);owner->renderResult=ok?1:-1;});
  });}
 void refresh(){updating=true;song=p.snapshot();auto s=song.settings;revision=p.uiRevision.load();key.setSelectedId(s.key+1,dontSendNotification);mode.setSelectedId(s.mode+1,dontSendNotification);style.setSelectedId(s.style+1,dontSendNotification);bars.setText(String(s.bars),dontSendNotification);bpm.setValue(s.bpm,dontSendNotification);density.setValue(s.density,dontSendNotification);selected=jlimit(0,s.bars-1,selected);
  for(int i=0;i<16;i++){cards[i].setVisible(i<s.bars);cards[i].setButtonText(String(i+1).paddedLeft('0',2)+"   "+hp::displayChord(song.chords[i],song.settings)+(song.chords[i].locked?String::fromUTF8("  •"):""));cards[i].setColour(TextButton::buttonColourId,Colour(i==selected?0xff345b52:0xff252d38));}
  root.setSelectedId(song.chords[selected].root+1,dontSendNotification);quality.setSelectedId(song.chords[selected].quality+1,dontSendNotification);lock.setToggleState(song.chords[selected].locked,dontSendNotification);backing.setToggleState(p.backing,dontSendNotification);sync.setToggleState(p.follow,dontSendNotification);
  for(int i=0;i<4;i++)mix[i].setValue(p.gains[i],dontSendNotification);updating=false;idea.update(song);score.update(song);applyPage();}
 void timerCallback()override{if(int result=renderResult.exchange(0)){if(exportWorker.joinable())exportWorker.join();rendering=false;wav.setEnabled(true);status.setText(result>0?String::fromUTF8("WAV сохранён: 48 кГц / 24 бит, текущий микс, один круг."):String::fromUTF8("Не удалось сохранить WAV."),dontSendNotification);}if(revision!=p.uiRevision.load())refresh();score.tick(p.position,p.active);play.setButtonText(p.active?String::fromUTF8("Играет…"):String::fromUTF8("Пуск"));repaint();}
 void label(Graphics& g,const String& s,int x,int y,int w){g.setColour(Colour(0xff93a2b3));g.setFont(FontOptions(12));g.drawText(s,x,y,w,18,Justification::centredLeft);}
public:
 BandEditor(BandProcessor& processor):AudioProcessorEditor(processor),p(processor){
  logo=ImageCache::getFromMemory(BandAssets::appicon_png,BandAssets::appicon_pngSize);
  setLookAndFeel(&theme);setSize(1060,790);
  addAndMakeVisible(idea);addAndMakeVisible(score);for(int i=0;i<3;i++){addAndMakeVisible(navigation[i]);navigation[i].setButtonText(String::fromUTF8(i==0?"Группа":i==1?"Идея":"Ноты и TAB"));navigation[i].onClick=[this,i]{setPage(i);};}
  idea.onApply=[this](const hp::Settings& s,const std::string& wishes){song.settings=s;song.wishes=wishes;song.settings.harmonySeed++;hp::harmony(song);commit();status.setText(String::fromUTF8("Создано по новым настройкам. Закреплённые аккорды сохранены."),dontSendNotification);};
  score.onSettings=[this](const hp::Settings& s){song.settings=s;p.publish(song,false,false);refresh();status.setText(String::fromUTF8("Строй применён к TAB. Звучащая мелодия сохранена; новая генерация учтёт диапазон."),dontSendNotification);};score.onPreview=[this](int pitch){p.previewNote=pitch;};
  score.onExport=[this](bool pdf){choose(true,String::fromUTF8(pdf?"Сохранить партитуру PDF":"Сохранить MusicXML"),pdf?".pdf":".musicxml",[safe=Component::SafePointer<BandEditor>(this),pdf](File file){if(!safe)return;bool ok=pdf?hp::writeScorePDF(safe->p.snapshot(),file.withFileExtension("pdf")):hp::writeMusicXML(safe->p.snapshot(),file.withFileExtension("musicxml"));safe->status.setText(ok?String::fromUTF8("Партитура сохранена."):String::fromUTF8("Не удалось сохранить. Для MusicXML ноты должны быть не ниже C0."),dontSendNotification);});};setWantsKeyboardFocus(true);
  StringArray keys;for(auto& n:hp::names)keys.add(n);addCombo(key,keys);addCombo(root,keys);
  StringArray modes;for(auto& n:hp::modeNames)modes.add(String::fromUTF8(n.c_str()));addCombo(mode,modes);addCombo(style,{String::fromUTF8("Рок"),String::fromUTF8("Метал"),String::fromUTF8("Блюз / шаффл")});addCombo(bars,{"4","8","12","16"});
  StringArray qualities;for(size_t i=0;i<hp::suffix.size();i++)qualities.add(i==0?String::fromUTF8("Мажор"):String(hp::suffix[i]));addCombo(quality,qualities);
  key.onChange=[this]{changeSettings(true);};mode.onChange=[this]{changeSettings(true);};style.onChange=[this]{changeSettings(true);};bars.onChange=[this]{changeSettings(true);};
  root.onChange=[this]{if(!updating){song.chords[selected].root=root.getSelectedId()-1;commit();}};quality.onChange=[this]{if(!updating){song.chords[selected].quality=quality.getSelectedId()-1;commit();}};
  for(auto* s:{&bpm,&density}){addAndMakeVisible(s);s->setSliderStyle(Slider::LinearHorizontal);s->setTextBoxStyle(Slider::TextBoxRight,false,48,25);}
  bpm.setRange(40,240,1);density.setRange(10,95,1);bpm.onDragEnd=[this]{changeSettings(false);};bpm.onValueChange=[this]{if(!updating&&!bpm.isMouseButtonDown())changeSettings(false);};density.onDragEnd=[this]{changeSettings(false);};density.onValueChange=[this]{if(!updating&&!density.isMouseButtonDown())changeSettings(false);};
  for(int i=0;i<16;i++){addButton(cards[i]);cards[i].onClick=[this,i]{selected=i;refresh();};}
  for(auto* b:{&generate,&melody,&play,&stop,&save,&load,&wav,&midi,&sounds})addButton(*b);
  for(auto* b:{&backing,&sync,&lock})addButton(*b);
  generate.onClick=[this]{prepareIdea();song.settings.algorithm=3;song.settings.harmonySeed+=1;hp::harmony(song);commit();status.setText(String::fromUTF8("Новая гармония. Закреплённые аккорды сохранены."),dontSendNotification);};
  melody.onClick=[this]{prepareIdea();song.settings.algorithm=3;song.settings.melodySeed+=1;commit();status.setText(String::fromUTF8("Новый мотив поверх текущей гармонии."),dontSendNotification);};
  backing.onClick=[this]{p.backing=backing.getToggleState();};sync.onClick=[this]{p.follow=sync.getToggleState();};lock.onClick=[this]{song.chords[selected].locked=lock.getToggleState();commit(false);};
  play.onClick=[this]{p.follow=false;sync.setToggleState(false,dontSendNotification);p.run=!p.run.load();};stop.onClick=[this]{p.run=false;p.follow=false;sync.setToggleState(false,dontSendNotification);};
  save.onClick=[this]{prepareIdea();p.publish(song,false,false);choose(true,String::fromUTF8("Сохранить проект"),".bpilot",[safe=Component::SafePointer<BandEditor>(this)](File f){if(safe){bool ok=f.withFileExtension("bpilot").replaceWithText(JSON::toString(safe->p.project()));safe->status.setText(ok?String::fromUTF8("Проект сохранён."):String::fromUTF8("Не удалось сохранить проект."),dontSendNotification);}});};
  load.onClick=[this]{choose(false,String::fromUTF8("Открыть проект"),".bpilot",[safe=Component::SafePointer<BandEditor>(this)](File f){if(safe){bool ok=f.getSize()<4000000&&safe->p.restore(JSON::parse(f.loadFileAsString()));safe->status.setText(ok?String::fromUTF8("Проект открыт."):String::fromUTF8("Неподдерживаемый или повреждённый проект."),dontSendNotification);if(ok)safe->refresh();}});};
  sounds.onClick=[this]{
   PopupMenu menu,ampMenu,bassMenu,kitMenu;
   ampMenu.addItem(100,String::fromUTF8("Авто по стилю"),true,song.settings.amp==-1);ampMenu.addItem(101,"Clean / Blues",true,song.settings.amp==0);ampMenu.addItem(102,"Crunch / Rock",true,song.settings.amp==1);ampMenu.addItem(103,"High Gain / Metal",true,song.settings.amp==2);
   bassMenu.addItem(200,String::fromUTF8("Авто по стилю"),true,song.settings.bass==-1);bassMenu.addItem(201,String::fromUTF8("Пальцами · Darkblack"),true,song.settings.bass==0);bassMenu.addItem(202,String::fromUTF8("Медиатор · Babyblue"),true,song.settings.bass==1);
   kitMenu.addItem(300,String::fromUTF8("Авто по стилю"),true,song.settings.kit==-1);kitMenu.addItem(301,"DRS Studio",true,song.settings.kit==0);kitMenu.addItem(302,"Crocell Metal",true,song.settings.kit==1);kitMenu.addItem(303,"DRS Brushes",true,song.settings.kit==2);
   menu.addSubMenu(String::fromUTF8("Гитара / усилитель"),ampMenu);menu.addSubMenu(String::fromUTF8("Бас-гитара"),bassMenu);menu.addSubMenu(String::fromUTF8("Барабаны"),kitMenu);
   menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&sounds),[safe=Component::SafePointer<BandEditor>(this)](int id){if(!safe||!id)return;if(id>=300)safe->song.settings.kit=id-301;else if(id>=200)safe->song.settings.bass=id-201;else safe->song.settings.amp=id-101;safe->commit(false);});
  };
  wav.onClick=[this]{exportWav();};midi.onClick=[this]{exportMidi();};
  for(int i=0;i<4;i++){auto& s=mix[i];addAndMakeVisible(s);s.setRange(0,1,.01);s.setSliderStyle(Slider::LinearHorizontal);s.setTextBoxStyle(Slider::TextBoxRight,false,40,25);s.onValueChange=[this,i]{if(!updating)p.gains[i]=float(mix[i].getValue());};}
  addAndMakeVisible(status);status.setColour(Label::textColourId,Colour(0xff9aaabd));status.setFont(FontOptions(12));status.setText(String::fromUTF8("Гитара FreePats · Бас Karoryfer · Барабаны DrumGizmo · 4/4"),dontSendNotification);
  generate.setColour(TextButton::buttonColourId,Colour(0xff27775f));play.setColour(TextButton::buttonColourId,Colour(0xff27775f));
  if(!hp::SampleBank::shared()->ready)status.setText(hp::SampleBank::shared()->error,dontSendNotification);
  refresh();startTimerHz(20);
 }
 ~BandEditor()override{stopTimer();if(exportWorker.joinable())exportWorker.join();setLookAndFeel(nullptr);}
 bool keyPressed(const KeyPress& k)override{if(k==KeyPress::spaceKey){play.triggerClick();return true;}return false;}
 void resized()override{
  for(int i=0;i<3;i++)navigation[i].setBounds(644+i*130,25,122,32);idea.setBounds(24,236,1012,455);score.setBounds(24,236,1012,455);
  key.setBounds(24,118,88,34);mode.setBounds(124,118,235,34);style.setBounds(371,118,177,34);bars.setBounds(560,118,76,34);bpm.setBounds(650,118,168,34);density.setBounds(830,118,206,34);
  generate.setBounds(24,177,190,38);melody.setBounds(226,177,190,38);backing.setBounds(444,177,210,38);sync.setBounds(690,177,260,38);
  for(int i=0;i<16;i++)cards[i].setBounds(24+(i%8)*128,252+(i/8)*51,116,43);
  sounds.setBounds(704,371,250,32);root.setBounds(24,371,100,32);quality.setBounds(136,371,245,32);lock.setBounds(402,371,230,32);
  for(int i=0;i<4;i++)mix[i].setBounds(125+(i%2)*506,615+(i/2)*45,360,30);
  play.setBounds(24,710,115,38);stop.setBounds(149,710,90,38);save.setBounds(270,710,120,38);load.setBounds(400,710,100,38);wav.setBounds(645,710,185,38);midi.setBounds(842,710,194,38);status.setBounds(24,755,1012,25);
 }
 void paint(Graphics& g)override{
  g.fillAll(Colour(0xff11151b));g.setColour(Colour(0xff73dfbd));g.setFont(FontOptions(27,Font::bold));g.drawImageWithin(logo,24,18,57,57,RectanglePlacement::centred);g.drawText("BAND PILOT",94,22,510,36,Justification::centredLeft);
  g.setColour(Colour(0xffa4b1bf));g.setFont(FontOptions(14));g.drawText(String::fromUTF8("Аккорды · Мелодии · Ноты · Аппликатура"),25,63,700,25,Justification::centredLeft);
  g.setFont(FontOptions(12));g.drawText("0.3  /  MELODY & HARMONY",788,69,247,20,Justification::centredRight);
  label(g,String::fromUTF8("ТОНАЛЬНОСТЬ"),24,96,100);label(g,String::fromUTF8("ЛАД"),124,96,200);label(g,String::fromUTF8("СТИЛЬ"),371,96,170);label(g,String::fromUTF8("ТАКТОВ"),560,96,90);label(g,String::fromUTF8("ТЕМП · BPM"),650,96,160);label(g,String::fromUTF8("ПЛОТНОСТЬ МЕЛОДИИ"),830,96,206);
  if(page!=0)return;
  label(g,String::fromUTF8("ГАРМОНИЯ · выбери такт для редактирования · • = закреплён"),24,228,850);label(g,String::fromUTF8("АККОРД В ТАКТЕ ")+String(selected+1),24,348,500);
  int current=int(p.position.load()/4)%song.settings.bars;if(p.active){auto r=cards[current].getBounds().toFloat().expanded(2);g.setColour(Colour(0xff73dfbd));g.drawRoundedRectangle(r,4,2);}
  Rectangle<float> box(24,425,1012,162);g.setColour(Colour(0xff1a212b));g.fillRoundedRectangle(box,7);g.setColour(Colour(0xff718399));g.setFont(FontOptions(11));g.drawText(String::fromUTF8("МЕЛОДИЯ · предпросмотр фразы"),38,431,700,17,Justification::centredLeft);
  const float x=42,y=457,w=976,h=114;double beats=song.settings.bars*4.;
  for(int b=0;b<=song.settings.bars;b++){float px=x+float(b*4/beats)*w;g.setColour(Colour(0xff323d49));g.drawVerticalLine(int(px),y,y+h);}
  int low=59,high=85;for(auto n:song.notes)if(n.track==1){low=std::min(low,n.pitch-1);high=std::max(high,n.pitch+1);}
  for(auto n:song.notes)if(n.track==1){float nx=x+float(n.beat/beats)*w,ny=y+h-float(n.pitch-low)/float(high-low)*h;g.setColour(p.backing?Colour(0xff617b76):Colour(0xff73dfbd));g.fillRoundedRectangle(nx,ny,std::max(3.f,float(n.duration/beats)*w-1),5,2);}
  if(p.active){g.setColour(Colour(0xfff0c77e));g.drawVerticalLine(int(x+p.position.load()/beats*w),y,y+h);}
  label(g,String::fromUTF8("ГИТАРА"),24,620,100);label(g,p.backing?String::fromUTF8("МЕЛОДИЯ · OFF"):String::fromUTF8("МЕЛОДИЯ"),530,620,108);label(g,String::fromUTF8("БАС"),24,665,100);label(g,String::fromUTF8("БАРАБАНЫ"),530,665,108);
 }
};
AudioProcessorEditor* BandProcessor::createEditor(){return new BandEditor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new BandProcessor;}
