# Auditoria final v2.6 (sobre v2.5)
Corrigido: TRANSPOSE->transpose, DRIVE->drive, POWER/BYPASS ButtonAttachment,
Key/Scale/InputType/12 notas -> atomics no processor -> Params do DSP a cada bloco,
Auto-Key atualiza UI com sendNotification (propaga ao DSP), presets XML carregados de verdade,
freq Hz real + nota nomeada, teclado horizontal, Save grava XML/Undo restaura/Help funcional,
licenca verify confere device+hash 64, sem senha pura.
Testes C++ expandidos: sha256, pitch 4 SR x 6 buffers, 24 escalas, bypass identico,
stereo identico, transpose+12, drive, NaN/clipping.
Espelho Python executado do YIN: ver relatorio na entrega.
Pendente Windows/FL: compilar VST3 JUCE, voz real, API licenca admin, latencia/CPU medidos no host.
