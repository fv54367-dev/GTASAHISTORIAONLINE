# TESTEAR_HOY — qué probar (actualizado 2026-11-12)

Pruebas automáticas: Claude corre `tools/prueba_auto.py` antes de pedirte que pruebes (ver WORKFLOW.md).

> Scripts originales (`vanilla-scripts=true`). Todo lo de acá está SIN PROBAR en juego. Lo confirmado se borra (queda en git y en tags `probada-*`); los crashes difíciles de repetir no se anotan. `[x]` funciona · `[N]` no funciona · `[I]` funciona con cosas por corregir. Cada punto: "Interruptor: x" = poner `x=false` (cliente `coopandreas.ini`, server `server-config.ini`; ver `INTERRUPTORES.md`) vuelve a lo anterior. Si falla, pasar `CoopAndreas_mirror.log` de los dos.

## Rama `peticiones-lyrax` (pedidos de Lyrax, 2026-11-13; canal de la rama, protocolo 0.4.49)
1. TAB: mantenerlo apretado con 2-4 jugadores. Arriba a la izquierda: logo, "Jugadores 2/4", tu fila primero con barra amarilla y "Tú" (con tilde), dinero verde de cada uno (el del otro aparece en <= 5 s y cambia al gastar), vida y blindaje que bajan al recibir daño, arma en mano y ping "NN ms" verde/amarillo/rojo. Nombre largo: se achica sin pisar las barras. Otro jugador en F1 o recién entrando: fila con barras vacías. Interruptor: `player-list-coopsa`.
2. Marcador del auto del invitado: en una misión con autos para invitados (Drive-By, Los Sepulcros, Just Business...) el invitado se sube al suyo: el ícono y la flecha encima del auto desaparecen (para él y para el host); al bajarse vuelven. Interruptor: `guest-car-blip-hide`.
3. `/tpm`: poner un marcador en el mapa y escribir `/tpm` a pie, manejando y desde un interior: aparecés en el marcador sobre el piso (con el auto si manejás). Sin marcador avisa. Interruptor: `chat-tpm-fijar`.
4. `/fijar`: subirse al techo de un auto que maneja el otro, escribir `/fijar` y que arranque, doble y frene: no te caés, girás con el auto y podés apuntar/disparar. `/fijar` otra vez o saltar te suelta; si el auto explota o desaparece, también. Sin auto debajo avisa.

## Probar ahora (tandas `claude_abiertos` y `claude_prompts`, 2026-11-12)
**Jugar libre, dos jugadores cerca**
1. NPC a pie sin saltos. Seguir un recluta o mirar peatones caminando/corriendo: en el invitado la copia camina fluida, sin tirones cada medio segundo, y frena sin patinar. Interruptor: `npc-velocity-sync` (en el invitado).
2. Animaciones del otro jugador. Uno compra en máquina expendedora, come en Cluckin' Bell, usa el gimnasio, se sienta o usa el teléfono: el otro le ve la misma animación; al terminar vuelve a quieto/caminar sin T-pose. Alejándose o entrando a un interior la copia no la hace en el lugar equivocado. Logs `player-anim-send` / `player-anim-play`. Interruptor: `player-anim-mirror`.
3. Iconos propios. El host carga una partida DISTINTA a la del invitado: el invitado, fuera de misión, sigue viendo SUS contactos (Sweet, Ryder, Cesar...); en misión coop ve los blips de la misión y al terminar se van. Si falta o sobra un ícono: cuál y qué partida tenía cada uno (log del invitado `rx-static-blips own=1 made=N`). Interruptor: `own-static-blips`.
4. Armas. Dar/recibir armas, cambiar varias veces, tiroteo largo: nadie queda con el arma invisible o manos vacías a la vista del otro; en el log `perf` el campo `pinned` queda bajo y estable. Interruptor: `weapon-model-release`.
5. Telemetría. Sesión de 1 h o más y mandar `CoopAndreas_mirror.log`; buscar `perf t=`: si caen los FPS, ver qué número sube sin parar (commit, stream, models, pinned, pools). Interruptor: `perf-telemetry`.
6. `/actualizar` (alias `/refrescar`). A muere/arrestado y se recupera, B lo ve tirado: B escribe `/actualizar` y A aparece de pie con vida y arma. Si todos están bien, avisa que no hay nadie. Con A muerto de verdad o arrestado no lo toca; en cinemática no hace nada. Con `remote-revive-auto` se arregla solo a los 4 s (log `remote-refresh player=`).
7. Cuatro jugadores o F1 individual: ver que no cambió nada raro en NPC/animaciones.

**Cop Wheels (HEIST4)** — Interruptor: `coop-mission-machines` (+ `mission-guest-counts`)
1. El invitado sube a UNA moto de misión del dueño (si no lo deja subir, anotarlo: es el supuesto sin confirmar), la lleva a la rampa detrás del Packer y la carga: queda en el camión, el contador del dueño (uno solo) sube sin que el CJ del dueño se mueva y el invitado se baja al lado con un aviso. La moto cargada se ve también en el invitado.
2. Bordes: 3-4 jugadores (dos motos distintas cuentan las dos); invitado en F1 o muerto no cuenta; se desconecta o muere con la moto sin cargar: el script vuelve a pedirla.

