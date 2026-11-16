# TESTEAR_HOY — qué probar (actualizado 2026-11-16, tarde)

**Cómo marcar:** cambiá la cajita de cada línea: `[x]` anda bien · `[N]` no anda · `[I]` anda pero con algo raro · `[ ]` sin probar. Al lado de `[N]`/`[I]` escribí qué pasó (ej. `- [N] El invitado queda afuera en el vacío`).
En la sesión siguiente Claude borra las `[x]`, arregla las `[N]`/`[I]` y deja las `[ ]`. Si algo falla, pasá `CoopAndreas_mirror.log` de los dos GTA (al lado de `gta_sa.exe`).
"Interruptor" = nombre que se pone en `false` en `coopandreas.ini` para volver a como era antes (lista en `INTERRUPTORES.md`). Todo con scripts originales; las pruebas automáticas (`tools/prueba_auto.py`) solo si las pedís.

**Orden:** 1) Misiones de historia, una por una en el orden del juego · 2) Cosas que valen para todas las misiones · 3) Secundarias y minijuegos · 4) Mundo y jugar libre. Lo más nuevo de cada misión va primero y lleva *(nuevo)*.

# 1. MISIONES DE HISTORIA

## Partida nueva / intro
- [N] Partida nueva: en la cinemática del principio la cinta transportadora y lo demás se ven.

## Big Smoke
- [ ] (`intro-follow-host`) Al terminar, al invitado se le va el ícono de CJ y el marcador rojo sobre CJ (y le aparece el de Ryder).
- [ ] (`mission-wide-car-on-screen`) Con el host adelantado, el auto de los Ballas ya no se teletransporta delante del invitado.
- [ ] Salida de casa (cinemática): las copias van sentadas o escondidas; ninguna corre detrás.

## Ryder
- [ ] *(nuevo)* Fuera de horario (la R antes de las 12 o después de las 20): sale solo el texto rojo de abajo del juego; ya NO aparece la caja negra de arriba a la izquierda.
- [ ] Al terminar, al invitado no le queda el marcador rojo sobre CJ ni el ícono en el radar; se le van los íconos del intro.
- [ ] Mientras el host juega Ryder, al invitado no se le borra el marcador de Ryder después (al terminar o fallar sigue/queda bien).
- [ ] (`cutscene-table-fallback`, también otras misiones) El invitado ve los subtítulos de la cinemática. Si no, `mirror.log` del invitado.
- [ ] Invitado que carga un guardado más adelantado (ej. después de Cleaning the Hood): no aparece la misión Ryder en el mapa.

## Tagging Up Turf
- [ ] *(nuevo)* El invitado recibe el aerosol igual que el host.
- [ ] Después de la primera cinemática los dos ven un solo auto.
- [ ] (`mission-scene-skip-no-control`) Pintar el último graffiti con los dos lejos: la escena de Sweet arranca sola, nadie queda congelado.

## Drive-Thru
- [ ] Después de la primera cinemática el auto de invitados aparece al lado del Greenwood del host (con ícono azul).
- [ ] El auto del invitado aparece solo al empezar; después de la escena del Cluckin' Bell no aparece otro suelto.
- [ ] Después de la cinemática del Cluckin' Bell aparece un Greenwood detrás del del host con los invitados adentro (uno maneja, el resto de acompañantes); el de antes desaparece.
- [ ] Entrando en auto a la cinemática, el auto del invitado queda detrás; a pie, escondido. Sin autos duplicados al final.
- [ ] Al llegar al último marcador nadie es bajado del auto (si pasa, `mirror.log` del invitado: buscar `scene-guest-exit-vehicle` o `rx-scripted-exit`).

## Drive-By (SWEET4)
- [ ] *(nuevo)* El invitado ya NO recibe Tec9 (el host tampoco la recibe en el juego original).
- [ ] Cada invitado a pie recibe un auto cerca (no en una pared); el que ya tiene uno lo conserva.
- [ ] Un solo auto extra para todos los invitados, con ícono, al lado del Greenwood.

