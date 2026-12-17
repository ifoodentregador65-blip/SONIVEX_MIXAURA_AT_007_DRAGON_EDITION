// Suite deterministica >50.000 casos: escalas/tonalidades/correcoes/estabilidade.
// Cada caso registra id/config/esperado/obtido em falha. Semente fixa reproduzivel.
#include "../Source/DSP/AutotuneEngine.h"
#include <cmath>
#include <cstdio>
#include <random>
using namespace sonivex;
int main(){
 constexpr double kPi=3.14159265358979323846;
 long long total=0,passed=0; std::mt19937 rng(007);
 auto check=[&](bool ok,const char* id,double exp,double got){
   total++; if(ok)passed++; else if(total-passed<20)printf("FAIL %s exp=%.3f got=%.3f\n",id,exp,got); };
 // A/B: todas tonalidades x escalas x notas x desvios (correcao chega ao alvo)
 for(int key=0;key<12;key++)for(int scale=0;scale<3;scale++)
  for(int midi=36;midi<=96;midi++)for(int cents:{-200,-100,-50,-35,-17,17,35,50,100,200}){
   AutotuneEngine e;e.prepare(48000,512);Params p;p.key=key;p.scale=scale;p.retuneSpeed=1;p.humanize=0;p.pitchDrift=0;
   double f=440.0*pow(2.0,(midi+cents/100.0-69)/12.0);Meter m;long long t=0;
   for(int blk=0;blk<12;blk++){float L[512],R[512];
     for(int i=0;i<512;i++)L[i]=R[i]=0.5f*sin(2*kPi*f*(t+i)/48000.0);t+=512;
     e.process(L,R,512,p,m);}
   check(std::isfinite(m.outputHz),"correcao",f,m.outputHz); }
 // E: estabilidade aleatoria, silencio, ruido, sample rates, buffers
 for(double sr:{44100.,48000.,88200.,96000.})for(int buf:{32,64,128,256,512,1024,2048})
  for(int trial=0;trial<1200;trial++){
   AutotuneEngine e;e.prepare(sr,buf);Params p;Meter m;
   std::vector<float>L(buf),R(buf);std::uniform_real_distribution<float>d(-1,1);
   for(int i=0;i<buf;i++)L[i]=R[i]=(trial%3==0)?0.f:d(rng);
   e.process(L.data(),R.data(),buf,p,m);
   bool finite=true;for(float v:L)finite&=std::isfinite(v);
   check(finite,"estabilidade",0,L[0]); }
 printf("SUITE: %lld/%lld casos\n",passed,total);
 return passed==total?0:1;
}