**Home Invasion (GUNS1)** — Interruptores: `coop-home-invasion`, `teleport-load-interior`, `mission-hold-on-entry`, `mission-wait-scenes`
1. Entrada: el host entra a la casa y en ~1 s el invitado aparece ADENTRO al lado (log del host `rule-hold-entry-teleport`; del invitado `teleport-load-interior area=8`) y ve la casa normal; recién ahí sale "Debes guardar silencio". Si no apareció se reintenta cada 10 s y a los 45 s sigue (`rule-hold-entry-giveup`).
2. El host entra y el invitado queda afuera: la cinemática del interior espera ("Esperando a que X entre..."). Al terminar adentro, si el host sale y el invitado queda: la de salida espera ("...salga").
3. Salir con una caja y volver a entrar: NO hay "Esperando..." (solo la primera entrada espera).
4. Caja: el invitado se acerca, pulsa entrar junto a la caja, espera confirmación; la lleva su CJ (copia remota en el dueño); cruza la puerta con el dueño dentro y fuera; en la furgoneta pulsa entrar: una sola entrega, sin caja pegada ni crash. Con 3-4, dos piden la misma caja: gana uno; también contra el dueño. F1/desconexión/muerte/fallo: caja libre donde estaba el portador.
5. Cajas en paralelo: cada uno levanta la suya (log `home-invasion grant`); dos a la misma: solo el primero. Dueño carga otra: entrega nativa sin regresión y las siete flechas en el invitado.
6. Ruido: una sola barra para todos; el invitado hace ruido y sube; llena = coronel despierto; con el host afuera y el invitado adentro la barra sigue y a 100 falla para todos (`home-invasion woke-outside`); al volver el host no se duplica. Individual/abandono/desconexión no suman.
7. Entrega sin esperar: el host entrega con el invitado adentro (sin "Esperando a... salga") y al revés; las entregas salen una por vez.

**Catalyst (RYDER3)** — Interruptores: `mission-wait-scenes`, `mission-scene-prelude`, `mission-guest-train`, `train-sync-rail`, `scene-guest-end-near-host`, `mission-guest-actions`
1. Primera cinemática: con el invitado a unos metros el host NO se funde a negro ni arranca hasta que llega (a 35 m); el invitado ve el mundo y se mueve ("Esperando a X"). Con 3 espera al que falta; a los 90 s sigue sola (`rule-wait-scene-giveup`).
2. Mini cinemáticas (barras negras): igual, esperan al que quedó atrás o en otro interior. Después de la mini cinemática de los Ballas el invitado cerca y a la vista NO se teletransporta (solo si >25 m o tapado).
3. Tren: el tren del invitado va pegado al del host sin saltos (`train-sync: copy pos` vs `host pos` difieren <3 m, comparar x,y,z cada 5 s). El invitado queda ARRIBA del vagón trasero junto al dueño (`guest-action train-attach`, `train-check away=` >4 m = se vuelve a pegar); con 3 quedan a los lados; al terminar el lanzamiento se despega.
4. Lanzamiento (T66): invitado sobre el vagón (no sentado) mantiene disparo (Circle/L1) para cargar potencia y suelta mirando a Ryder; ve ayuda de potencia y la caja física la crea el dueño; solo el chequeo nativo de Ryder suma. Dos invitados pueden lanzar (500 ms mínimos por persona). Fuera del tren se rechaza; cambio de foco entre dos GTA no lanza; F1, desconexión, reinicio.
5. Un tren de tráfico (subte/carga en estación): el invitado lo ve arrancar y frenar a la vez que el host, sin tirones. Interruptor: `train-sync-rail`.

**Just Business (DRUGS1, T96 y 11-12)** — Interruptores: `coop-just-business`, `just-business-bike-escort`, `just-business-no-marker-wait`
1. Con 2 y luego 3-4. SMOKE4A: rutas distintas, sin cruces ni extras en primer plano; saltar la escena también.
2. Interior 18 al empezar la charla: el invitado queda DENTRO (no aparece afuera al terminar la escena).
3. Salida: 466 por invitado cercano a pie (sin ocupar el asiento de Smoke); quien ya conduce conserva el suyo; la llegada espera a 50 m.
4. Azotea: cada invitado sale de acompañante en una moto con un Grove manejando (`just-business-escort create`, `start slot=N path=250`..); el 1.º 1 s después de la moto de Smoke, el 2.º 2 s, el 3.º 3 s; dispara desde atrás. Si no aparecen o van raro: log del host `just-business-escort start-skipped`.
5. Cruzar marcadores rojos con el host solo, sin esperar a los invitados: avanza sin cartel (en otras misiones la espera a 12 m sigue).
6. Moto: una 581 por invitado a pie, sobre suelo; conservan control tras cámaras dirigidas, salto, canal y puente; medir retraso frente a Smoke. Un invitado dispara a perseguidores: bajas y explosiones por daño 051C. Limpieza al final sin motos/blips.
7. Muerte/arresto falla para todos; mantener 2 saca solo al invitado; desconexión/otro interior cancela su cola; F1 no recibe vehículos ni cuenta.
8. El invitado mata a los rusos del techo (el de MP5 que antes revivía): mueren y no se levantan (log del host `ped-damage-apply ... after=0`). Interruptor: `ped-damage-any-player`.

