# Tarea E — Host que se va + guardado central + consola del server

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (cliente `client/src`, server `server/src`, paquetes `shared/network`).
Contexto: cada cliente corre su propio `main.scm`; una misión coop corre en el juego del host y se replica con opcodes sincronizados (`client/src/COpCodeSync.cpp`). El server marca host al primer jugador (`server/src/CNetworkPlayerManager.cpp` `AssignHostToFirstPlayer`) y reenvía `ON_MISSION_FLAG_SYNC` solo del host (`server/src/PacketHandlers/scripts.cpp`). Persistencia por jugador: `server/src/CPersistence.cpp` (`server\saves\<nick>.bin`) + `client/src/CPersistenceSync.cpp`. Historia: `server/src/CStorySave.cpp` y `client/src/CStorySync.cpp` (verificá si siguen activos: un commit `c1b535a` revirtió parte de esto).

## Reglas
- Solo dentro del repo (y `E:\juegos\gtasacoopnuevo\server\server-config.ini`). CRLF preservado, estilo existente, sin commit. Paquetes nuevos al final del enum.
- Interruptores en `server-config.ini` / `coopandreas.ini` con defaults indicados; apagados = como hoy.
- Dinero y estrellas: SIEMPRE por jugador (no sincronizar).

## 1. Host que se va a mitad de misión (`host-leave-abort`, server, default 1)
- El server recuerda si el host tiene una misión coop activa (a partir de `ON_MISSION_FLAG_SYNC`, mirá qué trae el paquete).
- Si el host se desconecta con misión activa: antes de asignar el nuevo host, mandar a todos un paquete nuevo `MISSION_ABORTED { reason }`.
- Cliente al recibirlo: limpiar el estado de misión coop que dejó el host en este juego (flag de "en misión", checkpoints/blips/textos de red: buscá `CNetworkCheckpoint`, `CNetworkEntityBlip`, `CNetworkStaticBlip`, `ClearAllEntityBlipsForNetworkPlayer`), y mostrar en pantalla y en el chat: "El host se desconectó: misión cancelada." Los NPCs/autos de misión del host ya se borran en el server al desconectarse (no traspasarlos).
- El nuevo host recibe además un mensaje: "Ahora sos el host."
- Todos reciben en el chat quién es el nuevo host (si ya existe algo así, reutilizalo).

## 2. Guardado central
- Comando de chat `/guardar` (ver `client/src/CChatCommands.cpp`): pide al server que fuerce el guardado de la persistencia de TODOS los jugadores ya (el server pide a cada cliente su estado actual con un paquete nuevo o reutiliza el envío periódico de `CPersistenceSync`, y escribe los `.bin`). Si la sincronización de historia (`CStorySync`/`CStorySave`) está activa, el host además sube su partida. Responder en el chat "Partida guardada en el server." cuando termine (o el error).
- Guardado automático cada `autosave-minutes` (server, default 10; 0 = apagado) y cuando el host termina una misión (flag de misión pasa de activo a inactivo).
- Copias de seguridad: antes de sobrescribir `server\saves\<archivo>`, rotar `.1` … `.5` (máx. 5 copias por archivo). Interruptor `save-backups` (default 5; 0 = sin copias).

## 3. Consola del server
Un hilo que lea la entrada estándar del server (sin bloquear el loop de red; pasá los comandos al loop con una cola protegida por mutex) con comandos: `help`, `status` (jugadores, host, misión activa, entidades ped/auto, uptime), `players` (id, nick, ping, posición), `save` (igual que `/guardar`), `say <texto>` (mensaje de chat del server a todos), `kick <id>`. Si `stdin` no es una consola (server lanzado sin consola), el hilo termina sin errores.

## Verificación
`xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).

## Respuesta
≤15 líneas: qué hiciste por punto, cómo funciona hoy la historia/persistencia (activo o no), TODOs, compilación.
