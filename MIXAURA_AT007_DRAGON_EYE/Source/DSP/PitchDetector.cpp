#include "PitchDetector.h"
namespace sonivex{static const int kW=4096; // janela efetiva adaptativa abaixo
PitchDetector::PitchDetector(double s):sr(s){ring.assign(kW,0);win.assign(kW,0);dBuf.assign(4096,0);cmndBuf.assign(4096,1);}
void PitchDetector::setSampleRate(double s){sr=s;reset();}
void PitchDetector::reset(){std::fill(ring.begin(),ring.end(),0);ringPos=0;totalFed=0;lastFreq=smoothed=0;}
float PitchDetector::yin(const float* x,int N,float& conf){
 int maxLag=int(sr/50),minLag=int(sr/1000);if(N<=maxLag+10)return 0;int Wd=N-maxLag;
 std::fill(dBuf.begin(),dBuf.end(),0);std::fill(cmndBuf.begin(),cmndBuf.end(),1);
 for(int tau=minLag;tau<=maxLag;tau++){float s=0;for(int i=0;i<Wd;i++){float d=x[i]-x[i+tau];s+=d*d;}dBuf[tau]=s;}
 float run=0;for(int tau=1;tau<=maxLag;tau++){run+=dBuf[tau];cmndBuf[tau]=run>1e-12f?dBuf[tau]*tau/run:1;}
 int best=-1;
 for(int tau=minLag;tau<=maxLag;tau++)if(cmndBuf[tau]<0.15f){while(tau+1<=maxLag&&cmndBuf[tau+1]<cmndBuf[tau])tau++;best=tau;break;}
 if(best<0)best=int(std::min_element(cmndBuf.begin()+minLag,cmndBuf.begin()+maxLag+1)-cmndBuf.begin());
 if(cmndBuf[best]>0.30f){conf=0;return 0;}
 float a=dBuf[std::max(1,best-1)],b=dBuf[best],c=dBuf[std::min(maxLag,best+1)],den=a-2*b+c;
 float shift=den!=0?0.5f*(a-c)/den:0;conf=1.f-cmndBuf[best];return float(sr/(best+shift));}
PitchResult PitchDetector::detect(const float* buf,int n){
 for(int i=0;i<n;i++){ring[ringPos]=buf[i];ringPos=(ringPos+1)%kW;totalFed++;}
 int W=sr>60000?4096:2048; for(int i=0;i<W;i++)win[i]=ring[(ringPos-W+i+kW)%kW];
 float rms=0;for(int i=0;i<W;i++)rms+=win[i]*win[i];rms=std::sqrt(rms/W);
 float conf=0,f=(totalFed>=512&&rms>0.003f)?yin(win.data(),W,conf):0;
 PitchResult r;r.voiced=(f>50&&f<1200&&conf>0.55f&&rms>0.003f);
 if(!r.voiced){r.confidence=conf;return r;}
 if(lastFreq>0&&std::abs(12*std::log2(f/lastFreq))>12&&conf<0.8f)f=lastFreq;
 smoothed=smoothed==0?f:smoothed*0.6f+f*0.4f;
 if(std::abs(smoothed-f)/f>0.06f)smoothed=f;
 lastFreq=f;r.freqHz=smoothed;r.confidence=r.clarity=conf;return r;}}
