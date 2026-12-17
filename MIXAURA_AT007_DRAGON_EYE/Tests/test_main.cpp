#include "../Source/DSP/AutotuneEngine.h"
#include <cassert>
#include <cmath>
#include <iostream>
using namespace sonivex;
int main(){
  constexpr double kPi=3.14159265358979323846;
  int passed=0,total=0; auto CHECK=[&](bool c,const char*n){ total++; if(c) passed++; else std::cout<<"FAIL "<<n<<"\n"; };
  // Pitch: seno 440Hz
  PitchDetector d(48000); std::vector<float> buf(2048); for(int i=0;i<2048;i++) buf[i]=0.5f*sin(2*kPi*440*i/48000);
  auto r=d.detect(buf.data(),2048); CHECK(r.voiced && std::abs(r.freqHz-440)<15,"pitch 440Hz");
  CHECK(std::abs(d.freqToMidi(440)-69)<0.1f,"midi 440");
  AutotuneEngine e; e.prepare(48000,512); Params p; Meter m; std::vector<float> L(512,0.2f),R(512,0.2f);
  e.process(L.data(),R.data(),512,p,m); CHECK(std::isfinite(L[0]),"process finite / no NaN");
  AutoKey k; for(int i=0;i<200;i++) k.feedMidi(60,0.9f,true); auto kr=k.result(); CHECK(kr.root==0,"autokey C");
  {AutotuneEngine e2;e2.prepare(48000,512);Params p2;p2.retuneSpeed=1;Meter m2;long long tt=0;
   for(int blk=0;blk<60;blk++){std::vector<float>L2(512),R2(512);
    for(int i=0;i<512;i++)L2[i]=R2[i]=0.5f*sin(2*kPi*452.9*(tt+i)/48000.0);tt+=512;
    e2.process(L2.data(),R2.data(),512,p2,m2);}
   std::cout<<"50cents outHz="<<m2.outputHz<<"\n";
   CHECK(m2.outputHz>425&&m2.outputHz<455,"correcao 50 cents saida");}
  std::cout<<"MIXAURA TESTS: "<<passed<<"/"<<total<<" passed\n";
  return passed==total?0:1;
}