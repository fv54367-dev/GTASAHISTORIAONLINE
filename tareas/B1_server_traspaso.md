# Tarea B1 — Server: posiciones + traspaso de NPCs/autos (SOLO server y shared)

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (mod coop de GTA SA; server ENet en `server/src`, paquetes compartidos en `shared/network`).
Diseño completo: `E:\juegos\gtasacoopnuevo\docs\DISENO_BCD_POBLACION.md`, sección "B) Traspaso". Leela entera antes de empezar.

## Reglas
- Escribí SOLO dentro de `E:\juegos\gtasacoopnuevo\coopandreas-server`. No toques `client/` en esta tarea (otra tarea lo hace), salvo que un cambio en `shared/` rompa la compilación del cliente: en ese caso arreglá lo mínimo.
- Muchos archivos usan CRLF: conservá los finales de línea de cada archivo.
- Seguí el estilo existente (`PACKET_HANDLER`, `Packets::Peds::...`, miembros `m_`, `GetPacketFactory().Send/SendToAll`).
- Paquetes nuevos SIEMPRE al final del enum de `shared/network/packet_types.h`.
- Al agregar campos a un struct de paquete existente, agregalos AL FINAL del struct.
- No hagas commit. No borres archivos.

## Qué implementar
1. **El server guarda dónde está cada jugador.** En `server/src/CNetworkPlayer.h`: `CVector m_vecPos{}; uint8_t m_nAreaCode = 0; uint32_t m_nPosTime = 0;` (ms, usá el reloj que ya use el server; mirá `CServerTime`). Actualizalos en el handler de `PLAYER_ONFOOT_UPDATE` (`server/src/PacketHandlers/players.cpp`), en `VEHICLE_DRIVER_UPDATE` (pos del auto) y en `VEHICLE_PASSENGER_UPDATE` (pos del `CNetworkVehicle` del jugador) en `server/src/PacketHandlers/vehicles.cpp`. Un jugador sin update hace más de 5 s no es candidato.
2. **Datos por entidad** en `server/src/CNetworkPed.h` y `CNetworkVehicle.h`: `uint8_t m_nAreaCode = 0;` (el área del syncer cuando se creó), `uint32_t m_nLastHandoverTime = 0;`, `std::vector<CNetworkPlayer*> m_vTried;`. Mantené `m_vecPos` del ped actualizado también en `PED_DRIVER_UPDATE` / `PED_PASSENGER_UPDATE` si existen.
3. **Paquetes nuevos** (`shared/network/packet_types.h` + `shared/network/packets/peds.h` y `vehicles.h`, imitando los structs vecinos):
   - `PED_RELEASE { pedid; CVector pos; float heading; float health; uint8_t areaCode; uint8_t reason; }` con `reason`: 0 = lejos de mí (cull), 1 = rechazo (no lo pude crear).
   - `VEHICLE_RELEASE { vehicleid; CVector pos; uint8_t areaCode; uint8_t reason; }`.
   - A `AssignPedSyncer` y `AssignVehicleSyncer` agregales al final: `bool takeover; CVector pos; float heading;` (takeover=true significa "te lo paso porque el dueño anterior lo soltó; crealo en pos si no lo tenés").
4. **Handler `PED_RELEASE` en el server** (`server/src/PacketHandlers/peds.cpp`), solo si `sender == m_pSyncer` (si no, ignorar):
   - Si `handover` está apagado en la config → comportamiento de hoy: igual que recibir `PED_REMOVE` de ese jugador.
   - Guardar pos/área del paquete en el ped. Agregar el emisor a `m_vTried`.
   - Si algún jugador tiene el ped en `m_vPedClaims` → misma lógica que ya existe en el handler de `PED_REMOVE` (líneas ~76-110): asignar a ese.
   - Si no: candidato = jugador != emisor, no en `m_vTried`, con posición fresca (<5 s), misma área (`m_nAreaCode`), a menos de `handover-ped-radius` (default 100) del ped; el más cercano; empate → id menor.
   - Si el ped tuvo un traspaso hace menos de 5 s (`m_nLastHandoverTime`) → no traspasar: REMOVE.
   - Hay candidato: `m_pSyncer = candidato`, `m_nLastHandoverTime = ahora`, mandar `ASSIGN_PED_SYNCER` al candidato con `syncing=true`, `takeover=true`, pos y heading (mirá cómo se arma hoy ese paquete en el handler de `PED_REMOVE`). Si el candidato no tenía el ped, también mandale el `PED_SPAWN` como hace hoy el código de claims.
   - No hay candidato: mandar `PED_REMOVE` a TODOS (incluido el emisor), limpiar claims y borrar el ped (igual que `PED_REMOVE` hoy).
   - `reason == 1` (rechazo del candidato): mismo flujo (probar el siguiente candidato o REMOVE).
5. **Handler `VEHICLE_RELEASE`** (`server/src/PacketHandlers/vehicles.cpp`): igual que el de peds con `handover-vehicle-radius` (default 200). Nunca traspasar un auto con un jugador adentro (`m_pPlayers`): en ese caso ignorar el release (el conductor jugador sigue siendo el dueño). Al traspasar un auto, los peds cuyo syncer era el emisor y que estén a menos de 6 m del auto (ocupantes) pasan al MISMO candidato (ASSIGN para cada uno).
6. **Desconexión** (`server/src/CNetwork.cpp`, `HandlePlayerDisconnected`, donde hoy llama a `RemoveAllHostedAndNotify`): si `handover` está prendido, para cada ped/auto del que se va intentar el traspaso con el mismo criterio (usando la última posición conocida de la entidad); los que no tienen candidato → REMOVE como hoy. Con `handover` apagado, exactamente como hoy. Ojo: el jugador que se va no puede ser candidato y hay que limpiarlo de `m_vTried`/claims antes de borrarlo (no dejar punteros colgando).
7. **Config** (`server/src/ConfigManager.cpp/.h` y `E:\juegos\gtasacoopnuevo\server\server-config.ini`): `handover` (default 1), `handover-ped-radius` (100), `handover-vehicle-radius` (200). Mirá cómo se leen las claves existentes (`sim-latency-ms`, `test-commands`).
8. **Versión de protocolo:** subí la versión en `shared/config.h` (`COOPANDREAS_VERSION`, p.ej. a `"0.4.0-alpha"`) y verificá dónde se compara (buscá `COOPANDREAS_VERSION` / `semver`) para que un cliente viejo y un server nuevo se rechacen con el mensaje de versión.

## Verificación obligatoria
Desde `E:\juegos\gtasacoopnuevo\coopandreas-server` corré `xmake build server` y `xmake build client` (si alguno tarda ~1 s, `xmake build -r server`). Los dos tienen que compilar sin errores. Si hay errores, arreglalos.

## Respuesta
Respondé con un resumen de ≤12 líneas: archivos tocados, decisiones que tomaste, y resultado de las dos compilaciones.
