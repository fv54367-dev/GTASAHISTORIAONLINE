# Tarea T3_subida: cuando el host queda en un auto con un NPC de la misión, los invitados van de pasajeros (o con copia)

Leé primero `tareas\COMUN_reglas.md`, `tareas\TANDA_2026-11-08b.md` (casos borde) y los puntos 3 y 5 de `tareas\TANDA_2026-11-08b_informe.md`.

## Regla (decidida por el usuario el 2026-11-08)
Durante una misión de historia sincronizada de la autoridad, cuando el jugador de la autoridad **queda dentro de un vehículo en el que hay al menos un ped de misión** (`m_nCreatedBy == PED_MISSION`, no jugador) — sea porque lo subió el script (Nines and AKs, `scm/scripts/SWEET2.txt:2637-2648` y el WARP de respaldo `:2792-2798`) o porque subió a mano —, cada jugador de la misión que esté **a pie** queda de pasajero en un asiento libre de ese vehículo. Los que no entran reciben una copia estacionada al lado con blip propio (Drive-Thru: el Greenwood ya lleva a Smoke, Sweet y Ryder, `SWEET3.txt:307-335`).
- Vehículo sin ped de misión adentro (la bici de Big Smoke, un auto vacío de misión) → no pasa nada, como hoy (decisión anterior, `CMissionSyncRules.cpp:~426` y TESTEAR_HOY).
- Una sola vez por subida: si el host baja y vuelve a subir al mismo vehículo se repite; no repetir cada frame.

## Cómo
1. Detectar el cambio en `CMissionSyncRules::Process()` (sondeo del estado del jugador local: antes a pie / ahora `bInVehicle` con `m_pVehicle`), con las mismas validaciones de misión que `FilterCompareFlag`. Contar NPC de misión entre `m_pDriver` y `m_apPassengers`. Si el script le dio un `TASK_ENTER_CAR_AS_PASSENGER` a un NPC que todavía camina hacia el auto (Smoke en SWEET2), esperar hasta ~3 s a que se siente antes de repartir, para no darle su asiento a un invitado; reservale el asiento si podés detectarlo (`CTaskComplexEnterCarAsPassenger`) y si no, simplemente esperá.
2. Repartir con lo que ya existe: `client/src/Commands/Commands/CCommandPutNetworkPlayersInCar.cpp` (reparto de asientos + envío dirigido, l.~92; copia estacionada `ParkCopiesNextTo` l.~175) y el receptor `client/src/PacketHandlers/scripts.cpp:~279-310` (ya tiene fallback de copia; si el auto remoto todavía no llegó, que espere un poco antes de decidir "lleno").
3. El rule-teleport actual (0x036A en `CMissionSyncRules.cpp:~397`) teletransporta a los invitados al host cuando el script lo mete en un auto: si esta regla reparte asientos, que ese teleport no se dispare para esa misma subida (no hacer las dos cosas).
4. Log `rule-boarding vehicle=<modelo> seats=<n> copies=<n>`.
5. Interruptor `mission-scripted-boarding` (cliente, `CConfigLoader`, default true). Apagado = como hoy.

## Casos borde
- 3 invitados y 2 asientos libres → 2 pasajeros + 1 copia.
- Invitado que ya maneja otro auto: se queda en el suyo (no arrastrarlo).
- Desconexión o fin de la misión con un reparto pendiente: cancelarlo.

## Aceptación
Compilan client y server. Resumen ≤10 líneas (decí si tocaste el protocolo).
