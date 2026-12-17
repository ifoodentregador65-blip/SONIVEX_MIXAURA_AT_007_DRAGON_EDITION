#include "FormantEngine.h"
#include <cmath>
#include <algorithm>
namespace sonivex{
void FormantEngine::reset(){coef.fill(0);hasCoef=false;framePos=sinceAnalysis=0;
 for(int i=0;i<12;i++)pastIn[i]=pastOut[i]=0;}
bool FormantEngine::lpc(const float* x,int n,std::array<float,13>& a){
 const int P=12;float R[13]={0};
 for(int lag=0;lag<=P;lag++){float s=0;for(int i=0;i+lag<n;i++)s+=x[i]*x[i+lag];R[lag]=s;}
 if(R[0]<1e-9f)return false;float e=R[0];a.fill(0);a[0]=1;
 for(int i=1;i<=P;i++){float acc=R[i];for(int j=1;j<i;j++)acc+=a[j]*R[i-j];float k=-acc/e;
  float prev[13];for(int j=0;j<=P;j++)prev[j]=a[j];
  for(int j=1;j<i;j++)a[j]=prev[j]+k*prev[i-j];a[i]=k;e*=(1-k*k);if(e<=0)return false;}return true;}
float FormantEngine::process(float s,float ratio,float preservation,float shift){
 frame[framePos]=s;framePos=(framePos+1)%512;
 if(++sinceAnalysis>=256){sinceAnalysis=0;float ordered[512];
  for(int i=0;i<512;i++)ordered[i]=frame[(framePos+i)%512];
  std::array<float,13> a;if(lpc(ordered,512,a)){coef=a;hasCoef=true;}}
 if(!hasCoef||preservation<0.01f){for(int i=11;i>0;i--){pastIn[i]=pastIn[i-1];pastOut[i]=pastOut[i-1];}pastIn[0]=pastOut[0]=s;return s;}
 // gamma: preservation compensa ratio, shift desloca envelope independentemente
 float gamma=std::pow(0.98f,preservation)*std::pow(2.f,-shift/24.f)*std::pow(std::max(0.5f,std::min(2.f,ratio)),-preservation*0.5f);
 float residual=s;for(int i=1;i<=12;i++)residual+=coef[i]*pastIn[i-1];
 float y=residual;float g=gamma;
 for(int i=1;i<=12;i++){y-=coef[i]*g*pastOut[i-1];g*=gamma;}
 y=s*(1-preservation)+y*preservation;
 if(!std::isfinite(y)||std::abs(y)>4.f){reset();return s;}
 for(int i=11;i>0;i--){pastIn[i]=pastIn[i-1];pastOut[i]=pastOut[i-1];}
 pastIn[0]=s;pastOut[0]=y;return y;}}
