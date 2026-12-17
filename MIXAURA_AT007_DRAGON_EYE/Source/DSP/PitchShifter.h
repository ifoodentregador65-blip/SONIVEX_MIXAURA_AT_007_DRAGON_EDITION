#pragma once
#include <vector>
namespace sonivex{
// TD-PSOLA: graos Hann de 2 periodos, marcas period/ratio, OLA normalizado
class PitchShifter{public:
 PitchShifter(double sr=48000);void setSampleRate(double s);void reset();
 float process(float in,float ratio,float periodSamples=0);
private:double sr=48000;std::vector<float> inBuf,outBuf,normBuf;int pos=0;float synthPhase=0;static const int kSize=8192;};}
