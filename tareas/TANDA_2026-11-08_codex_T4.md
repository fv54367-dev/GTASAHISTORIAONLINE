# T4 - bajada por guion (Codex, 2026-11-08)
Objetivo: ejecutar T4_bajada despues de T3. SIN REVISAR / SIN PROBAR.
Archivos: client/src/CMissionSyncRules.cpp, client/src/PacketHandlers/scripts.cpp,
client/src/CConfigLoader.cpp y .h, server/src/PacketHandlers/scripts.cpp,
shared/network/packets/scripts.h, shared/network/packet_types.h,
ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md, tareas/TANDA_2026-11-08b.md y esta tanda.
Protocolo: Codex unico responsable; paquete al final. Conserva 0.4.17-alpha ya subida por T1 en esta tanda, segun T4.
Restricciones: CRLF, sin SCM/dist/instalacion/juego. Aceptacion: client/server/testbot compilan; resumen <=10 lineas.

## Critica previa y casos borde
- 2-4 jugadores, cada uno sale de SU vehiculo, incluso lejos u otro interior; no mover por una salida de NPC ni manual.
- Solo historia sincronizada de autoridad, CJ local y fuera de ejecucion de opcodes de red. Individual/tardios/otros scripts excluidos.
- Cancelar subida pendiente de T3 incluso si el invitado ya esta a pie; de otro modo puede subir despues de la salida.
- Sin salidas pendientes: evento fiable y ordenado en SCRIPT antes del rule-teleport de WARP. Fin/fallo/abandono/muerte/desconexion se validan al recibir.
- WARP limpia tareas y vehiculo nativamente antes del teleport existente; no usar coordenadas del auto ni inventar asientos.
- Scripts originales y coop aplican la misma orden sobre CJ. Interruptor apagado conserva los caminos anteriores.

Referencia: gta-reversed eScriptCommands.h (0362, 05CD, 0622, 0633), CharacterCommands.cpp:1988 (FlushImmediately(true) antes de Teleport).
Estado: en implementacion.

Resultado: implementado. Client OK (22.578 s; retoque de validacion del receptor recompilado y enlazado OK), server OK (7.297 s), testbot OK (2.469 s). Paquete MISSION_SCRIPTED_EXIT al final, version 0.4.17-alpha de T1 conservada segun T4. Se verifica autoridad presente en receptor y m_bOnMission del emisor en server. CRLF y git diff --check OK. Sin instalar ni ejecutar juego; SIN REVISAR / SIN PROBAR, pendiente Claude y casos de TESTEAR_HOY.md.

Commit pendiente: git add fallo al crear .git/index.lock (Permission denied); no se puede escribir .git en este entorno. Mensaje propuesto: feat: bajar participantes cuando el guion baja a CJ (gta-reversed CharacterCommands.cpp:1988).

Verificacion final: xmake build -r client OK (36.953 s), sin errores. Documentacion de pruebas e interruptor actualizada.