## Cesar Vialpando
- [ ] Con Lyrax de host: después de actualizar, cargar su partida; en Grove Street aparece el marcador de Sweet y la misión arranca en coop con los dos en el círculo. Guardar y volver a cargar: el marcador sigue estando.
- [ ] El invitado ve el subtítulo de César y el panel "Apuesta".
- [ ] Cuando le dan el lowrider al host, el invitado recibe uno igual al lado; sale "Subi a tu lowrider (icono azul)".
- [ ] En el garaje Loco Low Co. entra uno a la vez: con un invitado adentro, al host le sale "Garaje ocupado. Espera afuera tu turno" y no entra.
- [ ] El host llega al garaje y entra primero aunque haya un invitado al lado.
- [ ] El host pone pausa (Esc) unos 5 s durante la preparación o el concurso: el lowrider del invitado no desaparece.
- [ ] En los saltos cada uno con su auto y chica; los dos suman contra el rival.
- [ ] Al terminar, el invitado conserva su lowrider.

## OG Loc
- [ ] Al sacarlo de la cárcel el auto de invitados aparece con los invitados adentro (uno maneja).
- [ ] (`coop-og-loc-escape`) El host lejos y el invitado sigue a Freddy: no se escapa.
- [ ] Freddy acelera o frena según el que lo sigue más cerca (host o invitado).
- [ ] Saltear viaje: fracasar después del 2.º marcador, reintentar y aceptar el salto con D-pad derecha: el invitado se teletransporta al host y entra a un asiento libre del auto o a un auto que aparece al lado.

## Running Dog (SMOKE2)
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás (sin auto extra). Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] Cada invitado a pie recibe auto propio; la llegada espera al último a 50 m.
- [ ] Si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Persecución: si el host queda lejos pero el invitado sigue al fugitivo, no se pierde.
- [ ] El invitado mata al fugitivo: la misión se gana.

## Wrong Side of the Tracks
- [ ] *(nuevo)* El invitado ya NO recibe Tec9 (el host tampoco la recibe en el juego original).
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás. Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] Tramo de la moto: de a 2 por moto.
- [ ] En la persecución, si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Cuando el tren se escapa, la escena final arranca sin esperar a los demás.

## Just Business
- [ ] *(nuevo)* El invitado recibe la Micro SMG al empezar el asalto, y munición infinita en la huida en moto, igual que el host (log `rule-guest-weapon`).
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás. Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] El invitado maneja el auto con Smoke y el host va a pie o en otro auto: la misión avanza.
- [ ] Las motos con Grove de los invitados salen apenas detrás de la de Smoke (0,5 s, 1 s, 1,5 s).

## Home Invasion
- [ ] *(nuevo)* Con 4 jugadores (3 invitados): al aparecer la camioneta de la misión hay un Greenwood al lado para los invitados. Con 2 o 3 jugadores NO aparece (entran en la camioneta). Log `rule-guest-vehicle case=home-invasion`.
- [ ] *(nuevo)* El host entra a la casa y el invitado que está afuera NO es teletransportado ni toma la cámara del host (sigue con la suya, sin barras negras). Al host le sale "esperando a que X entre".
- [ ] *(nuevo)* El invitado entra caminando por la misma puerta de atrás y aparece adentro con la casa normal; puede llevar cajas. Para salir usa la puerta.
- [ ] Con los dos adentro de la casa: la barra de ruido sube como cuando juega uno solo, no el doble.

## Catalyst (RYDER3)
- [ ] Aparece una camioneta igual a la de la misión para los invitados; uno la maneja y el otro va de acompañante. Las cajas que caen en ella no cuentan (es así a propósito).
- [ ] Primera cinemática: con el invitado a unos metros, el host no arranca hasta que llega ("Esperando a X"). A los 90 s sigue sola.
- [ ] Mini cinemáticas (barras negras): esperan al que quedó atrás o en otro interior.
- [ ] Después de la mini cinemática de los Ballas, el invitado cerca y a la vista NO se teletransporta.
- [ ] El invitado queda ARRIBA del vagón trasero; al terminar el lanzamiento se despega.
- [ ] Con ~100 de ping: el invitado arriba del vagón trasero va fluido.
- [ ] Lanzar cajas: mantener disparo para cargar y soltar mirando a Ryder; cuenta igual que las del host. Dos invitados pueden lanzar; fuera del tren no deja.
- [ ] (`object-moving-nocollide`) Las cajas que caen en la camioneta en marcha y las del tren se mueven sin chocar ni empujar al invitado.

