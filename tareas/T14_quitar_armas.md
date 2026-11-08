# Tarea T14_quitar_armas: la misión también le saca el arma al invitado
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`. Continúa T1 (`OnPlayerEquipment` en `client/src/CMissionSyncRules.cpp`, handler `MISSION_PLAYER_EQUIPMENT` en `client/src/PacketHandlers/scripts.cpp`).

## Problema (probado en juego)
Tagging Up Turf (SWEET1): al empezar la misión da spray con 30000; al terminar, el original hace `REMOVE_WEAPON_FROM_CHAR` (0x0555) sobre `$scplayer` y da 1000 (confirmado en `main.scm` original: `55 05 / 02 0C 00 / 04 29`, char y después arma). Hoy solo se replican 0x01B2 y 0x01B9: el invitado se queda con 30000 + 1000, o sea, casi infinito.

## Cambio
Replicá también 0x0555 con el mismo filtro de `OnPlayerEquipment` (mismo interruptor `mission-player-equipment`), en orden con los otros envíos. Parámetros: `ScriptParams[0]` char, `[1]` arma. Agregá a `Packets::Scripts::MissionPlayerEquipment` un campo para distinguir la acción, o reutilizá los existentes si queda claro; protocolo sigue 0.4.17, sin subir la versión. El receptor saca solo ESA arma con la función nativa (`CPed::ClearWeapon` o la que use el comando; verificá en gta-reversed/plugin-sdk) y no toca otras armas. Si no la tiene, nada. **No** repliques `REMOVE_ALL_CHAR_WEAPONS`. Log `rule-equipment ... remove=1` y `rx-equipment ... remove=1`.

## Casos borde
Invitado en individual, tarde o desconectado: nada. Arma que el invitado tenía de antes: se le saca igual que al host, porque el script la saca en ese slot.

## Aceptación
Compilan client y server. Diff acotado + `TESTEAR_HOY.md` en lenguaje simple. No instales ni toques los GTA. Resumen ≤6 líneas.
