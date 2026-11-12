# TESTEAR_HOY — qué probar (actualizado 2026-11-10)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora

- Iconos propios (2026-11-12, SIN PROBAR, `own-static-blips`): el host carga una partida DISTINTA (más adelante o más atrás que la del invitado). El invitado, fuera de misión, tiene que seguir viendo SUS contactos (Sweet, Ryder, Cesar, etc.) y no los del host; al cargar otra partida el host, al invitado no le desaparece nada. Durante una misión coop el invitado sí ve los blips de esa misión, y al terminarla se van. Si falta o sobra un ícono: anotar cuál, qué partida tenía cada uno, y mirar en `CoopAndreas_mirror.log` del invitado las líneas `rx-static-blips` (own=1 y made=N: cuántos blips del host creó). Con `own-static-blips=false` vuelve a como antes.


**Grupo D (2026-11-12, Claude, rama del worktree, compila, SIN PROBAR):**
Life's a Beach (baile en equipo):
1. Con 2 jugadores bailando: en pantalla (arriba a la derecha, bajo el contador nativo) host e invitados ven "EQUIPO X / 5000" (verde al llegar a la meta); con `dance-team-score=false` no sale. Al unirse el invitado sale en el chat "Baile en equipo: meta 5000 puntos entre 2 bailarines". Al terminar sale "Baile en equipo: X de 5000 puntos (2 bailarines)" y la mision se aprueba si X >= 5000 (con 3: 7500, con 4: 10000). Log del host: `dance-team-result participants= total= required=`.
2. Que un solo bailarin haga mas de 2500 y el otro casi nada: pasa si la suma llega a la meta. Con `dance-team-score=false`: suma directa de antes (meta 2500).
Billar (F7):
1. El que abre el billar ve "Billar listo: el OTRO jugador (a menos de 8 m) aprieta F7"; el host NO aprieta F7 (solo sirve para salir una vez en juego). El otro aprieta F7 a menos de 8 m en la pantalla de apuesta.
2. Si no arranca, pasar los dos `CoopAndreas_mirror.log` y buscar `pool-offer-open`, `pool-f7`, `pool-join-tx`, `pool-join-rx ok=`, `pool-start-rx`, `pool-start-skip`: dicen en que paso se corta (tecla, JOIN, local 35/178 del script, START).
Trucos F8:
1. Abrir F8: categorias plegables, buscador arriba, scroll; estan los 91 trucos (Personaje, Armas, Busqueda, Vehiculos, Trafico, Peatones, Clima y hora, Juego). Los activos se ven en verde y los (on/off) se apagan al volver a apretar.
2. Probar uno de cada categoria; Suicidio y Explotar autos piden confirmacion; clima solo habilitado al host. Los de mundo (trafico rosa, medianoche, etc.) se ven en la otra pantalla. Con `cheat-menu-all=false`: lista corta de antes.

- Reclutas: host e invitado reclutan por turnos un Grove que simula otro jugador. Apretar G, alejarse y comprobar que sigue. Mantener H y confirmar que desaparece el blip, también al morir o desconectar. Con 3–4 jugadores, probar reclamos simultáneos y un acompañante de misión.

- Garajes: abrir y cerrar un Pay n Spray, una cochera y el garaje de Life’s a Beach. Observar a distancia con otro GTA y repetir entrando tarde. En F1 individual se ve el movimiento remoto; dinero, guardado y avance de misión siguen locales. Probar con garage-sync=false.

- Policías en moto: provocar una persecución y comparar disparos desde el GTA perseguido y otro cercano. Comprobar pose al terminar y al bajarse, y que el observador no cambia el daño.

- Life’s a Beach: probar solos y con 2–4 bailarines; `dance-team-result` debe mostrar 2500 por bailarín y un solo resultado. Probar invitado en F1 individual y desconexión a mitad. El contador nativo de cada bailarín debe mostrar solo su puntuación.

- F1: activar Saltar tutorial de muerte y arresto, probar la primera muerte y arresto, recuperar cámara/control y repetir dentro de una misión coop para verificar el fallo. Repetir con opción apagada desde una partida sin el tutorial visto.
- Crash de streaming de vehículos: con el cliente nuevo, cargar la partida y jugar el tramo habitual con 2–4 jugadores cambiando de zona. Si vuelve a cerrar, conservar el nuevo log/dump y revisar VehicleStruct y la dirección del crash. Ver [tanda](tareas/TANDA_2026-11-12_codex_vehicle_struct_pool.md).

**2026-11-12 (Claude, compila, SIN PROBAR):**
1. Avisos de espera: el INVITADO entra primero a un marcador de inicio (host lejos). El host ve arriba a la izquierda "Te esperan en el marcador para empezar la mision" (log del host: `rx-wait kind=0 mine=1`). Con 3 jugadores, el otro invitado ve "Esperando a <host> ...".
2. Wrong Side of the Tracks: en la escena por script donde CJ y Smoke corren, el invitado corre (log `scene-guest-place ... run`). En cinematicas .cut donde CJ corre, el invitado usa la animacion de correr (log `Cutscene partner runs`).
3. Todas las misiones: el host y los invitados se esperan a 12 m de los marcadores (se saco el 50 m de las misiones de LS).
6. Lanzadores de Sweet/Ryder/Smoke/Strap en el invitado: arrancan los que tiene vivos el host, aunque los contadores de la partida no coincidan (log del invitado `guest-launcher start name=RYDER`). En Home Invasion el invitado ve "Vuelve entre las 12:00 y las 20:00" fuera de hora y al host le sale "Te esperan" (probado con las dos instancias 2026-11-12).
7. Cada uno guarda SU progreso: el invitado conectado (que copio lanzadores/contadores del host) guarda en una casa; al cargar esa partida SOLO, tiene que tener sus propias misiones (no las del host). Log del invitado al guardar: `guest-launcher save-own`. Ojo: una mision coop terminada juntos SI cuenta para el invitado.
8. Progreso distinto en CUALQUIER cadena (Sweet, Ryder, Smoke, OG Loc ... Riot): si uno ya hizo la mision del marcador y el otro no, no arranca; los dos ven arriba a la izquierda "Progreso distinto: X va por A y vos por B..." (log `rule-start-progress`). Probado con Ryder (2026-11-12, contador cambiado en memoria): bloquea con 1 vs 0 y arranca Home Invasion con 0 vs 0.
5. Marcadores de MITAD de mision (cualquier mision): el invitado llega primero y el host esta lejos. El host ve "Te esperan en el marcador para seguir la mision" y los invitados "Esperando a <host> para seguir la mision" (log del host `rule-host-awaited`).
4. Launcher nuevo de tu amigo: el exe ahora es `CoopSA.exe` (Rust, sin serial). ACTUALIZAR.bat mueve el LaunchCoopAndreas.exe viejo al respaldo.


- Launcher CoopSA, botón de actualización (2026-11-12, SIN PROBAR): arriba a la derecha hay un cuadrado con un círculo. Con `token.txt` y una versión vieja en `CoopAndreas_version.txt` tiene que salir una flecha amarilla; al apretarla se cierra el launcher, se abre ACTUALIZAR.bat sin preguntar canal (el mismo que tenés instalado) y al terminar bien se vuelve a abrir CoopSA con el tilde verde. Sin token queda gris y al apretarlo avisa qué falta. Pasar el mouse muestra el texto (versión nueva o "Al día"). Ya no dice "Mod cooperativo no oficial".

- Launcher CoopSA: revisar la barra oscura, los controles de minimizar y cerrar, el logo COOP SA centrado, el icono propio y el pie COOPSA 2026. Probar el clic en Jugar GTA San Andreas.
- Launcher CoopSA.exe: abrir en la carpeta del GTA actualizado, pulsar Jugar GTA San Andreas y comprobar que se cierra el launcher y abre el menú coop sin pedir serial. Entrar a un server desde el menú del juego. En Propiedades > Detalles, comprobar descripción en español, versión 0.4.43.0 / 0.4.43-alpha y copyright CoopSA (C) 2026. Usar el ACTUALIZAR.bat nuevo para el paquete con CoopSA.exe.

**T98 - invitados visibles en escenas (2026-11-11, Claude, compila, SIN PROBAR, `scene-guests-visible`):** mirar las DOS pantallas en cada escena; logs `scene-guests-visible`, `scene-guest-place/keep/hide/restore` en `CoopAndreas_mirror.log`.
Wrong Side of the Tracks (SMOKE3):
1. Escena por script con barras al llegar/irse de lo de Smoke: el invitado (a pie) aparece parado al costado o detras del host en las dos pantallas; no queda adentro de un auto ni tapando la camara.
2. Cinematica SMOKE3A: el invitado sigue apareciendo como compañero en el host (en su propia pantalla el CJ es el, como siempre).
3. Al terminar o saltear la escena, el invitado vuelve a donde estaba y tiene control.
Just Business (DRUGS1):
4. Escena SMOKE4A y escenas por script (charla en el interior 18, salida, motos): invitado a pie visible al lado del host en las dos pantallas; si esta en su moto queda en su moto.
5. Si el host camina durante la escena, el invitado camina detras (no se teletransporta salvo saltos grandes).
Drive-By (SWEET4), Los Sepulcros (SWEET7), Running Dog (SMOKE2):
6. Escenas por script: igual que 1; con el auto del host andando el invitado queda donde estaba (log `reason=host-car-moving`), no desaparece.
7. `scene-guests-visible=false` y reiniciar: vuelve a ocultar las copias como antes.
**Baile al lado, ropa del invitado y NPC que revivía (2026-11-11, Claude, rama `sync`, compila, SIN PROBAR):**
1. Life's a Beach, baile: los dos bailan juntos (~1,25 m) y cada uno ve al otro en cuadro en las cámaras fijas, en las dos pantallas; nadie atraviesa la furgoneta ni a los NPC (log del invitado `dance-spot slot=0 side=.. dist=..`).
2. Después de Life's a Beach (y de cualquier cinemática), en la pantalla del host el invitado sigue con SU ropa (y el host con la suya en la del invitado).
3. Just Business: el invitado mata a los rusos del techo/edificio (el de MP5 que antes revivía): mueren y no se levantan (log del host `ped-damage-apply ... after=0`, no `before=150 after=150`).
4. Con `dance-side-by-side=false`, `player-full-rebuild=false` o `ped-damage-any-player=false`: comportamiento anterior.

