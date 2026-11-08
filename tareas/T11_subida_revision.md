# Tarea T11_subida_revision: hallazgos de la revisión de 725edd5
Leé `tareas\COMUN_reglas.md`. Archivo `client/src/PacketHandlers/scripts.cpp` (`ProcessWalkingBoarding`, `ClearPendingBoarding`, handler `MISSION_SCRIPTED_EXIT`).

1. `CLEAR_CHAR_TASKS` solo si la tarea activa sigue siendo la subida como pasajero (buscá el task correcto en gta-reversed, `TaskComplexEnterCarAsPassengerTimed`). Si otra tarea la reemplazó, dejá de seguir sin limpiar nada. Si el jugador murió, pasó a individual o se desconectó, dejá de seguir.
2. Reemplazá `GetTickCount` por el reloj del juego (`CTimer::m_snTimeInMilliseconds`), el mismo del timer nativo.
3. Si llega la orden de bajar (`MISSION_SCRIPTED_EXIT`) o se llama a `ClearPendingBoarding` mientras camina hacia el auto, cancelá también la tarea nativa (con la condición del punto 1).

## Aceptación
Compila el client. Diff acotado. Resumen ≤6 líneas.
