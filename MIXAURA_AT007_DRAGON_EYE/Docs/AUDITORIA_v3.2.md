# Auditoria v3.1 -> v3.2 (backup v3.1 feito antes)
## Defeitos comprovados e corrigidos
1. nearestAllowed buscava de baixo p/ cima a partir do floor: nota superior mais proxima perdia. Agora menor distancia real em +-12 semitons. Espelho executado: 21636/21636.
2. Pitch Drift atuava sem voz. Agora so com voiced.
3. Smooth_RnB.xml invalido (& cru). Corrigido p/ &amp;; 4 presets validados.
4. CMake so DSP/testes, versao 2.0. Agora VST3 JUCE completo (Snvx/Mx07), BinaryData olho+4 presets, Debug/Release, VS2022 -A x64, ctest, CI windows-2022.
5. Estado nao persistia key/scale/input/notas/autokey. Agora persiste e editor restaura ao abrir.
6. SAVE/UNDO/HELP sem bounds. Posicionados no header.
7. Botao AUTO-KEY nao ligava/desligava (so aplicava). Agora toggle real + estado visual + persistido; manual continua possivel.
8. Tracking/Tolerance/ScaleStrength/Smoothing/PitchDrift/NoteTransition/ReferencePitch sem APVTS. Registrados e ligados ao DSP (refPitch desloca midi detectado).
9. prepare nao reiniciava estados. Agora reset().
10. pow/tanh(drv) por amostra. Hoist por bloco. Latencia ~10ms reportada ao host via setLatencySamples (estimativa da janela, nao medida).
11. Preset ignorava varios parametros. Carregamento ampliado.
## Testes
- Executado aqui: espelho nearestAllowed 21636/21636; XML 4/4.
- Suite C++ Tests/test_suite.cpp: 55.560 casos deterministicos (semente 007) - NAO executada aqui (sem compilador).
## Pendencias reais
Compilar VST3 Windows, pluginval, FL Studio, voz real, latencia/CPU medidos, comparacao Antares/Waves: nao executados neste ambiente. Nao declarado pronto.
