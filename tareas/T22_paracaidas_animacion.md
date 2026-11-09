# Tarea T22_paracaidas_animacion: la copia del jugador queda dura mientras cae con el paracaídas
Leé `tareas\COMUN_reglas.md`. Archivo: `client/src/CParachuteSync.cpp`.

## Problema (probado en juego)
La copia ya baja bien, pero queda rígida: no se ven las animaciones de girar a cada lado ni la de frenar.

## Causa probable
`PlayParachuteAnim` (`:124`) arma `flags` solo con `ANIMATION_LOOPED`, o 0, sin el bit de reproducción (`ANIMATION_IS_PLAYING` en gta-reversed, `AnimBlendAssociation.cpp:263`: `UpdateTime` no avanza si no está). Confirmá en gta-reversed y plugin-sdk qué hace `CAnimManager::BlendAnimation` con ese bit y qué nombre tiene en plugin-sdk. Compará con cómo arranca las animaciones `CNetworkPed.cpp` y con los flags de `Task.PlayAnimNonInterruptable` en `PLCHUTE.txt:266-347`.

## Cambio
1. Que la animación se reproduzca: bit de reproducción, y en las que no repiten (`bLoop=false`), quedarse en el último cuadro.
2. Si la IA de la copia saca la animación (otro blend del juego), reaplicala: en `ApplyState`, si `appliedAnim != 0` y ya no existe la asociación de ese nombre en el clump, volver a reproducirla. Sin reiniciar la animación cada cuadro.
3. No cambies el enganche del paracaídas ni el protocolo.

## Aceptación
Compilan client y server. Diff acotado. No instales ni toques los GTA. Resumen ≤6 líneas.
