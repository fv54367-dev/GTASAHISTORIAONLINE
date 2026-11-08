# Tarea T5_area_teleport: el teletransporte de misión no deja al invitado en el interior equivocado
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`.

## Problema (leído en vivo)
En Ryder, el host sale último de la peluquería; la misión lo mueve afuera (`Streaming.SetAreaVisible(0)` y `Char.SetCoordinates`). `rule-teleport` manda `TELEPORT_PLAYER_SCRIPTED` y el invitado, ya afuera, ejecuta `ApplyAuthorityArea` (`client/src/PacketHandlers/scripts.cpp:292`), que copia `pAuthority->m_pPed->m_nAreaCode`: esa copia todavía dice 2 porque el on-foot llega después. Log invitado `teleport-area from=0 to=2`; quedó con ped area=2 y `CGame::currArea`=0 y cae por el mapa.

## Cambio
1. Agregá al paquete `Packets::Scripts::TeleportPlayerScripted` (`shared/network/packets/scripts.h`) `unsigned char area`, serializado; el emisor (`CCommandTeleportPlayersToHostSafely.cpp:85`) manda `CGame::currArea` de la autoridad en ese momento. Revisá en `_refs\gta-reversed` qué hacen `SET_AREA_VISIBLE`/`SET_CHAR_AREA_VISIBLE`.
2. El receptor usa ese valor en vez de leer la copia. Mantené los pasos de limpieza al quedar en 0.
3. Red de seguridad para scripts que cambian el área varios frames después de mover al host: guardá la posición recibida y, unos 1200 ms después, si el área de la copia de la autoridad (ya actualizada) difiere de la local, aplicala y volvé a poner al invitado en esa posición para que no quede bajo el mapa. Sin pendientes colgados al desconectarse, morir o pasar a individual.
4. Log `teleport-area from= to= source=packet|recheck`.

## Aceptación
Compilan client y server. Diff acotado. Resumen ≤10 líneas.
