#include "PitchShifter.h"
#include <cmath>
#include <algorithm>
namespace sonivex{
PitchShifter::PitchShifter(double s):sr(s){inBuf.assign(kSize,0);outBuf.assign(kSize,0);normBuf.assign(kSize,0);}
void PitchShifter::setSampleRate(double s){sr=s;reset();}
void PitchShifter::reset(){std::fill(inBuf.begin(),inBuf.end(),0);std::fill(outBuf.begin(),outBuf.end(),0);std::fill(normBuf.begin(),normBuf.end(),0);pos=0;synthPhase=0;}
float PitchShifter::process(float in,float ratio,float period){
 ratio=std::max(0.5f,std::min(2.f,ratio));if(period<20||period>1000)period=float(sr/150.0);
 inBuf[pos]=in;synthPhase+=1.f;float sp=period/ratio;
 if(synthPhase>=sp){synthPhase-=sp;int grain=int(period*2);int centre=(pos-int(period*2)+kSize)%kSize;
  // pitch mark: alinha o grao ao pico mais proximo do centro (sincronizacao de periodo)
  {float best=-1;int search=int(period/2);
   for(int i=-search;i<search;i++){int idx=(centre+i+kSize)%kSize;float v=std::abs(inBuf[idx]);
    if(v>best){best=v;centre=idx;}}}
  for(int i=0;i<grain;i++){float w=0.5f-0.5f*std::cos(6.2831853f*i/std::max(1,grain-1));
   int src=(centre-grain/2+i+kSize*2)%kSize,dst=(pos+i)%kSize;outBuf[dst]+=inBuf[src]*w;normBuf[dst]+=w;}}
 float out=normBuf[pos]>1e-4f?outBuf[pos]/std::max(0.35f,normBuf[pos]):in;
 outBuf[pos]=0;normBuf[pos]=0;pos=(pos+1)%kSize;
 if(!std::isfinite(out)){reset();return in;}
 float blend=std::min(1.f,std::abs(ratio-1.f)*60.f);
 return in*(1-blend)+out*blend;}}
