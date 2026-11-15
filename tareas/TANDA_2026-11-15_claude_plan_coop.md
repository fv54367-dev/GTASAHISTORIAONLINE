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

## Segunda pasada (el dueño: "S6 y F5 no hagas lo incorrecto y seguí con lo demás")
Salteados por decisión del dueño: F1.2-F1.6 y F5. Todo lo de abajo compilado (cliente, server, testbot), testbot TODO PASS, SIN PROBAR en juego.
- **F2** `npc-anim-blend-smooth`: fundido al peso recibido en el hueco entre conjuntos (0,05-0,25 s); acciones de una vez que arrancan en la copia, secas; la cola de anim opcodes no duplica.
- **F3A** `vehicle-copy-log`: líneas `veh-copy reason=...` en mirror.log (solo registra).
- **F9** `divergence-check` (cliente y server, protocolo **0.4.56**): reporte cada 500 ms, comparación en el server contra el syncer, `server\logs\divergence.log`. Versión chica: sin replay ni grabación de controles (SA no es determinista), sin variables de misión (el invitado no corre el script: difieren por diseño), sin estado de tareas (la copia corre otras tareas por diseño).
- **F4** `npc-script-puppet` (cliente) + `script-ped-keep-syncer` (server): copia de NPC de misión alimentada por el espejo sin tarea de arma propia; `PED_TAKE_HOST` no le saca un ped de misión a la autoridad del script. Digests: `_refs\digests\sa_gtasrc_autoridad.md`, `sa_gtasrc_ghosting.md`.
- **Desvío de F4.2:** el plan pedía apagar también el espejo de animación en esas copias; así no queda ningún escritor de animación (vuelve a deslizarse, el problema que T49 arregló). Se dejó el espejo como único escritor, igual que el plan medido de `ESTADO.md` (bug 6). Lo que falta de ese plan (bloquear las animaciones de giro propias con un gancho en `BlendAnimation`) no se hizo.
- **F4.3 no hecho:** `AssignHost` comentado le daba a TODOS los NPC una tarea de pasear (`GetWanderTaskByPedType`) al volverse host: rompería los NPC de misión, lo contrario de F4.
- **F3B no hecho:** el modelo marcado borrable no deja invisible una copia viva (el streaming no descarga un DFF con `m_nRefCount > 0`, digest ghosting); no hay "ghost sin promover" en el código (ghost = copia sin colisión; las lejanas ya entran al acercarse). Esperar logs F3A.
- **F6 no hecho:** lo de "barco anclado con gas y timón en 0" ya lo cubre `remote-boat-sync` (14-11, sin probar); el respaldo a `CAutomobile` solo toma `VEHICLE_AUTOMOBILE` (los tipos sin uso FHELI/FPLANE no aparecen). Pasar barcos/aviones a cinemáticos es rediseño sin evidencia: esperar la prueba de `remote-boat-sync` y F9.
- **F7 no hecho:** las posiciones viajan con 1 mm; redondear el valor propio del emisor solo sirve en lockstep determinista, que esto no es (sección 3 del plan), y movería la física del dueño.
- **F8 ya cumplido:** ningún handle de `CPools` viaja: los opcodes traducen a `entityid_t` (`COpCodeSync.cpp:766-819`), objetos con id propio (`CObjectSync`); `hostHandle` de blips/pickups es solo clave de identidad.
- **F10 no hecho:** el plan lo condiciona a A y B probadas.

## Límite de esta tanda
Las IAs no juegan (AGENTS.md) y el dueño pidió no abrir los GTA: los criterios de aceptación del plan (sección 10) quedan
para que los corra el dueño. Fase B depende de que Fase A cumpla sus criterios (y del detector F9): no se arranca sin eso.
