# Tarea M_blips: blips de misión visibles para todos (auto, destino en radar)

Leé `E:\juegos\gtasacoopnuevo\tareas\COMUN_reglas.md` y `AUDIT_MISIONES_informe.md` (secciones B y E.17-18).

Síntoma: (a) al iniciar la misión aparece un auto para el 2.º jugador pero sin su flecha/blip; (b) al llegar al punto, el checkpoint rojo se ve en ambos pero falta el blip del minimapa.

Cambios:
1. `client/src/CNetworkEntityBlip.cpp` (~l.24-36): guardar el pedido de blip por entidad (vehicleid/pedid → color/tipo/escala) cuando la entidad todavía no existe en el cliente y aplicarlo cuando exista (en el stream-in de `CNetworkVehicle`/`CNetworkPed` o reintentando en un `Process` periódico), con limpieza al terminar la misión y al quitar el blip. Un pedido nuevo reemplaza al pendiente.
2. Blip de destino: extender `Coop.UpdateCheckpointForNetworkPlayer` (cliente `CNetworkCheckpoint.cpp` y el paquete en `shared/network/packets/`) para que, además de la zona resaltada, cree/borre en los no-dueños un blip de radar de coordenada (`CRadar::SetCoordBlip` o equivalente del SDK) en la misma posición, y lo elimine al borrar/terminar el checkpoint y al terminar la misión. No agregar `Blip.AddForCoord` a `syncedOpcodes`.
3. Que los handles de blips propios del dueño no choquen con los remotos (cada cliente guarda sus handles locales).

Criterio: compila client y server; diff acotado a blips/checkpoint + el header del paquete si se amplía (campos nuevos al final, compatibles).
