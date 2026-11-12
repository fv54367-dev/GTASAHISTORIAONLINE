# Interruptores

- Cliente `[config]`: `remote-revive-auto=true` (receptor; cada cliente decide). Si la copia de otro jugador se ve muerta/caída (estado de muerte guardado, vida 0 o ped DIE/DEAD) pero el último paquete de red (a pie, conductor o pasajero, de hace menos de 2,5 s y posterior a su muerte) dice vivo, tras 4 s seguidos se reconstruye la copia (DestroyPed + CreatePed) con la posición, vida, chaleco y arma del último sync; si iba en auto, el siguiente update lo vuelve a subir. No toca a los realmente muertos, arrestados (BUSTED), ni en cinemática, ni al jugador local. `false`: solo el comando manual `/actualizar` (alias `/refrescar`), que hace lo mismo al instante. Sin protocolo. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `native-hints=true` (default; cada cliente decide). Avisos de marcadores y misiones en el estilo nativo de GTA SA: el invitado que pisa un marcador de misión fuera de horario ve el texto del juego ("MTIMEx", abajo) que el lanzador solo mostraba a quien lo ejecutaba hasta el final, y varios avisos del mod (esperando jugadores, misión coop en curso, cancelaron/cayó un compañero, misión individual) salen además en el cuadro de ayuda arriba a la izquierda. Apagado = solo chat y los carteles de antes.
- Cliente `[config]`: `mission-wait-notices=true` (2026-11-11, protocolo 0.4.43-alpha; requiere `native-hints`). Cuando la autoridad espera a jugadores de la mision (marcador de inicio, marcador dentro de la mision, salir/entrar a un interior, playa de MUSIC1) manda `MISSION_WAIT_NOTICE` cada 1 s y todos ven arriba a la izquierda "Esperando a X para empezar/seguir la mision" o, el que falta, "Te esperan en el marcador...". El invitado parado solo en el marcador de inicio ve a quien espera. Cuadro permanente mientras dura la espera (sin sonido repetido), no tapa otra ayuda, se borra 2,5 s despues. `false`: chat de antes y aviso solo del host. SIN PROBAR.
- Cliente `[config]`: `sync-local-text-vars=true` (2026-11-11, en el que manda; reiniciar). Engancha la salida 0x46404D de `ReadTextLabelFromScript`: los textos que los scripts imprimen desde una variable local (`PRINT_NOW(237@s)`, dialogos de DRUGS1 y 29 scripts mas) llegan a los invitados; al replicar `load_cutscene` el invitado carga la tabla de textos del host si no la tiene (subtitulos de la cinematica). `false`: como antes. SIN PROBAR.
- Cliente `[config]`: `coop-drive-by=true` (T92, en todos los participantes). Con `vanilla-scripts` y `mission-sync-rules`, SWEET4 da un auto 492 de 1450 HP a cada invitado cercano a pie cuando el dueno monta el suyo; quien ya tiene vehiculo lo conserva. T40 valida piso, pendiente, visibilidad y colision; sin lugar seguro no crea. Tec9/1000 por `mission-player-equipment`. Marcadores esperan al grupo con alcance minimo de 50 m, excepto los LOCATE del Pay n Spray (solo el auto del dueno). Con `cutscene-partners`, SWEET4A sigue rutas/mocap T58 y T86; falta de clips/ruta: oculto. Escenas GDB_CAR/GDB_CAR2: copias remotas fuera de plano, auto nativo completo. `false`: comportamiento anterior en autos, escenas y esperas; T46, espejo y demas sistemas conservan sus propios interruptores. Estrellas y dinero propios. SIN REVISAR / SIN PROBAR EN JUEGO.


- Cliente `[config]`: `interior-population-sync=true` (T83, protocolo 0.4.41-alpha; mismo valor en todos, reiniciar al cambiar). Un solo publicador por interior/ubicacion elegido por servidor al primer registro; solicitudes cada 500 ms, vencimiento 3 s. Dependientes de scripts locales conservan actores ocultos para sus handles; solo se publica la presentacion del dueno y al traspasar se adopta el actor local compatible. Copias reciben area y poses de interior por mecanismos existentes; requiere `npc-task-sync`, `npc-named-anim-sync`, `npc-anim-mirror` e `interior-handover` para toda la cobertura. `false` en todos: eleccion local, filtros y animaciones anteriores. No cambia dinero, estrellas ni progreso. Logs y pruebas: TESTEAR_HOY T83. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `coop-mission-machines=true` (T67/T70; configurar en cada cliente). Mientras el dueño de la misión usa la máquina de la misión, cada invitado recibe un puesto propio: en Air Raid (ZERO1) una ametralladora propia junto a la del dueño en el techo de Zero (puestos separados según cantidad de invitados), en Supply Lines (ZERO2) su propio RC Baron en el mismo techo. Lo que la máquina del invitado daña en los vehículos de misión compartidos (aviones, furgones) le llega al dueño y lo aplica con el InflictDamage del propio juego: cuenta una sola vez en su script. La tecla de subir al vehículo deja el puesto; el RC se borra. T75 (Fable): en New Model Army (ZERO4) cada invitado pasa al interior de la mesa (area 10) y recibe su RC Goblin con imán; lo que levanta y suelta (barriles, tablas) mueve el objeto real del dueño por GUEST_OBJECT_MOVE (ahora con bit `released`: al soltar, el real cae desde ahí) y la misión cuenta sola. En Up, Up and Away! (HEIST5) la minigun del depósito da un puesto propio a cada invitado como en Air Raid (el Leviathan sigue del dueño). Protocolo 0.4.38-alpha (MACHINE_PHASE con kind FORKLIFT, GUEST_MACHINE_DAMAGE y GUEST_OBJECT_MOVE al final). `false`: como hoy, invitado espectador. SIN REVISAR / SIN PROBAR / SIN INSTALAR. Quedan fuera: grua de Customs Fast Track, cabrestante del Leviathan y Cop Wheels (ver tanda T75).

- Cliente `[config]`: `gps-route=true` (T57; cada jugador, se cambia en el menú F1). Mientras conduce un vehículo de calle (auto, camión, quad, moto, BMX), el radar dibuja la ruta por calles hasta el punto que marcó en el mapa (roja; los puntos de otros jugadores ya se ven como antes, sin ruta). Se recalcula una vez por segundo, al instante si cambia el punto o se sale de la ruta; en interior, cinemática, radar de sólo blips, mapa grande del menú, sin punto o sin conexión no dibuja nada. `false`: radar exacto de hoy. Sin protocolo. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Server `server-config.ini`: `tp-request=true` (T60, protocolo 0.4.29-alpha). Fuera del modo prueba, `/tp <nombre>` (ir hacia el), `/ir <nombre>` y `/traer <nombre>` piden consentimiento Y/N al destino (15 s): el server crea una sesion por jugador, la caduca, revalida cercania/coop/a pie/mision al aceptar y envia las coordenadas del server, nunca las del paquete. `false`: sin pedido de TP fuera del modo prueba (los comandos siguen solo del modo prueba, como antes); no afecta animaciones de a dos. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `emotes=true` (T60; cada cliente decide). F9 o `/anims`: ventana con flechas/Enter de animaciones propias del juego y 16 de a dos (uno invita, el otro acepta Y/N, se colocan enfrentados); pose remota por latido de bloque/animacion, igual en todos los juegos. Archivos `.ifp` propios (ANP2/ANP3, validados, max 32 archivos) en `coopnims`, mismos en todas las PC. `false`: sin ventana, sin poses ni paquetes de emote; el TP con pedido sigue segun `tp-request`. SIN REVISAR / SIN PROBAR / SIN INSTALAR.
- Cliente `[config]`: `coop-photos=true` (T65, default true). Cada disparo nativo del invitado comunica las entidades de misión fotografiadas al dueño, con sesión por intento y filtro de participantes/área. Fotos recibidas del mismo objetivo se agrupan durante 500 ms de captura en reloj compartido; permite reintentos posteriores porque el script consume la marca. Apagado en cualquiera de los dos extremos: no transmite/aplica fotos de invitados y mantiene TakePhotograph anterior. Sin copia de entidad no puede contar; no modifica coleccionables. Fuente 0.4.31-alpha, SIN REVISAR / SIN PROBAR.


