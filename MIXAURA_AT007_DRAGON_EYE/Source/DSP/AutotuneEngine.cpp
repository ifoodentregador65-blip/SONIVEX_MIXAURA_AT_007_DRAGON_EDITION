#include "AutotuneEngine.h"
#include <cmath>
#include <algorithm>
namespace sonivex{
void AutotuneEngine::prepare(double s,int){sr=s;det.setSampleRate(s);shL.setSampleRate(s);shR.setSampleRate(s);reset();}
void AutotuneEngine::reset(){det.reset();shL.reset();shR.reset();fL.reset();fR.reset();keyDet.reset();curCorrection=targetMidi=0;}
float AutotuneEngine::nearestAllowed(float midi,const Params& p)const{
 float best=std::round(midi),bestDist=1e9f;
 for(int cand=int(std::floor(midi))-12;cand<=int(std::ceil(midi))+12;cand++){
  int pc=((cand%12)+12)%12;int interval=((pc-p.key)%12+12)%12;bool allowed=p.allowedNotes[pc];
  if(p.scale==0){static const bool maj[12]={1,0,1,0,1,1,0,1,0,1,0,1};allowed=maj[interval]&&p.allowedNotes[pc];}
  if(p.scale==1){static const bool mn[12]={1,0,1,1,0,1,0,1,1,0,1,0};allowed=mn[interval]&&p.allowedNotes[pc];}
  if(!allowed)continue;float d=std::abs(midi-float(cand));
  if(d<bestDist){bestDist=d;best=float(cand);}}
 return best;}
void AutotuneEngine::process(float* L,float* R,int n,Params& p,Meter& m){
 float rms=0;for(int i=0;i<n;i++)rms+=L[i]*L[i];rms=std::sqrt(rms/std::max(1,n));
 float inGain=std::pow(10.f,p.inputGain/20.f);last=det.detect(L,n);
 m.voiced=last.voiced;m.detectedHz=last.freqHz;m.inputDb=20*std::log10(rms*inGain+1e-9f);
 float detectedMidi=last.voiced?det.freqToMidi(last.freqHz)+12.f*std::log2(440.f/std::max(400.f,std::min(480.f,p.refPitch))):targetMidi;
 if(p.bypass||!p.power){m.outputDb=m.inputDb;m.detectedMidi=m.correctedMidi=detectedMidi;m.centsError=0;return;}
 if(last.voiced)keyDet.feedMidi(detectedMidi,last.confidence,true);
 float target=nearestAllowed(detectedMidi,p)+p.transpose;
 float centsErr=(detectedMidi-target)*100.f;
 if(std::abs(centsErr)<p.tolerance)centsErr=0;
 if(std::abs(centsErr)<p.flexTune*0.8f)centsErr*=0.25f;
 float coeff=(1.f-std::exp(-(n/sr*1000.f)/std::max(1.f,p.retuneSpeed*(0.5f+p.noteTransition/100.f))))*(1.f-p.humanize/200.f)*(0.5f+p.tracking/200.f);
 float desired=last.voiced?-centsErr*(p.correctionAmount/100.f)*(p.scaleStrength/100.f):0.f; // ruido nao corrige
 if(last.voiced)desired+=(nextRand()-0.5f)*p.pitchDrift*0.02f*(p.humanize/100.f); // drift so com voz
 if(std::abs(centsErr)>5.f)desired*=(1.f-p.naturalVibrato/400.f);
 curCorrection+=(desired-curCorrection)*std::min(1.f,coeff+p.smoothing/500.f);
 float transient = (prevRms>0.01f && rms>prevRms*2.5f)?0.3f:1.f; prevRms=rms;
 float ratio=std::pow(2.f,curCorrection*transient/1200.f);
 float period=last.voiced&&last.freqHz>0?float(sr/last.freqHz):0;float outRms=0;
 float mix=p.mix/100.f,og=std::pow(10.f,p.outputGain/20.f),drv=1.f+p.drive*0.09f,tanhDrv=std::tanh(drv);
 for(int i=0;i<n;i++){float inL=L[i]*inGain,inR=R?R[i]*inGain:inL;
  float sL=fL.process(shL.process(inL,ratio,period),ratio,p.formantPreservation/100.f,p.formantShift);
  float sR=R?fR.process(shR.process(inR,ratio,period),ratio,p.formantPreservation/100.f,p.formantShift):sL;
  float dryL=(inL*(1-mix)+sL*mix)*og,dryR=(inR*(1-mix)+sR*mix)*og;
  float oL=p.drive<0.01f?dryL:std::tanh(dryL*drv)/tanhDrv;
  float oR=p.drive<0.01f?dryR:std::tanh(dryR*drv)/tanhDrv;
  if(!std::isfinite(oL))oL=0;if(!std::isfinite(oR))oR=0;L[i]=oL;if(R)R[i]=oR;outRms+=oL*oL;}
 m.outputDb=20*std::log10(std::sqrt(outRms/std::max(1,n))+1e-9f);
 m.detectedMidi=detectedMidi;m.correctedMidi=target;m.targetMidi=target;m.centsError=centsErr;m.outputHz=last.voiced?last.freqHz*ratio:0;}}
