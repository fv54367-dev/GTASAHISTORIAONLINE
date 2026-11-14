# TANDA 2026-11-14 — Claude: testeo del viernes (`testeo_viernes.md`)

Pedido del dueño: arreglar lo que salió probando con el amigo (Big Smoke, Ryder, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs). Análisis: 3 subagentes Sonnet de solo lectura (auto de los Ballas, íconos que quedan, subtítulos/escena congelada) + logs `mirror.log` del host del 13-11. Escribió Claude (Opus) en main; SIN PROBAR, sin revisión cruzada. Sin cambio de protocolo (0.4.50).

Archivos: `client/src/CConfigLoader.{h,cpp}`, `CMissionSceneWait.cpp`, `CMissionSyncRules.cpp`, `CMissionMirror.{h,cpp}`, `Main.cpp`, `CNetworkStaticBlip.{h,cpp}`, `Commands/Commands/CCommandPutNetworkPlayersInCar.{h,cpp}`.

## Hecho
1. `mission-no-auto-board`: en misiones de historia nadie es subido a un vehículo (ni caminando solo hasta el asiento ni warp). Los asientos libres del host quedan libres y el auto compartido se estaciona con su ícono; cada invitado se sube solo. Máximo UN auto de invitados por misión (en Drive-Thru ya no aparece otro después de la escena del Cluckin' Bell). Se exceptúa la escolta de Just Business (`QueueGuestPassenger`, mecánica de la misión). Logs: `rule-guest-board skipped`, `rule-guest-vehicle case=drive-thru skipped=already-made`.
2. `mission-entry-no-teleport`: cuando el host entra a un interior con puerta (barbería, pizzería, casa de crack de Cleaning the Hood, tienda de ropa) su script espera (hold de `mission-hold-on-entry`, 120 s) pero no teletransporta a los invitados: entran por la puerta y por eso salen por la misma. Solo Home Invasion (GUNS1, entrada armada por el script) sigue teletransportando. La ventana de 30 s de `mission-wait-on-entry` tampoco teletransporta.
3. `mission-wide-car-on-screen`: INTRO1 mueve el auto de los Ballas (51@) 40 m detrás del host si está a más de 50 m y fuera de su pantalla (`INTRO1.txt:1344`). `IS_CAR_ON_SCREEN` de un auto de misión ahora cuenta invitados hasta 250 m (antes 120): si un invitado puede estar viéndolo, el script no lo salta.
4. `mission-scene-skip-no-control`: una escena que el script arranca después de sacarle el control al jugador (`SET_PLAYER_CONTROL` off, bit `bPlayerSafe` del pad) ya no se retiene esperando que los lejanos se acerquen (nadie podía moverse: Tagging Up Turf, Sweet llegando). Los lejanos se juntan al final de la escena como siempre. Log `rule-wait-scene-skip reason=no-control`.
5. `cutscene-table-fallback`: antes de arrancar una cinemática en el invitado, si la clave del primer subtítulo del `.cut` no está en las tablas cargadas, carga la tabla del host, la del nombre de la escena o ese nombre sin la última letra (INTRO2A -> INTRO2). Log `table-load ... key=cutscene-start`.
6. `intro-follow-host`: la cadena del intro (INT: Big Smoke, Ryder) no tiene lanzador de invitado; INT del invitado seguía con su contador en 0 y dejaba el ícono de CJ y el marcador rojo. Ahora sigue a los íconos de contacto del host (ícono en introX = 0, en ryderX = 1, ninguno = 2), sin guardarlo (como los lanzadores). Y un guardado propio que ya avanzó con Sweet pero quedó con el intro atrás se corrige a 2 (era el "Ryder" que aparecía al cargar el guardado de Cleaning the Hood).

7. `random-cops-cap` (pedido aparte: demasiados patrulleros, aun con los jugadores lejos): `cop-watch` del host en PROBAR_SOLO daba 1-8 policías a 100 m sin estrellas. En el original los patrulleros al azar salen de `CCarCtrl::ChooseModel` (clase 13, proporción `CPopCycle::m_NumCops_Cars` de la zona) sin tope propio; el coop cuenta como tráfico solo los autos a 100 m (`NumRandomCars`), así que la calle se llena más. Ahora sin estrellas, con un vehículo policial a 150 m, el sorteo se repite como tráfico normal (hasta 4 veces, si no se aborta). Persecuciones (2+ estrellas, rama propia de `GenerateOneRandomCar`) sin cambios.

## Casos borde
- 3-4 jugadores: el hold de interiores espera a todos; un solo auto compartido para todos los que no entran en el del host.
- F1/abandono: `ShouldIncludeNetworkPlayer` en todo.
- Invitado en otro interior: el hold espera 120 s y sigue (ya no lo trae).
- Desconexión del host a mitad: nada nuevo queda colgado (los pendientes de subida se descartan igual).
- Interruptores apagados: comportamiento anterior.

## Sin hacer
- "Varios 1" (invitado al volante del auto de misión no hace avanzar, según el dueño en todas): pasó en la PC del amigo, sin logs. La regla (`FilterGuestCar`) no cambió desde el 10-11, cuando andaba (Ryder: `rule-any-player-in-car`). Con el punto 1 el invitado ya no es metido en otro auto, puede que eso lo destrabe. Se agregó `rule-guest-car-near`: el host pregunta por su auto y no hay invitado adentro, pero hay uno a 8 m (en otro auto o a pie) = su entrada no llegó al host como ese mismo auto.
- Subtítulos: si siguen sin verse, el log del invitado tiene que mostrar `table-load` o `tx-text ... dropped`.