- Cliente `[config]`: `mission-guest-counts=true` (T63, por defecto). En el dueño amplía las consultas de daño, disparo y apuntado a participantes vivos en la misma área, y cuatro condiciones puntuales verificadas del script original. Nunca amplía marcadores de inicio ni la espera de todos. `false` conserva las respuestas anteriores y no envía/acepta estados nuevos. Para disparo/apuntado los invitados también necesitan la opción activa (valor predeterminado); estados caducan en 600 ms, por dueño/intento. No duplica el daño T46 ni modifica dinero/estrellas/progreso. Protocolo fuente 0.4.29-alpha; recompilar todos. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `cutscene-partners=true` (T58; valor por defecto). Extras de misión por toma, caminos/asientos y clips COOPCS extraídos en memoria de `anim/cuts.img`. Solo los que confirman la misma cinemática coop y están cerca del dueño. `false`: sin extras, paquetes ni extracción; el CJ de T48 sigue igual. Cada cliente decide; quien lo apaga no aparece en los otros. Protocolo 0.4.28-alpha. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `scene-guests-visible=true` (T98, 2026-11-11; cada cliente). Escenas por script de la mision (barras/camara fija, cualquier mision): cada invitado a pie se para solo, en su propio juego, al costado o detras del host (o al lado del auto del host si esta quieto), con piso validado (FindGroundZFor3DCoord), sin chocar autos/NPC/objetos (TestSphereAgainstWorld), con linea de vista y sin tapar la camara; si el host camina, el invitado lo sigue caminando; mira al host. Los demas lo ven por la sync normal (las dos pantallas muestran lo mismo). Solo se oculta mientras tapa la camara y no hay otro lugar (log `scene-guest-hide reason=covers-camera`); invitado en auto queda en su auto; sin lugar seguro o auto del host andando queda donde estaba (log `scene-guest-keep reason=...`). Al terminar/saltear vuelve a donde estaba. En cinematicas SMOKE2A/B, SMOKE3A, SMOKE4A, SWEET4A, SWEET7A e INTRO1B, si faltan rutas/clips T58 usa la eleccion general al lado de CJ en vez de ocultarlo. `false`: como antes (copias ocultas "fuera de plano" T86/T92-T96, asientos del Perennial en Big Smoke). Sin protocolo. SIN PROBAR.

- Cliente `[config]`: `pool-two-players=true` (T55; configurar en cada participante). En scripts originales habilita F7 para unirse a POOL2 cercano en pantalla de apuesta; solo dos juegan, los demás cercanos en coop observan la mesa. Replica segundo pad/mouse, cámara, bolas y tacos por sesión. Partida de a dos **sin apuesta**: el START nativo reintegra el depósito del dueño, dinero del segundo intacto. F7 o pérdida de participante termina por limpieza nativa; timeout 5 s. `false` conserva el comportamiento anterior y no envía/acepta billar nuevo. Protocolo 0.4.26-alpha. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `npc-anim-mirror = true` (T49, protocolo 0.4.22-alpha). El dueño de un NPC a pie manda cada 100 ms sus animaciones más fuertes (`PED_ANIM_SET`) y la copia reproduce ese mismo conjunto: pose de pelea, pasos, golpes, giros. `false` en un cliente: ese cliente ve las copias como antes (move state + una animación por segundo). SIN PROBAR.
- Cliente `[config]`: `emergency-dedupe = true` (T50). La ambulancia o el camión de bomberos de un accidente o un incendio lo genera solo el jugador dueño de ese punto, y nadie genera otro si ya hay uno ajeno del mismo modelo a menos de 150 m. Log `emergency-skip`. `false`: cada juego genera el suyo. SIN PROBAR.
- Cliente `[config]`: `spawn-watch = true` (T50, solo registro). Cada 5 s anota en `CoopAndreas_mirror.log` peds duplicados (`dup-ped`), vehículos de emergencia duplicados (`dup-vehicle`) y los policías alrededor (`cop-watch`), hasta 150 líneas por sesión. No cambia nada del juego.
- Cliente `[config] player-jack-native = true` (T51/T72). Robo entre jugadores: aviso al comenzar el arrastre real; tarea nativa de auto o BikeJacked para moto/bici. Mientras la tarea sigue activa no se aplican warp, posición, salida ni tareas de red sobre la víctima; pasajero tampoco reclama su asiento. `false` restaura el camino anterior a T51 (animación suelta + salida a 900 ms). Logs `player-jacked drag-start` y `player-jacked native`. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `npc-aim-sync = true` (T47, receptor; cada cliente decide el suyo). La copia de un NPC le da a su tarea de arma la orden de apuntar en cada frame mientras su dueño apunta, y la de disparar por cada `PED_SHOT_SYNC`: se ve el brazo estirado y la animación del tiro. No cambia el daño ni el protocolo. `false` restaura lo anterior (la copia se ve quieta y solo sale el fogonazo). Probado 2026-11-10.

- Cliente `[config]`: `ped-damage-authority = true` (T46; **tiene que valer lo mismo en todos los clientes**). El dueño (syncer) de un NPC decide su vida, su muerte y si sus NPC le pegaron a un jugador. La copia de un NPC solo acepta daño del jugador local, lo mide y lo manda (`PED_DAMAGE`); la repetición del balazo de otro jugador ya no daña NPC; el daño de un NPC a otro jugador viaja con `PED_HIT_PLAYER`. Una copia muerta que el dueño da por viva se rearma. `false` restaura lo anterior (cada PC resuelve el daño por su cuenta). Logs en `CoopAndreas_mirror.log`: `ped-damage-report`, `ped-damage-apply`, `ped-hit-player-report`, `ped-hit-player-apply`, `ped-copy-revive`. Protocolo 0.4.21-alpha. Probado 2026-11-10.

- Cliente `[config]`: `mission-hood-door-open = true` (autoridad; requiere `mission-sync-rules` y scripts originales). En SWEET1B reabre LACRAK tras un cierre 07FB si el host ya estuvo en area 5 y ahora esta en area 0; log `rule-hood-door-open`, sincroniza despues del envio ENEX normal. Cierres iniciales y con host adentro intactos; `false` conserva comportamiento anterior. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

