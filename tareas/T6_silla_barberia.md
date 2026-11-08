# Tarea T6_silla_barberia: silla de peluquería, uno a la vez, también con scripts originales
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`.

## Problema
El "uno a la vez" solo existe en `scm/scripts/BARB.txt:315` (`Coop.IsAnyNetworkPlayerInArea3D`). Con el `main.scm` original no corre y dos jugadores se sientan a la vez y se bugean.

## Cambio
En `FilterCompareFlag` (`client/src/CMissionSyncRules.cpp`), solo con `CConfigLoader::ms_bVanillaScripts` y un interruptor nuevo `mission-shop-one-at-a-time` (default true, en `CConfigLoader`, documentado en `INTERRUPTORES.md`): si el script es la peluquería (nombre interno, comparar sin mayúsculas; verificalo) y el resultado es verdadero en el LOCATE del jugador sobre el marcador de la silla (`BARB.txt:310`; confirmá el opcode y los parámetros en `_refs\gta-reversed` y que `ScriptParams` los tenga), devolvé falso si otro jugador vivo, en el mismo interior, está en la caja 1.2 x 1.2 x 3.0 alrededor de ese punto: misma lógica que `CCommandIsAnyNetworkPlayerInArea3D.cpp`, reutilizala extrayendo una función. Ese script no es de misión y corre en cada cliente: no le apliques los filtros de autoridad ni el corte inicial que lo descarte. Chat una sola vez por espera, igual texto que `BARB.txt:320`. Si los dos pisan a la vez, los dos esperan como en `BARB.txt`. Log `rule-shop-wait`.

## Aceptación
Compila el client. Diff acotado + `INTERRUPTORES.md`. Resumen ≤10 líneas.
