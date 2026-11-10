# Tanda 2026-11-10 sync visual de NPC

Sigue a `TANDA_2026-11-09_sync_dano.md` (daño confirmado en juego el 2026-11-10).

Decisión del dueño (2026-11-10): la copia que tarda 1 o 2 segundos en caer se acepta como está. No se retoma.

## T47: `npc-aim-sync`, la copia apunta y dispara (Claude a mano)
Síntoma: el invitado ve quieto al NPC que le dispara; solo levanta el arma al recargar y se ve el fogonazo.

Causa (gta-reversed `TaskSimpleUseGun.cpp`, `ControlGun` 0x61E040 y `ProcessPed` 0x62A380): la tarea de arma solo sigue viva si alguien le da una orden **cada frame** (`m_IsInControl`); en el dueño lo hace la IA del NPC. En la copia, `PED_ONFOOT` creaba la tarea y cada 50 ms le cambiaba el objetivo, sin darle órdenes: la tarea se terminaba sola y se volvía a crear. Y el disparo (`PED_SHOT_SYNC`) llamaba a `CWeapon::Fire` directo, sin pasar por la tarea, así que no había animación de disparo.

Cambio: la copia recuerda si su dueño apunta y a dónde. `CNetworkPedManager::Process` (cada frame) le da a la tarea la orden de apuntar, y la de disparar cuando llegó un `PED_SHOT_SYNC`. La bala de la tarea no sale (`CWeapon__Fire_Hook` ya la corta en las copias); la traza y el efecto siguen saliendo del paquete.

Archivos: `client/src/CNetworkPed.{h,cpp}`, `client/src/CNetworkPedManager.cpp`, `client/src/PacketHandlers/peds.cpp`, `client/src/CConfigLoader.{h,cpp}`, `INTERRUPTORES.md`, `TESTEAR_HOY.md`, `ESTADO.md`. Sin protocolo nuevo (sigue 0.4.21-alpha).

Casos borde:
- 3-4 jugadores: cada copia se anima sola con los mismos paquetes.
- NPC en vehículo (drive-by), muerto o subiendo a un auto: no se toca, queda como hoy.
- Dejan de llegar paquetes (lejos, fuera de rango): sin ped no hay nada que animar; al volver, el primer `PED_ONFOOT` corrige.
- Disparo que llega sin que la copia estuviera apuntando: apunta 400 ms para mostrar el tiro.
- Daño: no cambia; lo decide el dueño (T46).
- Interruptor `npc-aim-sync = false`: código anterior.

Aceptación: compila; en juego, prueba en `TESTEAR_HOY.md`.

## Estado
Compilado e instalado el 2026-11-10. SIN PROBAR en juego. Falta la revisión cruzada de Codex.
