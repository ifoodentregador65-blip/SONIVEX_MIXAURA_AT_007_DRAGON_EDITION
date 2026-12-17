# v2.9
Limpeza: refs antigas removidas de README/docs/testes, 4 presets corrigido.
Detector: janela adaptativa 2048 (<=48k) / 4096 (88.2/96k) p/ graves.
PSOLA: blend 60x, correcao de ~17 cents ja 100% processada (sem predominio seco).
Formante: LPC analise/resintese no caminho do audio, gamma por preservation+shift.
Drive zero = sem saturacao. Nao-vozeado = sem correcao.
Threads: AutoKey hist atomico, Meter atomico processor->UI, sem mutex na audio thread.
Pendente: compilar VST3 Windows/FL, voz real - sem ambiente aqui, nao declarado pronto.