**Cinemáticas con compañero** — Interruptor: `cutscene-partner-smooth`
1. Wrong Side of the Tracks (SMOKE3A) y otra con caminata (Tagging Up Turf, OG Loc): el compañero camina/corre junto a CJ sin tirones, el primer paso no sale rígido.

**Life's a Beach (MUSIC1)** — Interruptores: `coop-dance`, `dance-team-score`, `dance-side-by-side`, `dance-guest-story`, `music1-beach-arrival`, `mission-audio-zones`, `fade-guard`, `player-full-rebuild`
1. Fiesta de la playa: el host llega primero y el invitado lejos: el host NO ve la escenita hasta que el invitado llega a ~60 m ("Esperando a ..."); luego arranca para los dos sin teletransportar (log `rule-teleport players=0 near-kept=1`). Música de la playa en el invitado cercano (`rx-audio-zone name=BEACH on=1`); al terminar o fallar se va.
2. Baile con 2-4: cada uno en su lugar a ~1,25 m, flechas, música y cámara propias, en cuadro en las cámaras fijas en las dos pantallas, sin atravesar la furgoneta ni NPC (`dance-spot slot=0`, `dance-join`, `dance-guest-started`; si no entra: `dance-skip reason=` anotarlo). CJ baila en las otras pantallas (no verificado).
3. Puntaje: "EQUIPO X / 5000" arriba a la derecha (verde al llegar); al unirse el invitado sale en chat "Baile en equipo: meta 5000 puntos entre 2 bailarines"; al terminar "X de 5000" y se aprueba si X >= meta (3: 7500, 4: 10000). Uno solo puede hacer >2500 y el otro casi nada. Log `dance-team-result participants= total= required=`. Con `dance-team-score=false`: suma de antes (meta 2500). El contador nativo de cada bailarín muestra solo su puntaje.
4. Últimos puntos llegan antes del resultado (espera máx 3 s); repetir la misión no reutiliza puntos. Invitado abandona/desconecta: no falla a los demás; muerte/arresto sí. Dueño cancela: limpia baile/cámara/control en todos. F1 individual, otro interior, >40 m: no inicia DANCE invitado.
5. Si el invitado está lejos (>40 m) o no entra, su pantalla vuelve a verse en ~4 s, nunca negro permanente (`fade-stuck-restore`).
6. Después del baile (y de cualquier cinemática) el invitado sigue con SU ropa en la pantalla del host.
7. Camioneta al garaje: el invitado maneja y el host va de acompañante: el host pasa al volante, la furgoneta entra sola y la escena termina sin saltearla (`music1-garage-host-driver`). Invitado maneja solo (host afuera): ¿avanza? anotar y mandar log (`rule-any-player-in-car` / `rule-guest-car-miss`). Después del baile el invitado maneja la camioneta y el host a pie: avanza (entrega espera al host cerca).

