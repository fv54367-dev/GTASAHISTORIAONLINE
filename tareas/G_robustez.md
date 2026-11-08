# Tarea G — Robustez y experiencia de usuario

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (cliente `client/src`, server `server/src`, paquetes `shared/network`).
Antes de cada punto, INVESTIGÁ si ya existe (este repo ya tiene mucho). Si ya está hecho, no lo dupliques: decilo en la respuesta.

## Reglas
Solo dentro del repo (y `E:\juegos\gtasacoopnuevo\server\server-config.ini`). CRLF preservado, estilo existente, sin commit. Paquetes nuevos al final del enum. Cada punto con interruptor si cambia comportamiento visible (default encendido); apagado = como hoy. Textos al usuario en español rioplatense.

## Puntos
1. **Log del server a archivo** (`server-log-file = 1`): todo lo que el server imprime en consola (printf / `logger`) también va a `server\logs\server_AAAA-MM-DD.log` (append, con hora). Sin romper la consola.
2. **Validación de paquetes en el server** (`server/src/CPacketFactory.cpp`, `Receive`): tipo fuera de rango, tamaño que no coincide o deserialización fallida → descartar y registrar en el log. Si un mismo jugador manda más de 50 paquetes inválidos en 10 s → desconectarlo con motivo. Revisá también que los handlers con índices (asientos `seatid`, arrays de pasajeros, ids) validen rangos antes de indexar (`server/src/PacketHandlers/vehicles.cpp`: `m_pPlayers[seatid]` etc.); agregá los chequeos que falten.
3. **Reconexión automática del cliente** (`auto-reconnect = true` en `coopandreas.ini`): si se pierde la conexión con el server sin que el jugador haya salido (timeout / caída), reintentar cada 5 s durante 2 minutos mostrando "Conexión perdida, reintentando (n)..." en pantalla, y volver a entrar con el mismo nick y servidor (mirá `client/src/CNetwork.cpp`, `CNetworkThread`, `CLaunchManager` y cómo se conecta hoy). Al volver, la persistencia (`CPersistenceSync`) restaura el estado. Si hoy el cliente ya reintenta (hay un mensaje "Failed to connect. Retrying..."), extendé eso en vez de duplicarlo.
4. **Entrar tarde**: verificá que al conectarse un jugador el server le mande todas las entidades que ya existen (peds, autos, con su dueño, objetos de misión, blips estáticos, clima). Si falta algo, agregalo al handshake (`server/src/CNetwork.cpp`, `HandlePlayerConnected`).
5. **Mensajes claros**: en el chat de todos, "<nick> se conectó", "<nick> se desconectó (<motivo>)", "<nick> es el nuevo host" cuando cambia el host. Si existen en inglés, traducilos.

## Verificación
`xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`). Después corré `E:\juegos\gtasacoopnuevo\tools\correr_testbot.bat`: tiene que seguir dando TODO PASS (si la validación nueva rompe el bot, el bug puede estar en el bot o en la validación: investigalo).

## Respuesta
≤12 líneas: por punto, qué existía y qué agregaste; resultado de compilación y testbot.
