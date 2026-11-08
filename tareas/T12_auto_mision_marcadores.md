# Tarea T12_auto_mision_marcadores: el invitado que maneja el auto de misión también cumple los marcadores
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`. Continúa T8 (`FilterGuestCar`, `CanUseGuestCar`, `FindGuestInMissionCar` en `client/src/CMissionSyncRules.cpp`).

## Problema (probado en juego)
Ryder (INTRO2): el invitado maneja el Picador (2 asientos, Ryder y él); la misión avanza por `IS_CHAR_IN_CAR`, pero al llegar a la peluquería y al marcador final no cuenta hasta que sube el host. Las condiciones son `scm/scripts/INTRO2.txt:411-416` y `:2238-2243`: `Char.IsSittingInCar($scplayer, $ryder_car)` (0x0448) no está contemplado. Confirmado en el `main.scm` original.

## Cambio (mismas validaciones e interruptor `mission-any-player-in-car`)
1. `IS_CHAR_SITTING_IN_CAR` (0x0448) sobre el ped local se trata igual que 0x00DB (`IS_CHAR_IN_CAR`), también recordando el vehículo.
2. Con el auto recordado, sobre el ped local y resultado falso, evaluá con la posición del auto también: `LOCATE_CHAR_ANY_MEANS_2D/3D` y `LOCATE_STOPPED_CHAR_ANY_MEANS_2D/3D` (0x00EC, 0x00EF, 0x00FE, 0x0101), y los `IS_CHAR_(STOPPED_)IN_AREA_IN_CAR_2D/3D` y `IS_CHAR_(STOPPED_)IN_AREA_2D/3D` (confirmá números y orden de parámetros en `eScriptCommands.h` y gta-reversed). Las variantes contra otro char, auto u objeto, solo si son tan simples como las que ya están. Nada de `ON_FOOT`. No toques `IS_CHAR_IN_ANY_CAR`, `IS_CHAR_SITTING_IN_ANY_CAR` ni `IS_CHAR_IN_MODEL`.
3. El auto solo se recuerda a partir de 0x00DB/0x0448: sin ese paso previo, ningún LOCATE cambia.

## Casos borde
- Auditá de nuevo la lista `requiresHostCar`: buscá en `scm/scripts/*.txt` misiones donde, tras `IsSittingInCar`/`IsInCar`/`LocateAnyMeans` de `$scplayer`, el script lea el auto del jugador (`StoreCarIsIn*`, `GetCar...`), lo teletransporte con él, o donde el host deba estar cerca para que tenga sentido (persecuciones, carreras, escenas sin corte que lo usen). Agregalas a la lista y citá archivo:línea en el resumen. Ante la duda, excluir.
- Host muerto, invitado que baja antes del marcador o se desconecta: se olvida el auto (ya existe `ProcessGuestCar`).
- Dos invitados: cuenta el que esté en ese auto; sigue la espera de todos los invitados.
- Al llegar, la escena mueve al host con el script; no agregues teletransportes nuevos.
- Crítica previa: antes de codear, escribí en la tanda 3–5 líneas sobre qué podría romper esto.

## Aceptación
Compilan client y server. Diff acotado + `INTERRUPTORES.md`/`TESTEAR_HOY.md` en lenguaje simple. No instales ni toques los GTA. Resumen ≤10 líneas.