## Robbing Uncle Sam
- [ ] Al salir de Grove hay un Greenwood para los invitados al lado de la Mule.
- [ ] (`coop-robbing-uncle-sam`) El invitado recibe SU montacargas al lado del del host; cada jugador de la misión (hasta 4) tiene el suyo, aunque siga dentro del auto al llegar.
- [ ] Al acercar las paletas a una caja, se mueve (no es una pared) y al dejarla en el carrito cuenta.
- [ ] (`coop-robbing-guest-deliver`) El invitado lleva una caja con su montacargas al fondo de la Mule: la caja se va y el contador CAJAS sube (una sola vez).
- [ ] Cuando el host entrega una caja, los invitados no se teletransportan ni les sale una caja propia (si sale, anotar cuándo y dónde).

## Life's a Beach (MUSIC1)
- [ ] Host llega a la fiesta e invitado lejos: el host no ve la escena hasta que el invitado está a ~60 m; después arranca para los dos sin teletransportar.
- [ ] El invitado cerca escucha la música de la playa; al terminar se va.
- [ ] Baile con 2-4: cada uno en su lugar, con sus flechas, música y cámara; nadie atraviesa la furgoneta ni a los NPC.
- [ ] Arriba a la derecha sale "EQUIPO X / 5000"; se aprueba si entre todos llegan a la meta (3 jugadores: 7500, 4: 10000).
- [ ] Si el invitado abandona o se desconecta, no falla para los demás. Si muere, sí.
- [ ] Invitado lejos (>40 m): su pantalla nunca queda negra (vuelve en ~4 s).
- [ ] Después del baile el invitado sigue con SU ropa en la pantalla del host.
- [ ] Furgoneta al garaje: invitado maneja y host de acompañante: el host pasa al volante, entra sola y la escena termina.
- [ ] Invitado maneja solo (host afuera): ¿avanza la misión? Anotar qué pasa.

## Madd Dogg's Rhymes
- [ ] (`coop-madd-dogg`) Al salir con el libro, cada invitado tiene una bici con ícono al lado de la del host.

## Management Issues
- [ ] (`coop-management-issues`) Después de la escena, un invitado aparece adelante en el Elegant y los demás en un auto compartido.
- [ ] En el muelle, cuando el host se baja del Elegant, el invitado de adentro se baja solo y el auto cae al agua con la escena.

## Burning Desire
- [ ] (`mission-pickup-weapon-share`) El invitado agarra el extintor primero: al host también le aparece y la misión sigue.
- [ ] El host agarra el extintor: el invitado también lo recibe y puede apagar fuegos. Lo mismo con el molotov del principio.
- [ ] Al terminar, el invitado no recibe armas del piso que nadie agarró.

## Gray Imports
- [ ] (`coop-gray-imports`) El host se queda atrás y el invitado sigue al jefe de cerca: no se escapa.

## Los Sepulcros (SWEET7)
- [ ] Invitados a pie reciben cada uno un Greenwood cerca y visible; un solo auto extra con ícono al lado del Greenwood.
- [ ] Cementerio: todos ven texto, reloj e íconos; los invitados pueden matar guardias y a Kane y cuenta una vez.
- [ ] Mientras el host espera a alguien en un marcador, el reloj se frena y después sigue.
- [ ] Huida: invitados a pie reciben su propio Admiral; la vuelta a Grove espera al grupo.
- [ ] Si el invitado perdió su Greenwood, cuando el host sale con el Admiral del cementerio aparece un auto para él.
- [ ] Al saltar la escena, fallar, morir o desconectarse no quedan autos ni copias congeladas.

## Reuniting the Families
- [ ] (`coop-car-gunners`, `mission-boarding-shared-car`) Con el Greenwood lleno, los invitados tienen UN auto compartido al lado.
- [ ] Persecución final: cuando el host está arriba del auto con la AK, el invitado también aparece enganchado y puede disparar; al terminar se suelta solo.
- [ ] Persecución final: el invitado enganchado al auto no se suelta solo a cada rato.

## The Green Sabre
- [ ] *(nuevo)* El invitado recibe la cámara igual que el host.
- [ ] (`coop-green-sabre`) Al subir el host al Bravura, un invitado va de acompañante y los demás en un auto compartido.
- [ ] Al terminar, el invitado también queda en Badlands y le aparece el marcador de Badlands.