**Avisos de espera, lanzadores y progreso (todas las misiones)** — Interruptores: `mission-wait-notices`, `native-hints`, `sync-local-text-vars`, `guest-launcher`
1. El INVITADO entra primero a un marcador de inicio (host lejos): el host ve "Te esperan en el marcador para empezar la mision" (log `rx-wait kind=0 mine=1`); con 3 el otro invitado ve "Esperando a <host>...". Host en el marcador sin los otros: "Esperando a X en el marcador..." y el invitado lejos "Te esperan...", nada en el chat; se va ~2 s después de que llegan. Invitado primero y host lejos: "Esperando a <host>..." (`rule-start-ask`).
2. Marcadores de MITAD de misión: el host ve "Te esperan en el marcador para seguir la mision" (`rule-host-awaited`), los invitados "Esperando a <host> para seguir"; igual con salir/entrar de interior y playa. Si la misión muestra su propio cuadro de ayuda, el aviso no lo tapa. Con 3 el tercero ve "Esperando a <el que falta>".
3. Los dos se esperan a 12 m de los marcadores (se sacó el 50 m de LS).
4. Lanzadores de Sweet/Ryder/Smoke/Strap en el invitado: arrancan los que el host tiene vivos aunque los contadores no coincidan (`guest-launcher start name=RYDER`). Home Invasion fuera de hora: el invitado ve "Vuelve entre las 12:00 y las 20:00" y al host "Te esperan".
5. Cada uno guarda SU progreso: el invitado guarda en una casa, carga SOLO y tiene sus propias misiones (`guest-launcher save-own`). Una misión coop terminada juntos SÍ cuenta.
6. Progreso distinto en cualquier cadena: si uno ya hizo la misión del marcador y el otro no, no arranca y ambos ven "Progreso distinto: X va por A y vos por B..." (`rule-start-progress`).
7. Textos nativos: de noche/día según la misión (Los Sepulcros 9-17, Home Invasion 12-20, Life's a Beach 22-6, Management Issues 12-5, House Party / Ice Cold Killa / Amphibious / Black Project / Up Up and Away 20-6) el invitado en el marcador fuera de horario ve el "vuelve entre..." abajo; dentro de horario nada. Cambiar la hora con F8. Misión coop en curso (otro intenta empezar), cancelar, desconexión del dueño, caída de un compañero: ayuda arriba a la izquierda. Con `native-hints=false`: solo chat.
8. Subtítulos: en Just Business tras la cinemática el invitado ve los diálogos SMO4_AA... (`rx-text op=00BC key=SMO4_AA`); en la cinemática de inicio ve los subtítulos (`table-load ... key=cutscene`). Con `sync-local-text-vars=false` no ve los de 237@s.

**Autos de invitados (Drive-By, Los Sepulcros, Running Dog, Wrong Side, Just Business, Life's a Beach)** — Interruptores: `mission-guest-vehicles-self-board`, `mission-host-driver-hint`, `mission-guest-car-host-reach`, `mission-guest-car-sections`
1. Mínimo de autos: Running Dog / Wrong Side / Just Business con 2: al subir el host al 466 con Smoke el invitado aparece sentado atrás (sin auto extra). Con 3-4: 2 atrás y el que sobra en un auto propio al lado. Drive-By y Los Sepulcros: un solo auto para todos los invitados (uno maneja). Wrong Side, tramo de la Sanchez: de a 2 por moto. Si falla: `rule-guest-vehicle` (`host-seats=`, `vehicles=`) y `rule-guest-host-seat dropped`.
2. Al terminar la cinemática de Drive-By/Los Sepulcros ya hay un auto extra con blip junto al Greenwood (nadie es metido adentro); el invitado maneja el Greenwood con los 3 aliados y el host lo sigue: avanza.
3. Aviso "Solo <host> puede manejar este vehiculo en esta mision" cuando el invitado se sienta al volante en Running Dog y en la persecución del tren de Wrong Side.
4. Wrong Side antes de la persecución (466 con Smoke): si el invitado está en el auto de la misión, la acepta (`rule-guest-car-sections script=SMOKE3 match=1`); la persecución de la Sanchez sigue exigiendo al host.
5. Just Business: el invitado maneja el auto con Smoke y el host va a pie u otro auto: avanza. Moto de Smoke: moto extra con blip, el invitado se sube solo.

**Drive-By (SWEET4, T92)** — Interruptor: `coop-drive-by`
1. Con 2 y 3-4: al montar CJ su auto con los tres aliados, cada invitado a pie recibe un auto cercano y fuera de estructuras; quien ya usa uno lo conserva. Tec9 con munición; conductor dispara a los lados.
2. SWEET4A completa y saltada: rutas separadas, caminar con mocap; sin clips, oculto. Llegada a Ballas y regreso: nadie atraviesa el auto lleno ni tapa la toma.
3. Invitados matan Ballas de los cuatro grupos, incluso simultáneo: baja/contador/vida/blips comunes, sin doble conteo. Uno a >50 m demora la escena; otro interior no satisface la espera.
4. El dueño repinta sin meter todos los autos al taller. Estrellas del invitado no cambian por las del dueño. Regresar juntos a Grove (50 m).
5. F1 individual no participa; muerte/arresto falla para todos; mantener 2 saca solo al invitado; desconexión deja continuar. Reintento: una sola copia por invitado.

**Los Sepulcros (SWEET7, T93)** — Interruptor: `coop-los-sepulcros`
1. Con 2 y 3-4: SWEET7A completa y saltada (acompañantes por ruta; sin clip fuera de plano). Al volver, control y colisiones normales.
2. El dueño recluta los homies y lleva a Sweet; invitados a pie reciben cada uno un Greenwood cercano y visible; el que ya conduce conserva el suyo; sin sitio seguro no crea en pared (no hay reintento).
3. Cementerio: todos ven texto/reloj/blips; el marcador espera a 50 m; escenas fijas sin invitados atravesando; invitados matan guardias/Kane y el dueño cuenta la baja una vez.
4. Huida en Admiral: invitados a pie reciben Admiral propio; regreso a Grove espera al grupo; estrellas y dinero propios.
5. Tras fallo/salto/muerte/abandono/desconexión; F1 y entrada tardía no reciben auto ni escena. Logs `rule-guest-vehicle case=los-sepulcros`, `rule-wait`, `scene-script-rule mission=20`.

**Running Dog (SMOKE2, T94)** — Interruptor: `coop-running-dog`
1. El dueño entra al 466 con Smoke; cada invitado a pie recibe auto propio separado; quien trae auto lo conserva. Llegada: espera al último a 50 m sin amontonar coches.
2. SMOKE2A/B completas y saltadas: ropa propia, rutas, sin atravesar actores; cámaras fijas de carrera/azotea con invitados ocultos y restaurados.
3. Persecución: dueño a >300 m con invitado vivo junto al fugitivo en la misma área: no pierde; todos lejos: falla. El invitado mata al fugitivo a pie o en auto: victoria nativa. Si el fugitivo escapa al destino tras 180 s sigue fallando.
4. Tercero individual, muerte/arresto, abandono, desconexión, invitado lejos/otro interior, reintento. Sin sitio seguro no crea copia (usar auto de calle).

**Wrong Side of the Tracks (SMOKE3, T95)** — Interruptor: `coop-wrong-side-tracks`
1. Con 2 y 3-4: SMOKE3A (rutas/escucha/caminata, sin tics). El dueño conduce el 466 con Smoke y cada invitado a pie recibe auto sin meterse en pared.
2. Estación: el convoy espera a 50 m; escena completa/saltada dejan extras fuera de plano. En la Sanchez cada incluido cercano recibe Tec9/1000; Smoke conserva el asiento de pasajero; 3 copias sin solaparse.
3. Un invitado mata Vagos del tren: baja y contador del dueño una vez, sin peds/trenes duplicados. Dueño >200/320 m con invitado dentro del rectángulo: no pierde; todos lejos: falla. El Vago a pie no desaparece con un participante a <=50 m.
4. Retorno con Smoke, espera 50 m, despedida fuera de plano. Reiniciar tras fallar: copias nuevas sin acumular trenes/motos. Bajarse antes de la etapa moto para recibir Sanchez.
5. F1 no recibe equipo; muerte/arresto falla para todos; desconexión cancela embarque.

**Escenas de invitados visibles (T98)** — Interruptor: `scene-guests-visible` (mirar las DOS pantallas; logs `scene-guest-place/keep/hide/restore`, `scene-guests-visible`)
1. Wrong Side (SMOKE3): escena por script con barras: el invitado a pie aparece parado al costado o detrás del host en las dos pantallas, no adentro de un auto ni tapando la cámara. SMOKE3A: sigue como compañero en el host. Al terminar o saltear vuelve a donde estaba y tiene control. En la escena donde CJ y Smoke corren, el invitado corre (`scene-guest-place ... run`; en .cut `Cutscene partner runs`).
2. Just Business (SMOKE4A y charla interior 18, salida, motos): invitado a pie al lado del host en las dos pantallas; en su moto queda en su moto; si el host camina el invitado camina detrás.
3. Drive-By, Los Sepulcros, Running Dog: igual; con el auto del host andando el invitado queda donde estaba (`reason=host-car-moving`).

**Cinemáticas y escenas por misión (T81-T87)**
1. Intro (T81, `intro-independent`): partida nueva simultánea y con segundos de diferencia: cada uno ve su aeropuerto completo, sin cartel de misión ocupada; saltear en uno no saltea al otro. Terminar uno antes e intentar Big Smoke: el marcador espera al que sigue en INTRO. Desconectar durante la intro. Logs `mission-start id=2` sin `mission-blocked id=2`. Si cierra sin log, debe quedar `.log` en `CoopAndreas_crashes`.
2. Big Smoke (T86), salida de casa: copias sentadas si hay asiento u ocultas si está lleno; ninguna corre detrás. Cementerio (INTRO1B): cada copia sigue su recorrido o queda oculta; ninguna dura ni reaparece en un punto viejo.
3. Cleaning the Hood: plano desde el piso sin invitados atravesados; al final vuelta a Grove con invitados fuera de plano; probar salto.
4. Drive-Thru (SWEET3/SWEET2B): entrar con auto y a pie. En auto, copia sentada en decorado del modelo/color de entrada a ~2 m detrás del auto de misión; a pie, oculta. 3-4: autos separados, sin duplicados al final (`scene-entry-car`, `scene-decor-car`). T87: la escena de la puerta de casa ("El respeto hay que ganarselo...") muestra solo la puerta del decorado en ambos; al terminar la del mapa reaparece (`cutscene-hide-snapshot`, `cutscene-hide-request`, `cutscene-hide-extra`; modelo 1498). Interruptor: `cutscene-hide-extras`.
5. Nines and AKs (SWEET2/SWEET3B), despedida de Emmet: invitados caminan con animación, sin quedar parados ni deslizarse (`scene-rule` en cutscene.log).
6. T85: Big Smoke y Ryder en ambos roles: la cabeza del otro no sube/baja con un tic; mover cámara/apuntar antes y durante la espera no altera la cabeza; al terminar/saltar, mirada y armas remotas vuelven.
7. T84: ropas/peinados bien distintos, cambiarse en tienda y barbería por turnos y empezar una cinemática: cada uno ve su propia ropa, pelo y cuerpo, también en una segunda cinemática. Log `cutscene-cj-rebuild` (full=1).
8. T58 (`cutscene-partners`): Big Smoke INTRO1A acompañante al lado de CJ sin atravesar actores; Cleaning the Hood SWEET2B compañero sentado en el auto; Ryder RYDER1A tomas/poses sin tapar; saltar por unanimidad y luego caminar/entrar en autos sin congelamientos. Dueño distinto del host, desconexión, muerte, `cuts.img` ausente (pose base, sin crash).
9. En todos: fin normal, salto, muerte/desconexión y abandono no dejan copias/autos decorativos congelados; F1, otro interior y lejos no reciben la puesta en escena. Interruptor: `cutscene-partners`.
10. T82 NPC de misión: iniciar Cleaning the Hood y ver a Ryder desde el inicio en el invitado; terminar Tagging Up Turf y ver a Sweet en la cinemática final; repetir tras cambiar de misión. Logs `ped-copy-fail` / `ped-copy-created`. Con 10 especiales ocupados: copia pendiente, no se borra ninguno.
11. T83 interiores (`interior-population-sync`): pizzería y barbería: el invitado entra primero, esperar 5 s, entra el host; al revés y juntos. Un solo dependiente visible, misma pose; comprar y cortarse el pelo por turnos; sale el primero y el segundo queda sin duplicado ni NPC por paredes. Muerte/desconexión, 3-4, F1. Logs `interior-owner`, `interior-publish`, `interior-adopt-service`.

**Maquinas y acciones del invitado** — Interruptores: `coop-mission-machines`, `mission-guest-actions`, `mission-guest-counts`, `coop-photos`
1. Air Raid (ZERO1): el invitado recibe su ametralladora junto a la del dueño; los derribos cuentan para todos; Enter deja el puesto.
2. Supply Lines (ZERO2): el invitado tiene su RC Baron en el mismo techo; sus tiros dañan las metas y cuenta en el dueño; invitado lejos: se lo trae a la puerta.
3. Robbing Uncle Sam (Ryder): cada invitado recibe su carretilla; levanta cajas y las lleva a los carritos: la caja cuenta en el dueño. Dos invitados con cajas distintas: cada caja la mueve uno; si se baja/muere/desconecta queda donde estaba. Las cajas de botín a tiros siguen siendo del dueño. Apuntado/disparo: ver T63 abajo.
4. New Model Army (ZERO4): el invitado pasa al interior de la mesa y recibe su Goblin con imán (hasta 8 s); disparar levanta barril o tabla 1 m debajo y lo suelta: el dueño ve el objeto colgando. Tabla sobre la zanja: el tanque cruza. Barril sobre tanque enemigo: explota y cuenta. Enter o Goblin derribado vuelve a CJ. Dos invitados: cada uno su Goblin; el mismo barril lo mueve el primero.
5. Up Up and Away (HEIST5): el invitado cercano (300 m) recibe su minigun junto a la del dueño; los Hunter que derriba cuentan; el Leviathan sigue como hoy.
6. Casos: invitado muerto, en auto o en misión propia no recibe puesto; desconectado no rompe nada.
7. Dam and Blast (HEIST2): invitado a pie en su marca pulsa entrar: secuencia de colocar en su CJ y en las copias; tras ~6 s aparece una carga y sube el contador una vez; el dueño conserva movimiento. Dos invitados en la misma carga; terminar las cinco; abandonar libera la reserva.
8. Amphibious Assault (WUZI2): el invitado llega al micrófono del barco, pulsa entrar y hace la secuencia; tras ~6 s cambia el objetivo.
9. Fotos (T65): Badlands (BCRASH1) el invitado fotografía al cadáver; Photo Opportunity (SYN1) fotografía cada objetivo (anotar si zoom/dirección del dueño bloquea); Architectural Espionage (HEIST1) fotografía los planos. Foto mala no cuenta; 3-4 sobre el mismo objetivo = una marca. Logs `coop-photos shot` / `applied`.
10. T63 (log `guest-counts script= opcode= spot=`): Black Project (el invitado detenido en el interruptor de compuertas abre la puerta con el dueño lejos); Green Goo (recoge el frasco y avanza el contador); Vertical Bird (un guardia detecta al invitado: alarma, spots `2614F8` y `264BA2`); Robbing Uncle Sam disparo/apuntado. Inicio y destinos siguen esperando a todos.

**Resto de las misiones de César, High Stakes y Reclutas**
1. César (T53/T88, `coop-lowrider`): cinemática del auto con subtítulo de César en el invitado; panel "Apuesta" también en el invitado; al darle el lowrider al host el invitado recibe uno igual a ~4-5 m con marcador; solo uno a la vez en el garaje Loco Low Co. ("Garaje ocupado"); en los saltos cada uno con su auto y chica, ambos suman contra el rival; ver auto remoto saltando e hidráulica. 3-4, F1, bajarse/destruir el auto, desconexión, cancelación del dueño: sin chica/auto prestado/cámara pegados.
2. High Stakes Lowrider (`high-stakes-coop`): desconexión o F1 individual deja de contar; muerte/arresto falla para todos; cancelar/reintentar/cargar sin coche congelado ni checkpoints viejos; invitado tardío no entra. Carreras libres siguen con el menú VS; concurso de Cesar, baile y billar intactos; mismo valor en todos los clientes.
3. Reclutas de Grove: reclutar por turnos, G y alejarse (sigue), H lo despide (desaparece el blip, también al morir o desconectar). 3-4 jugadores: reclamos simultáneos y acompañante de misión.

## Mundo y extras
**Robo de vehículo entre jugadores (T72)** — Interruptor: `player-jack-native`
1. Invitado roba al host y al revés, conductor y acompañante: la víctima sale por la puerta, cae y se levanta en ambas pantallas, sin teleport ni regreso al asiento. Cancelar antes de abrir: sigue sentada. Moto/bici (caída nativa), observador, F1, misión coop (sin muerte no falla); desconectar o matar al ladrón a mitad: sin crash. Log `player-jacked drag-start`. Si algo se ve peor: apagar de a uno `npc-anim-mirror`, `emergency-dedupe`, `player-jack-native`.

**Policías en moto**
1. Provocar una persecución y comparar disparos desde el GTA perseguido y otro cercano; pose al terminar y al bajarse; el observador no cambia el daño.

**Garajes (T90)** — Interruptor: `garage-sync`
1. En una misión con garaje de script, o abriendo un Pay n Spray, una cochera y el garaje de Life's a Beach: uno abre/cierra y el otro ve la misma puerta; un tercero que entra tarde la ve abierta. Pay n Spray y tuneo siguen locales. En F1 individual se ve el movimiento remoto; dinero, guardado y misión locales.

**Trenes (T62/T80)** — Interruptor: `train-sync`
1. Dos clientes: ver el mismo tren completo, sin copias quietas ni trenes extra; conectar al invitado con trenes ya circulando; subir/bajar; borrar o descarrilar con invitado encima: sin crash ni vagones sueltos, una sola copia. Interiores y F1. Desconectar al host para cambiar autoridad. Logs `train-sync:`, `train-orphan-removed id= pos= reason=`. El invitado todavía no conduce.

**GPS (T57)** — Interruptor: `gps-route` (casilla en F1)
1. En auto, marcar un punto en el mapa: ruta roja por calles en el radar, se recalcula al salirse, por tramos si está lejos. A pie, barco, avioneta, helicóptero, tren, interior, cinemática: sin ruta. Isla sin calles: hasta el nodo más cercano o nada. Apagar en F1.

**TP y animaciones (T60/T78)** — Interruptores: `tp-request` (server), `emotes`
1. `/tp <nombre>`, `/ir <nombre>`, `/traer <nombre>`: al destino le sale Y/N (15 s); acepta: teleport y el que viaja queda 2 m al lado. Rechazo, vencimiento, pedir dos veces, tercero que acepta, misión, F1, desconectado: ninguno teleporta, con mensaje claro.
2. F9 o `/anims`: flechas + Enter, N para parar (U es del desafío T56). Animaciones propias al instante; Izq/Der elige compañero a <4 m; de a dos: uno invita, el otro acepta Y, se enfrentan y los cercanos ven la pose. Un `.ifp` propio (ANP2/ANP3) en `coopnims` aparece en la lista; archivo dañado se omite sin crash.
3. Modo prueba (`test-mode=true`): `/tp Jugador2`, `/tp jugador2`, `/ir Jugador2`, prefijo único, sin Y/N, incluso a otro interior (informa el área); `/tp jug2` desconocido; con 3-4 `/tp Jugador` lista candidatos; `/tp x y [z]` sigue. `tp-request=false`: rechazado fuera del modo prueba.

**Billar de a dos (T55)** — Interruptor: `pool-two-players`
1. Uno abre POOL2 y deja la pantalla de apuesta; el otro a <8 m en el mismo interior pulsa F7 (el host NO). Entra sin iniciar otro POOL2; turnos alternados con mouse/teclado o mando; el dinero final no cambia. Comparar cámara, mesa, bolas, guía y taco. F7 sale limpio; repetir al revés. 3-4: solo juega el primero que acepta. Desconexión, muerte, F1, cargar partida: sin bolas copiadas ni NPC oculto. Si no arranca, logs `pool-offer-open`, `pool-f7`, `pool-join-tx`, `pool-join-rx ok=`, `pool-start-rx`, `pool-start-skip`.

**Desafíos de a dos (T56)** — Interruptor: `activity-challenge`
1. Ambos en F1 coop, <=12 m y misma área: el primero inicia y pulsa U (20 s); el otro Y; N rechaza. Premios propios. Probar: básquet, blackjack, ruleta, rueda de la fortuna, Kickstart, Blood Ring, triatlón (comparar puntos/saldo/tiempo en ms; fallar o N da victoria al otro). 4 clientes: solo el destinatario recibe la oferta; F1/misión/lejos excluidos. Esperar >8 s al otro.

**Voz por cercanía (T59)** — Interruptor: `voice-chat` (cliente y server)
1. Mantener F4: voz y nombre en pantalla; soltar cierra el micrófono. El volumen baja lineal hasta silencio a 50 m (`voice-range` del server). 3-4 hablando se mezclan sin colas crecientes. Otra área, F1 individual, muerte, desconexión: no se escucha. F1 > silenciar a todos. Alt-tab, pausa, chat: micrófono cerrado. Sin micrófono: un aviso, sin crash.

**Conexión sin VPN (T61)** — Interruptor: `upnp`
1. Router con UPnP: server con `upnp=true`, ver lease y código; otro jugador fuera de la LAN entra pegando el código en `IP / code`. IPv4 e IPv4:puerto, minúsculas, editar/borrar, código inválido rechazado.
2. Sin UPnP, CGNAT, puerto ocupado: aviso claro y VPN/IP sigue. Dos servers con puertos distintos no se pisan. Ctrl+C borra la regla; crash expira en <=3600 s; >30 min renueva.

**Trucos F8 y menús**
1. F8 (`cheat-menu-all`): categorías plegables, buscador, scroll, 91 trucos; los activos en verde y los (on/off) se apagan al repetir; Suicidio y Explotar autos piden confirmación; clima solo al host; los de mundo se ven en la otra pantalla. `false` = lista corta.
2. Menús estilo SA (`menus-estilo-sa`): F1, F8, F9, desafío, lobby de Carrera VS, misión coop e icono de voz en negro translúcido con hover celeste, títulos en Pricedown, legibles en tu resolución; avisos del mod sin acentos ni "?". `false` = azul de antes.
3. F1 `skip-death-arrest-help`: saltar el tutorial de muerte y arresto, primera muerte y arresto, recuperar cámara/control, y dentro de misión coop (falla para todos). Repetir apagado desde una partida sin el tutorial visto.

**Launcher CoopSA**
1. `CoopSA.exe` en la carpeta del GTA: Jugar GTA San Andreas cierra el launcher y abre el menú coop sin serial; entrar a un server. Propiedades > Detalles: descripción en español, versión 0.4.43.0 / 0.4.43-alpha, copyright CoopSA (C) 2026. Usar el ACTUALIZAR.bat nuevo (mueve el LaunchCoopAndreas.exe viejo al respaldo).
2. Aspecto: barra oscura, minimizar/cerrar, logo COOP SA centrado, ícono, pie COOPSA 2026.
3. Botón de actualización (arriba a la derecha): con `token.txt` y versión vieja en `CoopAndreas_version.txt` sale flecha amarilla; al apretarla se cierra, corre ACTUALIZAR.bat sin preguntar canal y reabre CoopSA con tilde verde. Sin token queda gris y avisa. El mouse muestra la versión o "Al día".

**Crash de streaming de vehículos**
1. Con el cliente nuevo, jugar el tramo habitual con 2-4 cambiando de zona. Si cierra, conservar log/dump y revisar VehicleStruct y la dirección (`tareas/TANDA_2026-11-12_codex_vehicle_struct_pool.md`).

## Pendientes de antes
1. La puerta no se cierra para el que sigue afuera (CAT4, DESERT9, HEIST2, CASINO6): el invitado todavía puede entrar. Log `enex-keep-open` (T18).
2. Vigilante (T19, `coop-side-missions=true`): el premio nativo del que hace la misión (+50 de chaleco, 055F) llega también a los incluidos, una vez por misión (`rule-oddjob-reward`).
3. Misiones siguientes (casino, Madd Dogg's, las que mueven al host `rule-teleport`, otras cadenas): arrancan solo con todos en el marcador (`rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp`.
4. Secundarias en coop (Paramédico, Vigilante, Bombero, Mensajero BMX): oferta coop/individual como siempre (`side-hold`/`side-release`); el invitado juega; en el Mensajero ve los checkpoints (`rx-race-checkpoint`). Paramédico hasta nivel 13: la vida máxima sube también en el invitado.
5. Blips por espejo (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; se van al terminar; con F1 no los ve. Log `blips`. `mirror-blips=false`.
6. Pickups de misión: el invitado los ve; si los agarra él, avanza la misión del host y desaparecen para todos. Log `pickups`. `mirror-pickups=false`.
7. Falta en este modo (conocido, no es bug): textos que solo veía el invitado ("subí al auto"); el ícono de Big Smoke lo ve cada uno.

## Crashes y congelamientos
- Si crashea, dejar `.log` y `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`; si no responde 15 s queda un `hang_*.log`. No provocar crashes de sesión larga a propósito.
