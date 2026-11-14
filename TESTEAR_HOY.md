# TESTEAR_HOY — qué probar (actualizado 2026-11-13)

## Cómo marcar
Cada prueba es una línea con una cajita. Cambiá lo que está entre corchetes:

- `[x]` anda bien
- `[N]` no anda (escribí al lado qué pasó)
- `[I]` anda pero con algo raro (escribí al lado qué)
- `[ ]` todavía no la probaste

Ejemplo: `- [N] El invitado no aparece adentro, queda afuera en el vacío`

En la sesión siguiente Claude borra las `[x]`, arregla las `[N]`/`[I]` y deja las `[ ]`.
Si algo falla, pasá `CoopAndreas_mirror.log` de los dos GTA (está al lado de `gta_sa.exe`).
"Interruptor" = el nombre que se pone en `false` en `coopandreas.ini` para volver a como era antes (lista en `INTERRUPTORES.md`).
Todo se prueba con los scripts originales. Las pruebas automáticas (`tools/prueba_auto.py`) no se corren salvo que las pidas.

---

## 0e. Mods de SkyGFX y Open Limit Adjuster (14-11)
1. - [ ] Con `MAINsegmentSize = 0` y `MissionSize = 0` en `III.VC.SA.LimitAdjuster.ini` (los dos PC), Nines and AKs: el invitado aparece en las cinemáticas y no ve sus propios iconos ni marcadores durante la misión.
2. - [ ] Tu amigo actualiza con ACTUALIZAR.bat y abre el GTA: si sale un cartel de CoopSA pidiendo reiniciar, lo reinicia una vez y ya no vuelve a salir (el coop puso solo esas dos líneas en su ini).

## 0f. Helicóptero del otro jugador (14-11)
1. - [ ] Con estrellas, el helicóptero de la policía (o uno de noticias) que ve uno: el otro también lo ve con las hélices girando y las luces prendidas.
2. - [ ] Uno maneja un helicóptero (Maverick, por ejemplo) y lo hace despegar: el otro ve las hélices girando y las luces prendidas. Si no anda, pasame el `CoopAndreas_mirror.log` del que miraba (líneas `heli-rotor`).

## 0d. UserFiles con SilentPatch (14-11)
- [ ] Con SilentPatch instalado (GTA_JUGADOR1), el juego usa la carpeta de `user-dir` (UserFilesOriginal / UserFiles) y no la de Documentos: las partidas y el `gta_sa.set` son los de esa carpeta
- [ ] SkyGFX Deferred (GTA_JUGADOR1) se nota en el juego (nubes, colores, luces) y Insert abre su menú; antes el coop le apagaba el arranque
- [ ] Siguen abriendo dos GTA a la vez en la misma PC (con y sin SilentPatch)
- [ ] Helicóptero de otro jugador: las hélices giran (arrancan despacio y aceleran) y tiene luces; cuando se baja, se frenan
- [ ] Con "Saltar tutorial de muerte y arresto" (F1): la primera muerte/arresto no muestra los textos del hospital/comisaría (al amigo no le anduvo con scripts originales; si falla, pasar `CoopAndreas_mirror.log`: buscar `death-help`, dice skip=0/1)

