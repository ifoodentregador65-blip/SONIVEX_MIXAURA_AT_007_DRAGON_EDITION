
#include "PluginProcessor.h"
#include "../UI/PluginEditor.h"
MixauraProcessor::MixauraProcessor()
 : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true)
                                  .withOutput("Output",juce::AudioChannelSet::stereo(),true)),
   apvts(*this,nullptr,"PARAMS",createLayout()){for(auto&n:uiNotes)n.store(true);}
juce::AudioProcessorValueTreeState::ParameterLayout MixauraProcessor::createLayout(){
  std::vector<std::unique_ptr<juce::RangedAudioParameter>> ps;
  auto add=[&](const char* id,const char* name,float lo,float hi,float def){
    ps.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},name,lo,hi,def)); };
  add("retuneSpeed","Retune Speed",0,100,20); add("humanize","Humanize",0,100,30);
  add("flexTune","Flex Tune",0,100,20); add("naturalVibrato","Natural Vibrato",0,100,50);
  add("correctionAmount","Correction",0,100,100); add("formantPreservation","Formant",0,100,90);
  add("formantShift","Formant Shift",-12,12,0); add("transpose","Transpose",-12,12,0);
  add("drive","Drive",0,100,0); add("inputGain","Input Gain",-24,24,0);
  add("outputGain","Output",-24,24,0); add("mix","Mix",0,100,100); add("tracking","Tracking",0,100,70);
  add("tolerance","Tolerance",0,50,15); add("scaleStrength","Scale Strength",0,100,100);
  add("smoothing","Correction Smoothing",0,100,60); add("pitchDrift","Pitch Drift",0,100,20);
  add("noteTransition","Note Transition",0,100,50); add("referencePitch","Reference Pitch",415,466,440);
  ps.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"bypass",1},"Bypass",false));
  ps.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"power",1},"Power",true));
  return {ps.begin(),ps.end()};
}
void MixauraProcessor::prepareToPlay(double sr,int bs){ engine.prepare(sr,bs); setLatencySamples((int)(sr*0.010)); } // ~10ms janela YIN, reportado ao host
void MixauraProcessor::releaseResources(){ engine.reset(); }
void MixauraProcessor::processBlock(juce::AudioBuffer<float>& buf,juce::MidiBuffer&){
  juce::ScopedNoDenormals noDenormals;
  sonivex::Params p;
  auto get=[&](const char* id){ return apvts.getRawParameterValue(id)->load(); };
  p.retuneSpeed=get("retuneSpeed"); p.humanize=get("humanize"); p.flexTune=get("flexTune");
  p.naturalVibrato=get("naturalVibrato"); p.correctionAmount=get("correctionAmount");
  p.formantPreservation=get("formantPreservation"); p.formantShift=get("formantShift");
  p.transpose=std::round(get("transpose")); p.drive=get("drive");
  p.inputGain=get("inputGain"); p.outputGain=get("outputGain"); p.mix=get("mix");
  p.bypass=get("bypass")>0.5f; p.power=get("power")>0.5f;
  p.tracking=get("tracking");p.tolerance=get("tolerance");p.scaleStrength=get("scaleStrength");
  p.smoothing=get("smoothing");p.pitchDrift=get("pitchDrift");p.noteTransition=get("noteTransition");p.refPitch=get("referencePitch");
  p.key=uiKey.load();p.scale=uiScale.load();
  for(int i=0;i<12;i++)p.allowedNotes[i]=uiNotes[i].load();
  float* L=buf.getWritePointer(0); float* R=buf.getNumChannels()>1?buf.getWritePointer(1):nullptr;
  engine.process(L,R,buf.getNumSamples(),p,meter);
  meterHz.store(meter.detectedHz);meterDet.store(meter.detectedMidi);meterCorr.store(meter.correctedMidi);meterCents.store(meter.centsError);meterVoiced.store(meter.voiced);meterOut.store(meter.outputHz);
}
juce::AudioProcessorEditor* MixauraProcessor::createEditor(){ return new MixauraEditor(*this); }
void MixauraProcessor::getStateInformation(juce::MemoryBlock& d){
  auto state=apvts.copyState();
  state.setProperty("uiKey",uiKey.load(),nullptr);state.setProperty("uiScale",uiScale.load(),nullptr);
  state.setProperty("uiInputType",uiInputType.load(),nullptr);state.setProperty("uiAutoKey",uiAutoKey.load(),nullptr);
  juce::String notes;for(int i=0;i<12;i++)notes+=uiNotes[i].load()?"1":"0";
  state.setProperty("uiNotes",notes,nullptr);
  std::unique_ptr<juce::XmlElement> xml(state.createXml()); copyXmlToBinary(*xml,d); }
void MixauraProcessor::setStateInformation(const void* data,int size){
  std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data,size));
  if(xml && xml->hasTagName(apvts.state.getType())){auto vt=juce::ValueTree::fromXml(*xml);apvts.replaceState(vt);
    uiKey.store((int)vt.getProperty("uiKey",0));uiScale.store((int)vt.getProperty("uiScale",0));
    uiInputType.store((int)vt.getProperty("uiInputType",0));uiAutoKey.store((bool)vt.getProperty("uiAutoKey",true));
    auto notes=vt.getProperty("uiNotes","111111111111").toString();
    for(int i=0;i<12&&i<notes.length();i++)uiNotes[i].store(notes[i]=='1');} }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new MixauraProcessor(); }