## High Stakes, Low-Rider
- [ ] Durante la carrera solo se ve la tabla grande "POSICIONES" (abajo a la derecha), sin el cuadrito "6/6 0:04" ni el cartel "4 /6", TAMBIÉN en la pantalla del host; la cuenta regresiva sigue saliendo.
- [ ] El título "POSICIONES" se lee bien (letra tipo GTA, no la gótica) y a su derecha hay un reloj que cuenta desde la largada y se congela (celeste) cuando llegás.
- [ ] Invitados que ya estaban en un auto (manejando o de acompañante) siguen adentro después de la cinemática de César (si no: `cutscene-keep-seat` en el `mirror.log` del invitado).
- [ ] Un invitado maneja y el host va de acompañante: al largar el auto queda derecho en la grilla, mirando como los demás.
- [ ] Si el cuadrito chico vuelve a aparecer: buscar `high-stakes-native-hud-hidden` en el `mirror.log` del que manda la carrera.

## Badlands (`coop-badlands`, `vehicle-damage-any-player`)
- [ ] Los dos tienen cámara al empezar la misión.
- [ ] Cuando el testigo escapa en el auto, el invitado le dispara o lo choca y el auto se rompe.
- [ ] Si el invitado sigue al testigo y el host queda lejos o sin verlo, la misión NO falla.
- [ ] Muerto el testigo, el invitado le saca la foto y la misión sigue (marcador para devolver la cámara).
- [ ] Si el host se aleja del cadáver mientras el invitado saca la foto, la misión NO falla.
- [ ] Después de Badlands, al invitado le aparece el marcador de Catalina y puede empezar sus misiones con el host.

## Misiones del campo (`coop-countryside`)
- [ ] Local Liquor Store: cuando el host sube al quad, aparece un quad para el invitado al lado.
- [ ] Small Town Bank: *(nuevo)* el invitado recibe la escopeta con 48 balas, igual que el host.
- [ ] Small Town Bank: al salir del banco hay una moto para el invitado al lado de la del host.
- [ ] Tanker Commander: al lado del camión hay un auto para el invitado.
- [ ] King in Exile: al invitado le sigue apareciendo el marcador de Catalina después.
- [ ] Body Harvest: hay un auto para el invitado cerca de la cosechadora, y si el invitado la maneja la misión sigue igual.
- [ ] Are You Going To San Fierro?: *(nuevo)* el invitado recibe el lanzallamas y después el RPG, igual que el host.
- [ ] Are You Going To San Fierro?: las plantas que quema el invitado cuentan y hay un auto para él al lado del camper.

## Misiones de más adelante (`coop-mission-machines`, `mission-guest-actions`, `mission-guest-counts`, `coop-photos`)
- [ ] Fotos (Photo Opportunity, Architectural Espionage): las del invitado cuentan, una vez por objetivo.
- [ ] Air Raid (ZERO1): el invitado tiene su propia ametralladora; sus derribos cuentan.
- [ ] Supply Lines (ZERO2): el invitado tiene su avioncito RC en el mismo techo; sus tiros cuentan.
- [ ] New Model Army (ZERO4): el invitado recibe su helicóptero con imán y puede levantar barriles y tablas; cuentan.
- [ ] Amphibious Assault (WUZI2): el invitado usa el micrófono del barco y cambia el objetivo.
- [ ] Dam and Blast (HEIST2): el invitado pone una carga en su marca y el contador sube una vez.
- [ ] Cop Wheels (HEIST4): el invitado sube a una moto de la misión y la carga en la rampa: queda en el camión (también en su pantalla), el contador (uno solo) sube y el CJ del host no se mueve.
- [ ] Cop Wheels con 3-4: dos motos distintas cuentan las dos; invitado en F1 o muerto no cuenta; si se desconecta o muere con la moto sin cargar, la misión la vuelve a pedir.
- [ ] Up Up and Away (HEIST5): el invitado cerca recibe su minigun; los Hunter que derriba cuentan.
- [ ] Black Project: el invitado abre la compuerta desde el interruptor.
- [ ] Green Goo: el invitado agarra el frasco y el contador sube.
- [ ] Vertical Bird: si un guardia ve al invitado, suena la alarma.
- [ ] Puertas de misión (CAT4, DESERT9, HEIST2, CASINO6): se cierran también para el que sigue afuera.
- [ ] Misiones del casino, Madd Dogg's y demás: arrancan solo con todos en el marcador. Anotar cuáles andan.

