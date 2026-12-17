#include "DragonEyeComponent.h"
void DragonEyeComponent::paint(juce::Graphics& g){
  auto b=getLocalBounds().toFloat(); auto centre=b.getCentre(); float r=juce::jmin(b.getWidth(),b.getHeight())*0.48f;
  // anel metalico externo
  g.setGradientFill(juce::ColourGradient(juce::Colour(0xff3a3a3a),juce::Point<float>(centre.x,centre.y-r),juce::Colour(0xff0a0a0a),juce::Point<float>(centre.x,centre.y+r),false));
  g.fillEllipse(centre.x-r,centre.y-r,r*2,r*2);
  g.setColour(juce::Colour(0xffff6a00)); g.drawEllipse(centre.x-r,centre.y-r,r*2,r*2,2.0f);
  // olho recortado em circulo
  juce::Path clip; clip.addEllipse(centre.x-r*0.82f,centre.y-r*0.82f,r*1.64f,r*1.64f);
  g.saveState(); g.reduceClipRegion(clip);
  if(dragonEye.isValid()) g.drawImage(dragonEye, juce::Rectangle<float>(centre.x-r*0.82f,centre.y-r*0.82f,r*1.64f,r*1.64f), juce::RectanglePlacement::fillDestination);
  else { g.setGradientFill(juce::ColourGradient(juce::Colour(0xffff8800),centre,juce::Colour(0xff220000),juce::Point<float>(centre.x,centre.y+r),true)); g.fillEllipse(clip.getBounds()); }
  // pupila vertical
  g.setColour(juce::Colours::black); g.fillEllipse(centre.x-r*0.07f,centre.y-r*0.45f,r*0.14f,r*0.9f);
  g.restoreState();
  // notas circulares C..B
  const char* notes[12]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
  int pc=((int)std::lround(corr)%12+12)%12;
  for(int i=0;i<12;i++){ float a=juce::MathConstants<float>::twoPi*i/12.0f - juce::MathConstants<float>::halfPi;
    float x=centre.x+std::cos(a)*r*0.92f, y=centre.y+std::sin(a)*r*0.92f;
    g.setColour(i==pc&&voiced?juce::Colour(0xffffaa00):juce::Colour(0xffcccccc));
    g.setFont(juce::Font(13.0f, i==pc?juce::Font::bold:juce::Font::plain));
    g.drawText(notes[i], juce::Rectangle<float>(x-14,y-9,28,18), juce::Justification::centred); }
  // agulha de cents -50..+50
  float ang=juce::jmap(juce::jlimit(-50.0f,50.0f,cents),-50.0f,50.0f,-0.7f,0.7f)-juce::MathConstants<float>::halfPi;
  g.setColour(juce::Colour(0xffffcc00)); g.drawLine(centre.x,centre.y,centre.x+std::cos(ang)*r*0.78f,centre.y+std::sin(ang)*r*0.78f,3.0f);
}
