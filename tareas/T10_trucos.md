# Tarea T10_trucos: "los trucos a veces se ven que se activan y a veces no"
Leé `tareas\COMUN_reglas.md`. Archivos: `client/src/CCheatSync.cpp`, `client/src/UI/CCheatMenu.cpp`, `client/src/PacketHandlers/world.cpp`, `system.cpp` y gta-reversed `Cheat.cpp`.

Investigá causas reales de que un truco no se aplique o no se vea, tanto en el menú F8 como tecleado, en local y en los demás clientes. Sospecha concreta: `CCheatSync::HandlePacket` llama `Snapshot()` y pisa TODOS los estados: un truco activado localmente antes del `Process` de ese frame nunca se envía (corregilo actualizando solo el índice recibido). Revisá también: orden de `Process`, trucos con función que no alternan su slot o se apagan entre sí (eco o desincronización), `SyncCurrentState`, y que `RunCheat` no falle callado (por ejemplo por estar en un vehículo o por modelos sin cargar en los spawns). Corregí solo lo que puedas demostrar con el código; lo que no, listalo en el resumen indicando qué dato haría falta del jugador. No sincronices trucos marcados como "por jugador".

## Aceptación
Compila el client. Diff acotado. Resumen ≤12 líneas.