# 2. EN TODAS LAS MISIONES
- [ ] *(nuevo)* F1 → "Cinemáticas": con "Un solo CJ" en las cinemáticas te ves solo a vos (los otros CJ no aparecen en tu pantalla); con "Varios CJ" como siempre. Probar los dos eligiendo distinto: cada uno ve lo suyo y la cinemática termina normal para los dos.
- [ ] *(nuevo)* (`contacts-follow-host`) Íconos y marcadores amarillos de misión: después de terminar una misión en coop, al invitado ya no le queda el ícono ni el marcador de esa misión; ve los mismos contactos que el host (ni atrasados ni adelantados). Probar también con el invitado con una partida más avanzada que el host: ve los contactos del host mientras juegan juntos, y al pasar a individual (F1) o desconectarse vuelven los suyos. Guardar como invitado y cargar esa partida solo: tiene sus propios íconos, sin repetidos ni íconos que no hacen nada. Log del invitado `contacts-follow-host own= hidden= made=`.
- [ ] *(nuevo)* (`mission-guest-weapon-parity`) Cualquier arma que el juego le da al host en una misión, el invitado la recibe igual (misma arma y balas), aunque esté lejos; si al host no le dan nada, al invitado tampoco. Log `rule-guest-weapon`.
- [ ] Lanzadores: el invitado con la partida atrasada ve y puede entrar a Tenpenny (Burning Desire), César (High Stakes) y Reuniting the Families junto con el host.
- [ ] Saltear viaje en cualquier misión que lo ofrezca (el juego muestra "SKIP_1" / D-pad derecha): el invitado se teletransporta al host y entra a un asiento libre o a un auto al lado.
- [ ] Íconos de misión (ej. Burning Desire): el invitado ve los mismos que el host, sin repetidos; al terminar se van.
- [ ] Pickups de misión: el invitado los ve; si los agarra él, avanza la misión y desaparecen para todos.

# 3. SECUNDARIAS Y MINIJUEGOS

## Carreras: 8-Track y carreras VS
- [ ] *(nuevo)* Al entrar al marcador, el menú dice "4 = salir del marcador": con 4 salís y la carrera no arranca. También sirve esperando jugadores (cancela) y como invitado que ya entró (el host lo cuenta como que no viene).
- [ ] *(nuevo)* Carrera VS: si descalifican a uno (o se va), los demás siguen viendo la tabla POSICIONES (no vuelve el panel viejo) y el descalificado aparece al final tachado en rojo con "DQ"; en Resultados dice "descalificado".
- [ ] *(nuevo)* Carrera solo contra NPC (sin otro jugador): sale nuestra tabla POSICIONES con vos y los NPC, sin el panel viejo del juego. VS solo jugadores: solo jugadores. VS con NPC: todos.
- [ ] *(nuevo)* 8-Track: el host ofrece (1 o 2), el invitado acepta (1) y entra al marcador: arrancan LOS DOS juntos, nadie queda en negro. Si falla, `mirror.log` de los dos (buscar `vs-lobby`).
- [ ] Al entrar al marcador aparece el menú viejo (ventana arriba al centro, también con la pantalla en negro) con 1 = VS contra jugadores y NPC, 2 = VS solo contra jugadores, 3 = solo contra NPC; cada tecla hace eso. El invitado responde 1 = sí, 2 = no. La oferta sale también para el invitado y con 3-4 jugadores.
- [ ] Si todos rechazan o nadie llega al marcador, la carrera no arranca (vuelve al lado del marcador) y al invitado que esperaba le pasa lo mismo.
- [ ] VS con NPC (tecla 1): el host corre con sus NPC; el invitado ve esos mismos NPC y arranca detrás de la grilla, sobre la pista, no metido en una estructura (si falla: `vs-race-npc-behind` en el `mirror.log` de ese jugador).
- [ ] VS con NPC: la tabla POSICIONES muestra también a los NPC ("Corredor N", en gris) en su orden real, en la pantalla de todos.
- [ ] Solo se ve la tabla "POSICIONES" con letra tipo GTA y reloj a la derecha (se congela en celeste al llegar); sin el cuadrito "N/total tiempo" ni el cartel viejo de puesto/vueltas, tampoco en la pantalla del que crea la carrera (si sigue: `vs-race-native-hud-hidden` en su log). La pantalla de resultados del final sigue saliendo.
- [ ] Con 3-4: cada uno en su lugar de la parrilla, el puesto es correcto y la tabla final muestra a todos en orden de llegada.

