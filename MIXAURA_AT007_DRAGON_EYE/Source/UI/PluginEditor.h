#pragma once
#include <JuceHeader.h>
#include "DragonEyeComponent.h"
#include "../Plugin/PluginProcessor.h"
// Layout fiel a referencia: header, esquerdo (Input/Key/Scale/Teclado), centro olho, direito (Pitch Display), inferior (graficos+knobs)
class MixauraEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
  explicit MixauraEditor(MixauraProcessor& p);
  void paint(juce::Graphics&) override; void resized() override;
private:
  void timerCallback() override;void loadPreset(int idx);
  std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> powerAtt,bypassAtt;juce::ValueTree undoState;
  MixauraProcessor& proc; DragonEyeComponent dragonEye;
  juce::ComboBox presetBox, inputType, keyBox, scaleBox;
  juce::TextButton powerBtn{"POWER"}, saveBtn{"SAVE"}, undoBtn{"UNDO"}, helpBtn{"?"}, autoKeyBtn{"AUTO-KEY"}, bypassBtn{"BYPASS"};
  juce::ToggleButton noteBtns[12];
  struct Knob{ juce::Slider s; juce::Label l; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att; };
  Knob retune, formant, transpose, flex, vibrato, humanize, drive, output, correction, input, mix, formantShift;
  bool autoKeyOn=true; int autoKeyStable=0,lastAutoRoot=-1;
  juce::Label title, subtitle, pitchLabel, freqLabel, centsLabel, outLabel;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixauraEditor)
};
