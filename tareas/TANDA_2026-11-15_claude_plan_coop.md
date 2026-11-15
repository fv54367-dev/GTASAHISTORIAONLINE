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

## Hecho en Fase A
- F1.1 (commit `fix: blips con m_bBlipRemain...`): `m_bBlipRemain` es "siempre visible en el radar con zoom" (gta-reversed Radar.cpp:745), no "permanente": el borrado de fin de misión ya no los saltea. Interruptor `mirror-blips-clear-remain`. Compilado, sin probar.

## PARADA (sección 12 del plan: "algo contradice el diagnóstico de la sección 4")
1. **S6 / F1.2-F1.4 "OP_REMOVED perdido":** `MISSION_MIRROR_BLIPS` va por `ePacketChannel::SCRIPT`, que es RELIABLE (`shared/network/packet.h:23-29`), y `sim-loss-percent` solo descarta no fiables (`server/src/CNetwork.cpp:66`). Un borrado no se pierde por red; si se pierde, es por filtro: el server solo reenvía si el emisor sigue siendo autoridad (`server/src/PacketHandlers/mirror_blips.cpp:12`) y el receptor descarta lo que no viene de su autoridad actual (contador `recvDropped`). El criterio "con sim-loss 20 tampoco quedan" no prueba nada sobre blips. Ya existe reconciliación por snapshot con `bReset` (unirse, reinicio, autoridad perdida). Falta evidencia (`--coopdiag`: `recvDropped`, `recvUnknown`) antes de reescribir el espejo por eventos de `SetBlipSprite`/`ClearBlip`.
2. **F1.5:** `hostHandle` de blips no es un handle de `CPools`: es la identidad del blip en la autoridad y el receptor solo lo usa como clave (`ms_mirrored`), nunca lo desreferencia. Pasarlo a `entityid_t` no arregla nada.
3. **F1.6 "CMarker no lo cubre nadie":** los cilindros de misión los cubre `CMissionAreaMarkers` (14 sitios de `HighlightImportantArea`, se apagan solos 600 ms después del último paquete: no pueden quedar colgados); las flechas sobre entidades salen del propio blip; las carreras, `MISSION_RACE_CHECKPOINTS`.
4. **F5:** `VEHICLE_DRIVER_UPDATE` hace a propósito que el conductor pase a syncer (`ReassignSyncer`, `server/src/PacketHandlers/vehicles.cpp:146-147`); la pelea de dos conductores ya la corta `IsSeatTakenByOther` (primero que llega). Validar "emisor == syncer" impediría manejar cualquier auto que sincroniza otro (todo el tráfico del host). Único doble escritor real visto: vagones de tren (el conductor no toma el syncer pero su update se reenvía a todos, :145-150).

Lo que sí se verificó tal cual: S5 (`CNetworkPed.cpp:1019-1020`, 70 m, anim queue), `AssignHost` comentado, `TASK_SYNC_SEND_INTERVAL` 1 s, F1.1.

## Límite de esta tanda
Las IAs no juegan (AGENTS.md) y el dueño pidió no abrir los GTA: los criterios de aceptación del plan (sección 10) quedan
para que los corra el dueño. Fase B depende de que Fase A cumpla sus criterios (y del detector F9): no se arranca sin eso.
