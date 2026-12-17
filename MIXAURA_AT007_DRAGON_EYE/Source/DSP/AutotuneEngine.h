#pragma once
#include "PitchDetector.h"
#include "PitchShifter.h"
#include "FormantEngine.h"
#include "AutoKey.h"
#include <array>
namespace sonivex{
struct Params{float retuneSpeed=20,humanize=30,flexTune=20,naturalVibrato=50,correctionAmount=100,noteTransition=50,formantPreservation=90,formantShift=0,pitchDrift=20,tracking=70,tolerance=15,scaleStrength=100,smoothing=60,refPitch=440,inputGain=0,outputGain=0,mix=100,transpose=0,drive=0;
 bool bypass=false,power=true;int key=0,scale=0;std::array<bool,12> allowedNotes{1,1,1,1,1,1,1,1,1,1,1,1};};
struct Meter{float inputDb=-60,outputDb=-60,detectedMidi=0,correctedMidi=0,centsError=0,detectedHz=0,outputHz=0,targetMidi=0;bool voiced=false;};
class AutotuneEngine{public:
 void prepare(double sr,int block);void reset();void process(float* L,float* R,int n,Params& p,Meter& m);
 AutoKey& autoKey(){return keyDet;}PitchResult lastPitch()const{return last;}
private:double sr=48000;PitchDetector det;PitchShifter shL,shR;FormantEngine fL,fR;AutoKey keyDet;
 PitchResult last;float targetMidi=0,curCorrection=0,prevRms=0;unsigned rngState=22222;
 float nextRand(){rngState=rngState*1664525u+1013904223u;return (rngState>>8)/16777216.f;}
 float nearestAllowed(float midi,const Params& p)const;};}
