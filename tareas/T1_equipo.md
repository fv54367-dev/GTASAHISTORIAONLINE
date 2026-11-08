# Tarea T1_equipo: las armas/objetos que la misión le da a CJ, también a cada jugador de la misión

Leé primero `tareas\COMUN_reglas.md`, `tareas\TANDA_2026-11-08b.md` (casos borde) y el punto 6 de `tareas\TANDA_2026-11-08b_informe.md`.

## Problema
Con los scripts originales, `GIVE_WEAPON_TO_CHAR($scplayer, ...)` (p.ej. el spray de Tagging Up Turf, `scm/scripts/SWEET1.txt:185-186`; la pistola de `SWEET2.txt:1341`) se replica al **ped de red del host** en el invitado (`client/src/COpCodeSync.cpp:139`, `:823`, `:1246-1255`), no al jugador del invitado. El invitado se queda sin spray.

## Cambio
1. En la autoridad, cuando una misión de historia sincronizada (mismas validaciones que `FilterCompareFlag` en `client/src/CMissionSyncRules.cpp`) ejecuta `GIVE_WEAPON_TO_CHAR` (0x01B2) **sobre el ped del jugador local** (`ScriptParams[0] == CPools::GetPedRef(FindPlayerPed(0))`), avisar a cada jugador de la misión (`CCoopMission::ShouldIncludeNetworkPlayer`) para que el juego de cada uno se dé esa arma con esa munición a su propio jugador. Si además el script hace `SET_CURRENT_CHAR_WEAPON` (0x01B9) sobre CJ con esa arma, que el invitado también la equipe.
2. Engancharlo donde ya se observan los comandos ejecutados por la autoridad (ver cómo `CMissionSyncRules` detecta 0x00A1/0x036A en `OnCommandExecuted` o similar, ~l.390-410) y no con un hook nuevo si se puede evitar.
3. Envío: reusar un paquete existente si hay uno que sirva (mirá `client/src/CChatCommands.cpp:217`, que ya da un arma desde un paquete, y `shared/network/packets/`). Si hay que crear uno, seguir el orden de AGENTS.md (packet_types.h → packets/<area>.h → handlers cliente y server), el server lo reenvía solo a quien `CanReceiveMissionPacket` (`server/src/CCoopMission.cpp:109`) y se sube la versión de protocolo en `shared/config.h`.
4. En el receptor: `CPed::GiveWeapon` del jugador local (`FindPlayerPed(0)`), y descartar si el receptor está en individual o no está en la misión (igual que los demás paquetes de misión). Nada de re-entregar al reconectar.
5. Interruptor `mission-player-equipment` (cliente, `CConfigLoader` .h/.cpp, default true, igual que `mission-wait-same-place`). Apagado = como hoy.

## No hacer
- No dar armas que el script le da a NPC. No comparar inventarios. No tocar `scm/`.
- No quitar la réplica actual al ped de red del host (es la visual).

## Aceptación
Compilan client y server. `git diff --stat` acotado. Resumen ≤10 líneas, incluido si cambiaste el protocolo.
