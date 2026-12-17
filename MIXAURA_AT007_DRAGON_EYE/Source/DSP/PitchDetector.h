#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
namespace sonivex{
struct PitchResult{float freqHz=0,confidence=0,clarity=0;bool voiced=false;};
class PitchDetector{public:
 PitchDetector(double sr=48000);void setSampleRate(double s);void reset();
 PitchResult detect(const float* b,int n);
 float freqToMidi(float f)const{return 69.f+12.f*std::log2(std::max(1.f,f)/440.f);}
 float midiToFreq(float m)const{return 440.f*std::pow(2.f,(m-69.f)/12.f);}
private:double sr=48000;std::vector<float> ring,win,dBuf,cmndBuf;
 int ringPos=0;long long totalFed=0;float lastFreq=0,smoothed=0;
 float yin(const float* x,int N,float& conf);};}