- Cliente `[config]`: `remote-bullet-no-force = true` en `UserFiles\coopandreas.ini`. Restaura velocidades lineal/angular tras impactos remotos en vehiculos y locales contra el propio vehiculo ocupado; dano, gomas, efectos, peds y disparos NPC conservan camino nativo. `false` restaura comportamiento anterior; apagar en todos para comparar. Log `bullet-force-cancelled weapon/model/remote/dv` si dv >0.05, maximo una linea cada 2 s entre ambos caminos. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `remote-horn-sync=true` (receptor). Usa el `horn` de VehicleDriverUpdate al servir audio de un conductor remoto valido y vivo; evita el azar de PlayCarHorn y los patrones NPC. STATUS_PLAYER solo durante el audio, se restaura antes de fisica; conserva contexto local de radio. `false` restaura el camino anterior. Sin protocolo nuevo.
- Cliente `[config]`: `mission-ally-no-guest-damage = true` (requiere `mission-sync-rules`, configurar en cada cliente). En historia coop, la PC que simula al aliado descarta dano/apuntado de invitados antes de propagar reacciones; relacion POR PED o grupo de jugador, solo peds de mision. Autoridad, enemigos e individual conservan comportamiento. `false` restaura lo anterior; log `rule-ally-protected` cada 5 s maximo. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-any-player-trigger = true` (requiere `mission-sync-rules`, configurar en autoridad). Solo el LOCATE de activacion de enemigos HOODS5 cuenta a cualquier participante incluido vivo en la misma area y caja nativa; log `rule-any-player-trigger` cada 5 s como maximo. `false` conserva el resultado anterior. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-guest-car-copies = false` (por defecto; configurar en la autoridad, `UserFiles\coopandreas.ini`). Sin asiento en la subida de mision no envia copia ni blip al invitado; las bicis/motos objetivo de scripts originales tampoco crean copias y conservan el blip del host. Los invitados buscan su propio vehiculo. `true` restaura exactamente las copias anteriores en ambos caminos. No cambia la subida caminando a asientos libres ni `Coop.PutNetworkPlayersInCar` de los scripts Coop. No borra copias ya creadas. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-any-player-in-car = true` (requiere `mission-sync-rules`). En misiones de historia de la autoridad, el invitado coop vivo en el auto concreto puede cumplir ?estar/sentarse en ese auto? y recordar su handle. Solo despues de esa consulta, su posicion sirve para LOCATE en auto o ANY_MEANS, contra coordenadas/char/auto/objeto, y areas 2D/3D. STOPPED exige estar parado; conserva la espera existente. No cambia ON_FOOT, ANY_CAR ni IN_MODEL. Se excluyen misiones que necesitan el auto o la cercania del host (lista y evidencia T12 en `tareas/TANDA_2026-11-08c.md`). Bajarse el ultimo ocupante, morir, salir de coop, desconectarse o terminar la mision invalida el recuerdo; otra area no cuenta. Log `rule-any-player-in-car` cada 5 s como maximo. `false` vuelve al comportamiento anterior. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-interior-safety = true`. Invitado coop conserva peds de misión creados por la autoridad presente, con participación válida y mismo modo de scripts; streaming recupera los ya suprimidos. Log `interior-mission-ped-keep` como máximo cada 5 s. ENEX conserva solo el bit de acceso ya abierto de puertas del área interior ocupada o su enlace; al exterior aplica el último paquete. Desconexión descarta pendiente. `false` conserva ambos comportamientos anteriores. SIN REVISAR / SIN PROBAR.
  T18: participante coop aun afuera conserva acceso ya abierto del area/enlace de la autoridad interior; aplica ultimo cierre al entrar, a los 35 s sin renovar por paquetes o al salir la autoridad. Log `enex-keep-open area=` una vez por ventana. No abre puertas previamente cerradas ni retiene cierres con autoridad exterior; false conserva conducta previa.


