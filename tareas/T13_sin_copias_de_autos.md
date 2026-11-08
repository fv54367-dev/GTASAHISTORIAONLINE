# Tarea T13_sin_copias_de_autos: no crear más autos copia para los invitados
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`.

## Problema (probado en juego)
En Ryder aparecen varias copias del mismo auto en distintos lugares: cada vez que el host vuelve a subir al auto de misión, `PutPlayersInCar(..., bMissionBoarding=true)` manda otra copia (`rule-boarding ... copies=1`, varias veces en el log). Decisión del dueño: **a los invitados no se les crea ningún auto; que roben uno.**

## Cambio
Interruptor nuevo `mission-guest-car-copies` en `CConfigLoader`, **default false**, documentado en `INTERRUPTORES.md`. Con false:
1. `client/src/Commands/Commands/CCommandPutNetworkPlayersInCar.cpp:~228`, camino `bMissionBoarding`: al que no le toca asiento no se le manda nada (ni copia ni blip). El log sigue con `copies=0`.
2. `CMissionSyncRules.cpp:~752`, objetivo de vehículo (bici/moto): no llames a `ParkCopiesNextTo`, y volvé antes de `CMirrorBlips::Disown`, para que el invitado siga viendo el blip del vehículo del host.
Con true, comportamiento actual exacto. El camino `Coop.PutNetworkPlayersInCar` de los scripts coop (bMissionBoarding=false) no cambia. La subida caminando a un asiento libre tampoco.

## Aceptación
Compilan client y server. Diff acotado + `TESTEAR_HOY.md` en lenguaje simple (actualizá las líneas que digan que aparece una copia al lado). No instales ni toques los GTA. Resumen ≤6 líneas.
