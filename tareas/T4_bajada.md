# Tarea T4_bajada: cuando el script baja al host del auto, los invitados también se bajan del suyo

Leé primero `tareas\COMUN_reglas.md`, `tareas\TANDA_2026-11-08b.md` (casos borde) y el punto 4 de `tareas\TANDA_2026-11-08b_informe.md`. Hacela DESPUÉS de T3_subida (mismo archivo).

## Problema
En las escenas con guion el script baja a CJ: `Task.LeaveCar` (`scm/scripts/SWEET1.txt:743`, `INTRO2.txt:2471`), `WarpFromCarToCoord` (`SWEET3.txt:931`). Hoy se replica al ped de red del host (`COpCodeSync.cpp:185/188/298/206`, mapeo `:823/:1246`), pero el invitado sigue sentado en su auto (o de pasajero en el del host).

## Cambio
1. En la autoridad, misión de historia sincronizada (validaciones de `FilterCompareFlag`), cuando se ejecuta sobre el ped del jugador local uno de: `TASK_LEAVE_CAR`, `TASK_LEAVE_ANY_CAR`, `TASK_LEAVE_CAR_IMMEDIATELY`, `WARP_CHAR_FROM_CAR_TO_COORD` (números en `_refs\gta-reversed\source\game_sa\Enums\eScriptCommands.h`), avisar a los jugadores de la misión (`ShouldIncludeNetworkPlayer`).
2. Cada receptor que esté en un vehículo hace la salida nativa de su propio vehículo: animada para TASK_LEAVE_* (`Command<TASK_LEAVE_ANY_CAR>` sobre su ped) e inmediata para LEAVE_IMMEDIATELY/WARP (semántica de `_refs\gta-reversed\source\game_sa\Scripts\Commands\CharacterCommands.cpp:~1988`). Para WARP: el rule-teleport existente (0x0362) ya los acerca al host; asegurate de que primero salgan del vehículo (hoy el receptor usa `Teleport` sin la limpieza del WARP, `PacketHandlers/scripts.cpp:~243`).
3. Solo por estos comandos sobre CJ. No por NPC que bajan, no porque el host baje a mano (sin script).
4. Reusar paquete/envío de T3 o de `CCommandPutNetworkPlayersInCar` si sirve; si creás paquete, protocolo según AGENTS.md y versión en `shared/config.h` (si T1/T3 ya la subieron en esta tanda, no subirla otra vez).
5. Log `rule-scripted-exit opcode=..`. Interruptor `mission-scripted-exit` (cliente, `CConfigLoader`, default true).

## Casos borde
- Invitado ya a pie → nada. Invitado manejando su copia lejos → baja igual (la escena es de todos).
- Escena cancelada / desconexión → nada pendiente.

## Aceptación
Compilan client y server. Resumen ≤10 líneas.
