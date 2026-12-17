# Auditoria v2.3 - correcoes sobre v2.2 (backup feito antes)
## Corrigido
1. PitchDetector: ring buffer acumulador 2048 - aceita bloco 64..2048 (antes 512 falhava).
2. Escala: interval=(pc-key)%12 - antes sempre C. D/F/G maior e A menor validados.
3. PitchShifter: TD-PSOLA real por graos Hann de 2 periodos, marcas period/ratio, OLA normalizado. Nao e mais delay modulado.
4. FormantEngine: LPC ordem 12 Levinson-Durbin + compensacao de inclinacao espectral por ratio/shift.
5. Olho piscando da v2.2 preservado.
## Teste executado
Espelho em Python/NumPy da mesma matematica YIN+escala (este ambiente nao tem compilador C++: g++/clang ausentes, verificado).
Resultado: 16/16 - 440Hz em todos buffers, 82-880Hz, escalas.
Teste C++ equivalente incluido em Tests/test_audit.cpp para rodar no Windows/VS.
## Pendente honesto
- Compilar C++/VST3 Windows, captura FL Studio, 500 visuais do binario, 1000 testes com voz real, comparacao Antares/Waves: exige Windows+FL+licencas, nao disponivel aqui. Nao inventado.
- Licenciamento: prototipo local, sem API admin real fornecida.
- Graph Mode edicao: display sim, edicao grafica nao.