## Billar (`pool-two-players`, F7)
- [ ] Al unirse, ambos entran a la partida; el invitado no queda mirando al techo y ve las 16 bolas, la mesa y los tacos.
- [ ] Al romper el triángulo se mueven las mismas bolas en las dos pantallas; siguen la tirada sin saltos grandes y terminan en la misma posición.
- [ ] En el turno del invitado, sus controles apuntan y tiran (también pulsaciones cortas seguidas); en el del dueño no mueve nada. F7 devuelve el control y la cámara a los dos.
- [ ] Si una bola no aparece o vuelve a desincronizarse: guardar las líneas `pool-view-tx/rx/invalid` y `pool-mirror-wait` del `mirror.log` de ambos.

## Desafíos de a dos (U ofrecer, Y aceptar, N rechazar)
- [ ] Básquet, blackjack, ruleta, Kickstart, Blood Ring, triatlón.

## Paramédico, Vigilante, Bombero, Mensajero
- [ ] Paramédico coop: el dueño lejos del herido y el invitado llega con SU ambulancia: el herido sube (animación normal), cuenta como pasajero y al llegar al hospital el invitado cuenta la entrega.
- [ ] Vigilante en coop: el chaleco de premio también llega a los demás, una vez por misión.
- [ ] Secundarias en coop (Paramédico, Vigilante, Bombero, Mensajero BMX): el invitado juega; en el Mensajero ve los checkpoints.

# 4. MUNDO Y JUGAR LIBRE