- Cliente `[config]`: `mission-shop-one-at-a-time = true`. Solo scripts originales (`vanilla-scripts=true`): BARB espera si otro jugador vivo ocupa la caja de la silla (radios 1.2/1.2/3.0), incluidos individuales F1. Misma consulta que Coop (area 0 remota desconocida cuenta). Aviso una vez por espera y log `rule-shop-wait`. Independiente de `mission-sync-rules`; `false` conserva el comportamiento anterior. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-scripted-exit = true` (requiere `mission-sync-rules`). Salidas de CJ ordenadas por historia sincronizada: cada participante sale de su propio vehiculo; animada para TASK_LEAVE_CAR/ANY_CAR, inmediata para IMMEDIATELY/WARP. WARP limpia nativamente antes del teleport existente. Cancela subidas pendientes de T3. `false` en autoridad o receptor conserva el comportamiento anterior de salida; apagar en todos para comparar. SIN REVISAR / SIN PROBAR.

- Cliente `[config]`: `mission-scripted-boarding = true` (requiere `mission-sync-rules`). Autoridad: entrada a auto con NPC de historia sincronizada, espera 3 s y reparte los asientos libres entre invitados a pie. Sin asiento no manda nada; las copias estacionadas con blip requieren `mission-guest-car-copies=true`. Receptor: espera hasta 1,5 s por el auto remoto; si el asiento ya no esta libre cancela la subida. Otra area/interior excluida. `false` conserva el camino anterior; para comparar, apagar en todos los clientes. Sin cambios de protocolo. SIN REVISAR / SIN PROBAR.


> Cada sistema nuevo se apaga desde un archivo. Con el interruptor apagado el comportamiento es el de antes.
> Cliente: `GTA_JUGADORx\UserFiles\coopandreas.ini` (`[config]`). Server: `server\server-config.ini`.

## A — Modo prueba
Archivo aparte: `<carpeta del GTA>\CoopAndreas\coopandreas.ini` (se lee antes de que arranque el juego; el de User Files es justo lo que este modo cambia).
| Clave | Default | Qué hace |
|---|---|---|
| `test-mode` | `false` | User Files propia, entrada solo en la ventana con foco, `/traer /ir /tp /caminar`, la ventana sin foco no se frena. |
| `user-dir` | `UserFiles` con test-mode | Carpeta de partidas, `gta_sa.set` y `coopandreas.ini` (relativa o absoluta, máx. 200 letras). |
| `windowed` | igual a `test-mode` | Modo ventana (D3D9). El tamaño es la resolución elegida en el menú. |
| `window-pos` | `center` | `left`, `right`, `center` o `x,y`. |

Argumentos (pisan el archivo): `-testmode`, `-userdir <ruta>`, `-windowed`, `-winpos <valor>`, `-connect ip[:puerto]`, `-nick <nombre>`, `-autoload new|slot1..slot8`.
Server: `test-commands` (`1` en `E:\...\server`), `sim-latency-ms`, `sim-jitter-ms`, `sim-loss-percent` (con los tres en 0 el envío es el de antes; el server imprime `LAG SIMULATOR ON` si están activos).

## B — Traspaso de NPCs y autos
- Server: `handover = 1`, `handover-ped-radius = 100`, `handover-vehicle-radius = 200` (metros).
- Cliente: `handover = true`.
- Con cualquiera de los dos apagado, comportamiento anterior. Nunca se traspasan NPCs/autos de misión ni autos con un jugador adentro.

## C — Población por zonas y policía por jugador (cliente)
- `zone-population = true`: cada jugador genera en los puntos que le quedan más cerca. `false` = regla vieja de 300 m (solo genera el de id más bajo).
- `zone-ped-budget = 25`: máximo de NPCs (propios + de otros) a <80 m antes de dejar de generar.
- `police-per-player = true`: cada jugador con estrellas genera su propia policía aunque haya otro cerca; los policías nunca se traspasan. `false` = como antes.

## D — Interiores (cliente)
- `npc-named-anim-sync = true`: animaciones con nombre (bailar, barra, casino...), pide los bloques que falten y reenvía el estado cada 3 s.
- `interior-handover = true`: al salir el dueño, sus NPCs pasan al que queda (3 s de gracia antes de mostrar los propios).

## E — Host y guardado (server)
- `host-leave-abort = 1`: si el host se va con una misión coop activa, se cancela para todos con aviso.
- `autosave-minutes = 10` (0 = sin guardado automático). También se guarda al terminar una misión.
- `save-backups = 5`: copias `.1`…`.5` de cada archivo de `server\saves`, máximo una nueva cada 10 minutos.
- Chat: `/guardar` (o `/save`). Consola: `help`, `status`, `players`, `save`, `say <texto>`, `kick <id>`.

## F — Secundarias coop
- `coop-side-missions = true/1`: cualquiera puede iniciar una secundaria como cooperativa e invitar a los demás. Apagado = solo el host.

## G — Robustez
- Cliente `auto-reconnect = true`: al perderse la sesión reintenta cada 5 s durante 2 minutos (24 intentos).
- Cliente `clear-messages = true`: no duplica en el chat los avisos de conexión que manda el server.
- Server `server-log-file = 1`: escribe `server\logs\server_AAAA-MM-DD.log`.
- Server `packet-validation = 1`: valida tipo, tamaño y deserialización; cuenta los inválidos y desconecta al jugador si manda más de 50 en 10 s.
- Server `clear-messages = 1`: manda al chat los avisos de conexión/desconexión de todos.

## Notas técnicas (gta_sa.exe 1.0 US)
- `0x744FB0` `psGetUserFilesFolder`: se reemplaza entera con `RedirectJump` (lee `Shell Folders\Personal` y devuelve `0xC92368`).
- `0x53BEE6` / `0x53E78B` (`CPad::UpdatePads` 0x541DD0): tras leer los pads, la copia sin foco borra `TempKeyState`, `NewKeyState`, mouse y `Pad(0).NewState`.
- `0x747FB6`: `ForegroundApp = 0` en WM_ACTIVATE(WA_INACTIVE); al perder el foco no se abre el menú (solo se pausa el audio de esa copia).
- `0x8E3ED4`: IAT de `d3d9!Direct3DCreate9`; se envuelve para enganchar `IDirect3D9::CreateDevice` y `IDirect3DDevice9::Reset`.

## Bloqueo de misiones (`mission-lock`, server-config.ini, 0.4.1-alpha)
`mission-lock = 1` (por defecto): un jugador que inicia una mision la reserva; nadie mas puede iniciar esa misma mision hasta que el primero la termine, falle o se desconecte (el segundo ve el mensaje "Esa mision ya la esta jugando X" y su mision se cierra). Con esto el server ya no reenvia el lanzamiento individual del host a los invitados (cada uno juega solo las que inicia). Poner `mission-lock = 0` y reiniciar el server para volver a lo anterior (el lanzamiento del host va a todos y no hay bloqueo). Codigo: `server/src/CMissionLock.*`, `client/src/CMissionLock.*`.

## Diagnóstico — vigilante de congelamientos (`CHangWatchdog`, 2026-10-25)
- Siempre activo, no cambia el juego: si el juego no avanza un cuadro en 15 s escribe `CoopAndreas_crashes\hang_<fecha>.log` (dónde quedó trabado).
- Vigilancia de escritura (cazar memoria pisada): crear `<carpeta del GTA>\CoopAndreas_watch.txt` con una dirección en hex (múltiplo de 4, ej. `0xB7CD98`). Cada escritura a esos 4 bytes queda en `CoopAndreas_watch.log` (primeras 500). Borrar el archivo = apagado.

## Marcadores nativos en el invitado (`CMissionAreaMarkers`, 2026-10-25)
- Cliente: `native-markers = true`. Apagado: el invitado solo ve el cilindro de `Coop.UpdateCheckpoint...` (lo de antes).

## Enemigos sobre los invitados y blips por espejo (2026-10-25)
- Cliente: `mission-hunters = false` por defecto (`CMissionHunters`, T17, 2026-11-08), por pedido del usuario. Apagado: se conserva la IA del script, sin reasignar enemigos ni enviar ociosos al invitado. El código sigue disponible con `true`; los INI existentes con `true` deben cambiarse a `false` para apagarlo.
- Cliente: `mirror-blips = true` (`CMirrorBlips`). Apagado: los blips vuelven a ir solo por los `Coop.*Blip*` de los scripts (lo de antes).

## Pickups de misión espejados (`CMirrorPickups`, tanda 2026-10-25)
- Cliente: `mirror-pickups = true`. Apagado: los pickups de misión existen solo en el host (lo de antes).

## Paramédico coop: pacientes al jugador con ambulancia (`CPatientHandover`, 2026-10-25)
- Cliente: `patient-handover = true`. Apagado: el paciente es siempre del dueño de la misión y la subida a la ambulancia de un invitado corre en el juego del dueño (lo de antes: con el dueño lejos no sube).
- `mission-hunters = false` también apaga que los enemigos ociosos vayan por el invitado cercano.

## Fase 4: reglas de misión en C++ (`CMissionSyncRules`, 2026-10-25)
- Cliente: `mission-sync-rules = true`. Apagado: scripts sincronizados, teletransportes al host y checkpoints vuelven a depender de los `Coop.*` de los scripts, los cilindros (y el auto en el marcador, la salida de un interior) no esperan a todos y se desactiva tambien el camino de copias de bicis de mision (que requiere `mission-guest-car-copies=true`).

- Cliente: `mission-wait-same-place = true` (2026-11-08). Un "parate quieto ahí" de la misión sin cilindro adentro de un interior (`LOCATE_STOPPED_CHAR_*`, el mostrador de la pizzería en Ryder) espera a que todos los de la misión estén en el mismo interior que el host (o afuera con él). Apagado: solo espera al salir de un interior (como la peluquería), y la escena de la pizzería arranca aunque los demás sigan afuera.

- Cliente: `mission-wait-on-entry = true` (T15, SIN REVISAR / SIN PROBAR). En misiones de historia sincronizadas de la autoridad, cambiar del exterior a un interior (o entre areas interiores distintas) abre una ventana de 30 s del reloj del juego. Los LOCATE/areas sin cilindro de punto fijo y radio <=20 esperan tambien sin STOPPED si falta un participante en otra area. Todos adentro cierra la ventana; salir, fin/cambio de mision, perdida de autoridad, muerte/arresto o desconexion la limpian. Al vencer, traslada una sola vez solo a los ausentes incluidos y vivos mediante `TeleportToHost`. Requiere `mission-sync-rules=true`; independiente de `mission-wait-same-place`. Apagado conserva las esperas anteriores, sin ventana ni traslado por vencimiento. No retrasa cierres de puertas anteriores al LOCATE.

## Scripts originales (`vanilla-scripts`, fase 5/6)
- `vanilla-scripts = false` (por defecto) en `<GTA>\CoopAndreas\coopandreas.ini` (el de modo prueba, NO el de User Files). En `true` el juego usa su `main.scm`/`script.img` originales y el C++ hace el coop (secundarias, vehículos, checkpoints de carrera; las 11 misiones por jugador pasan a las reglas generales). Cambiarlo con `MODO_SCRIPTS_ORIGINALES.bat` (también separa las partidas: `UserFilesOriginal`). **El modo scripts coop está ARCHIVADO (2026-11-08): ya no se distribuye** (el `MODO_SCRIPTS_COOP.bat` salió de `dist\` y del `ACTUALIZAR.bat`, que ahora lo borra del que lo tenga).

## T1 — equipo del jugador de misión (2026-11-08)
- Cliente `[config]`: `mission-player-equipment = true` (default). Requiere `mission-sync-rules` en la autoridad.
- Replica dar/equipar/retirar (0555) armas sobre CJ a los participantes de historia sincronizada. Dar usa GiveWeapon nativo; equipar solo selecciona un arma que el jugador ya tenga; retirar usa ClearWeapon nativo y solo borra ese tipo exacto, aunque fuera previo a la mision. Si falta, no cambia nada. No replica REMOVE_ALL_CHAR_WEAPONS ni restaura inventario ni sincroniza ADD_AMMO/SET_CHAR_AMMO.
- Dar, equipar y retirar comparten paquete: dar/equipar/retirar mantienen el orden en SCRIPT. false tambien desactiva retirar.
- `false` en autoridad impide los envíos; `false` en receptor descarta las entregas. La réplica visual al ped remoto del host sigue igual.
- Scripts coop con lógica por jugador conservan sus entregas explícitas.

## T2 — visibilidad compartida (2026-11-08)
- Cliente `[config]`: `mission-shared-on-screen = true` (default); requiere `mission-sync-rules=true` en autoridad.
- IS_CAR/CHAR/OBJECT_ON_SCREEN considera visible la entidad si un participante está a menos de 120 m (3D), en el mismo interior. Aproximación conservadora: no se conoce la cámara remota.
- Solo historia sincronizada de la autoridad; excluye opcodes de red y jugadores ajenos a la misión. No requiere cambios de protocolo.
- `false` conserva exactamente el resultado anterior.

## T5: comprobación tardía del área (2026-11-08)
- Cliente: reutiliza `mission-sync-rules`. Activado: tras un teleport de misión revisa una vez a los 1200 ms el área de la autoridad y recupera la posición recibida si difiere. Apagado: sin comprobación tardía. La corrección del paquete (área explícita) sigue aplicada en teleports Coop. SIN REVISAR / SIN PROBAR.

- **T19 Vigilante original**: reutiliza `vanilla-scripts=true` y `coop-side-missions=true` en autoridad. Al ejecutar COPCAR el premio nativo +50 de chaleco, envia una vez por mision a incluidos mediante OddjobReward existente; receptor usa bandera de completado para evitar acumulacion. Cualquiera apagado = sin esta entrega adicional; scripts Coop mantienen su comando. SIN REVISAR / SIN PROBAR.

- `mission-ally-follow-area=true` (cliente, `UserFiles\coopandreas.ini`): durante 3 s tras cambiar de area, la autoridad de historia coop recupera una vez a cada seguidor vivo a pie que siga en el area anterior o a mas de 30 m. Usa PED_TAKE_HOST si es remoto, sin retorno al anterior, y espera asignacion. `false` conserva el warp anterior del juego; requiere `mission-sync-rules`. Log `rule-ally-follow-area`.

- Cliente `[config]`: `mission-nines-ammo-repair = true` en autoridad (requiere `mission-sync-rules` y `mission-player-equipment`). SWEET2/017B/pistola: valores finales >=9000 salvo 30000 se corrigen a 60 localmente y para invitados; practica intacta. Log `rule-ammo-repair from=%d to=60`; `false` conserva lo anterior. SIN REVISAR / SIN PROBAR.

- `mission-og-loc-bikes=true` (cliente, UserFiles/coopandreas.ini): requiere mission-sync-rules y scripts originales; TWAR7 crea en autoridad una moto por cada dos invitados incluidos tras orientar la moto del host; al montar el host, suben conductor y pasajero (espera maxima 90 s, luego 8 s). Apagado conserva el comportamiento anterior; independiente de mission-guest-car-copies. Blip por mirror y liberacion al terminar la mision.

- `mission-drive-thru-guest-car` (cliente, `UserFiles\coopandreas.ini`, default `true`): SWEET3 crea una sola vez un auto de red compartido para los invitados incluidos tras Cluckin Bell; mismo modelo/colores, estacionamiento validado y blip por `mirror-blips`. Requiere `vanilla-scripts` y `mission-sync-rules`; apagado conserva lo anterior. Subida automatica en 8 s desde el disparador, conductor y pasajeros; sin lugar libre, vehicles=0 y no crea. No depende de mission-guest-car-copies ni cambia CanUseGuestCar.

- `mission-og-loc-guest-car=true` (cliente, `UserFiles\coopandreas.ini`): TWAR7 crea un auto de red para hasta tres invitados al subir OG Loc al Glendale tras la prision (escena/salteo), una vez estable su heading. Subida automatica, blip espejo y liberacion al terminar. Requiere scripts originales y mission-sync-rules; apagado conserva el comportamiento previo. No depende de mission-guest-car-copies.

- Cliente [config]: mission-nines-far-boarding = true (requiere mission-scripted-boarding): solo SWEET2/mision 16, invitados a >=25 m con asiento libre se warpean de pasajeros; conserva reservas de NPC entrando. false restaura omision de lejanos. SIN REVISAR / SIN PROBAR.

- `guest-story-launchers=true` (cliente): con scripts originales, invitado conectado, vivo y fuera de mision/escena, sube su contador Sweet hasta el del host sin bajarlo y recupera el hilo SWEET ausente una vez por partida. Requiere `mission-sync-rules`; apagado no recupera el hilo ni ajusta el contador. Firma ausente/ambigua: log y sin reintento hasta cargar otra partida.

## Trenes (T62)
- Cliente `train-sync=true` (predeterminado): host de conexión simula; invitados reciben copias reales y blips por vagón. `false`: sin TRAIN_*, sin borrado de randoms al conectar, trenes locales y blips por posición como antes. No habilita conducción del invitado. Requiere protocolo 0.4.23-alpha en todos.
- Cliente `train-sync-rail=true` (predeterminado, 2026-11-12, SIN PROBAR; requiere `train-sync`): refina el espejo por distancia de via, sin cambio de protocolo. Estado del tren a 10 Hz (antes 5), la prueba de salto del host usa el tiempo real transcurrido (antes 10 pasos fijos) y la copia que se adelanta se frena sin retroceder (antes el adelanto quedaba para siempre). `false`: exactamente como antes.

- **`coop-lowrider = true`** (cliente, sección `[config]` de `coopandreas.ini`, requiere `vanilla-scripts=true`): César Vialpando en equipo, autos/chicas de los invitados, flechas en el reloj musical del dueño y suma de puntos. `false`: César vuelve a individual como antes. Usar la misma configuración entre participantes. No activa VS.
  - T88 cuelga del mismo interruptor (entrega temprana del auto/chica, subtítulos y panel de apuesta espejados, un solo jugador en el garaje). `false`: sin nada de esto. Protocolo 0.4.42-alpha.

## T54: baile de Life's a Beach
- Cliente `UserFiles/coopandreas.ini`: `coop-dance=true` por defecto (requiere `vanilla-scripts=true`). Invitados participantes ejecutan DANCE local; puntos acumulados se suman al dueño. `false`: conserva baile solo del dueño como antes. Configurar igual en los clientes; no se negocia el interruptor.
- Solo MUSIC1: otros DANCE (clubes) intactos. Reutiliza COOP_LOWRIDER con kind=2; protocolo 0.4.25-alpha.
- Cliente `fade-guard=true` (T89, por defecto): si un fade-out replicado del host deja negro al invitado (p. ej. el baile de MUSIC1, cuyo fade-in es del hilo DANCE no sincronizado) y pasan 4 s sin cinematica, menu, minijuego propio ni mision local, vuelve la imagen (log `fade-stuck-restore`). `false`: comportamiento anterior. Sin cambio de protocolo.

## T56 - activity-challenge (cliente, default true)
U ofrece durante los primeros 20 s de basquet, blackjack, ruleta, rueda de la fortuna, Kickstart, Blood Ring o triatlon. Y/N responde; N abandona un desafio activo. Dos jugadores cercanos (12 m, misma area), F1 coop. Puntajes y recompensas propios; tabla/chat comparan resultados, tiempos en ms. Basquet/casino entran al recoger pelota/acercarse al puesto; estadios/triatlon lanzan mision nativa local. Con true, estos tres eltimos corren independientes; false conserva su menu coop anterior y desactiva todo el desafio. Carreras conservan CVsRace. Sin VS de baile/lowrider ni cambios al billar.
## T59 - voz por cercanía
- Cliente `[config] voice-chat=true` en `UserFiles\coopandreas.ini` (o la carpeta de usuario del modo activo). `false`: no abre micrófono, no envía ni reproduce voz; reiniciar cliente.
- Servidor `voice-chat=true` en `server-config.ini`; `false`: no reenvía voz y comunica al conectar que el cliente no debe capturar. `voice-range=50` metros, limitado a 1-500. Reiniciar servidor al cambiar. Los INI nuevos incluyen ambas claves; los existentes usan estos defaults.
- Mantener **F4** para hablar; F1 ofrece **Silenciar a todos**, que también cierra el micrófono propio (solo esta sesión). Sin micrófono abierto automático. Solo jugadores cooperativos, misma área y dentro del rango.
- Protocolo `0.4.40-alpha`: `VOICE_SETTINGS` fiable; `VOICE_FRAME` en canal dedicado no confiable. Captura PCM mono 16 kHz, 20 ms, IMA ADPCM; cada trama lleva estado independiente.

## T61 - conexion sin VPN
- Server `server-config.ini`: `upnp=true` (default). Descubre el router y pide abrir solo su puerto UDP, lease 3600 s, renovacion cada 30 min. Al cerrar intenta borrar solo su propia regla. Routers que exigen lease permanente se rechazan.
- `upnp=false`: no descubre router, no abre puertos ni imprime codigo; VPN/IP sigue igual. Siempre se omite UPnP con `test-commands=true` o puertos 6799/6800.
- Cliente: campo `IP / code` o clave `ip` en `[config]` acepta IPv4, IPv4:puerto y codigo XXXX-XXXX-XXXX (tambien SA-...). Codigo/IP:puerto prevalecen sobre la casilla `port`. No es clave de seguridad: contiene la direccion publica del host.
- Si no hay UPnP, conflicto, lease rechazado o CGNAT/doble NAT: aviso en consola, ENet sigue disponible por VPN/IP/forward manual. Sin promesa de acceso desde Internet; firewall de Windows tambien debe permitir el servidor. NAT punching/TURN quedan en fase 2.

## T64 / T69 / T71 — `coop-home-invasion` (cliente, default `true`)
T69 agrega balaclava/sigilo; T74 reemplaza el ruido propio por aportes a una sola barra nativa del dueno (protocolo 0.4.36-alpha); T71 (protocolo 0.4.35-alpha) agrega reserva de caja confirmada por el dueÃ±o de misiÃ³n, recogida nativa y entrega por portador. Activar en todos; independiente de mission-guest-counts. Caja por identidad/Ã©poca, sin escrituras de ObjectSync mientras estÃ¡ reservada; Ã¡rea corregida despuÃ©s de BAA62/BAD13. Al apagar: soltar y cancelar recogida pendiente, liberar reserva, restaurar ropa/HUD y volver al comportamiento anterior de ObjectSync. Limpieza por F1/fin/fallo/muerte/desconexiÃ³n/timeout. MÃ¡scara temporal excluida del guardado central. Aportes parciales deduplicados se suman a 167@ tras BAD5A; valor y visibilidad por HUD espejo. Con 94@=0 no suma ni guarda aportes para despues: todos ven lo mismo que el dueno. T91 (protocolo 0.4.42-alpha, mismo interruptor): sin arrastre de invitados a la casa en GUNS1, una caja por jugador a la vez, barra de ruido que sobrevive al dueño afuera y entrega del dueño sin esperar a los de adentro; apagado = comportamiento anterior. Solo original validado por huella; sin SCM. SIN REVISAR / SIN PROBAR / SIN INSTALAR.

## T66 — `mission-guest-actions` (cliente, default `true`)
`UserFiles\coopandreas.ini`, sección `[config]` (o el user-dir elegido): acciones de colocación del invitado en HEIST2/WUZI2 y lanzamiento en Catalyst. Requiere `vanilla-scripts=true` y participantes coop. Independiente de `mission-guest-counts`; apagar en todos conserva condiciones originales del dueño. Si se apaga durante una acción, se libera la reserva y se limpian únicamente nuestras animaciones; no se restan cargas completadas. Sin controles/teletransporte del dueño. Protocolo 0.4.32-alpha; cliente/server deben coincidir.

T68 (2026-11-10): detenida por la salida prevista en la tarea; serializacion no implementada. Puerta 60@/51@ anterior al LOCATE y WAIT dentro del borrado requieren estado persistente y propiedad de caja. Evidencia y continuacion: `tareas/TANDA_2026-11-10_codex_t68.md`, `tools/inspect_t68.py`. T64 sigue parcial; ropa/ruido/entrega pendientes.

- T79: `gps-route` tambien controla compartir el punto del conductor y dibujar su ruta como pasajero coop. Apagado no envia ni dibuja; caduca en otros clientes en 2,5 s. Sin punto del conductor no hay ruta para pasajeros; su punto propio se conserva.
- Cliente `[config]`: `high-stakes-coop = true`. Solo scripts originales y sesion autenticada: adapta High Stakes (CESAR1 -> CPRACE), espera lowriders, evita oferta VS, conserva NPC y usa checkpoint por invitado con espera final. `false` deja el comportamiento anterior. Mismo valor en todos los clientes; protocolo 0.4.40-alpha. Logs `high-stakes-start-wait`, `high-stakes-race-start`, `high-stakes-finish`, `high-stakes-all-finished`. SIN REVISAR / SIN PROBAR.

## High Stakes, pedidos del 2026-11-12 (cliente `[config]` de `coopandreas.ini`, todos default `true`, mismo valor en todos los clientes; apagado = comportamiento anterior)
- `high-stakes-guest-notice`: el invitado que entra al marcador de Cesar sin el anfitrion ve a quien espera, y el anfitrion/los demas ven "Esperando a X" / "Te esperan" (reusa `mission-wait-notices`; sin ese, cuadro de ayuda simple). Apagado: el invitado no ve nada, como antes.
- `guest-clear-area-keep-car` (general, todas las misiones): durante un `clear_area` (0395) replicado del anfitrion, el coche que maneja este jugador se trata como vehiculo de mision para que `CWorld::ClearExcitingStuffFromArea` no lo borre. Apagado: el coche del invitado puede desaparecer.
- `high-stakes-no-grid-wait`: el marcador de la grilla (CESAR1) no espera a nadie; corren los invitados con lowrider al arrancar y los que suben antes de la cuenta atras; los de a pie reciben un aviso. Apagado: espera de 12 m y de lowrider como antes.
- `high-stakes-guest-blips`: el invitado conserva los blips de entidad espejados (autos NPC) durante la carrera; solo reemplaza los de coordenadas por los suyos. Apagado: se borran todos los blips espejados.
- `high-stakes-board`: tabla de posiciones (hasta 10 filas) dibujada con el estilo del menu de SA para anfitrion e invitados; el puesto de cada invitado sale de la misma tabla. Apagado: solo el texto "High Stakes: puesto/total".
- `high-stakes-finish-notice`: aviso de quien falta en la meta (nuevo tipo `RACE_FINISH` de `MISSION_WAIT_NOTICE`).
- `high-stakes-end-cleanup`: al ganar, marca el pase para `CStoryProgress`, y el anfitrion y los invitados quitan el icono de contacto de Cesar. Apagado: el icono se queda en los invitados.
- Protocolo 0.4.46-alpha: `STORY_RACE` lleva las filas de la tabla y `END` lleva `type=1` si se gano; `PREPARE` con `type=8` es solo un aviso "sube a un lowrider".

## T81: intro independiente
- Cliente, `UserFiles\coopandreas.ini`, sección habitual: `intro-independent=true` (default). Usar el mismo valor en todos.
- INTRO (id 2) corre local sin lock ni autoridad: no espeja y rechaza paquetes de misión entrantes durante su ejecución. No cambia F1, progreso, dinero ni estrellas.
- Big Smoke y demás marcadores esperan al jugador todavía en INTRO aunque está cerca. Al terminar vuelve a las reglas normales. CCutscenePartners no incorpora compañeros; CCutsceneSkipVote oculta las copias durante cinemáticas.
- `false`: comportamiento anterior, incluido bloqueo de la intro. Sin cambios de protocolo ni SCM.

### T87: ocultos adicionales de cinematica
- Cliente `UserFiles\coopandreas.ini`: `cutscene-hide-extras = true` por defecto (usar el UserFiles del modo activo; reiniciar). Oculta entidades visibles de building/dummy/object a 2 m de cada REMOVE de la escena local; excluye CCutsceneObject y restaura las que oculto al salir. No transmite estado por red.
- `false`: conserva la ocultacion nativa, sin extras; el diagnostico `CoopAndreas_cutscene.log` sigue activo (inicio y +2 s, candidatos a 30 m). Tambien funciona en individual, solo para su propia escena.
- Cliente [config]: `garage-sync=true` (protocolo 0.4.45-alpha). Sincroniza la apertura y el cierre. Los garajes de misión aplican el estado del script en coop y solo el movimiento de puerta en individual. Talleres, casas y depósitos comparten el movimiento; su lógica local sigue a cargo de cada GTA. `false`: puertas locales.

## T93 - Los Sepulcros
`coop-los-sepulcros=true` (cliente, `UserFiles\coopandreas.ini`, mismo valor en todos): SWEET7 vanilla usa un auto por invitado cercano a pie al salir en Greenwood y al huir en Admiral, esperas de convoy de 50 m en marcadores, SWEET7A con rutas/mocap y escenas de camara fija fuera de plano. Apagado conserva comportamiento anterior. Requiere `mission-sync-rules` para autos/esperas y `cutscene-partners` para escenas; dano/bajas siguen `mission-guest-counts` y `ped-damage-authority` existentes, independientes de este toggle. No otorga armas, dinero ni estrellas.

- Cliente `[config]`: `coop-running-dog=true` (T94, SMOKE2/id 28). Autos T40 propios para invitados a pie al conducir el dueno el 466 inicial; destino espera a 50 m. El chequeo de perdida de 300 m considera participantes vivos de la misma area. SMOKE2A/B usan rutas/mocap existentes por rango u ocultan sin pista; escenas por script fuera de plano. `false`: comportamiento anterior. Requiere `vanilla-scripts`, reglas de mision y sistemas existentes de vehiculos/escenas encendidos. Sin protocolo; sin revisar/probar/instalar.

- Cliente `[config]`: `coop-wrong-side-tracks=true` (T95, SMOKE3/id 29). Autos iniciales 466 y Sanchez 468 T40 por invitado cercano a pie, Tec9/1000 para participantes cercanos al montar el dueno la Sanchez; llegadas esperan a 50 m. Perdida del tren 200/320 m y alejamiento del Vago 50 m consideran participantes vivos/misma area. SMOKE3A usa rutas/mocap u oculta; escenas por script fuera de plano. `false`: comportamiento anterior. Requiere vanilla-scripts, mission-sync-rules, mission-player-equipment (arma), cutscene-partners (escenas), sistemas T40/espejo y ped-damage-authority (bajas). Sin protocolo; sin revisar/probar/instalar.

## T96 - Just Business
Cliente UserFiles/coopandreas.ini: coop-just-business=true (por defecto).
DRUGS1 vanilla: 466 propio por invitado cercano a pie, moto 581 propia antes de playback, cola T40 al embarcar CJ, convoy inicial a 50 m, proteccion de motos ante warp 0430 del dueno y escenas SMOKE4A/por script (incluido interior 18).
false conserva comportamiento previo. Requiere mission-sync-rules y sistemas existentes T40/espejo/equipo/cutscene-partners para sus respectivas partes. SIN REVISAR / SIN PROBAR.
- Cliente `[config]`: `menus-estilo-sa=true` (default; solo apariencia). Todos los menus/paneles ImGui del mod (F1 modo, F8 trucos, F9/animaciones, desafios, lobby VS, mision coop, voz) usan paleta de SA: panel negro semitransparente sin redondeo, borde negro, texto gris claro, seleccion/hover celeste del menu de pausa (172,203,241), fuente Arial Bold, espaciado segun resolucion. `false`: estilo anterior (azul oscuro, Segoe UI). No cambia teclas, opciones ni logica. SIN REVISAR / SIN PROBAR EN JUEGO.

## T97 - Life's a Beach (MUSIC1) y autos de invitados por tramo
Cliente `UserFiles/coopandreas.ini`, todos `true` por defecto; `false` = comportamiento anterior. SIN PROBAR.
- `dance-guest-story=true`: el invitado del baile (T54) se valida como el del lowrider: en misiones de historia no hay CCoopMission (solo en secundarias), así que antes todo invitado rechazaba el baile con `not-participant`. `false`: chequeo anterior (nadie entra al baile en historia). `coop-dance=false` sigue apagando todo el baile coop.
- `music1-beach-arrival=true`: el LOCATE de 50 x 50 m de la fiesta (MUSIC1_3053, centro 526.84,-1885.19) que arranca la escenita "hay una fiesta" espera a los jugadores de la misión a 60 m (chat "Esperando a ..."; log `rule-wait-beach` / `rule-beach-arrival`), y el ajuste al piso del host de esa escena (MUSIC1_14856) ya no teletransporta a los que están a 60 m o menos (log `rule-teleport ... near-kept=N`). `false`: arranca con el host solo y junta a todos.
- `mission-audio-zones=true`: `SWITCH_AUDIO_ZONE` (0917) de una misión sincronizada llega a los invitados (música de la fiesta 'BEACH' de MUSIC1, 'LOWRIDE' de SWEET6, 'MADDOGL' de MANSIO1, 'AWARDS' de MUSIC3). Al terminar la misión del host (o perderlo) el invitado apaga las zonas que le prendió la red (log `rx-audio-zone`, `audio-zone-reset`). Un invitado que entra a mitad de misión no la recibe. `false`: solo el host las oye.
- `mission-guest-car-sections=true` (con `vanilla-scripts=true`): en la lista `requiresHostCar` de `CMissionSyncRules.cpp`, un script cuyo bloque original de `main.scm` se reconoce (offset, tamaño y FNV-1a) excluye solo sus tramos en vez de la misión entera; fuera de esos tramos vale `mission-any-player-in-car`. Por ahora solo MUSIC1 y SMOKE3 tienen tramos; el resto de la lista sigue excluido entero. Log `rule-guest-car-sections script=... match=`. `false` (o bloque distinto): misión entera excluida como antes.
  - MUSIC1 excluye `MUSIC1_14856..15131` (escena de llegada a la fiesta: guarda y gira el auto en que está el host; T12 MUSIC1.txt:2373/2381).
  - SMOKE3 excluye `SMOKE3_10370..16921` (etapa `80@ == 2`, persecución del tren: drive-by de Smoke y distancias del host al tren/Vagos; T12 SMOKE3.txt:1535/1578).

## Sync de baile, ropa y daño (2026-11-11, Claude, rama `sync`)
Cliente `UserFiles/coopandreas.ini`, todos `true` por defecto; `false` = comportamiento anterior. SIN PROBAR.
- `dance-side-by-side=true`: en el baile de MUSIC1 el invitado baila a 1,25 m del host (perpendicular a la cámara fija, esquivando peds, la furgoneta y paredes) y su cámara se corre la mitad: los dos salen en cuadro. `false`: 3 m al costado del rumbo con la cámara propia (no se veían).
- `player-full-rebuild=true`: `CClothes::RebuildPlayer` arma siempre el CJ completo (sin la caché `PlayerClothes`). `false`: armado incremental del juego (un CJ remoto podía salir con la ropa del jugador local tras una cinemática).
- `ped-damage-any-player=true`: un NPC con `SET_CHAR_ONLY_DAMAGED_BY_PLAYER` (bInvulnerable) recibe el daño/la muerte autoritativos de cualquier jugador coop. `false`: el dueño rechaza el daño de otro jugador y la copia revive (DRUGS1 59@).
- `mission-guest-vehicles-self-board=true` (T98): en Drive-By, Los Sepulcros, Running Dog, Wrong Side of the Tracks y Just Business (y la moto de Smoke en Just Business) los vehículos extra de los invitados se estacionan apenas la misión crea el vehículo del host (no cuando el host se sube), al lado, con blip, la cantidad mínima (asientos libres del host, un 4 puertas compartido o motos de a 2), y **nadie es subido**: cada invitado se sube solo. Sentar invitados en los asientos libres del auto del host al subir el host sigue igual. Log `rule-guest-vehicle ... park-only=1` y `phase=host-seats`. `false`: se crean al subir el host y se mete a cada invitado.
- `mission-host-driver-hint=true` (T98): un invitado al volante de un vehículo que hizo la misión, donde la misión exige al host (lista `requiresHostCar` o tramo excluido de `mission-guest-car-sections`, p. ej. la persecución del tren de SMOKE3 o todo Running Dog), ve en el cuadro de ayuda "Solo <host> puede manejar este vehiculo en esta mision" (cada ~6 s). Va en `MISSION_SCRIPTED_EXIT` con opcode `0x7FFF` (sin cambio de protocolo; un invitado con una versión anterior lo tomaría como "bajate"). Log host `rule-host-driver-hint`, invitado `rx-host-driver-hint`. `false`: sin aviso.
- `mission-guest-car-host-reach` (T98): **sin efecto desde 2026-11-12**: el host espera a 12 m en todas las misiones (pedido del usuario), y los invitados tambien (ya no 50 m en las misiones de LS).
- `music1-garage-host-driver=true` (T98): en Life's a Beach, al abrirse el garaje del final (`OPEN_GARAGE`, MUSIC1_11920) con el host de acompañante y un invitado al volante de la furgoneta, el invitado sale y el host queda al volante (la secuencia `TASK_CAR_DRIVE_TO_COORD` de `$scplayer`, MUSIC1_12313, no terminaba y la escena quedaba colgada hasta saltearla). Log `rule-music1-garage-host-driver`. `false`: como antes.

- `skip-death-arrest-help=false` (cliente, F1): activarlo omite los avisos y esperas del tutorial de primera muerte y arresto en scripts originales.

- `dance-team-score=true` (cliente): para Life’s a Beach, contabiliza puntos al cierre con 2500 por bailarín. Apagado conserva la suma directa anterior en el HUD del dueño.

- `recruit-dismiss-sync=true` (cliente): el servidor transfiere los reclutas de Grove al jugador que los reclutó para G y permite despedir las copias de población aleatoria con H.

- `mission-wait-scenes=true` (cliente, 2026-11-12, SIN PROBAR): toda cinemática y escena de misión espera a los jugadores de la misión. La autoridad (dueño del script) retiene el script justo antes de `START_CUTSCENE` (02E7) o `SWITCH_WIDESCREEN` encendido (02A3) hasta que todos los incluidos (vivos, no individuales) estén en el mismo lugar (mismo interior o ambos afuera, a 35 m afuera / 80 m adentro; con auto cuenta el auto). El aviso de quién falta sale en la caja de ayuda de todos (`mission-wait-notices`; si no, chat). Sale solo a los 90 s. Logs `rule-wait-scene`, `rule-wait-scene-go`, `rule-wait-scene-giveup`. `false`: las escenas arrancan como antes. Sin cambio de protocolo.
- `mission-guest-train=true` (cliente, 2026-11-12, SIN PROBAR): Catalyst (RYDER3), el invitado queda pegado al vagón trasero junto al dueño (ATTACH_CHAR_TO_CAR, 1,5 m más adelante por jugador, a los lados) para lanzar cajas desde el tren en marcha; se despega al terminar el lanzamiento. Depende de `mission-guest-actions`. Log `guest-action train-attach`. `false`: el invitado no se pega solo.
- `mission-scene-prelude=true` (cliente, 2026-11-12, SIN PROBAR): la espera de escenas (`mission-wait-scenes`) empieza en el PRIMER comando que prepara la escena (fundido a negro `DO_FADE` 016A, `SELECT_INTERIOR` 04BB con interior distinto de 0, `LOAD_CUTSCENE` 02E4), no recien en `START_CUTSCENE`/barras. Antes el fundido, el cambio de area visible y la carga de la cinematica ya se habian replicado a los invitados (pantalla negra / mundo vacio, hipotesis) mientras se los esperaba. Una vez liberada la escena, sus comandos pasan 15 s (se renueva con las barras puestas). Log `rule-wait-scene opcode=016A...`. `false`: solo `START_CUTSCENE` y barras como antes.
- `mission-hold-on-entry=true` (cliente, 2026-11-12, SIN PROBAR): cuando la autoridad entra a un interior durante una mision de historia (el area del jugador pasa a otro distinto de 0), TODO su script se detiene (ni textos, ni camara, ni escenas) hasta que los demas jugadores de la mision esten en el mismo interior (80 m); aviso "Esperando a que X entre". No teletransporta. Tope 120 s. La ventana de entrada de 30 s (`mission-wait-on-entry`, que si teletransporta al host) ahora espera tambien a los que vienen caminando (afuera a menos de 60 m de la puerta, hasta 2 min). Home Invasion (GUNS1) incluido (el `SuppressGather` de T91 sigue sin teletransportar). Logs `rule-hold-entry-open`, `rule-hold-entry`, `rule-hold-entry-go`, `rule-hold-entry-giveup`. `false`: como antes.
- `scene-guest-end-near-host=true` (cliente, 2026-11-12, SIN PROBAR): al terminar una escena con barras (`CCutscenePartners::ReleaseSceneGuests`) el invitado local queda junto a la autoridad (lugar seguro alrededor de el, `CCommandTeleportPlayersToHostSafely::FindSafeSpots`) en vez de volver a la posicion guardada al empezar a ubicarlo, que en Home Invasion ya era dentro del garaje cerrado (el gather de la mision lo habia metido antes). No lo mueve si ya esta a menos de 4 m con linea de vista, ni si algo lo movio mientras tanto. Log `scene-guest-end-near-host`. `false`: restaura la posicion anterior (JB1).
- `cheat-menu-all=true` (cliente): el menu F8 lista los 91 trucos del juego (todos los slots de CCheat salvo el 59, sin codigo) con buscador, categorias y scroll; verde = activo. `false`: la lista corta de antes. Los que estan sincronizados (CCheatSync) se propagan solos; clima solo del host.
## Grupo B 2026-11-12 - Just Business y cinematicas (Claude Sonnet, SIN PROBAR)
Cliente `[config]` de `UserFiles\coopandreas.ini` (cada cliente), todos `true` por defecto; apagado = comportamiento anterior:
- `just-business-bike-escort`: cada invitado va de acompanante en una moto con un Grove Street que repite las grabaciones de la moto de Smoke con 1 s / 2 s / 3 s de retraso (`CJustBusinessEscort`). Apagado: una moto propia estacionada por invitado (T96/T98).
- `just-business-no-marker-wait`: en DRUGS1 los marcadores de la mision no esperan a los demas jugadores. Apagado: espera a 12 m como en el resto de las misiones.
- `cutscene-partner-smooth`: el compañero que camina/corre junto a CJ en una cinematica o escena usa velocidad suavizada, sin cambio brusco caminar/correr y con entrada rapida del primer clip. Apagado: el calculo anterior.
- Sin interruptor: el arreglo de `ReleaseSceneGuests` (el invitado no vuelve a la posicion de antes de la escena si cambio de interior; es un error corregido, no un sistema nuevo).
- `mission-gather-skip-near=20` (cliente, 2026-11-12, SIN PROBAR): metros. Cuando el script de la mision mueve al dueño (al pisar un marcador, antes de una escena), los jugadores que ya estan a esa distancia en el mismo interior no se teletransportan a el. `0` = se teletransporta a todos (como antes). La espera de los marcadores pasó de 12 m a 4 m.
- `own-static-blips=true` (cliente, 2026-11-12, SIN PROBAR): con scripts originales cada jugador conserva sus propios iconos del mapa (contactos de mision y blips de su partida). De la "foto del mundo" del host solo se crean los blips de la mision coop que juegan juntos, y cada foto nueva reemplaza solo esos. `false` = la foto del host reemplaza todos los iconos del invitado (como antes). Log: `rx-static-blips ... own=1 made=N`.
