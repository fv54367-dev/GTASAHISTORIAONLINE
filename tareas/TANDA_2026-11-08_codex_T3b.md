# T3b - subida natural (Codex, 2026-11-08)

Objetivo: ejecutar T3b_subida_natural.md; sin espera fija, cerca caminar, lejos nunca warp.
Archivos: client/src/CMissionSyncRules.cpp, client/src/Commands/Commands/CCommandPutNetworkPlayersInCar.cpp, client/src/PacketHandlers/scripts.cpp, shared/network/packets/scripts.h, TESTEAR_HOY.md, ESTADO.md y esta tanda.
Restricciones: CRLF; no SCM, dist, instalacion ni juego. Codex unico responsable del protocolo: campo walk, conserva 0.4.17-alpha por pedido expreso.
Aceptacion: client/server/testbot compilan, diff acotado, pruebas documentadas. Resumen <=10 lineas.

## Critica previa y casos borde
- Repartir cercanos antes de evaluar lejanos: el orden de la lista no debe consumir plazas para quien no va a subir.
- 2-4 jugadores: reservar NPC pasajeros en camino; esperar tambien al NPC conductor, como maximo 3 s desde la subida del host; sin NPC sentado no repartir.
- F1 individual, tardios, fuera de mision, muertos, otra area o ya en auto: excluir; cancelar pendientes al desconectar, abandonar, terminar o subir por cuenta propia.
- Distancia exacta de 25 m cuenta como lejos; si queda plaza no enviar nada; si no, copia estacionada sin mover al jugador.
- Walk sin auto remoto espera 1.5 s y cancela sin copia; asiento ocupado, auto destruido u otra area cancela sin warp.
- Scripts coop conservan el comando anterior; walk se identifica explicitamente para no atravesar su fallback. Interruptor apagado conserva el comportamiento anterior.

Referencia: gta-reversed Commands/CharacterCommands.cpp no implementa TaskEnterCarAsPassenger en este checkout. Verificado 05CA en exe 1.0 US (14.383.616 bytes): 0x49036C toma ped, auto, tiempo, asiento; 0x4903AB convierte indice pasajero con ComputeTargetDoorToEnterAsPassenger (0x64F190, gta-reversed CarEnterExit.cpp). Se envia indice 0..n, no puerta.

Resultado: implementado. Client OK (11.687 s tras corregir colision con macro Windows far), server OK (2.750 s), testbot OK (2.296 s). CRLF y git diff --check OK. Pruebas actualizadas en TESTEAR_HOY.md. Sin instalar ni ejecutar juego. SIN REVISAR / SIN PROBAR; pendiente revision de Claude.

Sin commit: .git es solo lectura en este entorno. Mensaje propuesto: fix: subir caminando al auto de mision sin espera fija (gta-reversed CarEnterExit.cpp 0x64F190).
