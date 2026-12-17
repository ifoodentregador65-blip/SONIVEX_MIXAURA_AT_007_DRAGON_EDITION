#include "PluginEditor.h"
MixauraEditor::MixauraEditor(MixauraProcessor& p):AudioProcessorEditor(&p),proc(p){
  setSize(1280,720); setResizable(true,true); setResizeLimits(960,540,1920,1080);
  title.setText("MIXAURA AT 007 EXCLUSIVE",juce::dontSendNotification);
  subtitle.setText("SONIVEX AUDIO LABS  |  DRAGON EYE EDITION",juce::dontSendNotification);
  addAndMakeVisible(title); addAndMakeVisible(subtitle); addAndMakeVisible(dragonEye);
  for(auto* c:{(juce::Component*)&presetBox,(juce::Component*)&inputType,(juce::Component*)&keyBox,(juce::Component*)&scaleBox,
    (juce::Component*)&powerBtn,(juce::Component*)&saveBtn,(juce::Component*)&undoBtn,(juce::Component*)&helpBtn,
    (juce::Component*)&autoKeyBtn,(juce::Component*)&bypassBtn,(juce::Component*)&pitchLabel,(juce::Component*)&freqLabel,(juce::Component*)&centsLabel,(juce::Component*)&outLabel}) addAndMakeVisible(c);
  inputType.addItemList({"Microphone","Instrument","Line / DI","Player"},1);
  keyBox.addItemList({"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"},1);
  scaleBox.addItemList({"Major","Minor","Chromatic","Custom"},1);
  const char* n[12]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
  for(int i=0;i<12;i++){ noteBtns[i].setButtonText(n[i]); noteBtns[i].setToggleState(true,juce::dontSendNotification); addAndMakeVisible(noteBtns[i]); }
  auto setup=[&](Knob& k,const char* name,const char* param){
    k.s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); k.s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,18);
    k.l.setText(name,juce::dontSendNotification); k.l.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(k.s); addAndMakeVisible(k.l);
    k.att=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts,param,k.s); };
  setup(retune,"RETUNE SPEED","retuneSpeed"); setup(formant,"FORMANT","formantPreservation");
  setup(transpose,"TRANSPOSE","transpose"); setup(flex,"FLEX TUNE","flexTune");
  setup(vibrato,"NATURAL VIBRATO","naturalVibrato"); setup(humanize,"HUMANIZE","humanize");
  setup(drive,"DRIVE","drive"); setup(output,"OUTPUT","outputGain");
  setup(correction,"CORRECTION","correctionAmount"); setup(input,"INPUT","inputGain");
  setup(mix,"MIX","mix"); setup(formantShift,"FORMANT SHIFT","formantShift");
  for(auto* k:{&retune,&formant,&transpose,&flex,&vibrato,&humanize,&drive,&output,&correction,&input,&mix,&formantShift})
    k->s.onDragStart=[this]{undoState=proc.apvts.copyState();}; // UNDO = estado antes da alteracao
  powerBtn.setToggleState(true,juce::dontSendNotification);powerBtn.setClickingTogglesState(true);bypassBtn.setClickingTogglesState(true);
  powerAtt=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts,"power",powerBtn);
  bypassAtt=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts,"bypass",bypassBtn);
  keyBox.onChange=[this]{proc.uiKey.store(keyBox.getSelectedItemIndex());};
  scaleBox.onChange=[this]{proc.uiScale.store(scaleBox.getSelectedItemIndex());};
  inputType.onChange=[this]{proc.uiInputType.store(inputType.getSelectedItemIndex());};
  for(int i=0;i<12;i++)noteBtns[i].onClick=[this,i]{proc.uiNotes[i].store(noteBtns[i].getToggleState());};
  autoKeyOn=proc.uiAutoKey.load();autoKeyBtn.setClickingTogglesState(true);autoKeyBtn.setToggleState(autoKeyOn,juce::dontSendNotification);
  autoKeyBtn.onClick=[this]{autoKeyOn=autoKeyBtn.getToggleState();proc.uiAutoKey.store(autoKeyOn);autoKeyStable=0;};
  presetBox.addItemList({"Natural Studio","Modern Brazilian Trap","Smooth RnB","Robotic Effect"},1);
  presetBox.onChange=[this]{loadPreset(presetBox.getSelectedItemIndex());};
  saveBtn.onClick=[this]{undoState=proc.apvts.copyState();auto f=juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("MIXAURA_preset.xml");if(auto xml=proc.apvts.copyState().createXml())xml->writeTo(f);};
  undoBtn.onClick=[this]{if(undoState.isValid())proc.apvts.replaceState(undoState);};
  helpBtn.onClick=[this]{juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,"MIXAURA AT 007","SONIVEX AUDIO LABS - Dragon Eye Edition");};
  keyBox.setSelectedItemIndex(proc.uiKey.load(),juce::dontSendNotification);
  scaleBox.setSelectedItemIndex(proc.uiScale.load(),juce::dontSendNotification);
  inputType.setSelectedItemIndex(proc.uiInputType.load(),juce::dontSendNotification);
  for(int i=0;i<12;i++)noteBtns[i].setToggleState(proc.uiNotes[i].load(),juce::dontSendNotification);
  startTimerHz(30);
}
void MixauraEditor::timerCallback(){
  auto m=proc.getMeter(); dragonEye.setPitch(m.detectedMidi,m.correctedMidi,m.centsError,m.voiced);
  outLabel.setText(m.voiced?"OUT "+juce::String(m.outputHz,1)+" Hz":"OUT --",juce::dontSendNotification);
  if(autoKeyOn){auto r=proc.engine.autoKey().result();
    if(r.confidence>0.35f&&r.root==lastAutoRoot){if(++autoKeyStable>60){ // ~2s estavel, sem oscilacao
      if(keyBox.getSelectedItemIndex()!=r.root)keyBox.setSelectedItemIndex(r.root,juce::sendNotification);
      int sc=r.minor?1:0; if(scaleBox.getSelectedItemIndex()!=sc)scaleBox.setSelectedItemIndex(sc,juce::sendNotification);}}
    else{lastAutoRoot=r.root;autoKeyStable=0;}}
  static const char* nn[12]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};int mi=(int)std::lround(m.correctedMidi);
  pitchLabel.setText(m.voiced?juce::String(nn[((mi%12)+12)%12])+juce::String(mi/12-1):"--",juce::dontSendNotification);
  freqLabel.setText(m.voiced?juce::String(m.detectedHz,1)+" Hz":"-- Hz",juce::dontSendNotification);
  centsLabel.setText(juce::String(m.centsError,1)+" cents",juce::dontSendNotification);
}
void MixauraEditor::paint(juce::Graphics& g){
  g.fillAll(juce::Colour(0xff050505));
  g.setGradientFill(juce::ColourGradient(juce::Colour(0xff1a1a1a),0,0,juce::Colour(0xff000000),0,(float)getHeight(),false));
  g.fillRect(getLocalBounds());
  g.setColour(juce::Colour(0xffff6a00)); g.drawRect(getLocalBounds(),1);
}
void MixauraEditor::resized(){
  auto a=getLocalBounds().reduced(12);
  auto header=a.removeFromTop(64); title.setBounds(header.removeFromLeft(520)); subtitle.setBounds(header.removeFromLeft(420));
  presetBox.setBounds(header.removeFromLeft(180)); helpBtn.setBounds(header.removeFromRight(40)); undoBtn.setBounds(header.removeFromRight(70)); saveBtn.setBounds(header.removeFromRight(70)); powerBtn.setBounds(header.removeFromRight(70));
  auto bottom=a.removeFromBottom(150);
  auto left=a.removeFromLeft(300); auto right=a.removeFromRight(300);
  dragonEye.setBounds(a.reduced(10)); // centro dominante, como referencia
  inputType.setBounds(left.removeFromTop(36)); keyBox.setBounds(left.removeFromTop(36)); scaleBox.setBounds(left.removeFromTop(36));
  {auto kb=left.removeFromTop(44);int kw2=kb.getWidth()/12;for(int i=0;i<12;i++)noteBtns[i].setBounds(kb.removeFromLeft(kw2));}
  pitchLabel.setBounds(right.removeFromTop(60)); freqLabel.setBounds(right.removeFromTop(30)); centsLabel.setBounds(right.removeFromTop(30)); outLabel.setBounds(right.removeFromTop(30));
  autoKeyBtn.setBounds(right.removeFromTop(40)); bypassBtn.setBounds(right.removeFromTop(40));
  Knob* ks[12]={&retune,&correction,&formant,&formantShift,&transpose,&flex,&vibrato,&humanize,&drive,&input,&output,&mix};
  int kw=bottom.getWidth()/12;
  for(int i=0;i<12;i++){ auto col=bottom.removeFromLeft(kw); ks[i]->l.setBounds(col.removeFromTop(20)); ks[i]->s.setBounds(col); }
}
void MixauraEditor::loadPreset(int idx){
  // Carrega os XML reais de Presets/ incorporados via BinaryData
  const char* data=nullptr; int size=0;
  switch(idx){
    case 0: data=BinaryData::Natural_Studio_xml; size=BinaryData::Natural_Studio_xmlSize; break;
    case 1: data=BinaryData::Modern_Brazilian_Trap_xml; size=BinaryData::Modern_Brazilian_Trap_xmlSize; break;
    case 2: data=BinaryData::Smooth_RnB_xml; size=BinaryData::Smooth_RnB_xmlSize; break;
    default: data=BinaryData::Robotic_Effect_xml; size=BinaryData::Robotic_Effect_xmlSize; break;
  }
  if(!data||size<=0) return;
  auto xml=juce::XmlDocument::parse(juce::String::fromUTF8(data,size));
  if(!xml||!xml->hasTagName("Preset")) return; // valida antes de aplicar
  auto set=[this,&xml](const char* tag,const char* param){
    if(auto* el=xml->getChildByName(tag))
      if(auto* prm=proc.apvts.getParameter(param))
        prm->setValueNotifyingHost(prm->convertTo0to1((float)el->getAllSubText().getDoubleValue())); };
  set("RetuneSpeed","retuneSpeed"); set("CorrectionAmount","correctionAmount");
  set("Humanize","humanize"); set("FlexTune","flexTune");
  set("FormantPreservation","formantPreservation"); set("Mix","mix"); set("OutputGain","outputGain");
  set("NaturalVibrato","naturalVibrato");set("FormantShift","formantShift");set("Transpose","transpose");
  set("Drive","drive");set("InputGain","inputGain");set("Tracking","tracking");set("Tolerance","tolerance");
}
