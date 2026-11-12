# TANDA 2026-11-12 (noche) — Claude: abiertos de ESTADO.md

Objetivo: atacar los "Bugs abiertos" y "Qué sigue" de `ESTADO.md` y mejorar la sync visual (que lo que ve un jugador lo vea el otro). Escriben subagentes Sonnet, cada uno en su worktree; Claude revisa, mergea, sube versión de protocolo y corre el testbot.

## Puntos y archivos (nadie toca los archivos de otro punto)
- **A. NPC a pie sin saltos (protocolo 0.4.47):** `shared/network/packets/peds.h` (PedOnFoot: velocidad), `client/src/PacketHandlers/peds.cpp` (PED_ONFOOT), `client/src/CNetworkPedManager.cpp`, `client/src/CNetworkPed.*`, `client/src/CNetworkSmoothing.h`, `CConfigLoader.*` (interruptor `npc-velocity-sync`), `shared/config.h`.
- **B. Animaciones del jugador remoto (protocolo 0.4.48):** paquete nuevo al final de `packet_types.h` + `shared/network/packets/players.h`, `client/src/CPlayerAnimMirror.*` (nuevo), `client/src/PacketHandlers/players.cpp`, `server/src/PacketHandlers/players.cpp`, `CConfigLoader.*` (interruptor `player-anim-mirror`), registro en `Main.cpp`/`CCore.cpp` (una línea).
- **C. Telemetría de memoria/FPS y armas sin KEEP_IN_MEMORY:** `client/src/CUtil.cpp` (GiveWeaponByPacket), `client/src/CCrashLog.cpp` o `CPerfWatch.*` (nuevo), `CConfigLoader.*` (interruptores `perf-telemetry`, `weapon-model-release`).
- **D. Máquinas de misión fase 3 (Cop Wheels, cabrestante del Leviathan, grúa de Customs Fast Track):** `client/src/CMissionMachines.*`, `shared/network/packets/mission_machines.h` (si hace falta: protocolo lo integra Claude).
- **E. Spawn-watch (Claude):** `client/src/CSpawnWatch.cpp`.

`CConfigLoader.*`, `INTERRUPTORES.md`, `TESTEAR_HOY.md`, `ESTADO.md` y `shared/config.h` los tocan varios: en el merge Claude resuelve (cada uno agrega su bloque al final, sin reordenar).

## Restricciones
- CRLF en `.cpp/.h` (Python `newline=''`), nunca `sed -i`. Estilo del código vecino, comentarios en inglés cortos.
- Todo sistema nuevo con interruptor (apagado = comportamiento anterior) y documentado en `INTERRUPTORES.md`.
- gta-reversed (`E:\juegos\gtasacoopnuevo\_refs\gta-reversed`) para cada función/offset; citarlo en el commit.
- Un commit por punto, en español, prefijo `feat:/fix:/net:`.

## Casos borde (todos los puntos)
- 3–4 jugadores: nada debe asumir "el otro jugador"; todo por jugador/ped.
- F1 individual: la sync visual (A, B) sigue igual (es mundo, no misión); D solo en misión coop.
- Desconexión/muerte a mitad: B corta la animación de la copia; D libera la máquina/objeto.
- Interior u otra punta del mapa: B no aplica si la copia está en otra área o fuera de streaming.
- Cinemáticas: B no aplica durante cinemática ni a copias poseídas por `CScenePartner`/`CCutscenePartners`.
- Interruptor apagado: formato de red y comportamiento viejos.

## Hallazgo E (Claude, evidencia logs 2026-11-12)
Los `dup-ped` de la última sesión (J1: 122× modelo 106, 18× 280; J2: 47× 107, 34× 7) son todos `sync=1/1`: dos peds del MISMO cliente (grupos de pandilla y parejas de policías nativos), no duplicados entre clientes. `cop-watch` sin copias ni locales. No hay evidencia de duplicados coop en esa sesión; el log se cambia para marcar solo pares dueño/copia.