## Editor de misiones (F5, `mission-editor`; ya está prendido en los GTA de prueba)
- [ ] *(nuevo)* La misión en Ariane: abrí `GTA_EDITOR\ABRIR_EDITOR.bat` y el GTA de prueba, empezá una misión y doble clic en `GTA_EDITOR\TRAER_MISION.bat`: en Ariane aparecen cilindros blancos donde están los marcadores de la misión y flechas sobre lo que creó. Movés la cámara de Ariane hasta ahí si no la ves.
- [ ] *(nuevo)* Autos de invitados desde Ariane: copiá (o agregá desde el buscador) la camioneta chocada `sw_pickupwreck01` donde querés que aparezca el auto del invitado, girala hacia donde tiene que mirar, y doble clic en `GUARDAR_MISION.bat`. Reiniciá la misión con tu amigo (o 2 GTA): el auto del invitado (Greenwood con ícono azul) aparece ahí, mirando para ese lado.
- [ ] *(nuevo)* Pedirle cosas a la IA: seleccioná un cilindro (marcador) en Ariane, doble clic en `QUE_SELECCIONE.bat` (te dice qué es) y decime en Claude Code qué hay que corregir de ese marcador.
- [ ] *(nuevo)* Reglas desde el editor (con tu amigo o en modo prueba con 2 GTA): en una misión, F5 → marcá con tipo "esperar_a_todos" parado en un lugar del camino, después "invitado_baja" en otro y "auto_invitado" en otro (subido a un auto, guarda ese modelo). Tocá "Probar estas marcas como reglas", fallá o reiniciá la misión y jugala: al llegar el host a cada lugar (o al mismo momento del script) pasa lo marcado: el host queda esperando con "Esperando a X" hasta que el invitado llega cerca, el invitado se baja solo del auto, aparece un auto con ícono azul para el invitado. Si algo no pasa: `rule-data` en el `mirror.log` del host.
- [ ] *(nuevo)* F5 abre "Editor de misiones" con el mouse; F5 de nuevo lo cierra y CJ vuelve a moverse. Con una misión andando (ej. Drive-Thru) arriba dice el nombre de la misión y un "offset" que va cambiando.
- [ ] *(nuevo)* Pausar: todo se queda quieto (autos, gente, el reloj de la misión). "Avanzar 1 s" la deja correr un segundo y se vuelve a frenar. "Seguir" la suelta. Con tu amigo conectado (sin modo prueba) el botón no aparece.
- [ ] *(nuevo)* Cámara libre: WASD mueve, Q/E baja y sube, Shift rápido, Ctrl lento, botón derecho apretado + mover el mouse para mirar. Al destildarla o cerrar con F5 la cámara vuelve a CJ. Tu amigo NO ve tu cámara libre.
- [ ] *(nuevo)* Marcar: elegí un tipo, escribí una nota y "Marcar donde estoy" (o "donde mira la cámara"): aparece un punto amarillo con el número y la nota en el mundo, y la marca en la lista. "Ir" lleva la cámara ahí, "X" la borra.
- [ ] *(nuevo)* Grabar recorrido: tocá "Grabar recorrido", cerrá con F5, caminá o manejá un rato (se dibuja una línea roja), abrí con F5 y "Parar y guardar": queda una línea celeste y la marca "recorrido".
- [ ] *(nuevo)* "Foto para la IA" y las marcas quedan en `GTA_JUGADORx\CoopAndreas\editor\` (un `.txt` por misión). Pasame esa carpeta cuando la uses.

## Reclutas de Grove
- [ ] *(nuevo)* Host e invitado: con Grove reclutados, subite de ACOMPAÑANTE a un auto (G): los reclutas a menos de 30 m suben a los asientos libres; al bajarte se bajan. Manejando sigue como siempre. Si falla: `recruit-passenger` en el `mirror.log`.
- [ ] El invitado (no el host) recluta un Grove apuntando y con el botón de reclutar; lo sigue; el host lo ve seguir al invitado; H lo despide.
- [ ] Reclutar, G para que te siga y alejarse: sigue. H lo despide (se va el ícono).
- [ ] Con 3-4, dos reclutando a la vez no se pisan.

## Vehículos
- [ ] Barcos: el otro ve tu barco avanzar suave con estela, el timón y la hélice; barcos de NPC también; los anclados quedan quietos.
- [ ] Trenes: los dos ven el mismo tren completo, sin copias quietas ni trenes de más; subirse, bajarse y descarrilar sin crash.
- [ ] Trenes de tráfico (`train-sync-rail`): subte o tren de carga en una estación: el invitado lo ve arrancar y frenar a la vez que el host.

## Conexión y actualizar
- [ ] *(nuevo)* Carpeta de partidas: en CoopSA, JUGAR → en PARTIDAS el cuadradito de arriba a la izquierda (carpeta). Al pasar el mouse, abajo dice dónde están las partidas. Elegí otra carpeta (ej. `E:\PartidasGTA`): la lista se actualiza, el juego guarda y carga ahí y conserva tus gráficos/controles. Elegir de nuevo `Documentos\GTA San Andreas User Files` vuelve a lo de siempre. Una carpeta con ñ o tildes tiene que dar aviso y no cambiar nada.
- [ ] *(nuevo)* Servidores en tu red: en CoopSA, el cuadradito de arriba a la izquierda (tres rayitas) abre "SERVIDORES EN TU RED". Con el server abierto en tu PC aparece una vez, con jugadores (ej. 0/8) y ping. Probalo también con tu amigo en la misma red o por Radmin/ZeroTier: le tiene que aparecer tu server. Tocarlo te lleva a PARTIDAS como JUGAR. Si no aparece: revisar que el firewall de Windows deje pasar server.exe.
- [ ] *(nuevo)* Nombre nuevo: la consola del server dice "COOP San Andreas Server", el launcher muestra "Servidor COOP San Andreas" (también con un `server-config.ini` viejo que decía "Servidor CoopAndreas") y en Discord sale "COOP San Andreas".
- [ ] *(nuevo)* Actualizar desde CoopSA sin ventana negra: cuando el botón de arriba a la derecha muestre la flecha amarilla (la próxima versión que se publique), apretala: al lado dice "Descargando... / Verificando... / Instalando...", sale el cartel "Listo: instalado main-..." y CoopSA se vuelve a abrir solo con "Al día". Mientras instala no se puede cerrar. Con el GTA o el server abiertos tiene que decir que los cierres y no tocar nada. Si falla, ofrece probar con ACTUALIZAR.bat. (Esta primera vez la flecha la instala todavía el ACTUALIZAR.bat; desde la siguiente lo hace CoopSA.)
- [ ] Tu amigo actualiza con ACTUALIZAR.bat y abre el GTA: si sale un cartel de CoopSA pidiendo reiniciar, reinicia una vez y no vuelve a salir.
- [ ] Conexión sin VPN: server con `upnp=true`, el otro entra pegando el código en `IP / code`.

---
**Si crashea:** guardar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si se congela 15 s queda un `hang_*.log`.
