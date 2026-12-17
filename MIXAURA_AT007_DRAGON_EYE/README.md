# MIXAURA AT 007 EXCLUSIVE — SONIVEX AUDIO LABS
## SUPREME AUTOTUNE ENGINE v2.9

Projeto real, modular, C++17, VST3 / Windows x64 / FL Studio.

### Estrutura
- Source/DSP/ - PitchDetector (YIN + Autocorrelação), PitchShifter (PSOLA + Phase Vocoder híbrido), FormantEngine, AutoKey, Smoothing
- Source/Plugin/ - Processor, Parameters, Presets
- Source/UI/ - Especificação da interface premium (JUCE)
- Tests/ - Testes unitários (pitch, correção, formantes, estabilidade, parâmetros)
- Presets/ - 4 presets .xml

### Como compilar (Windows)
1. Instale Visual Studio 2022 + CMake + JUCE 7 / VST3 SDK
2. Abra CMakeLists.txt, configure para x64
3. Build Release -> gera MIXAURA AT 007 EXCLUSIVE.vst3
4. Copie para C:\Program Files\Common Files\VST3\

IMPORTANTE: Este pacote entrega código-fonte auditável e testável. O binário .vst3 final deve ser compilado no Windows do desenvolvedor, pois este ambiente é Linux e não gera binário Windows assinado. O código está pronto para compilar sem placeholders de DSP.