**`/actualizar` - copias muertas que estan vivas (2026-11-11, Claude, compila, SIN PROBAR):** comando `/actualizar` (alias `/refrescar`, listado en `/ayuda`) e interruptor `remote-revive-auto`.
1. Con 2 jugadores: A muere (o es arrestado) y se recupera/respawnea; si B lo sigue viendo tirado, B escribe `/actualizar`: A aparece de pie, con su vida y arma, en su lugar real.
2. Si todos estan bien, `/actualizar` dice que no hay nadie que arreglar y no mueve a nadie.
3. Con A realmente muerto en el piso, `/actualizar` no lo toca. Con A arrestado (manos arriba) tampoco.
4. En una cinematica el comando no hace nada.
5. `remote-revive-auto=true`: si la copia queda caida >4 s mientras A se mueve, se arregla sola (log `remote-refresh player=` en `CoopAndreas_mirror.log`). Con `false` solo funciona el comando.

**Avisos nativos de marcadores (2026-11-11, Claude, compila, SIN PROBAR, `native-hints`):**
1. Con 2 jugadores en coop, scripts originales, de noche/día según la misión (Los Sepulcros solo 9-17, Home Invasion 12-20, Life's a Beach 22-6, Management Issues 12-5, House Party / Ice Cold Killa / Amphibious / Black Project / Up Up and Away 20-6): el INVITADO parado en el marcador fuera de horario ve el texto del juego "vuelve entre..." abajo (MTIMEx, fuente del juego). Dentro de horario no sale nada y el host arranca normal. Con `/ayuda` o F8 cambiar la hora para probar ambos lados. Al invitado de un tercero lejos del marcador no le sale.
2. El host sin que lleguen los otros al marcador: cuadro de ayuda arriba a la izquierda "Esperando a X en el marcador..." (ya no en el chat, ver bloque siguiente).
3. Misión coop en curso (otro intenta empezar), cancelar, desconexión del dueño y caída de un compañero: ayuda arriba a la izquierda con el mismo texto que el chat.
4. `native-hints=false` y reiniciar: vuelve a solo chat y a lo de antes (el invitado no ve el texto de horario).
**Subtitulos y avisos de espera para todos (2026-11-11, Claude, rama `texts`, compila, SIN PROBAR / SIN INSTALAR; protocolo 0.4.43-alpha, recompilar server):**
1. Just Business (DRUGS1) con invitado: despues de la cinematica, en el viaje con Smoke el invitado ve los dialogos abajo (SMO4_AA...) igual que el host. Log del invitado: `rx-text op=00BC key=SMO4_AA`.
2. Cinematica del inicio de una mision (SMOKE4A u otra): el invitado ve los subtitulos de la cinematica. Si su tabla no estaba cargada, el log dice `table-load ... key=cutscene`.
3. Host en el marcador de una mision coop sin el invitado: el host ve arriba a la izquierda "Esperando a X en el marcador para empezar la mision"; el invitado lejos ve "Te esperan en el marcador para empezar la mision". Nada en el chat. El cuadro no suena cada segundo y se va solo ~2 s despues de que llegan todos (o al salir el titulo).
4. Invitado en el marcador y host lejos: el invitado ve "Esperando a <host> en el marcador para empezar la mision" (log `rule-start-ask`).
5. Dentro de una mision, marcador que espera al grupo (rule-wait): el que llego ve "Esperando a X para seguir la mision", el que falta "Te esperan en el marcador para seguir la mision". Lo mismo afuera/adentro de un interior ("salga"/"entre", "Te esperan afuera/adentro") y en la playa de Life's a Beach.
6. Si la mision muestra su propio cuadro de ayuda, el aviso de espera no lo tapa (vuelve cuando el de la mision se va).
7. Con 3 jugadores: el tercero que ya llego ve "Esperando a <el que falta> ...".
8. `mission-wait-notices=false`: vuelve el chat de antes y solo el host ve el aviso de inicio. `sync-local-text-vars=false`: el invitado vuelve a no ver los dialogos de 237@s.
**T98 - Autos de invitados sin subirlos, aviso "solo el host maneja" y garaje de Life's a Beach (2026-11-11, Claude, rama `veh`, compila, SIN PROBAR / SIN INSTALAR):** si algo falla, mandar el `CoopAndreas_mirror.log` del host (buscar `rule-guest-car-miss`: dice por qué no se tomó al invitado al volante).
Drive-By (SWEET4):
1. Al terminar la cinemática, al lado del Greenwood de Sweet ya hay un auto extra con blip (antes de que el host se suba). Nadie es metido adentro: el invitado se sube solo.
2. El invitado maneja el Greenwood de Sweet con los 3 aliados y el host lo sigue en el auto extra: la misión avanza (marcadores esperan al host a 50 m).
Los Sepulcros (SWEET7):
3. Igual que 1, con el auto de ida y con el de vuelta.
Running Dog (SMOKE2):
4. Al subirse el host al auto de Smoke, el invitado aparece sentado atrás (como antes). Si el invitado se sienta al volante: cuadro de ayuda "Solo Jugador1 puede manejar este vehiculo en esta mision".
Wrong Side of the Tracks (SMOKE3):
5. Con 2 jugadores: al subirse el host al auto, el invitado aparece atrás (como antes). Al llegar a las motos ya hay una Sanchez extra con blip; el invitado se sube solo (nadie lo teletransporta).
6. Persecución del tren: si el invitado se sube al volante de la Sanchez de la misión, ve "Solo Jugador1 puede manejar este vehiculo en esta mision".
Just Business (DRUGS1):
7. El invitado maneja el auto con Smoke y el host va a pie u otro auto cerca: la misión avanza igual (no hace falta que el host vaya de acompañante).
8. Moto de Smoke: aparece una moto extra con blip al lado; el invitado se sube solo.
Life's a Beach (MUSIC1):
9. El invitado maneja la furgoneta y el host va de acompañante hasta el garaje: el host queda al volante, la furgoneta entra sola al garaje y la escena termina sin saltearla.
10. El invitado maneja la furgoneta solo (host afuera): ¿avanza? Anotar y mandar el log (`rule-any-player-in-car` o `rule-guest-car-miss`).
11. Con `mission-guest-vehicles-self-board=false`, `mission-host-driver-hint=false`, `mission-guest-car-host-reach=false` o `music1-garage-host-driver=false`: lo de antes.

**T97 - Life's a Beach y autos de invitados por tramo (2026-11-11, Claude, compila, SIN PROBAR / SIN INSTALAR):**
Life's a Beach (MUSIC1):
1. Host llega primero a la fiesta de la playa e invitado lejos: el host NO ve la escenita "hay una fiesta" hasta que el invitado llega a ~60 m (chat "Esperando a ..."). Cuando llega, la escena arranca para los dos y el invitado no es teletransportado (log `rule-teleport players=0 near-kept=1`).
2. Invitado cerca de la fiesta: escucha la música de la playa igual que el host (log `rx-audio-zone name=BEACH on=1`). Al terminar o fallar la misión la música se va (log `audio-zone-reset` solo si quedó prendida).
3. Baile: el invitado entra a su propio baile al lado del host (log del invitado `dance-join` y `dance-guest-started`; del host `dance-guest-joined`), con su música, flechas y cámara; sus puntos suman al host. Si no entra, el log del invitado dice `dance-skip reason=...`: anotarlo.
4. Después del baile: el invitado maneja la camioneta de la misión y el host va a pie o en otro auto: la misión avanza igual (marcador de entrega espera al host cerca, como en otras misiones).
Wrong Side of the Tracks (SMOKE3):
5. Antes de la persecución (auto 466 con Smoke): si el invitado está en el auto de la misión, la misión lo acepta. Log del host `rule-guest-car-sections script=SMOKE3 match=1`.
6. Persecución del tren (Sanchez): sigue exigiendo al host como antes (el invitado en la moto del host no cuenta por el host).
7. Con `music1-beach-arrival=false`, `mission-audio-zones=false`, `dance-guest-story=false` o `mission-guest-car-sections=false`: comportamiento anterior de cada cosa.

**Autos de invitados al mínimo (2026-11-11, Claude, compila, SIN PROBAR):** en Drive-By, Los Sepulcros, Running Dog, Wrong Side of the Tracks y Just Business ya no sale un auto por invitado.
1. Running Dog / Wrong Side of the Tracks / Just Business con 2 jugadores: al subir el host al 466 con Smoke, el invitado aparece sentado atrás en el auto del host (no se crea auto extra). Smoke sigue en su asiento.
2. Las mismas con 3-4 jugadores: 2 invitados atrás del host y el que sobra en un auto propio al lado.
3. Drive-By y Los Sepulcros con 2-4: el auto del host va lleno de aliados, así que sale UN solo auto para todos los invitados (uno maneja, los demás de pasajeros).
4. Wrong Side of the Tracks, tramo de la Sanchez: los invitados van de a 2 por moto.
5. Si algo sale mal: buscar `rule-guest-vehicle` (dice `host-seats=` y `vehicles=`) y `rule-guest-host-seat dropped` en `CoopAndreas_mirror.log`.

**T90 - garajes sincronizados (SIN PROBAR):**
- [ ] Con 2 jugadores en una mision con garaje de script (por ejemplo el garaje de Sweet o un lockup): uno dispara la apertura/cierre y el otro ve la misma puerta moverse. Un tercero que entra con la puerta ya abierta la ve abierta. Pay 'n' Spray y tuneo siguen locales. `garage-sync=false` vuelve a lo de antes.

### Drive-By / SWEET4 (17), T92 - SIN REVISAR / SIN PROBAR
- [ ] `coop-drive-by=true`, `vanilla-scripts=true`, `mission-sync-rules`, `mission-player-equipment`, `ped-damage-authority`, espejo y `cutscene-partners` activos en todos. Con 2 y luego 3-4 jugadores: al montar CJ su auto con los tres aliados, cada invitado a pie recibe un auto cercano, separado y fuera de estructuras; si ya usa uno, lo conserva. Tec9 con municion; conductor dispara a los lados, pasajero puede disparar.
- [ ] SWEET4A completa y saltada: rutas separadas, caminar y escuchar con mocap; sin clips/ruta, oculto. Llegada a Ballas (GDB_CAR_PLY) y regreso (GDB_CAR2_PLY): nadie atraviesa el auto lleno ni tapa la toma; recuperar visibilidad/control al salir o fallar.
- [ ] Invitados matan Ballas de los cuatro grupos, incluso simultaneamente: baja/contador/vida/textos/blips comunes, sin doble conteo. Uno a mas de 50 m demora la escena, cerca permite seguir; otro interior no satisface espera.
- [ ] Dueno repinta sin meter todos los autos al taller: no bloquear ayuda ni progreso. Estrellas del invitado no cambian por las del dueno. Regresar juntos a Grove (alcance minimo 50 m).
- [ ] F1 individual no participa; muerte/arresto de un participante falla para todos; mantener 2 sale solo ese invitado; desconexion deja continuar a presentes. Fallar y reintentar vuelve a crear solo una copia por invitado; sin sitio seguro revisar `rule-guest-vehicle` (no crear atravesando edificios).
- [ ] `coop-drive-by=false` en todos: transporte, escena y esperas anteriores; sin excepciones T92. Sin instalar en esta PC.


**High Stakes Low-Rider (PR #4, 0.4.40-alpha), SIN PROBAR:**
- [ ] Con 2 jugadores, intentar iniciar faltando uno, uno sin auto, en auto comun o pasajero: espera y avisa. Conductor de lowrider por jugador cerca del marcador: inicia. Repetir con 3-4; F1 individual no cuenta.
- [ ] Seguir a Cesar al segundo marcador: no aparece menu de secundaria/VS, cada uno conserva su lowrider y tiene lugar propio en la salida. Una cuenta atras comun; NPC presentes y comunes, sin duplicados.
- [ ] Separarse durante la carrera: cada invitado tiene su siguiente checkpoint y puesto; el checkpoint del dueño no lo reemplaza. Saltarse uno o usar un auto comun no avanza su recorrido.
- [ ] Dueño llega primero: sigue la carrera/NPC hasta que todos pasen meta o lleguen en auto a 12 m; resultado original despues, una sola vez. Invitado llega primero: espera al dueño y al resto. Conservar victoria/derrota nativa del dueño, no transformar una derrota en victoria.
- [ ] Desconexion o F1 individual deja de contar; muerte/arresto falla para todos; cancelar/reintentar/cargar no deja coche congelado, control bloqueado ni checkpoints viejos. Invitado tardio no entra.
- [ ] Regresion: carreras libres siguen ofreciendo el menu VS y su comportamiento anterior; concurso de Cesar, baile y billar intactos. high-stakes-coop=false vuelve al camino anterior; mismo valor en todos los clientes.

**High Stakes Low-Rider, pedidos del 2026-11-12 (0.4.46-alpha), SIN PROBAR (Claude, grupo A):**
2. Mismo caso, el invitado en su coche: al arrancar la mision el coche NO desaparece ni lo bajan (antes el clear_area replicado lo borraba). Mirar tambien un coche comun fuera de la mision: no cambia. Interruptor `guest-clear-area-keep-car`.
3. Segundo marcador (grilla): no hay oferta VS ni espera a nadie. El anfitrion entra con su lowrider y arranca la cuenta atras; cada invitado con lowrider aparece en su lugar de la grilla estando donde este. Un invitado a pie ve "High Stakes: sube a un lowrider para correr con los demas" (si sube antes de la cuenta atras, corre). Si aparece igual la oferta VS, mandar el log: linea `high-stakes-race-not-story`. Interruptores `high-stakes-no-grid-wait` y `high-stakes-guest-blips`.
1. Invitado en su lowrider entra SOLO al marcador de Cesar (anfitrion lejos): ve en el cuadro de ayuda "Esperando a <anfitrion> en el marcador para empezar la mision"; el anfitrion ve "Te esperan en el marcador para empezar la mision". Con el anfitrion en el marcador y el invitado lejos: el anfitrion ve "Esperando a <invitado>" y el invitado "Te esperan". Interruptor `high-stakes-guest-notice`.
2. Mismo caso, el invitado en su coche: al arrancar la mision el coche NO desaparece, tampoco despues de la escena de Cesar cuando lo bajan del coche (el segundo clear_area lo borraba; ahora se protegen sus ultimos 3 coches). Mirar tambien un coche comun fuera de la mision: no cambia. Interruptor `guest-clear-area-keep-car`.
3. Segundo marcador (grilla): no hay oferta VS ni espera a nadie. El anfitrion entra con su lowrider y arranca la cuenta atras; cada invitado con lowrider aparece en su lugar de la grilla estando donde este. Un invitado a pie ve "High Stakes: sube a un lowrider para correr con los demas" (si sube antes de la cuenta atras, corre). NO debe salir el menu "CARRERA VS" en ningun momento (antes no se reconocia la carrera de la historia: el CPRACE original empieza con GOSUB, no con script_name). Si sale igual, mandar la linea `high-stakes-race-not-story reason=...` del `CoopAndreas_mirror.log`. Interruptores `high-stakes-no-grid-wait` y `high-stakes-guest-blips`.
4. En carrera el invitado ve su siguiente checkpoint y los blips de los autos NPC (no solo el suyo); su puesto cuenta a los demas invitados ("1", "2", ...).
5. Tabla "POSICIONES" abajo a la derecha (caja negra del menu, letra del juego) con corredores NPC ("Corredor n"), anfitrion e invitados, ordenados, tu nombre resaltado, "Vn" vuelta o "META". La ven anfitrion e invitados durante la carrera. Interruptor `high-stakes-board`.
6. El primero que llega a la meta espera: aviso "Esperando a <nombres> en la meta para terminar la carrera" (los que faltan ven "Te esperan en la meta ..."). La mision termina cuando llegan todos. Interruptor `high-stakes-finish-notice`.
7b. Invitado de acompanante: sin lowrider propio, sube de acompanante al lowrider del anfitrion (o de otro invitado) y entra con el al marcador de Cesar: la mision arranca igual, sin aviso de "falta lowrider"; en la carrera va de paseo y el puesto es el del conductor. Interruptor `high-stakes-passenger`.
7c. Terminar la carrera SOLO (anfitrion sin invitados): al ganar, el icono de Cesar desaparece del mapa del anfitrion (log `high-stakes-contact-blip-removed`) y no vuelve a aparecer al recargar la partida ni al morir.
7. Ganar la carrera (anfitrion primero): el icono de Cesar del mapa desaparece para el anfitrion y los invitados (log `high-stakes-contact-blip-removed`), el progreso de Cesar llega a los invitados ("Progreso de la historia actualizado"). Si el anfitrion pierde, el icono queda (se puede reintentar). Interruptor `high-stakes-end-cleanup`.


**T87 - puerta del mapa en cinematica (SIN REVISAR / SIN PROBAR / SIN INSTALAR):** iniciar Drive-Thru con dos jugadores y dejar correr la escena de la puerta de casa ("El respeto hay que ganarselo, como el dinero"). En ambos clientes debe verse solo la puerta del decorado. Conservar ambos `CoopAndreas_cutscene.log`: `cutscene-hide-snapshot` (native-hide, start y start+2s), `cutscene-hide-request` (found/native-found) y entidades modelo 1498; `cutscene-hide-extra` identifica lo ocultado por T87. Al terminar/saltar, la puerta del mapa debe reaparecer. Repetir cambiando dueno, con 3-4/F1 individual, cancelacion y otra cinematica; ningun decorado debe desaparecer ni quedar un objeto oculto al volver al juego. Repetir reiniciando con `cutscene-hide-extras=false`: solo ocultacion nativa y mismo diagnostico. La causa T21 sigue sin demostrar hasta leer estos logs.


**T86 - reglas de invitados por escena (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Big Smoke, salida de casa: observar el auto desde ambos clientes. Copias sentadas si queda asiento, u ocultas si esta lleno; ninguna corre detras. Repetir con 3-4 para ocupar/sobrar asientos; al terminar recuperan movimiento normal.
- Big Smoke, cementerio (INTRO1B): observar la salida caminando. Cada copia sigue su recorrido con pasos o queda oculta donde la ruta no acompana a CJ; ninguna queda dura ni reaparece en un punto viejo mientras caminan.
- Cleaning the Hood: plano desde el piso mirando hacia CJ/Ryder sin invitados atravesados en primer plano; al final, vuelta a Grove, invitados fuera del plano. Al volver el control reaparecen normalmente. Probar tambien salto de escena.
- Drive-Thru (script SWEET3, escena SWEET2B): entrar a la mision con auto y repetir entrando a pie. En auto, copia sentada en decorado del modelo/color de entrada, aproximadamente 2 m libres detras del auto de mision; a pie, oculta. Comparar ambos roles y 3-4 jugadores (autos separados), sin duplicados que sobrevivan al final ni cambios del auto real. Entrada sin dato/modelo disponible debe ocultar, sin crash. Logs `scene-entry-car` y `scene-decor-car` en CoopAndreas_mirror.log.
- Nines and AKs (script SWEET2, escena SWEET3B), despedida de Emmet: ver el callejon mientras CJ/Smoke caminan; invitados con recorrido y animacion de caminar, sin quedar parados ni deslizarse. Cambiar quien inicia y repetir con 3-4. Log `scene-rule` en CoopAndreas_cutscene.log identifica escena/rango/pose.
- En los cinco puntos: fin normal, salto, muerte/desconexion y abandono; ninguna copia/auto decorativo queda congelado o visible despues. F1 individual, otro interior y jugadores lejos no reciben la puesta en escena. Repetir con `cutscene-partners=false` y reinicio: camino previo sin extras. El testbot valida red, no render/animacion; prueba visual del dueno pendiente.



**T85 - cabeza de la copia en cinematica (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Con `cutscene-partners=true`, repetir Big Smoke y Ryder en ambos roles: la cabeza del otro no debe subir/bajar con un tic; puede moverse segun la animacion. Mover la camara/apuntar antes de entrar y durante la espera del otro; no debe alterar la cabeza en escena.
- Terminar y saltar escenas, luego apuntar/mover camara: mirada y armas remotas vuelven a funcionar. Repetir escenas consecutivas, 3-4 jugadores, muerte/desconexion y uno F1 individual o lejos/en otro interior; no debe controlar a quien no participa.
- Con `cutscene-partners=false` y reinicio, vuelve el camino previo sin copias en escena. El testbot no verifica cabeza/IK/render: pendiente prueba visual del dueno.

**T84 - CJ propio tras cambiar ropa/pelo (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Con dos clientes y ropa/peinados bien distintos, cambiarse en tienda y barberia por turnos; despues iniciar una cinematica con CJ. Cada uno debe ver su propia ropa, pelo y cuerpo, tambien en una segunda cinematica consecutiva.
- Repetir con 3-4 jugadores, uno F1 individual, y otro cambiandose mientras se carga la escena. Verificar tambien el aspecto de los remotos y del CJ jugable al salir; muerte/desconexion durante carga no debe causar crash.
- Guardar CoopAndreas_mirror.log de cada cliente: cutscene-cj-rebuild identifica ped local, ped solicitado, modelos, claves head/torso y stats; full=1 fuerza el TXD sin cache. full=0 indica local no disponible y camino vanilla. El testbot no valida texturas/render de GTA.


**T83 - poblacion de interiores (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Mismo cliente/server 0.4.41-alpha; `interior-population-sync=true`, `interior-handover=true`, `npc-task-sync=true`, `npc-named-anim-sync=true`, `npc-anim-mirror=true` en todos. Pizzeria y barberia: invitado entra primero, esperar 5 s, host entra; repetir al reves y entrando juntos. Un solo dependiente visible, misma pose sentado/trabajando para el que llega despues (dar hasta 3 s para streaming de animaciones).
- Los dos compran comida y se cortan el pelo por turnos: menu, cobro y resultado locales correctos; observar tambien manos/herramientas y movimientos del dependiente durante el servicio. Los actores auxiliares locales quedan ocultos para conservar sus handles SCM: el testbot no verifica la coreografia del servicio.
- Sale el primero y el segundo queda: sin duplicado ni NPC que camine por paredes; volver a comprar/cortar. Repetir muerte y desconexion del primero, reentrada, 3-4 jugadores y uno en F1 individual. Ryder/actores de mision deben conservarse. Dos tiendas alejadas de igual area no comparten propietario.
- Guardar logs: cliente `interior-owner`, `interior-service-create`, `interior-publish`, `interior-hide`, `interior-unpublish`, `interior-local-remove`, `interior-adopt-service`, `interior-anim-play`; servidor `interior-reject` / `interior-transfer`. Con `spawn-watch=true`, mirar `dup-ped` junto con visibilidad (un auxiliar oculto puede compartir coordenadas con la copia y no es un duplicado visible).
- `interior-population-sync=false` en todos y reiniciar restaura el camino anterior de eleccion local y animaciones. No mezclar valores entre clientes. Sin instalar automaticamente.


**T82 - NPC de mision visibles (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Dos clientes, scripts originales: iniciar Cleaning the Hood y comprobar Ryder desde el inicio en el invitado; terminar Tagging up Turf y comprobar Sweet en la cinematica final. Repetir tras cambiar de mision para reutilizar especiales.
- Guardar CoopAndreas_mirror.log de ambos antes de actualizar. Buscar ped-copy-fail y ped-copy-created: identifican ped, modelo remoto, nombre, slot local, refs, area real/local y visibilidad. special-slots-busy espera un slot; special-missing, area-mismatch, hidden, interior-suppressed, removed-by-game y special-reassigned distinguen causas. El exito posterior aparece como ped-copy-created; un motivo no se repite por frame.
- Repetir con 3-4 jugadores, uno en F1 individual, interiores, muerte y desconexion. Los personajes locales del individual deben conservarse. Con diez especiales ocupados/reservados por SCM, no borrar ninguno: copia pendiente hasta liberar un slot. Cinematica con especial local reservado debe conservarlo. Testbot valida servidor, no creacion/render de GTA.

**T81 — intro para todos (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Con `intro-independent=true` en todos, iniciar partida nueva simultáneamente y luego con unos segundos de diferencia: cada uno ve/juega su aeropuerto completo, sin cartel de misión ocupada ni saltos causados por otro. Saltear solo en uno: no saltea al otro ni aparecen copias de jugadores en su escena.
- Terminar uno antes e intentar Big Smoke: el marcador espera al que sigue en INTRO incluso si su copia quedó cerca de Grove; terminar y acudir juntos permite arrancar normalmente. Repetir con host en INTRO e invitado afuera, F1 individual y 3–4 jugadores.
- Desconectar al invitado durante la intro y, en otra prueba, al host: la intro del que queda sigue con cámara/controles propios; después vuelve a las reglas normales. Verificar progreso y llegada normal a Grove, sin copiar guardados.
- `intro-independent=false` en todos restaura el bloqueo anterior. Logs `mission-start id=2` sin `mission-blocked id=2` al estar activado; las demás misiones conservan sus locks. Testbot solo cubre regresión del servidor.


**T80 — trenes sin copias huérfanas (SIN REVISAR / SIN PROBAR / SIN INSTALAR):**
- Con `train-sync=true`, dos clientes: esperar varios trenes y viajar por el mapa; ambos deben ver las mismas cadenas, sin copias quietas ni trenes extra en sentido contrario. Conectar al invitado cuando ya circulan.
- Subir/bajar; borrar/descarrilar un tren con invitado dentro o encima: queda fuera sin crash, sin vagones sueltos; si se reconstruye hay una sola copia. Repetir entrando/saliendo de interiores y con uno en F1 individual.
- Desconectar/reconectar y desconectar al host para cambiar autoridad; repetir con 3–4. Los trenes de misiones locales deben conservarse. Revisar `train-sync:` y `train-orphan-removed id=... pos=... reason=...` en CoopAndreas_mirror.log (también aparecen al retirar una copia normalmente).
- `train-sync=false` en todos: comportamiento anterior, cada juego con sus trenes. El testbot valida regresión del servidor; no prueba esta limpieza dentro de GTA.

**Tanda de la tarde del 2026-11-10 (0.4.39-alpha):** probada el 2026-11-10 a la noche; moto del policía, robo entre jugadores, `/tp`, GPS del conductor y partida nueva simultánea anduvieron (esta última no se cerró; si vuelve a cerrarse tiene que dejar `.log` en `CoopAndreas_crashes`). Trenes siguen duplicados: T80. Lo reportado de la Historia temprana: `tareas/TANDA_2026-11-10_pruebas_b.md` (T80-T87).

**T75 - New Model Army coop (Fable, SIN REVISAR / SIN PROBAR / SIN INSTALAR)**: `coop-mission-machines=true` en todos, protocolo 0.4.38-alpha (cliente y server iguales).
1. Coop en Zero's "New Model Army" (ZERO4): cuando el dueño toma su RC Goblin sobre la mesa de guerra, cada invitado (parado en la calle cerca de la tienda; si está lejos se lo trae a la puerta) pasa al interior de la mesa y recibe su propio Goblin con imán al lado del dueño (la cámara mira la mesa mientras carga el piso; hasta 8 s). Disparar (Círculo) levanta el barril o la tabla que esté 1 m debajo y lo vuelve a soltar: el dueño ve el objeto real colgando del Goblin del invitado y caer donde lo suelta. Tabla sobre la zanja: el tanque del dueño cruza. Barril sobre un tanque enemigo: explota y cuenta para la misión. La bomba (RCBOMB) solo la mueve el dueño.
2. Tecla de subir (Enter) o Goblin derribado: el invitado vuelve a CJ en la calle donde estaba (congelado hasta que aparece el piso, 5 s como mucho). Al terminar la parte del dueño pasa lo mismo solo.
3. Dos invitados: cada uno su Goblin (puestos separados). Dos sobre el mismo barril: lo mueve el primero; si suelta, se baja, muere o se desconecta, el barril cae donde quedó (1,5 s si fue desconexión) y lo puede tomar otro.
4. Apagar `coop-mission-machines`: espectador como hoy.

**T75 - Up, Up and Away! coop (Fable, SIN REVISAR / SIN PROBAR / SIN INSTALAR)**: mismo interruptor y protocolo.
1. Coop en "Up, Up and Away!" (HEIST5): cuando el dueño se sube a la minigun del depósito de combustible, cada invitado cerca (300 m) recibe la suya pegada (como en Air Raid); los Hunter que derriban los invitados cuentan en el dueño. Enter deja el puesto. La parte del Leviathan sigue como hoy (un solo helicóptero, lo vuela el dueño).
2. Apagar `coop-mission-machines`: espectador como hoy.

**T70 - Robbing Uncle Sam coop (SIN REVISAR / SIN PROBAR / SIN INSTALAR)**: `coop-mission-machines=true` en todos, protocolo 0.4.36-alpha.
- Coop en Ryder (deposito nacional): cuando el dueño tiene la carretilla del deposito, cada invitado recibe la suya al lado (separadas si son 2). El invitado sube, levanta cajas de madera con las horquillas y las lleva a los carritos de carga: la caja cuenta en el dueño y desaparece con su efecto en todos.
- Dos invitados con cajas distintas a la vez: cada caja la mueve uno solo (el otro la ve seguirla); si el que la lleva se baja, muere o se desconecta, la caja queda donde estaba y el otro puede tomarla.
- Las cajas de botin que se abren a tiros siguen siendo del dueño (los tiros de invitados no abren cajas todavia: ver tanda T70).
- Apagar `coop-mission-machines`: espectador como hoy.

**Instalado el 2026-11-10 (protocolo 0.4.35-alpha, cliente y server iguales).** Todo tiene interruptor en `coopandreas.ini` / `server-config.ini` (ver `INTERRUPTORES.md`): si algo anda peor, apagarlo y avisar.

**Orden sugerido:** 1) jugar libre un rato (trenes, NPC, que no crashee); 2) una cinemática con compañero (T58: Big Smoke al empezar); 3) César en coop (T53); 4) Home Invasion (T69+T71); 5) el resto en el orden que quieras.

**T67 — puestos de máquinas para el invitado (SIN REVISAR / SIN PROBAR)**: `coop-mission-machines=true` en todos, protocolo 0.4.50-alpha.
- **Air Raid (ZERO1)**: coop en Zero's, el dueño toma su ametralladora del techo: cada invitado recibe la suya pegada a la del dueño (puestos separados si hay 2 invitados). Los invitados derriban RC Barons y los derribos cuentan para todos (barra de aviones de la misión). La tecla de subir (Enter) deja el puesto y vuelve a CJ; el dueño baja de la torreta y los puestos desaparecen.
- **Supply Lines... (ZERO2)**: el dueño recibe su RC Baron: cada invitado obtiene el suyo en el mismo techo. Los disparos de los invitados dañan las metas compartidas y el daño cuenta en el dueño (misiones de destruir metas avanzan con tiros de cualquiera). Que un invitado esté lejos de la tienda: se lo trae a la puerta al momento del pedido (como al seguimiento).
- Casos: invitado muerto, en auto o en misión propia no recibe puesto; invitado desconectado no rompe nada; apagar `coop-mission-machines` en un cliente: ese cliente espectador como hoy.
- **Quedan fuera de T67 (sin puesto aún)**: New Model Army (imán del Goblin sobre la mesa, interior area 10), Customs Fast Track (grúa), Up, Up and Away! (torreta/cabrestante del Leviathan), Robbing Uncle Sam (cajas de la carretilla) y Cop Wheels (moto al camión). Ver tanda T67 para qué falta por misión.

**T57 — GPS ruta al punto del mapa (SIN REVISAR / SIN PROBAR)**: `gps-route=true` (ya viene así; se cambia en F1).
- En coop, subirse a un auto y marcar un punto en el mapa (pausa → mapa): el radar muestra la ruta por calles hasta el punto, roja y por debajo de los blips. Al salirse de la ruta se recalcula al instante; si el punto está lejos, la ruta avanza por tramos (aún sin calles cargadas adelante).
- Apagar "GPS" en el menú F1: desaparece y queda guardado en `coopandreas.ini` (`gps-route=false`); encender de nuevo.
- Casos: a pie no hay ruta; barco/avioneta/helicóptero/tren tampoco; en interior o cinemática no dibuja; punto en isla sin calles conectadas: ruta hasta el nodo alcanzable más cercano o nada, sin cuelgues; radar chico y mapa grande del menú sin romperse; HUD oculto (misión que lo tapa): no busca rutas.

**T60 — TP con pedido y animaciones de a dos (SIN REVISAR / SIN PROBAR)**: `tp-request=true` en server, `emotes=true` en clientes.
- Fuera del modo prueba: `/tp <nombre>` (voy hacia el), `/ir <nombre>`, `/traer <nombre>`: al destino le sale el cartel Y/N (15 s). Acepta: teleport anclado a la posicion del server; el que viaja queda 2 m al lado. Rechazo, vencimiento, pedir dos veces, respuesta vieja, tercero que intenta aceptar, mision propia o del destino, individual (F1), desconectado: ninguno teleporta y hay mensaje claro.
- F9 o `/anims`: ventana (flechas + Enter, N para parar; U sigue siendo del desafio de T56). Animaciones propias se ven al instante; `Izq/Der` elige companero cercano (menos de 4 m). De a dos: uno invita, el otro acepta Y, se colocan enfrentados y los demas cercanos en coop ven la pose en los dos.
- Poner un `.ifp` propio (ANP2/ANP3) en `coopnims` (mismo archivo en las dos PC): sus clips aparecen en la lista con el nombre del archivo. Archivo dañado o de otra PC: se omite con mensaje, sin crash.
- T78, modo prueba (`test-mode=true`, server `test-commands=1`): `/tp Jugador2`, `/tp jugador2`, `/ir Jugador2` y prefijo unico van sin Y/N, incluso a otra area/interior (se informa el area). `/tp jug2` desconocido; con 3-4 jugadores `/tp Jugador` lista candidatos. Probar nombre propio (rechazo), desconexion/sin ped y `/ir` vacio (cercano). `/tp x y [z]` conserva coordenadas. Fuera de prueba repetir Y/N de T60. SIN REVISAR / SIN PROBAR / SIN INSTALAR.
- Modo prueba (`test-mode=true`): `/tp x y z`, `/traer`, `/ir` de siempre, sin preguntar. `tp-request=false`: TP fuera del modo prueba rechazado con mensaje; `emotes=false`: sin ventana ni poses.
**T65 — fotos del invitado (SIN REVISAR / SIN PROBAR)**. Cliente/server 0.4.31-alpha, `coop-photos=true` en ambos. En `CoopAndreas_mirror.log`: invitado `coop-photos shot ... targets=N`, dueño `coop-photos applied ...`. Las comprobaciones adicionales del script original siguen vigentes.
1. **Badlands (BCRASH1):** en la etapa de fotografiar al cadáver, dueño sin disparar la cámara; invitado encuadra al reportero y toma la foto. Debe avanzar el objetivo del dueño. Una foto fuera de encuadre no debe contar; después debe poder reintentar.
2. **Photo Opportunity (SYN1):** desde la posición exigida por la misión, invitado fotografía cada objetivo mientras el dueño no toma fotos; verificar que el script acepta cada objetivo. Probar una foto prematura/mala y luego otra válida del mismo personaje. Anotar si las comprobaciones adicionales de zoom/dirección del dueño bloquean el avance.
3. **Architectural Espionage (HEIST1):** invitado fotografía los planos (copia del objeto) y el objetivo debe avanzar en el dueño. Sin copia del objeto, esa foto no puede contar.
4. Con 3–4 jugadores fotografiar simultáneamente al mismo objetivo: una sola marca (ventana de agrupación 500 ms). Repetir con un jugador F1 individual, abandono, desconexión, muerte/fallo y reinicio: excluir ajenos y fotos del intento anterior. Cambiar de interior debe impedir aplicar a entidades de otra área.
5. Repetir con `coop-photos=false`: comportamiento anterior. Fuera de misión, fotos coleccionables de San Fierro siguen exclusivamente por CCollectibleSync.


**T69 + T71 — Home Invasion / GUNS1 (SIN REVISAR / SIN PROBAR)**. Cliente/server 0.4.35-alpha; `coop-home-invasion=true`, scripts originales. No depende de mission-guest-counts. Una reserva confirmada por el dueño, por identidad y época; logs `home-invasion grant/release`.
1. **Invitado levanta y carga una caja:** pulsar entrar junto a la caja y esperar confirmación. La lleva su CJ y la copia remota del portador en el dueño. Cruzar la puerta con dueño dentro y fuera; llegar a la furgoneta y pulsar entrar: una sola entrega, sin caja pegada ni crash. Con 3–4, dos invitados piden la misma caja y luego distintas: gana uno solo; repetir compitiendo con el dueño. F1/desconexión/muerte/fallo durante aproximación o transporte: caja libre donde estaba el portador; reintento sin reserva vieja.
2. **Dueño carga otra:** comprobar entrega nativa sin regresión y las siete flechas/blips de T64 en el invitado. Repetir apagado; no se toca el SCM ni el dinero/progreso individual.
4. **Ruido compartido (T74, ajustado en T91):** dueno quieto y ambos en casa: el invitado hace ruido y sube la barra que ven todos; si se llena se despierta el coronel. Comparar valor, visibilidad y descenso en todos, tambien con 3-4 sumando. Dueno afuera: ver T91 punto 3 (la barra sigue para los de adentro). Individual/abandono/desconexion no suman; fin/reintento no reutiliza aportes. Comparar interruptor apagado.

**T91 — Home Invasion, ajustes (SIN REVISAR / SIN PROBAR)**. Cliente/server 0.4.42-alpha (protocolo cambia: recompilar los tres); mismo `coop-home-invasion=true`.
1. **Entrar por cuenta propia:** el host entra primero a la casa; el invitado NO se mueve ni cambia de interior ni de cámara y entra solo por la puerta cuando quiere. Lo mismo al salir y con 3-4. Log del invitado sin `teleport-area ... source=packet` y del host sin `rule-teleport`. Con `coop-home-invasion=false`, igual que antes.
2. **Cajas en paralelo:** host e invitado(s) levantan cajas distintas a la vez, cada uno la suya (logs `home-invasion grant`). Dos a la misma caja: solo la toma el primero. Con una caja en la mano de otro, pedir otra funciona. Morir/desconectar con caja: queda donde estaba y otro la toma.
3. **Barra de ruido:** el host sale de la casa y el invitado se queda adentro: la barra sigue visible (una sola, igual en todos) y sube con su ruido; si llega a 100 la misión falla para todos (`home-invasion woke-outside`). El host vuelve a entrar y la barra no se duplica.
4. **Entrega sin esperar:** el host entrega su caja en la furgoneta con el invitado todavía adentro (sin "Esperando a ... salga"); un invitado entrega la suya con el host adentro. Las entregas del script salen una por vez.


**T63 — acciones del invitado cuentan (SIN REVISAR / SIN PROBAR)**. Requiere cliente y servidor 0.4.29-alpha, scripts originales y `mission-guest-counts=true` en todos. Repetir con quien inicia la misión distinto del host cuando corresponda. Mirar `guest-counts script=... opcode=... spot=...` en `CoopAndreas_mirror.log` del dueño.

1. **Robbing Uncle Sam (disparo y apuntado; Drive-Thru y Nines and AKs ya probados 2026-11-10):** (a) en un paso que consulte disparar o apuntar, hacerlo solo con el invitado, dueño quieto; (b) dejar de apuntar y cambiar de blanco: no debe quedar el anterior seleccionado; (c) disparar fuera del rectángulo que consulta la misión no satisface IS_CHAR_SHOOTING_IN_AREA; (d) apagar la opción en el dueño y reiniciar: respuesta anterior. Si el paso no usa esos opcodes, anotarlo y no atribuirle el resultado a T63.
2. **Black Project:** (a) el invitado llega y se detiene a pie en el interruptor de las compuertas, dueño lejos en la misma área: abre la puerta; (b) dueño permanece donde estaba, sin congelarse; (c) otro invitado en individual/otra área no activa ese interruptor; (d) con la opción apagada se necesita al dueño. Los paneles que llevan animación NO están incluidos.
4. **Green Goo:** (a) que el invitado recoja el frasco: desaparece objeto/blip y avanza el contador; (b) el dueño no cambia posición ni tareas por esa recogida; (c) volver a la entrega: sigue esperando a todos por su LOCATE independiente; (d) con opción apagada solo la consulta al dueño activa esta recogida.
5. **Vertical Bird:** (a) que un guardia de las dos líneas incluidas detecte al invitado: activa su estado de alarma; (b) dueño quieto y fuera de su vista, sin teletransporte/control; (c) repetir con tercer/cuarto participante y luego uno individual: solo los incluidos cuentan; (d) reintentar tras fallar/desconectar: no reutiliza apuntado de la misión anterior. Solo `spot=2614F8` y `spot=264BA2`; otros guardias quedan para fase 2.

Transversal: confirmar que el inicio y destinos siguen esperando a todos; muerte/arresto falla la misión para todos y abandono saca solo al que abandona. Ice Cold Killa, Interdiction, tramos con animación y Catalyst NO se ampliaron en T63.

**T58 — compañeros en cinemáticas (SIN REVISAR / SIN PROBAR)**: `cutscene-partners=true` en todos, ropa diferente por jugador.
- Big Smoke / `INTRO1A`: acompañante al lado de CJ, escucha y camina sin atravesar actores. Mirar ropa, altura y entrada/salida de la escena en ambas ventanas; T48 conserva el CJ propio.
- Cleaning the Hood / `SWEET2B`: comprobar compañero sentado en el auto de la escena, sin ocupar otro actor. Con 3–4 jugadores: puestos/rangos estables y ocultar plazas que no existan.
- Ryder / `RYDER1A`: comparar tomas/lugares y poses al conversar, sin tapar a Ryder/CJ. Saltar por unanimidad; después caminar/entrar en autos sin congelamientos ni cigarrillos residuales.
- Repetir con dueño de misión distinto del host; desconectar dueño o invitado, morir/ser arrestado, abandonar, cargar partida. Individual, otra escena, otro interior/lejos y opción apagada: sin extras. Probar `cuts.img` ausente/modificado solo en copia de prueba: pose base y ningún crash.


**T55 — billar de a dos (SIN REVISAR / SIN PROBAR)**: scripts originales y `pool-two-players=true` en ambos. Uno abre POOL2 en el bar y deja la pantalla de apuesta; otro a menos de 8 m, mismo interior, pulsa F7. Ver ayuda, entrada sin iniciar otro POOL2, turnos alternados con mouse/teclado o mando y ganador igual; el dinero final no cambia por jugar de a dos. Comparar cámara, altura de mesa, bolas, guía y taco en mano. F7 sale limpiamente; repetir al revés (dueño no host). Con 3–4: solo el primero que acepta juega; demás ven la mesa y no controlan. Probar desconexión del dueño/invitado, muerte/arresto, F1 individual y cargar partida: liberar cámara/control, sin bolas copiadas ni NPC oculto residual; permitir volver a jugar. Otro interior/lejos, misión propia, interruptor apagado o individual: no entrar ni recibir la mesa.

**Sync de NPC, tanda del 2026-11-10 (T49-T51)** — modo libre, dos jugadores cerca:
- [ ] **Robo de vehículo entre jugadores (T72, SIN REVISAR / SIN PROBAR):** con `player-jack-native=true` en todos, invitado roba al host y al revés, conductor y acompañante: la víctima sale por la puerta, cae y se levanta en ambas pantallas, sin teleport ni regreso al asiento. Acercarse desde lejos y cancelar antes de abrir: la víctima sigue sentada. Repetir en moto/bici (caída nativa), con tercer/cuarto observador, F1 individual y durante misión coop (robo sin muerte no falla la misión); desconectar víctima o matar ladrón a mitad: sin crash ni asiento bloqueado. Apagado: comportamiento anterior a T51. Log nuevo `player-jacked drag-start`.
- Si algo se ve peor que antes, apagar de a uno en `coopandreas.ini`: `npc-anim-mirror`, `emergency-dedupe`, `player-jack-native` (= false).

**Pendientes de antes**
- [ ] **La puerta no se cierra para el que sigue afuera**: en misiones donde el host entra a un interior y la puerta se cierra enseguida (CAT4, DESERT9, HEIST2, CASINO6), el invitado todavía puede entrar. Log `enex-keep-open`.
- [ ] **Vigilante en coop (T19)**: el premio nativo del que hace la misión (p. ej. +50 de chaleco con 055F) les llega también a los incluidos, una vez por misión (log `rule-oddjob-reward`; requiere `coop-side-missions=true`).

- [ ] **Trenes T62**: con dos clientes y `train-sync=true`, ver el mismo tren completo y subir/bajar; conectar al invitado con el tren ya circulando. Al borrar/descarrilar no quedan ocupantes ni referencias al techo; si vuelve a los rieles se reconstruye. Con `train-sync=false` en ambos, cada juego conserva sus randoms y los blips siguen por posición. El invitado todavía no conduce.

- [ ] **César T53**: dos clientes en coop y `coop-lowrider=true`: el marcador espera a ambos; cada uno salta con auto/chica/flechas propios y ambos suman contra el rival. Ver auto remoto saltando y resultado/dinero de cada uno. Repetir con 3–4, un invitado individual, abandono/desconexión, muerte y cancelación del dueño; no deben quedar chica/auto prestado/cámara/frenos ni flechas. Probar `coop-lowrider=false` en todos: individual como antes. Confirmar hidráulica remota y reloj con audio local trabado.
- [ ] **César T88 (T53, SIN PROBAR)**: 2 clientes en coop, `coop-lowrider=true`. (1) En la cinemática del auto el invitado ve el subtítulo de César. (2) En la apuesta el invitado ve el panel "Apuesta" igual que el host. (3) Al darle el lowrider al host, el invitado recibe uno igual a ~4-5 m, con marcador, sin quedar dentro de nada. (4) Solo uno a la vez entra al garaje Loco Low Co.; el otro ve "Garaje ocupado". (5) En la competencia de saltos el invitado usa ese auto con su chica al lado. Repetir con 3-4, un invitado en F1, bajarse/destruir el auto y desconexión. Con `coop-lowrider=false` todo como antes.

## Seguir la historia en scripts originales
> Ya probado OK: Big Smoke, Ryder, Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl y Smoke.
- [ ] **Misiones siguientes**: las que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (log `rule-teleport`) y las de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`). Paramédico hasta el nivel 13: la vida máxima sube también en el invitado.
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), el ícono de Big Smoke lo ve cada uno.

## A futuro
- [ ] **Blips por espejo** en misiones fuera de las primeras (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; desaparecen al terminar o fallar; con F1 no los ve y al volver a coop los recupera. Log `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Pickups de misión** (armas/salud que deja la misión): el invitado los ve; si los agarra él, la misión del host avanza y desaparecen para todos. Log `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.

## Bugs conocidos

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
- Las watches corren solas (`eventpool-peak`, `event-pool-full`, `colmodel-peak` en `CoopAndreas_mirror.log`): **no hay que provocar nada ni probar crashes de sesión larga a propósito** (decisión del dueño). Si aparecen en una sesión normal, guardar los logs y pasárselos a la IA.


## T54 — Life's a Beach (SIN REVISAR / SIN PROBAR)
1. Con 2-4 en coop y coop-dance=true, llegar al baile MUSIC1: cada uno en lugar distinto, flechas, música, pasos y feedback propios; el dueño suma los puntos de todos y resuelve los 2500 para todos. Mirar que CJ baile en las otras pantallas (no verificado; usa sync existente).
2. Terminar cancion con invitados algo atrasados: ultimos puntos llegan antes del resultado, espera maxima 3 s. Repetir mision: no reutiliza puntos del intento anterior.
3. Invitado abandona baile, abandona mision o desconecta: deja de sumar sin fallar a los demas; morir/arresto si falla mision colectiva. Dueño cancela: limpia baile/cámara/control en todos.
4. F1 individual, otro interior, >40 m y coop-dance=false: no iniciar DANCE invitado. Clubes siguen igual. Revisar tambien lowrider T53 por paquete compartido.
5. Salir/cargar partida durante baile: sin hilos, cámara ni HUD pegados. Sin VS.
6. T89: el host empieza el baile y el invitado esta lejos (>40 m) o no entra: su pantalla debe volver a verse sola en ~4 s (log `dance-skip reason=...` y `fade-stuck-restore`), nunca negro permanente. Con `fade-guard=false` vuelve el negro anterior.

## T56 - desafios
Con ambos en F1 coop y activity-challenge=true, <=12 m y misma area: el primero inicia y pulsa U en 20 s; el otro Y. N rechaza o abandona. Cada uno conserva premio propio.
- [ ] Basquet: aceptar, recoger pelota local, BBCHAL inicia automaticamente; terminar ambos, comparar puntos y ganador/empate.
- [ ] Blackjack: aceptar y ponerse en puesto de la mesa local; entrada automatica, apuestas manuales; salir ambos, comparar ganancia neta con dinero inicial/final.
- [ ] Ruleta: mismo procedimiento, comprobar perdida negativa y saldo propio.
- [ ] Rueda de la fortuna: entrada nativa, jugar/salir, comparar saldo neto propio.
- [ ] Kickstart: dos en misma area/cercanos; U/Y lanza Kickstart local al invitado, comparar puntos al salir; premios separados.
- [ ] Blood Ring: U/Y inicia local, ambos completar; comparar tiempo desde reloj nativo. Fallar/N da victoria al otro.
- [ ] Triatlon: U/Y inicia misma variante local; completar y comparar tiempo en ms; comprobar fallo/abandono y carrera VS anterior intacta.
- [ ] Cuatro clientes: solo destinatario recibe oferta; F1 individual/mision/lejos/otra area excluidos; rechazo, desconectar, morir, N y recargar liberan sin cuelgue. Probar terminar uno y esperar mas de 8 s al otro.
- [ ] Opcion false: no hay U/Y/N del modulo y vuelven los modos anteriores de estadios/triatlon; baile/lowrider/billar sin cambios.
## T59 - voz por cercanía (SIN PROBAR)
- Dos clientes cooperativos: mantener F4 y comprobar voz y nombre en pantalla; soltar cierra micrófono. Alejarse: volumen baja linealmente hasta silencio a 50 m. Cambiar `voice-range` del servidor y reiniciarlo para verificar el límite nuevo.
- Tres/cuatro jugadores hablando juntos: se mezclan sin colas crecientes. Probar pérdida de paquetes: las siguientes tramas deben seguir decodificando.
- Otra área/interior, distancia mayor al rango, F1 individual, muerte o desconexión: no escuchar voz de ese jugador; al reconectar funciona de nuevo. Interiores con el mismo código de área siguen la identificación del juego.
- F1 -> silenciar a todos: silencio inmediato y micrófono cerrado. Reactivar y probar. Cliente `voice-chat=false` y servidor `voice-chat=false`, por separado (reiniciar): ni captura ni envío de voz; el resto funciona.
- Mantener F4, alt-tab, soltar afuera y volver; también pausa/chat/F1/F8: micrófono cerrado, sin audio viejo al volver. Sin micrófono/permisos: un aviso en chat, sin crash.
- Pendiente revisión de Claude y prueba real de calidad/latencia con Windows/3-4 micrófonos. Compilar no valida audio.

## T61 - conexion sin VPN (SIN INSTALAR / SIN PROBAR EN RED REAL)
- [ ] Router con UPnP: server con `upnp=true`, `test-commands=false`, puerto normal libre. Ver lease y codigo; otro jugador fuera de la LAN entra pegandolo en `IP / code` y luego desde `ip` del ini. Probar 3-4 clientes, y comprobar que puerto del codigo prevalece sobre `port`.
- [ ] Probar IPv4 y IPv4:puerto, codigo en minusculas, copiar/pegar y editar/borrar letras y guiones. Rechazar codigo largo/invalido/puerto 0 sin conectar. Comprobar menu con 32 caracteres.
- [ ] Router sin UPnP, lease permanente solamente, puerto ya mapeado por otro proceso, CGNAT/doble NAT: aviso claro y VPN/IP sigue funcionando; no reemplaza reglas existentes.
- [ ] Dos servers con puertos distintos: cada uno crea/renueva/borra solo su regla. Con `upnp=false`, `test-commands=true`, 6799 o 6800 no hace descubrimiento ni mapping.
- [ ] Cerrar con Ctrl+C y cerrar consola: desaparece su regla. Forzar crash y verificar expiracion en <=3600 s; dejar vivo >30 min para verificar renovacion. Comprobar que una regla reemplazada por otro programa no se renueve ni borre.
- Prueba automatica del codec: `tools/tests/connection_code.cpp`, compilar con MSVC /EHsc /std:c++17 /Ishared; ejecutada: PASS (9999 roundtrips y entradas malformadas). No se ejecuto testbot contra server ni se abrieron puertos reales.

## T66 — acciones con botón del invitado (sin probar)
Activar `mission-guest-actions=true` en todos los clientes; cliente y servidor 0.4.32-alpha. Solo scripts originales. Revisión cruzada pendiente.
1. **Dam and Blast (HEIST2):** dueño lejos de una carga, invitado a pie en su marca pulsa entrar al vehículo (Triangle / F o Enter según configuración). Debe hacer secuencia de colocar en su CJ y en las copias; tras unos 6 s aparece una carga y sube el contador una vez. Dueño conserva movimiento/control. Probar ambos invitados a la vez en la misma carga y dueño colocando otra; terminar las cinco. Repetir agachado. Muerto/arrestado falla para todos; abandonar/desconectarse durante secuencia libera reserva, sin animación colgada.
2. **Amphibious Assault (WUZI2):** invitado llega al punto del micrófono en el barco, pulsa entrar al vehículo y hace secuencia de colocar; tras unos 6 s cambia el objetivo/blip y continúa la misión. Dueño sigue libre. Original no crea micrófono físico: conservarlo. Probar otro invitado en el mismo punto, dueño llegando durante acción, cámara/área distinta, reinicio tras fallo.
3. **Catalyst (RYDER3):** durante lanzamiento, invitado sobre el vagón trasero (no sentado dentro) mantiene disparo (Circle/L1, según mapeo) para cargar potencia y suelta mirando hacia Ryder. Debe ver ayuda de potencia y caja física creada por el dueño; solo el chequeo nativo de captura de Ryder suma. Dos invitados pueden lanzar, 500 ms mínimos entre lanzamientos por persona; el dueño puede lanzar sus cajas. Probar fuera del tren (rechazo), cambio de foco entre dos GTA (sin lanzamiento), F1 individual, desconexión y reinicio.
En los tres casos, repetir con interruptor apagado: comportamiento anterior. Con 3–4 participantes no se duplican cargas; colocaciones de invitados se serializan por misión. No se probaron estas interacciones en GTA por la IA.

## Los Sepulcros (SWEET7, T93) - sin revisar / sin probar en juego
1. Con `coop-los-sepulcros=true` y toggles de reglas/escenas/dano habilitados en todos, iniciar con 2 y luego 3-4 participantes. Ver SWEET7A completa y saltada: acompanantes por ruta con escucha/caminar; sin clip/ruta, fuera de plano. Al volver, control, visibilidad y colisiones normales.
2. El dueno recluta los dos homies nativos y lleva a Sweet; invitados a pie reciben cada uno un Greenwood cercano y visible, con suelo y sin estructuras. Invitado que ya conduce conserva su auto. Sin sitio seguro no debe crear dentro de pared. No hay reintento automatico si falla la colocacion.
3. Cementerio: salir y seguir al dueno; todos ven texto/reloj/blips. Marcador espera participantes a 50 m; escenas fijas de llegada, explicacion y Kane sin invitados atravesando protagonistas. Al terminar deben volver a verse. Los invitados pueden atacar y matar guardias/Kane y el dueno cuenta la baja una sola vez. La ruta de huida por proximidad de Kane sigue mirando al dueno.
4. Al huir el dueno en Admiral, invitados a pie cercanos reciben Admiral propio; quienes conducen conservan auto. Regreso a Grove espera grupo, escena final sin copias superpuestas. Estrellas y dinero propios.
5. Repetir tras fallo/salto; morir/arrestar un participante falla para todos; abandonar saca solo a ese jugador, desconectar no deja espera/embarque pendiente. F1 individual y entrada tardia no reciben auto ni escena. Otro interior o >120 m no provoca embarque remoto.
6. Apagar `coop-los-sepulcros` en todos: comportamiento anterior. Revisar logs `rule-guest-vehicle case=los-sepulcros`, `rule-wait`, `scene-script-rule mission=20`, y probar restauracion tras salto/fallo/desconexion.

## Running Dog (T94, sin revisar / sin probar)
Con `coop-running-dog=true`, originales, 2-4 coop: iniciar juntos. Entrar el dueno al 466 junto a Smoke; cada invitado a pie recibe auto propio con separacion y sin colision; quien trae auto lo conserva. Llegar al destino: esperar al ultimo sin amontonar coches en el cilindro (50 m).
Ver SMOKE2A y SMOKE2B completas y saltadas: ropa propia, rutas de los tres rangos/mocap, sin atravesar actores ni gestos incoherentes. Sin ruta/clip, fuera de plano. Camaras fijas de carrera/cansancio y escape por azotea: invitados ocultos y restaurados al recuperar control.
Perseguir: dueno a mas de 300 m, invitado vivo junto al fugitivo en misma area: no perder por distancia; todos lejos: fallo. Invitado mata al fugitivo a pie o desde auto: victoria nativa. No esperar a todos en callejones. Escapar el fugitivo al destino tras 180 s sigue fallando.
Repetir con tercero individual, muerte/arresto de invitado, abandono, desconexion, invitado lejos/otro interior y reintento tras fallo. Individual/tardio/abandonado no mantiene persecucion ni recibe auto. Probar `coop-running-dog=false`: comportamiento previo. Limite T40: si no hay sitio seguro no crea copia ni reintenta ese trayecto; usar vehiculo de calle. El tutorial y dialogos siguen el estado del dueno (espejo compartido).

## Wrong Side of the Tracks (T95, SMOKE3, 29)
SIN REVISAR / SIN PROBAR / SIN INSTALAR. Usar scripts originales, `coop-wrong-side-tracks=true`, reglas/espejo/T40/equipo/escenas y dano autoritativo activos.
1. Con 2 y luego 3-4 coop: entrar juntos, mirar SMOKE3A (rutas/escucha/caminata o fuera de plano; sin tics/solapamientos). Dueno conduce 466 con Smoke y cada invitado a pie recibe auto visible sin meterse en pared. Quien ya usa auto conserva el suyo.
2. Estacion: destino espera convoy a 50 m, escena completa y salteada dejan extras fuera de plano y despues visibles. Al conducir el dueno Sanchez, invitados cercanos a pie reciben Sanchez propia segura y cada incluido cercano Tec9/1000; Smoke conserva asiento de pasajero. Probar 3 copias sin solaparse, todos pueden disparar.
3. Invitado mata Vagos del tren: baja y contador del dueno una sola vez, sin peds/trenes duplicados. Separar dueno >200/320 m conservando invitado dentro del rectangulo: no perder por distancia; al alejarse todos debe fallar. Vago a pie no desaparece mientras un participante esta <=50 m. Controles de velocidad/trafico y fallo del tren al final siguen originales.
4. Retorno a casa con Smoke del dueno, espera 50 m, despedida fuera de plano y restauracion al final; textos/blips/audio iguales. Reiniciar tras fallar y verificar nuevas copias sin acumular trenes/motos.
5. F1 individual no recibe equipo/copias ni cuenta. Muerte/arresto de cualquier participante falla para todos; mantener 2 saca solo invitado; desconexion cancela embarque/espera, salida dueno termina mision. Invitado lejos/otro interior no evita fallo ni es embarcado.
6. Reiniciar con `coop-wrong-side-tracks=false`: comportamiento anterior. Sin sitio seguro T40 no genera copia; con auto existente se conserva (bajarse antes de etapa moto para recibir Sanchez). Calibracion visual y prueba de adjuntos del tren pendientes del usuario.

## Just Business (T96, SIN REVISAR / SIN PROBAR / SIN INSTALAR)
- Con coop-just-business=true y scripts originales, iniciar DRUGS1 con 2; repetir con 3-4. SMOKE4A: escuchar/caminar por rutas distintas, sin cruces ni extras en primer plano; saltar tambien la escena.
- Salida: 466 por invitado cercano a pie, sin ocupar asiento de Smoke; quien ya conduce conserva su auto. Retrasar uno: la llegada al edificio espera dentro de 50 m.
- Entrar/salir del interior 18: todos en el area correcta, MicroUzi, enemigos, blips/textos/HUD comunes; un invitado mata enemigos y las bajas cuentan una sola vez. Escenas de charla: extras fuera de plano y restaurados despues/salteo.
- Moto: una 581 por invitado a pie, separada y sobre suelo; nadie ocupa el asiento de Smoke/CJ. Embarque al subir CJ, conducir y disparar. Validar que conservan control/moto tras cada camara dirigida, salto/autobus, canal y puente; medir retraso frente a Smoke al recuperar control.
- Un invitado dispara a perseguidores: verificar bajas y explosiones por dano 051C. No se frena playback por participantes retrasados. Despedida/pass/fail y limpieza sin motos/colas/blips residuales.
- Muerte/arresto de cualquiera falla para todos; mantener 2 saca solo al invitado, desconexion/otro interior cancelan su cola. F1 individual no recibe vehiculos/escenas ni cuenta; repetir con opcion false para comparar comportamiento previo.

**Menus estilo SA (SIN REVISAR / SIN PROBAR)**: `menus-estilo-sa=true` (default).
- F1: el panel "Modo de misiones" se ve negro translucido con borde negro, texto claro, hover celeste; casillas y radio funcionan igual.
- F8: panel "Trucos": botones oscuros que se aclaran a celeste al pasar el mouse; un truco aplica igual.
- F9 (animaciones/pedidos), desafio de a dos, lobby Carrera VS, mision cooperativa y icono de voz: mismo estilo, legibles en 1080p y otra resolucion.
- Titulos de los menus (F1, F8, F9, Carrera VS, mision coop...) en Pricedown, la fuente del propio juego (celeste con borde negro, centrado en la barra). Revisar que no se corte ni quede chico en tu resolucion.
- Avisos del mod en el cuadro de ayuda: sin acentos y sin "?" (ej. "Esperando a X en el marcador para empezar la mision").
- Poner `menus-estilo-sa=false` en coopandreas.ini y reiniciar: vuelve el azul oscuro anterior.

## Ryder: Catalyst y Home Invasion + esperas de escenas (Grupo C, 2026-11-12, SIN REVISAR / SIN PROBAR)
Sin cambio de protocolo. Interruptores nuevos: `mission-wait-scenes`, `mission-guest-train`; cada uno apagado = comportamiento anterior.

**Catalyst (RYDER3)**
1. Primera cinemática: host e invitado en el marcador; mientras el invitado se aleja o no llegó, la cinemática NO arranca y los dos ven "Esperando a X...". Cuando está cerca (35 m) arranca para los dos. Probar con 3 jugadores (espera al que falta).
2. Mini cinemáticas de la misión (escenas con barras negras): lo mismo, esperan al invitado que se quedó atrás o en otro interior; a los 90 s siguen solas (log `rule-wait-scene-giveup`).
3. Los dos arriba del tren: al subir el host al vagón trasero, el invitado queda pegado al vagón (log `guest-action train-attach`), apunta/carga con Circle/L1 y los dos tiran cajas a la vez (contador nativo del host). Con 3 jugadores quedan separados a los lados. Al terminar el lanzamiento el invitado se despega y puede moverse (`guest-action train-detach`).

**Home Invasion (GUNS1)**
1. Host entra a la casa y el invitado queda afuera: la cinemática del interior no arranca; los dos ven "Esperando a que X entre...". Cuando entra el invitado, arranca.
2. Al terminar la parte de adentro: el host sale y el invitado se queda adentro: la escena de salida no arranca ("Esperando a que X salga...") hasta que salen todos.
4. Final del garaje: con el invitado en la furgoneta, al llegar la cinemática el invitado baja del vehículo (log `scene-guest-exit-vehicle`), entra con el host al garaje y no queda "adentro" de la furgoneta borrada.

**Ajuste 2 de Catalyst / Home Invasion (2026-11-12, SIN PROBAR, sin cambio de protocolo; `mission-scene-prelude`, `mission-hold-on-entry`, `scene-guest-end-near-host`):**
Catalyst 1: arrancar la mision con el invitado a unos metros: el host NO se funde a negro ni arranca la cinemática hasta que el invitado llega al marcador; el invitado ve el mundo y se mueve libre mientras tanto ("Esperando a X"). Si no llega, a los 90 s sigue sola (`rule-wait-scene-giveup`).
Home Invasion 1 (cambiado 2026-11-12 tarde): el host entra a la casa y el invitado está afuera: en ~1 s el invitado aparece ADENTRO al lado del host (log del host `rule-hold-entry-teleport`), y recién ahí sale "Debes guardar silencio" y la cámara. Si no apareció, se reintenta cada 10 s y a los 45 s sigue igual (`rule-hold-entry-giveup`).
Home Invasion 4: salir con una caja y volver a entrar (host o invitado): NO aparece ningún "Esperando..." ni se frena la misión (solo la primera entrada a la casa espera).
Catalyst 1b: después de la mini cinemática de los Ballas llegando, el invitado que estaba cerca y a la vista del host NO se teletransporta (solo si está a más de 25 m o tapado, como en el garaje).
Home Invasion 2: en la cinemática del garaje el invitado baja de la furgoneta; al terminar queda afuera, junto al host (log `scene-guest-end-near-host`), no dentro del garaje cerrado. Si queda raro, mandar el log del invitado (`scene-guest-place`, `scene-guest-end-near-host`).
**General (todas las misiones):** probar una cinemática cualquiera con el invitado lejos y con `mission-wait-scenes=false` (arranca como antes). Un jugador en F1 individual no cuenta para la espera.
**Grupo B de la tanda 2026-11-12 (Claude Sonnet, compila, SIN PROBAR):**
Just Business (DRUGS1) con 2 jugadores, y repetir con 3 y 4:
1. Entrar al interior 18 con el host cuando empieza la charla: el invitado queda DENTRO (antes, al terminar la escena, aparecia afuera). Log del invitado: `scene-guest-restore` solo si seguia en la misma area; no debe haber un restore hacia afuera.
2. Al salir a la azotea: cada invitado aparece de acompanante en una moto con un Grove Street manejando (log del host: `just-business-escort create player=... slot=...`). El primer invitado sale 1 s despues de la moto de Smoke, el segundo 2 s, el tercero 3 s, todos por el mismo recorrido (log `just-business-escort start slot=N path=250`, despues 251, 252...). El invitado dispara desde atras como CJ.
3. Cruzar los marcadores de la mision (rojos) con el host solo, sin esperar a los invitados: la mision avanza sin cartel de espera. En otra mision (p. ej. Wrong Side of the Tracks) la espera a 12 m sigue igual.
4. Si el recorrido de las motos queda raro o no aparecen: mandar `CoopAndreas_mirror.log` del host (`just-business-escort start-skipped` = archivo de grabacion no cargado o sin slot libre).
5. Interruptores (cliente, `UserFiles\coopandreas.ini`): `just-business-bike-escort=false` vuelve a la moto propia estacionada; `just-business-no-marker-wait=false` vuelve a esperar en los marcadores.
Cinematicas (`cutscene-partner-smooth`, todas las cinematicas con el compañero caminando o corriendo junto a CJ):
6. Wrong Side of the Tracks (SMOKE3A) con 2: el otro jugador camina/corre junto a CJ sin tirones ni cambios bruscos de paso, y el primer paso al empezar la cinematica no sale rigido. Probar tambien otra cinematica con caminata (p. ej. Tagging Up Turf, OG Loc). `cutscene-partner-smooth=false` vuelve a lo anterior para comparar.

## Trenes: distancia de via mejorada (`train-sync-rail`, 2026-11-12, SIN PROBAR)
Sin cambio de protocolo. Apagado (`train-sync-rail=false` en el ini de ambos) = como antes.
1. Catalyst: el tren va por grabacion (velocidad 0 en el motor): desde el GTA del invitado debe verse en el mismo lugar y vagon que en el host, sin saltos. El invitado debe quedar ARRIBA del vagon trasero, junto al dueno (mirar en los dos juegos). Si falla, mandar los dos CoopAndreas_mirror.log: `train-sync: host pos` y `copy pos` (cada 5 s, comparar x,y,z), `guest-action train-attach` y `train-check away=` (mas de 4 m = se vuelve a pegar). `train-sync-rail=false` y `mission-guest-train=false` para comparar.
2. Un tren del trafico (ej. subte/carga en una estacion): el invitado lo ve arrancar y frenar a la vez que el host, sin tirones. Revisar `train-sync:` en CoopAndreas_mirror.log.
