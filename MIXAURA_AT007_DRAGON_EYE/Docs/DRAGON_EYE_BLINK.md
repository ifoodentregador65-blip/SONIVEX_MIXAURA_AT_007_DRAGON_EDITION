# Piscada do Olho de Dragao
- Timer 60Hz so na UI thread, zero impacto no audio/DSP
- Intervalo aleatorio 2.4s-5.5s, 18% de chance de piscada dupla
- Duracao ~280ms: fecha em 38% do tempo, abre em 62% (natural)
- Fecha ate 88% (sutil, nao esmaga), palpebra superior desce mais que a inferior
- Pupila estreita levemente, sombra sobre a iris, borda dourada na palpebra
- Agulha de cents e notas continuam visiveis durante a piscada
Ajuste fino: blinkAmount max 0.88 -> menor = mais sutil. framesUntilBlink -> frequencia.
