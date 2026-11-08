# Tarea F1-server — Misión coop con dueño (server)

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (mod coop GTA SA: cliente `client/src`, server `server/src`, paquetes `shared/network`).
Diseño (LEER las secciones indicadas antes de tocar): `E:\juegos\gtasacoopnuevo\docs\DISENO_F_SECUNDARIAS.md`.
Reglas: solo dentro del repo; CRLF preservado; estilo existente; paquetes nuevos al FINAL del enum de `shared/network/packet_types.h` (y en su tabla de nombres si existe); sin commit. Interruptor de cliente/server `coop-side-missions` (default true): apagado = comportamiento de hoy.
Verificación obligatoria: `xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).
Respuesta: ≤12 líneas con qué hiciste, TODOs y compilación.

Implementá la sección **2.5** completa y los paquetes de la **2.2** (sin `MISSION_MARKERS_SNAPSHOT`): `server/src/CCoopMission.{h,cpp}` (estado, timeout de oferta 12 s en el tick del server, `IsScriptAuthority`, `IsParticipant`, `SendToParticipants`, `OnPlayerLeft` desde la desconexión en `CNetwork.cpp`), handlers en `server/src/PacketHandlers/coopmission.cpp` (OFFER/REPLY/LEAVE/END con las validaciones del diseño), y el cambio de `m_bIsHost` por `CCoopMission::IsScriptAuthority` en `scripts.cpp`, `blips.cpp`, `world.cpp`, `vehicles.cpp` según la lista (lo del host que se queda con el host está en la lista). OJO: puede existir ya un paquete `MISSION_ABORTED` y lógica de "host se va a mitad de misión" de otra tarea (E): integrala, no la dupliques (si la misión activa es coop con dueño, al irse el dueño manda `COOP_MISSION_STATE` con reason 4).
