#pragma once
#include <JuceHeader.h>
// Olho de dragao central: renderiza imagem realista (Assets/dragon_eye.png) dentro de anel metalico,
// escala circular de notas, agulha de cents ligada ao Meter real do DSP. Nao e animacao falsa.
class DragonEyeComponent : public juce::Component, private juce::Timer {
public:
  DragonEyeComponent(){ startTimerHz(30); dragonEye = juce::ImageCache::getFromMemory(BinaryData::dragon_eye_png, BinaryData::dragon_eye_pngSize); }
  void setPitch(float detectedMidi,float correctedMidi,float cents,bool voiced){det=detectedMidi;corr=correctedMidi;this->cents=cents;this->voiced=voiced;}
  void paint(juce::Graphics& g) override;
private:
  void timerCallback() override { repaint(); }
  juce::Image dragonEye; float det=69,corr=69,cents=0; bool voiced=false; float glow=0;
};
