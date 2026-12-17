# v3.0
Sintaxe PitchShifter corrigida (comentario engolia return).
12 knobs: +Correction/Input/Mix/FormantShift. UNDO captura estado no inicio do drag.
Auto-Key automatico no timer com confianca>0.35 e ~2s de estabilidade (histerese).
Medidor: IN Hz, OUT Hz (detectado*ratio real), nota-alvo e cents separados.
Formant gamma usa ratio. Drive zero sem saturacao, nao-vozeado sem correcao.
Teste C++ mede outputHz apos correcao de 50 cents.
Pendente: compilar VST3 Windows/FL, voz real - sem ambiente aqui.