## 0c. Testeo del viernes (14-11, lo más nuevo)
**Autos en misiones** — interruptor `mission-no-auto-board`
- [ ] Ryder: cuando el host se sube al auto con Ryder, al invitado NO lo meten en ningún auto; aparece un Greenwood cerca con ícono azul y se sube solo.
- [ ] Cleaning the Hood: al salir de la casa y subirse el host a un auto, al invitado no le aparece otro auto ni lo suben.
- [ ] Drive-Thru: el auto del invitado aparece solo al empezar; después de la escena del Cluckin' Bell no aparece otro.
- [ ] Si el invitado se sube él mismo a un asiento libre del auto del host, la misión sigue igual.
**Interiores** — interruptor `mission-entry-no-teleport`
- [ ] Ryder (barbería y pizzería), Cleaning the Hood (casa de los Ballas), Nines and AKs (tienda): el host entra y el invitado NO es teletransportado; la misión espera con el aviso "esperando a que X entre" hasta que entra por la puerta.
- [ ] Al salir, el invitado aparece en la misma puerta por la que entró.
- [ ] Home Invasion: sigue igual que antes (ahí sí trae al invitado).
**Big Smoke: auto de los Ballas** — interruptor `mission-wide-car-on-screen`
- [ ] Con el host adelantado, el auto de los Ballas ya no se teletransporta delante del invitado.
**Tagging Up Turf: escena final** — interruptor `mission-scene-skip-no-control`
- [ ] Pintar el último graffiti con los dos lejos uno del otro: la escena de Sweet llegando arranca sola, nadie queda congelado.
**Subtítulos de cinemáticas** — interruptor `cutscene-table-fallback`
- [ ] Ryder y otras: el invitado ve los subtítulos de la cinemática. Si no, pasar el `CoopAndreas_mirror.log` del invitado.
**Ícono de CJ / misiones viejas en el mapa** — interruptor `intro-follow-host`
- [ ] Terminar Big Smoke: al invitado se le va el ícono de CJ y el marcador rojo (y le aparece el de Ryder).
- [ ] Terminar Ryder: al invitado se le van los íconos del intro.
- [ ] Invitado que carga un guardado más adelantado (p. ej. después de Cleaning the Hood): no aparece la misión Ryder en el mapa.
- [ ] (de antes, pasó en todas) Invitado al volante del auto de la misión del host (Ryder, Sweet, etc.): la misión avanza. Si no avanza, pasar el `CoopAndreas_mirror.log` **del host** (busca `rule-guest-car-miss` o `rule-guest-car-near`).

**NPC del jugador que está cerca** — interruptor del server `handover-proximity`
- [ ] Separarse (uno a 100 m del otro) y acercarse a gente de la calle que generó el otro: al rato pasa a ser tuya (en la consola del server: `[handover] proximity`). Pegarle, empujarla o chocarla responde sin retraso.
- [ ] Los dos juntos: los NPC no cambian de dueño a cada rato (nada de tirones ni gente que se da vuelta sola).
- [ ] Durante una misión del host: los NPC de la misión siguen igual.

**NPC disparando desde un auto** — interruptor `npc-driveby-sync`
- [ ] Un NPC hace drive-by (p. ej. a un jugador): los demás lo ven asomado por la ventanilla apuntando y disparando, no solo balas saliendo del auto. El daño sigue igual (una sola vez).

**Gente sentada en interiores** — interruptor `npc-synced-pose-keep`
- [ ] Entra uno a un restaurante/bar con gente sentada comiendo y después entra el otro: el segundo también los ve sentados (no parados encima de la silla). Si sigue mal, pasar el `CoopAndreas_mirror.log` de los dos (`interior-anim-owner` del primero, `interior-anim-copy` del segundo).

**Mods distintos al host** — interruptor del server `mod-check` (protocolo 0.4.51: actualizar los dos)
- [ ] Mismos mods que el host: entra normal; en la consola del server `[mod-check] ... same mods as the host`.
- [ ] Con un auto agregado o reemplazado (modelo distinto) que el host no tiene: no entra; el chat dice cuál falta / sobra / está cambiado, y al host le llega "X no pudo entrar".
- [ ] Con otro handling.cfg o un CLEO/ASI que el host no tiene: entra igual y el chat avisa la diferencia.

