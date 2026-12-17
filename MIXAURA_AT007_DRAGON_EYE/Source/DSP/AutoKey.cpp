#include "AutoKey.h"
#include <cmath>
#include <cstdio>
#include <algorithm>
namespace sonivex {
static const char* names[12]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
void AutoKey::feedMidi(float midi,float conf,bool voiced){
  if(!voiced||conf<0.5f) return;
  for(auto& h:hist)h.store(h.load()*0.995f); total.store(total.load()*0.995f); // decaimento: historico limitado
  int pc = ((int)std::lround(midi)%12+12)%12; hist[pc].store(hist[pc].load()+conf); total.store(total.load()+conf);
}
void AutoKey::reset(){for(auto&h:hist)h.store(0); total.store(0);}
KeyResult AutoKey::result() const{
  // Perfis Krumhansl-Schmuckler simplificados maior/menor
  static const float majorP[12]={6.35,2.23,3.48,2.33,4.38,4.09,2.52,5.19,2.39,3.66,2.29,2.88};
  static const float minorP[12]={6.33,2.68,3.52,5.38,2.60,3.53,2.54,4.75,3.98,2.69,3.34,3.17};
  float best=-1; KeyResult r;
  for(int root=0;root<12;root++){
    float smaj=0,smin=0;
    for(int i=0;i<12;i++){ int idx=(i-root+12)%12; float hv=hist[i].load(); smaj+=hv*majorP[idx]; smin+=hv*minorP[idx]; }
    if(smaj>best){best=smaj; r.root=root; r.minor=false;}
    if(smin>best){best=smin; r.root=root; r.minor=true;}
  }
  r.confidence = total.load()>1e-6f ? std::min(1.f,best/(total.load()*6.35f)) : 0;
  static thread_local char buf[32]; snprintf(buf,sizeof(buf),"%s %s",names[r.root],r.minor?"Minor":"Major"); r.name=buf;
  return r;
}
}
