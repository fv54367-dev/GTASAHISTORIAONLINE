# Tarea B3 — Bot de prueba del server (testbot)

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server`. Server ENet en `server/src`, paquetes en `shared/network`. El cliente real (`client/src/CNetwork.cpp`, `CPacketFactory`) es una DLL dentro del juego y no se puede usar acá; el bot reimplementa lo mínimo con ENet + `shared/`.

## Objetivo
Un ejecutable de consola `testbot.exe` (target nuevo `testbot` en `xmake.lua`, carpeta `tools/testbot/`) que se conecte a un server local como 1 o 2 jugadores falsos y verifique automáticamente el traspaso de NPCs que implementó el server (handlers `PED_RELEASE` en `server/src/PacketHandlers/peds.cpp`, desconexión en `server/src/CNetwork.cpp`). Imprime `PASS`/`FAIL` por escenario y sale con código 0 si todo pasa.

## Reglas
- Solo escribir dentro del repo. No modificar `server/` ni `client/` (si el server tiene un bug, describilo en la respuesta en vez de arreglarlo). Agregar el target en `xmake.lua` imitando el target `server` (mismas dependencias de ENet/shared que use).
- No abrir el juego. Cerrar todos los procesos que abras.

## Pasos
1. Estudiá el handshake: qué paquetes manda el cliente al conectar (`client/src/CNetwork.cpp`, buscá `PlayerConnected`, versión `COOPANDREAS_VERSION`, nick) y cómo los valida el server (`server/src/CNetwork.cpp` `HandlePlayerConnected`, `ReceivePacketNoAuth_ENet`). Cómo se serializa un paquete (`shared/network/packet.h`, `server/src/CPacketFactory.cpp`).
2. Bot = conexión ENet + handshake + función para mandar `PLAYER_ONFOOT_UPDATE` con una posición (el server la usa para elegir candidatos) + registro de paquetes recibidos (`ASSIGN_PED`, `PED_REMOVE`, `PED_SPAWN`).
3. Escenarios (cada uno con server fresco o ids nuevos):
   a. A y B conectados, ambos en (0,0,3). A manda `PED_SPAWN` de un ped ambiente (createdBy random, modelo civil válido p.ej. 7) en (5,0,3) → B debe recibir `PED_SPAWN`. A manda `PED_RELEASE` reason 0 → **B recibe `ASSIGN_PED` con syncing=true y takeover=true**.
   b. Igual que (a) pero B está a 1000 m → **todos reciben `PED_REMOVE`**.
   c. A crea un ped, B cerca; A se desconecta → **B recibe `ASSIGN_PED`** (no `PED_REMOVE`).
   d. Con `handover = 0` en la config del server: `PED_RELEASE` se comporta como `PED_REMOVE` (todos reciben `PED_REMOVE`).
4. Script `E:\juegos\gtasacoopnuevo\tools\correr_testbot.bat`: copia `server.exe` compilado a `E:\juegos\gtasacoopnuevo\_testserver\` con un `server-config.ini` en otro puerto (p.ej. 6799, `handover = 1`), lo arranca, corre `testbot.exe 127.0.0.1 6799`, y lo cierra. El escenario (d) arranca otra instancia con `handover = 0`.
5. Compilá (`xmake build testbot`, `xmake build server`) y corré el .bat. Iterá hasta que los escenarios pasen o hasta identificar claramente un bug del server.

## Respuesta
≤12 líneas: resultado de cada escenario (PASS/FAIL) y, si algo falla, archivo:línea del server y causa probable.