**Revisión de mods en el launcher** (`CoopSA.exe`, sin interruptor: solo avisa)
- [ ] Con mods conocidos como riesgosos o un `main.scm` en modloader: al tocar Jugar sale la lista (no andan / faltan dependencias / pueden dar problemas) y pregunta "¿Jugar igual?". Sin nada raro arranca directo.
- [ ] En el juego, con CLEO dentro de `modloader\`: si el host no los tiene, el aviso de mod-check los nombra.

**Policías** — interruptor `random-cops-cap`
- [ ] Andar sin estrellas por Los Santos (cada uno por su lado y juntos): se ve como mucho un patrullero cerca, como en el juego normal. Con estrellas la persecución es igual que antes.

## 0b. Misiones del campo (13-11) — interruptor `coop-countryside`
- [ ] Después de Badlands, al invitado le aparece el marcador de Catalina y puede empezar sus misiones con el host.
- [ ] Local Liquor Store: cuando el host se sube al quad, aparece un quad para el invitado al lado.
- [ ] Small Town Bank: al salir del banco hay una moto para el invitado al lado de la del host.
- [ ] Tanker Commander: al lado del camión hay un auto para el invitado.
- [ ] King in Exile: al invitado le sigue apareciendo el marcador de Catalina después.
- [ ] Body Harvest: hay un auto para el invitado cerca de la cosechadora, y si el invitado maneja la cosechadora la misión sigue igual.
- [ ] Are You Going To San Fierro?: las plantas que quema el invitado cuentan (baja el número) y hay un auto para él al lado del camper.

## 0. Badlands (13-11) — interruptores `coop-badlands` y `vehicle-damage-any-player`
- [ ] Los dos tienen cámara al empezar la misión.
- [ ] Cuando el testigo escapa en el auto, el invitado le dispara o lo choca y el auto se rompe (antes no le hacía nada).
- [ ] Si el invitado sigue al testigo y el host queda lejos o sin verlo, la misión NO falla ("se escapó").
- [ ] Muerto el testigo, el invitado le saca la foto y la misión sigue (marcador para devolver la cámara).
- [ ] Si el host se aleja del cadáver mientras el invitado está al lado sacando la foto, la misión NO falla.

## 1. Arreglos del 13-11, después de probar con tu amigo

**Garajes** — interruptor `garage-sync`
- [ ] Un tercero que entra tarde la ve abierta si está abierta.

**Negocios de a uno** — interruptor `mission-shop-one-at-a-time`
- [ ] Pizzería, Cluckin' Bell, Burger Shot, Ammu-Nation, ropa, tatuajes y peluquería: mientras uno compra, el otro no puede entrar al marcador y le sale "[Negocio] Ocupado: atienden de a uno".
- [ ] Pizzería, Cluckin' Bell y Burger Shot: se ve al que atiende en los dos GTA; entra uno, después el otro, y compran por turnos sin que se rompa nada.

**Animaciones del otro jugador** — interruptor `player-anim-mirror`
- [ ] Al terminar vuelve a quieto/caminar sin quedar en T (brazos abiertos).

**Escenas que no esperan si el host va en un vehículo en movimiento**
- [ ] Wrong Side: cuando el tren se escapa, la escena final arranca sin esperar a los demás.

**Just Business**
- [ ] Las motos con Grove de los invitados salen apenas detrás de la de Smoke (0,5 s, 1 s, 1,5 s).

**Home Invasion — entrada** — interruptores `teleport-load-interior`, `mission-hold-on-entry`
- [ ] El host entra a la casa y en ~1 s el invitado aparece ADENTRO y ve la casa normal (no solo la puerta en el vacío).

**Catalyst — tren con ping**
- [ ] Con ~100 de ping, el invitado arriba del vagón trasero va fluido, sin tirones.

**Robbing Uncle Sam** — interruptor del Greenwood `coop-robbing-uncle-sam`
- [ ] El invitado recibe SU montacargas al lado del del host.
- [ ] Al acercar las paletas a una caja, la caja se mueve (no es una pared) y al dejarla en el carrito cuenta.
- [ ] Cuando el host deja una caja en el camión, el invitado NO se teletransporta.
- [ ] Al salir de Grove hay un Greenwood para los invitados al lado de la Mule.

## 1b. Misiones de Los Santos adaptadas hoy (13-11, a la noche)

**Burning Desire** — interruptor `mission-pickup-weapon-share`
- [ ] El invitado agarra el extintor primero: al host también le aparece y la misión sigue (antes se trababa).
- [ ] El host agarra el extintor: el invitado también lo recibe y puede apagar fuegos.
- [ ] Lo mismo con el molotov del principio.

**Gray Imports** — interruptor `coop-gray-imports`
- [ ] Persecución del jefe: el host se queda atrás y el invitado lo sigue de cerca: el jefe no se escapa y la misión sigue.

**Madd Dogg's Rhymes** — interruptor `coop-madd-dogg`
- [ ] Al salir de la mansión con el libro, cada invitado tiene una bici con ícono al lado de la del host.

**Management Issues** — interruptor `coop-management-issues`
- [ ] Después de la escena de la banda: un invitado aparece adelante en el Elegant y los demás en un auto compartido al lado.
- [ ] En el muelle, cuando el host se baja del Elegant, el invitado que iba adentro se baja solo y el auto cae al agua con la escena.

**OG Loc** — interruptor `coop-og-loc-escape`
- [ ] Persecución de Freddy: el host se queda lejos y el invitado lo sigue: Freddy no se escapa.
- [ ] Freddy acelera o frena según el que lo sigue más cerca (host o invitado), no solo según el host.

**Reuniting the Families** — interruptores `coop-car-gunners`, `mission-boarding-shared-car`
- [ ] Al principio, con el Greenwood lleno (Sweet, Smoke, Ryder), los invitados tienen UN auto compartido al lado.
- [ ] Persecución final: cuando el host queda arriba del auto con la AK, el invitado también aparece enganchado al lado y puede disparar.
- [ ] Al terminar la persecución el invitado se suelta solo.

**The Green Sabre** — interruptor `coop-green-sabre`
- [ ] Al subir el host al Bravura, un invitado va de acompañante y los demás en un auto compartido (no quedan a pie).
- [ ] Al terminar la misión, el invitado también termina en Badlands y le aparece el marcador de la misión siguiente (Badlands).

**Sweet's Girl** — interruptor `mission-boarding-shared-car`
- [ ] Cuando las chicas suben al auto del host, los invitados que no entran tienen UN auto compartido.

**Lanzadores (todas)**
- [ ] El invitado con la partida atrasada ve y puede entrar a los marcadores de Tenpenny (Burning Desire), César (High Stakes) y Reuniting the Families junto con el host.

**Auditoría de Drive-By, Los Sepulcros y César**
- [ ] César: el host llega al garaje Loco Low Co. y entra primero aunque haya un invitado al lado (antes podía quedar "Garaje ocupado" para el host).
- [ ] César: cuando aparece el lowrider del invitado sale el aviso "Subi a tu lowrider (icono azul)".
- [ ] Los Sepulcros: si el invitado perdió su Greenwood, cuando el host sale con el Admiral del cementerio aparece un auto para él.
- [ ] Drive-By: todos los invitados tienen la Tec9 aunque hayan estado lejos.
- [ ] Los Sepulcros (y cualquier misión con reloj): mientras el host espera a alguien en un marcador, el reloj de arriba se frena y después sigue.

## 2. Pedidos de Lyrax (protocolo 0.4.49)

**TAB de jugadores** — interruptor `player-list-coopsa`

**Marcador del auto del invitado** — interruptor `guest-car-blip-hide`
- [ ] En Drive-By, Los Sepulcros o Just Business, cuando el invitado se sube a su auto, el ícono y la flecha encima desaparecen (para él y para el host); al bajarse vuelven.

**Comandos /tpm y /fijar** — interruptor `chat-tpm-fijar`

## 3. Jugar libre (dos jugadores cerca)
- [ ] Íconos propios (`own-static-blips`): el host carga una partida DISTINTA a la del invitado. Fuera de misión, el invitado sigue viendo SUS contactos (Sweet, Ryder, César...). En misión coop ve los de la misión y al terminar se van.
- [ ] Sin escribir nada, el que se ve tirado se arregla solo a los 4 s.
- [ ] Sesión de 1 hora o más: mandar el `CoopAndreas_mirror.log` (sirve para ver por qué caen los FPS).

## 4. Misiones

**Cop Wheels (HEIST4)** — interruptor `coop-mission-machines`
- [ ] El invitado puede subirse a una moto de la misión.
- [ ] La lleva a la rampa del camión y la carga: queda en el camión, el contador (uno solo) sube y el CJ del host no se mueve.
- [ ] La moto cargada se ve también en el invitado.
- [ ] Con 3-4: dos motos distintas cuentan las dos. Invitado en F1 o muerto no cuenta.
- [ ] Si el invitado se desconecta o muere con la moto sin cargar, la misión la vuelve a pedir.

**Catalyst (RYDER3)** — interruptores `mission-wait-scenes`, `mission-guest-train`, `mission-guest-actions`
- [ ] Primera cinemática: con el invitado a unos metros, el host no arranca hasta que llega ("Esperando a X"). A los 90 s sigue sola.
- [ ] Mini cinemáticas (barras negras): esperan al que quedó atrás o en otro interior.
- [ ] Después de la mini cinemática de los Ballas, el invitado que está cerca y a la vista NO se teletransporta.
- [ ] El invitado queda ARRIBA del vagón trasero; al terminar el lanzamiento se despega.
- [ ] Lanzar cajas: arriba del vagón, mantener disparo para cargar potencia y soltar mirando a Ryder. Cuenta igual que las del host.
- [ ] Dos invitados pueden lanzar. Fuera del tren no deja.

**Trenes de tráfico** — interruptor `train-sync-rail`
- [ ] Subte o tren de carga en una estación: el invitado lo ve arrancar y frenar a la vez que el host.

**Life's a Beach (MUSIC1)** — interruptores `coop-dance`, `dance-team-score`
- [ ] Host llega a la fiesta e invitado lejos: el host no ve la escena hasta que el invitado está a ~60 m; después arranca para los dos sin teletransportar.
- [ ] El invitado cerca escucha la música de la playa; al terminar se va.
- [ ] Baile con 2-4: cada uno en su lugar, con sus flechas, música y cámara; nadie atraviesa la furgoneta ni a los NPC.
- [ ] Arriba a la derecha sale "EQUIPO X / 5000"; al terminar, se aprueba si entre todos llegan a la meta (3 jugadores: 7500, 4: 10000).
- [ ] Si el invitado abandona o se desconecta, no falla para los demás. Si muere, sí.
- [ ] Invitado lejos (>40 m): su pantalla nunca queda negra (vuelve en ~4 s).
- [ ] Después del baile el invitado sigue con SU ropa en la pantalla del host.
- [ ] Furgoneta al garaje: invitado maneja y host de acompañante: el host pasa al volante, entra sola y la escena termina.
- [ ] Invitado maneja solo (host afuera): ¿avanza la misión? Anotar qué pasa.

**Autos de invitados (Drive-By, Los Sepulcros, Running Dog, Wrong Side, Just Business)**
- [ ] Running Dog / Wrong Side / Just Business con 2: cuando el host sube al auto con Smoke, el invitado aparece sentado atrás (sin auto extra).
- [ ] Con 3-4: dos atrás y el que sobra en un auto propio al lado.
- [ ] Drive-By y Los Sepulcros: un solo auto extra para todos los invitados, con ícono, al lado del Greenwood.
- [ ] Wrong Side, tramo de la moto: de a 2 por moto.
- [ ] Running Dog y la persecución de Wrong Side: si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Just Business: el invitado maneja el auto con Smoke y el host va a pie o en otro auto: la misión avanza.

**Drive-By (SWEET4)** — interruptor `coop-drive-by`
- [ ] Cada invitado a pie recibe un auto cerca (no adentro de una pared); el que ya tiene uno lo conserva. Tec9 con balas.
- [ ] Invitados matan Ballas de los cuatro grupos: el contador baja una vez por cada uno (sin contar doble).
- [ ] El host repinta el auto sin meter todos los autos al taller.
- [ ] Las estrellas de cada uno son propias.
- [ ] Si alguien muere o lo arrestan, falla para todos. Si uno se desconecta, los demás siguen.

**Los Sepulcros (SWEET7)** — interruptor `coop-los-sepulcros`
- [ ] Invitados a pie reciben cada uno un Greenwood cerca y visible.
- [ ] Cementerio: todos ven texto, reloj e íconos; los invitados pueden matar guardias y a Kane y cuenta una vez.
- [ ] Huida: invitados a pie reciben su propio Admiral; la vuelta a Grove espera al grupo.
- [ ] Al saltar la escena, fallar, morir o desconectarse no quedan autos ni copias congeladas.

**Running Dog (SMOKE2)** — interruptor `coop-running-dog`
- [ ] Cada invitado a pie recibe auto propio; la llegada espera al último a 50 m.
- [ ] Persecución: si el host queda lejos pero el invitado sigue al fugitivo, no se pierde.
- [ ] El invitado mata al fugitivo: la misión se gana.

**César (SWEET6)** — interruptor `coop-lowrider`
- [ ] El invitado ve el subtítulo de César y el panel "Apuesta".
- [ ] Cuando le dan el lowrider al host, el invitado recibe uno igual al lado.
- [ ] En el garaje Loco Low Co. entra uno a la vez ("Garaje ocupado").
- [ ] En los saltos cada uno con su auto y chica; los dos suman contra el rival.

**Reclutas de Grove**
- [ ] Reclutar, G para que te siga y alejarse: sigue. H lo despide (se va el ícono).
- [ ] Con 3-4, dos reclutando a la vez no se pisan.

**Máquinas y acciones del invitado** — interruptores `coop-mission-machines`, `mission-guest-actions`, `mission-guest-counts`, `coop-photos`
- [ ] Air Raid (ZERO1): el invitado tiene su propia ametralladora; sus derribos cuentan.
- [ ] Supply Lines (ZERO2): el invitado tiene su avioncito RC en el mismo techo; sus tiros cuentan.
- [ ] New Model Army (ZERO4): el invitado recibe su helicóptero con imán y puede levantar barriles y tablas; cuentan.
- [ ] Up Up and Away (HEIST5): el invitado cerca recibe su minigun; los Hunter que derriba cuentan.
- [ ] Dam and Blast (HEIST2): el invitado pone una carga en su marca y el contador sube una vez.
- [ ] Amphibious Assault (WUZI2): el invitado usa el micrófono del barco y cambia el objetivo.
- [ ] Fotos: Badlands, Photo Opportunity y Architectural Espionage: las fotos del invitado cuentan (una sola vez por objetivo).
- [ ] Black Project: el invitado abre la compuerta desde el interruptor.
- [ ] Green Goo: el invitado agarra el frasco y el contador sube.
- [ ] Vertical Bird: si un guardia ve al invitado, suena la alarma.

## 5. Cinemáticas
- [ ] Big Smoke, salida de casa: las copias van sentadas o escondidas; ninguna corre detrás.
- [ ] Drive-Thru: entrando en auto, el auto del invitado queda detrás; a pie, escondido. Sin autos duplicados al final (el auto de después de la escena: ver 0c).
- [ ] En todas: terminar, saltar, morir o desconectarse no deja copias ni autos congelados.

## 6. Mundo y extras
- [ ] Carrera VS: durante la carrera aparece el cuadro "POSICIONES" (como el de High Stakes) con los jugadores en orden, la vuelta de cada uno y "META" al llegar; tu fila en celeste.
- [ ] Carrera VS con 2 jugadores: ambos entran al marcador, el dueño dice Y, y la cuenta 3-2-1 arranca al mismo tiempo en las dos pantallas (grabar o contar en voz alta).
- [ ] Carrera VS con 3-4 jugadores: cada uno sale en su lugar de la parrilla, el puesto "N/total" es correcto y al terminar la tabla de resultados muestra a todos en orden de llegada.
- [ ] Carrera VS a 1280x720 y a 1920x1080 (y pantalla ancha): el cuadro de puesto/tiempo/vuelta queda en la esquina inferior derecha y la tabla de resultados arriba al centro, sin cortarse.
- [ ] Carrera VS: uno abandona la carrera a mitad y desaparece de la tabla/puestos de los demás.
- [ ] Trenes: los dos ven el mismo tren completo, sin copias quietas ni trenes de más; subirse, bajarse y descarrilar sin crash.
- [ ] Desafíos de a dos (U para ofrecer, Y aceptar, N rechazar): básquet, blackjack, ruleta, Kickstart, Blood Ring, triatlón.
- [ ] Voz (mantener F4): se escucha más bajo cuanto más lejos, y a 50 m nada. Sin micrófono: un aviso, sin crash.
- [ ] Conexión sin VPN: server con `upnp=true`, el otro entra pegando el código en `IP / code`.
- [ ] Jugar un rato largo con 2-4 cambiando de zona: no se cierra (si se cierra, guardar el `.log` y `.dmp`).

## 7. Pendientes de antes
- [ ] Puertas de misión (CAT4, DESERT9, HEIST2, CASINO6): se cierran también para el que sigue afuera.
- [ ] Vigilante en coop: el chaleco de premio también llega a los demás, una vez por misión.
- [ ] Misiones de más adelante (casino, Madd Dogg's...): arrancan solo con todos en el marcador. Anotar cuáles andan.
- [ ] Secundarias en coop (Paramédico, Vigilante, Bombero, Mensajero BMX): el invitado juega; en el Mensajero ve los checkpoints.
- [ ] Íconos de misión (ej. Burning Desire): el invitado ve los mismos que el host, sin repetidos; al terminar se van.
- [ ] Billar de a dos (`pool-two-players`), 1: el invitado (F7) ve las 16 bolas, la mesa y el taco del dueño en su lugar; al romper el triángulo ven lo mismo.
- [ ] Billar, 2: las bolas del invitado siguen la tirada del dueño sin saltos grandes y quedan en la misma posición final.
- [ ] Billar, 3: en el turno del invitado, sus controles apuntan y tiran; en el turno del dueño no mueve nada.
- [ ] Billar, 4: si una bola no aparece, anotar las líneas `pool-view-tx`, `pool-view-rx`, `pool-view-invalid` y `pool-mirror-wait` del `CoopAndreas_mirror.log` de ambos.
- [ ] Pickups de misión: el invitado los ve; si los agarra él, avanza la misión y desaparecen para todos.

---

**Si crashea:** guardar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si se congela 15 s queda un `hang_*.log`.
