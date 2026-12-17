#pragma once
#include <JuceHeader.h>
#include "../DSP/AutotuneEngine.h"
#include <atomic>
#include <array>
class MixauraProcessor : public juce::AudioProcessor {
public:
  MixauraProcessor(); void prepareToPlay(double,int) override; void releaseResources() override; void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
  juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override {return true;}
  const juce::String getName() const override {return "MIXAURA AT 007 EXCLUSIVE";}
  void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
  bool acceptsMidi() const override {return false;} bool producesMidi() const override {return false;}
  double getTailLengthSeconds() const override {return 0;} int getNumPrograms() override {return 1;} int getCurrentProgram() override {return 0;}
  void setCurrentProgram(int) override {} const juce::String getProgramName(int) const override {return {};} void changeProgramName(int,const juce::String&) override {}
  std::atomic<int> uiKey{0},uiScale{0},uiInputType{0};std::atomic<bool> uiAutoKey{true};std::array<std::atomic<bool>,12> uiNotes;
  juce::AudioProcessorValueTreeState apvts; sonivex::AutotuneEngine engine; sonivex::Meter getMeter() const {sonivex::Meter m;m.detectedHz=meterHz.load();m.detectedMidi=meterDet.load();m.correctedMidi=meterCorr.load();m.centsError=meterCents.load();m.voiced=meterVoiced.load();m.outputHz=meterOut.load();m.targetMidi=m.correctedMidi;return m;}
private:
  sonivex::Meter meter; std::atomic<float> meterHz{0},meterDet{0},meterCorr{0},meterCents{0},meterOut{0}; std::atomic<bool> meterVoiced{false}; static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
};
