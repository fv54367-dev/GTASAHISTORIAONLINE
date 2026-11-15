# TANDA 2026-11-15 — Claude — PLAN_COOP (rama `plan/coop-venice`)

Objetivo: ejecutar `tareas/PLAN_COOP.md` en una rama aparte (pedido del dueño: "trabajá esto sobre otra rama"). `main` no se toca.
Worktree: `E:\juegos\gtasacoopnuevo\wt-venice`. Un fix por commit, cada uno con interruptor (apagado = comportamiento anterior).

## Fase 0 (hecha)
- F0.1 `.ignore` / `.rgignore` en la raíz con `_refs/`. No hay GTA V en el disco del proyecto: queda anotado.
- F0.2 `_refs\INDICE_REF.md`; F0.3 `_refs\digests\README.md`; F0.4 `CLAUDE.md` > "Consulta de referencias"; F0.5 `AGENTS.md` > política de copia.
- F0.6 inventario: `sa_gtasrc` SÍ tiene netcode (`gamenet.cpp`, `netgames.cpp`, ganchos en `Ped/Automobile/PlayerPed/Game.cpp`). No tiene `Streaming.cpp` (para F3B se usa gta-reversed). La puerta de Fase B no cambia.
- Desfase de versión: `ESTADO.md` decía 0.4.54, `shared/config.h` 0.4.55 → corregido.
- Criterio F0: Grep (ripgrep) desde la raíz no devuelve nada de `_refs` (comprobado con `CGameNet::PreProcessServer`). `rg` no está en el PATH de Git Bash.

## Fase A (archivos por fix)
- F1 blips: `client/src/CMirrorBlips.cpp/.h`, `client/src/CConfigLoader.*`, `INTERRUPTORES.md`.
- F2 blend: `client/src/CNetworkPed.cpp`, `client/src/CNetworkAnimQueue.cpp`, `client/src/CConfigLoader.*`.
- F5 conductor: `server/src/PacketHandlers/vehicles.cpp`, `server/src/CServerConfig*` (si hace falta interruptor).
- F3A señal: `client/src/PacketHandlers/vehicles.cpp`, `client/src/CNetworkVehicle.cpp`, `server/src/PacketHandlers/vehicles.cpp`.
- F9 detector: archivos nuevos `client/src/CDivergenceCheck.*`, `server/src/CDivergenceCheck.*`, paquete nuevo al final de `packet_types.h`.

## Casos borde
- 3-4 jugadores: blips/hash se comparan por par dueño-copia; el server compara contra el syncer de cada entidad, no contra el host.
- Uno en individual (F1): sus blips de misión propia no son espejo; el borrado de fin de misión solo toca `ms_mirrored`.
- Desconexión a mitad: el traspaso cambia el syncer; F5 sigue aceptando al nuevo conductor si el asiento está libre.
- Interior / otra punta del mapa: el espejo de animación ya corta a 70 m; F2 retoma con fundido al volver.
- Interruptor apagado: cada fix vuelve exactamente al código anterior.

## Límite de esta tanda
Las IAs no juegan (AGENTS.md) y el dueño pidió no abrir los GTA: los criterios de aceptación del plan (sección 10) quedan
para que los corra el dueño. Fase B depende de que Fase A cumpla sus criterios (y del detector F9): no se arranca sin eso.
