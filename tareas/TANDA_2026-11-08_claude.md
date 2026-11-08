# Tanda 2026-11-08 (Claude)

## Objetivo
Ryder (INTRO2), pizzería: el host compra y la escena del robo arranca con los demás afuera. Regla nueva: un punto fijo
chico de la misión sin cilindro (mostrador de la pizzería) no avanza mientras alguien de la misión esté en otro lugar
(otro interior o afuera). Generaliza la regla de la salida de la peluquería (`rule-wait-interior`).

## Archivos
- `client/src/CMissionSyncRules.cpp` (`FilterCompareFlag`)
- `client/src/CConfigLoader.h`, `client/src/CConfigLoader.cpp` (interruptor `mission-wait-same-place`)
- `INTERRUPTORES.md`, `TESTEAR_HOY.md`, `ESTADO.md`

## Restricciones
CRLF; no tocar scripts ni protocolo. La compra del host no se bloquea (plata de cada uno): espera la escena.

## Hecho
- [x] Regla + interruptor (compilado, sin probar)
