#pragma once
#include <array>
namespace sonivex{
// LPC real no caminho do audio: residual por filtro inverso, resintese com
// coeficientes escalados (preservacao/shift independentes).
class FormantEngine{public:
 float process(float s,float ratio,float preservation,float shift);void reset();
 static bool lpc(const float* x,int n,std::array<float,13>& a);
private:
 std::array<float,13> coef{}; float pastIn[12]={0},pastOut[12]={0};
 float frame[512]={0};int framePos=0,sinceAnalysis=0;bool hasCoef=false;};}
