# Tarea K_jack: que el robo de vehículo a un NPC se vea bien en los dos jugadores

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (C++ con CRLF: editar con Python `open(...,newline='')` preservando `\r\n`; nunca `sed -i`). No tocar `scm/`, no tocar `D:\GTA SERVER`. Compilar con `xmake build client` y `xmake build server` (si el build tarda ~1 s usá `-r`). No usar inline asm nuevo.

Base: `E:\juegos\gtasacoopnuevo\tareas\AUDIT_JACK_informe.md` (leelo entero primero; trae `archivo:línea`).

## Problema
Cuando un jugador le roba el auto a un NPC conductor, CJ hace la animación pero el NPC solo "aparece" afuera por un warp instantáneo, sin animación de ser arrastrado, y después camina como si nada (no huye ni pelea). Debe pasar igual en los dos sentidos (robando el jugador 1 o el 2) y verse igual en ambos clientes.

## Cambios (en este orden; cada uno chico y compilable)
1. **C1 (`client/src/PacketHandlers/peds.cpp` ~l.213-226):** en el handler de `PED_ONFOOT`, si el ped está en la ventana de jack (`CJackSync::IsPedWarpSuppressed(pedid)` o hay un `ms_pendingPedJacks` para él), NO llamar `RemoveFromVehicle` ni teletransportar: dejar que corra la animación; aplicar el movimiento/posición recién cuando termine la ventana (expone un helper en `CJackSync.h`, p.ej. `IsPedJackInProgress(pedid)`).
2. **C3 (`client/src/CJackSync.cpp` `PlayJackedTask` ~l.93-106):** antes de `SetTask` asegurar que el bloque de animación `STDCARAMIMS` esté cargado y referenciado (mismo patrón que `CNetworkPed.cpp` ~l.187-204 y ~l.817-823: `RequestModel` del bloque + `AddAnimBlockRef` y liberar con `RemoveAnimBlockRef` al terminar la animación). Si el bloque no se pudo cargar, no fallar: hacer igual el fallback actual.
3. **C2 (`CJackSync::Process` ~l.258-298 + `CNetworkPed::RemoveFromVehicle` ~l.570-591):** al terminar la ventana, sacar al NPC con la animación del juego en vez del warp crudo: `CTaskSimpleCarSetPedOut` con `m_bWarpingOutOfCar = false` (o `CTaskComplexCarSlowBeDraggedOut`/`...AndStandUp` si ya está en el SDK `third_party/plugin-sdk`), sin `FlushImmediately`. Mantener un fallback por tiempo (si a los 2 s sigue en el auto, warp como hoy).
4. **C4 (`client/src/CNetworkPed.cpp` ~l.311-316 y `client/src/CJackSync.cpp`):** cuando el ped termina de ser sacado (en el syncer), restaurar su decision maker normal (`SetPedDefaultDecisionMaker` o equivalente del SDK) y rangos de visión/oído (30.0, como ya se setean), y darle una reacción explícita: tarea de huir del ladrón (`CTaskComplexSmartFleeEntity` o `TASK_SMART_FLEE_CHAR`-equivalente del SDK) por unos segundos. Si el SDK no tiene la clase, usar `plugin::Command<Commands::TASK_SMART_FLEE_CHAR>` / `TASK_SMART_FLEE_POINT` con el ped del jugador ladrón (`CPools::GetPedRef`) o con la posición del auto. El ladrón es el emisor de `PED_JACKED`: hoy el paquete no lo identifica; si hace falta, agregá `playerid thief` al paquete `Packets::Peds::PedJacked` (`shared/network/packets/peds.h`) y llenalo en `NotifyPedJacked` (la clase `PedJacked` se sigue serializando igual; subí `COOPANDREAS_VERSION` solo si ya existe esa convención para cambios de paquete).
5. **C5:** incluir `seatid` en `PedJacked` (hoy `ApplyPedJacked` usa siempre `-1`) y usarlo.

## Restricciones
- Los NPC ambiente y de misión no deben romperse: solo actuar sobre peds de red (`CNetworkPed`) y solo en la ventana de jack.
- No cambiar la lógica de takeover/handover (`Release`, `CHandover`).
- Cada cambio con un comentario de 1-2 líneas en el estilo del archivo (inglés, como los vecinos).
- Probar compilación de client y server al final. No intentes ejecutar el juego.

## Criterio de aceptación
`xmake build client` y `xmake build server` sin errores; `git diff --stat` limitado a los archivos mencionados (+ el header del paquete si lo tocaste). Respondé con un resumen de ≤10 líneas: qué cambiaste por ítem y qué dejaste sin hacer.
