# TESTEAR_HOY — qué probar (actualizado 2026-11-15)

**Cómo marcar:** cambiá la cajita de cada línea: `[x]` anda bien · `[N]` no anda · `[I]` anda pero con algo raro · `[ ]` sin probar. Al lado de `[N]`/`[I]` escribí qué pasó (ej. `- [N] El invitado queda afuera en el vacío`).
En la sesión siguiente Claude borra las `[x]`, arregla las `[N]`/`[I]` y deja las `[ ]`. Si algo falla, pasá `CoopAndreas_mirror.log` de los dos GTA (al lado de `gta_sa.exe`).
"Interruptor" = nombre que se pone en `false` en `coopandreas.ini` para volver a como era antes (lista en `INTERRUPTORES.md`). Todo con scripts originales; las pruebas automáticas (`tools/prueba_auto.py`) solo si las pedís.

---

## 0j. Pedidos del domingo (15-11 noche)
- [ ] Fuera de horario (ej. la R de Ryder antes de las 12): sale solo el texto rojo de abajo del juego; ya NO aparece la caja negra de arriba a la izquierda.
- [ ] Home Invasion: el host entra a la casa y el invitado que está afuera NO es teletransportado ni toma la cámara del host (sigue jugando con la suya, sin barras negras). Al host le sale "esperando a que X entre".
- [ ] Home Invasion: el invitado entra caminando por la misma puerta de atrás y aparece adentro con la casa normal; puede llevar cajas y la barra de ruido sigue siendo una sola. Para salir usa la puerta.
- [ ] 8-Track: el host ofrece (1 o 2), el invitado acepta (1) y entra al marcador: arrancan LOS DOS juntos, nadie queda en negro. Si falla, mandar `CoopAndreas_mirror.log` de los dos (buscar `vs-lobby`).
- [ ] Drive-By y Wrong Side: el invitado ya NO recibe Tec9 (el host tampoco la recibe en el juego original).
- [ ] Just Business: el invitado recibe la Micro SMG al empezar el asalto, y munición infinita en la huida en moto, igual que el host (log `rule-guest-weapon`).
- [ ] Reclutas (host e invitado): con Grove reclutados, subite de ACOMPAÑANTE a un auto (G): los reclutas a menos de 30 m suben a los asientos libres; al bajarte se bajan. Manejando sigue como siempre. Si falla: `recruit-passenger` en `CoopAndreas_mirror.log`.
- [ ] Badlands y The Green Sabre: el invitado recibe la cámara; Tagging Up Turf: el aerosol; Small Town Bank: la escopeta con 48; Are You Going To San Fierro?: lanzallamas y después el RPG.

## 0i. Testeo del sábado noche (15-11; abajo también Robbing Uncle Sam, Catalyst, Drive-Thru, OG Loc y saltear viaje)
- [ ] César: con un invitado adentro del garaje, al host le sale "Garaje ocupado. Espera afuera tu turno" y no entra.
- [ ] César: al terminar, el invitado conserva su lowrider.
- [ ] High Stakes Lowrider: ya no aparece el cartel "4 /6" y el tiempo abajo; queda solo nuestra tabla (y la cuenta regresiva sigue saliendo).
- [ ] Big Smoke y Ryder: al terminar, al invitado no le queda el marcador rojo sobre CJ ni el ícono en el radar.
- [ ] Tagging Up Turf: después de la primera cinemática los dos ven un solo auto.
- [N] Partida nueva: en la cinemática del principio la cinta transportadora y lo demás se ven.

## 0h. Pedidos del sábado (14-11)
- [ ] 8-Track: el que ofrece elige con 1 (VS jugadores), 2 (VS con NPC y jugadores) o 3 (solo); el invitado responde 1 = sí, 2 = no.
- [ ] 8-Track modo 2: el host corre con sus NPC; el invitado ve esos mismos NPC y arranca detrás de la grilla.
- [ ] 8-Track: si todos rechazan o nadie llega al marcador, la carrera no arranca (vuelve al lado del marcador) y al invitado que esperaba le pasa lo mismo.
- [ ] Carrera VS: la oferta (Y aceptar / N solo) sale en una caja negra arriba a la izquierda, también para el invitado y con 3-4 jugadores.
- [ ] Carrera VS: ya no aparece el cartel viejo de puesto/vueltas abajo a la derecha; la tabla POSICIONES y la de resultados sí.
- [ ] Barcos: el otro ve tu barco avanzar suave con estela, el timón y la hélice; barcos de NPC también; los anclados quedan quietos.

## 0e. SkyGFX, SilentPatch y Open Limit Adjuster (14-11)
- [ ] Tu amigo actualiza con ACTUALIZAR.bat y abre el GTA: si sale un cartel de CoopSA pidiendo reiniciar, reinicia una vez y no vuelve a salir (el coop puso solo esas dos líneas en su ini).

## 0g. Revisión del 14-11 (arreglos chicos)
- [ ] Mientras el host juega Ryder, al invitado no se le borra el marcador de Ryder después (al terminar o fallar sigue/queda bien).
- [ ] Home Invasion con los dos adentro de la casa: la barra de ruido sube como cuando juega uno solo, no el doble.
- [ ] César: el host pone pausa (Esc) unos 5 s durante la preparación o el concurso; el lowrider del invitado no desaparece.
- [ ] Reuniting the Families, persecución final: el invitado enganchado al auto no se suelta solo a cada rato.
- [ ] Al terminar una misión con armas en el piso (ej. Burning Desire), el invitado no recibe armas que nadie agarró.

- [ ] Cesar Vialpando con Lyrax de host: después de actualizar, cargar su partida; en Grove Street aparece el marcador de Sweet y la misión arranca en coop con los dos en el círculo. Guardar y volver a cargar: el marcador sigue estando.


**Autos en misiones** (`mission-no-auto-board`)
- [ ] Drive-Thru: el auto del invitado aparece solo al empezar; después de la escena del Cluckin' Bell no aparece otro.

**Interiores** (`mission-entry-no-teleport`)

**Escenas, íconos y subtítulos**
- [ ] Big Smoke (`mission-wide-car-on-screen`): con el host adelantado, el auto de los Ballas ya no se teletransporta delante del invitado.
- [ ] Tagging Up Turf (`mission-scene-skip-no-control`): pintar el último graffiti con los dos lejos: la escena de Sweet arranca sola, nadie queda congelado.
- [ ] Ryder y otras (`cutscene-table-fallback`): el invitado ve los subtítulos de la cinemática. Si no, `mirror.log` del invitado.
- [ ] Terminar Big Smoke (`intro-follow-host`): al invitado se le va el ícono de CJ y el marcador rojo (y le aparece el de Ryder).
- [ ] Terminar Ryder: al invitado se le van los íconos del intro.
- [ ] Invitado que carga un guardado más adelantado (ej. después de Cleaning the Hood): no aparece la misión Ryder en el mapa.

**Mods distintos al host** (`mod-check`, server, protocolo 0.4.51: actualizar los dos)

## 0b. Misiones del campo (13-11) — `coop-countryside`
- [ ] Después de Badlands, al invitado le aparece el marcador de Catalina y puede empezar sus misiones con el host.
- [ ] Local Liquor Store: cuando el host sube al quad, aparece un quad para el invitado al lado.
- [ ] Small Town Bank: al salir del banco hay una moto para el invitado al lado de la del host.
- [ ] Tanker Commander: al lado del camión hay un auto para el invitado.
- [ ] King in Exile: al invitado le sigue apareciendo el marcador de Catalina después.
- [ ] Body Harvest: hay un auto para el invitado cerca de la cosechadora, y si el invitado la maneja la misión sigue igual.
- [ ] Are You Going To San Fierro?: las plantas que quema el invitado cuentan y hay un auto para él al lado del camper.

## 0. Badlands (13-11) — `coop-badlands`, `vehicle-damage-any-player`
- [ ] Los dos tienen cámara al empezar la misión.
- [ ] Cuando el testigo escapa en el auto, el invitado le dispara o lo choca y el auto se rompe.
- [ ] Si el invitado sigue al testigo y el host queda lejos o sin verlo, la misión NO falla.
- [ ] Muerto el testigo, el invitado le saca la foto y la misión sigue (marcador para devolver la cámara).
- [ ] Si el host se aleja del cadáver mientras el invitado saca la foto, la misión NO falla.

## 1. Arreglos del 13-11
- [ ] Wrong Side: cuando el tren se escapa, la escena final arranca sin esperar a los demás.
- [ ] Just Business: las motos con Grove de los invitados salen apenas detrás de la de Smoke (0,5 s, 1 s, 1,5 s).
- [ ] Catalyst con ~100 de ping: el invitado arriba del vagón trasero va fluido.
- [ ] Robbing Uncle Sam (`coop-robbing-uncle-sam`): el invitado recibe SU montacargas al lado del del host.
- [ ] Robbing Uncle Sam (`coop-robbing-guest-deliver`): el invitado lleva una caja con su montacargas al fondo de la Mule: la caja se va y el contador CAJAS sube (una sola vez).
- [ ] Robbing Uncle Sam: cada jugador de la misión (hasta 4) tiene su montacargas, aunque siga dentro del auto al llegar.
- [ ] Robbing Uncle Sam: cuando el host entrega una caja, los invitados no se teletransportan ni les sale una caja propia (si sale, anotar cuándo y dónde).
- [ ] Catalyst (`object-moving-nocollide`): las cajas que caen en la camioneta en marcha y las del tren se mueven sin chocar ni empujar al invitado.
- [ ] Al acercar las paletas a una caja, se mueve (no es una pared) y al dejarla en el carrito cuenta.
- [ ] Cuando el host deja una caja en el camión, el invitado NO se teletransporta.
- [ ] Al salir de Grove hay un Greenwood para los invitados al lado de la Mule.

## 1b. Los Santos (13-11 noche)
- [ ] Burning Desire (`mission-pickup-weapon-share`): el invitado agarra el extintor primero: al host también le aparece y la misión sigue.
- [ ] El host agarra el extintor: el invitado también lo recibe y puede apagar fuegos. Lo mismo con el molotov del principio.
- [ ] Gray Imports (`coop-gray-imports`): el host se queda atrás y el invitado sigue al jefe de cerca: no se escapa.
- [ ] Madd Dogg's Rhymes (`coop-madd-dogg`): al salir con el libro, cada invitado tiene una bici con ícono al lado de la del host.
- [ ] Management Issues (`coop-management-issues`): después de la escena, un invitado aparece adelante en el Elegant y los demás en un auto compartido.
- [ ] En el muelle, cuando el host se baja del Elegant, el invitado de adentro se baja solo y el auto cae al agua con la escena.
- [ ] OG Loc (`coop-og-loc-escape`): el host lejos y el invitado sigue a Freddy: no se escapa.
- [ ] Freddy acelera o frena según el que lo sigue más cerca (host o invitado).
- [ ] Reuniting the Families (`coop-car-gunners`, `mission-boarding-shared-car`): con el Greenwood lleno, los invitados tienen UN auto compartido al lado.
- [ ] Persecución final: cuando el host está arriba del auto con la AK, el invitado también aparece enganchado y puede disparar; al terminar se suelta solo.
- [ ] The Green Sabre (`coop-green-sabre`): al subir el host al Bravura, un invitado va de acompañante y los demás en un auto compartido.
- [ ] Al terminar, el invitado también queda en Badlands y le aparece el marcador de Badlands.
- [ ] Lanzadores: el invitado con la partida atrasada ve y puede entrar a Tenpenny (Burning Desire), César (High Stakes) y Reuniting the Families junto con el host.
- [ ] César: el host llega al garaje Loco Low Co. y entra primero aunque haya un invitado al lado.
- [ ] César: cuando aparece el lowrider del invitado sale "Subi a tu lowrider (icono azul)".
- [ ] Los Sepulcros: si el invitado perdió su Greenwood, cuando el host sale con el Admiral del cementerio aparece un auto para él.
- [ ] Los Sepulcros (y misiones con reloj): mientras el host espera a alguien en un marcador, el reloj se frena y después sigue.



**Cop Wheels (HEIST4)** (`coop-mission-machines`)
- [ ] El invitado puede subirse a una moto de la misión, la carga en la rampa del camión: queda en el camión, el contador (uno solo) sube y el CJ del host no se mueve.
- [ ] La moto cargada se ve también en el invitado.
- [ ] Con 3-4: dos motos distintas cuentan las dos. Invitado en F1 o muerto no cuenta.
- [ ] Si el invitado se desconecta o muere con la moto sin cargar, la misión la vuelve a pedir.

**Catalyst (RYDER3)** (`mission-wait-scenes`, `mission-guest-train`, `mission-guest-actions`)
- [ ] Primera cinemática: con el invitado a unos metros, el host no arranca hasta que llega ("Esperando a X"). A los 90 s sigue sola.
- [ ] Mini cinemáticas (barras negras): esperan al que quedó atrás o en otro interior.
- [ ] Después de la mini cinemática de los Ballas, el invitado cerca y a la vista NO se teletransporta.
- [ ] El invitado queda ARRIBA del vagón trasero; al terminar el lanzamiento se despega.
- [ ] Lanzar cajas: mantener disparo para cargar y soltar mirando a Ryder; cuenta igual que las del host. Dos invitados pueden lanzar; fuera del tren no deja.
- [ ] Trenes de tráfico (`train-sync-rail`): subte o tren de carga en una estación: el invitado lo ve arrancar y frenar a la vez que el host.

**Life's a Beach (MUSIC1)** (`coop-dance`, `dance-team-score`)
- [ ] Host llega a la fiesta e invitado lejos: el host no ve la escena hasta que el invitado está a ~60 m; después arranca para los dos sin teletransportar.
- [ ] El invitado cerca escucha la música de la playa; al terminar se va.
- [ ] Baile con 2-4: cada uno en su lugar, con sus flechas, música y cámara; nadie atraviesa la furgoneta ni a los NPC.
- [ ] Arriba a la derecha sale "EQUIPO X / 5000"; se aprueba si entre todos llegan a la meta (3 jugadores: 7500, 4: 10000).
- [ ] Si el invitado abandona o se desconecta, no falla para los demás. Si muere, sí.
- [ ] Invitado lejos (>40 m): su pantalla nunca queda negra (vuelve en ~4 s).
- [ ] Después del baile el invitado sigue con SU ropa en la pantalla del host.
- [ ] Furgoneta al garaje: invitado maneja y host de acompañante: el host pasa al volante, entra sola y la escena termina.
- [ ] Invitado maneja solo (host afuera): ¿avanza la misión? Anotar qué pasa.

**Autos de invitados (Drive-By, Los Sepulcros, Running Dog, Wrong Side, Just Business)**
- [ ] Running Dog / Wrong Side / Just Business con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás (sin auto extra). Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] Drive-By y Los Sepulcros: un solo auto extra para todos los invitados, con ícono, al lado del Greenwood.
- [ ] Wrong Side, tramo de la moto: de a 2 por moto.
- [ ] Running Dog y persecución de Wrong Side: si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Just Business: el invitado maneja el auto con Smoke y el host va a pie o en otro auto: la misión avanza.

**Drive-By (SWEET4)** (`coop-drive-by`)
- [ ] Cada invitado a pie recibe un auto cerca (no en una pared); el que ya tiene uno lo conserva. Tec9 con balas.

**Los Sepulcros (SWEET7)** (`coop-los-sepulcros`)
- [ ] Invitados a pie reciben cada uno un Greenwood cerca y visible.
- [ ] Cementerio: todos ven texto, reloj e íconos; los invitados pueden matar guardias y a Kane y cuenta una vez.
- [ ] Huida: invitados a pie reciben su propio Admiral; la vuelta a Grove espera al grupo.
- [ ] Al saltar la escena, fallar, morir o desconectarse no quedan autos ni copias congeladas.

**Running Dog (SMOKE2)** (`coop-running-dog`)
- [ ] Cada invitado a pie recibe auto propio; la llegada espera al último a 50 m.
- [ ] Persecución: si el host queda lejos pero el invitado sigue al fugitivo, no se pierde.
- [ ] El invitado mata al fugitivo: la misión se gana.

**César (SWEET6)** (`coop-lowrider`)
- [ ] El invitado ve el subtítulo de César y el panel "Apuesta".
- [ ] Cuando le dan el lowrider al host, el invitado recibe uno igual al lado.
- [ ] En el garaje Loco Low Co. entra uno a la vez ("Garaje ocupado").
- [ ] En los saltos cada uno con su auto y chica; los dos suman contra el rival.

**Reclutas de Grove**
- [ ] (2026-11-14) El invitado (no el host) recluta un Grove apuntando y con el botón de reclutar; lo sigue; el host lo ve seguir al invitado; H lo despide.
- [ ] Reclutar, G para que te siga y alejarse: sigue. H lo despide (se va el ícono).
- [ ] Con 3-4, dos reclutando a la vez no se pisan.

**Máquinas y acciones del invitado** (`coop-mission-machines`, `mission-guest-actions`, `mission-guest-counts`, `coop-photos`)
- [ ] Air Raid (ZERO1): el invitado tiene su propia ametralladora; sus derribos cuentan.
- [ ] Supply Lines (ZERO2): el invitado tiene su avioncito RC en el mismo techo; sus tiros cuentan.
- [ ] New Model Army (ZERO4): el invitado recibe su helicóptero con imán y puede levantar barriles y tablas; cuentan.
- [ ] Up Up and Away (HEIST5): el invitado cerca recibe su minigun; los Hunter que derriba cuentan.
- [ ] Dam and Blast (HEIST2): el invitado pone una carga en su marca y el contador sube una vez.
- [ ] Amphibious Assault (WUZI2): el invitado usa el micrófono del barco y cambia el objetivo.
- [ ] Fotos (Badlands, Photo Opportunity, Architectural Espionage): las del invitado cuentan, una vez por objetivo.
- [ ] Black Project: el invitado abre la compuerta desde el interruptor.
- [ ] Green Goo: el invitado agarra el frasco y el contador sube.
- [ ] Vertical Bird: si un guardia ve al invitado, suena la alarma.

## 5. Cinemáticas
- [ ] Big Smoke, salida de casa: las copias van sentadas o escondidas; ninguna corre detrás.
- [ ] Drive-Thru: entrando en auto, el auto del invitado queda detrás; a pie, escondido. Sin autos duplicados al final.

## 6. Mundo y extras
- [ ] Carrera VS con 3-4: cada uno en su lugar de la parrilla, el puesto "N/total" es correcto y la tabla final muestra a todos en orden de llegada.
- [ ] Trenes: los dos ven el mismo tren completo, sin copias quietas ni trenes de más; subirse, bajarse y descarrilar sin crash.
- [ ] Desafíos de a dos (U ofrecer, Y aceptar, N rechazar): básquet, blackjack, ruleta, Kickstart, Blood Ring, triatlón.
- [ ] Conexión sin VPN: server con `upnp=true`, el otro entra pegando el código en `IP / code`.
- [ ] Billar (`pool-two-players`, F7): al unirse, ambos entran a la partida; el invitado no queda mirando al techo y ve las 16 bolas, la mesa y los tacos.
- [ ] Billar: al romper el triángulo se mueven las mismas bolas en las dos pantallas; siguen la tirada sin saltos grandes y terminan en la misma posición.
- [ ] Billar: en el turno del invitado, sus controles apuntan y tiran (también pulsaciones cortas seguidas); en el del dueño no mueve nada. F7 devuelve el control y la cámara a los dos.
- [ ] Si una bola no aparece o vuelve a desincronizarse: guardar las líneas `pool-view-tx/rx/invalid` y `pool-mirror-wait` del `mirror.log` de ambos.

## 7. Pendientes de antes
- [ ] Puertas de misión (CAT4, DESERT9, HEIST2, CASINO6): se cierran también para el que sigue afuera.
- [ ] Vigilante en coop: el chaleco de premio también llega a los demás, una vez por misión.
- [ ] Misiones de más adelante (casino, Madd Dogg's...): arrancan solo con todos en el marcador. Anotar cuáles andan.
- [ ] (2026-11-14) Paramédico coop: el dueño lejos del herido y el invitado llega con SU ambulancia: el herido sube (animación normal), cuenta como pasajero y al llegar al hospital el invitado cuenta la entrega.
- [ ] Secundarias en coop (Paramédico, Vigilante, Bombero, Mensajero BMX): el invitado juega; en el Mensajero ve los checkpoints.
- [ ] Íconos de misión (ej. Burning Desire): el invitado ve los mismos que el host, sin repetidos; al terminar se van.
- [ ] Pickups de misión: el invitado los ve; si los agarra él, avanza la misión y desaparecen para todos.

**Autos de invitados y saltear viaje (2026-11-15, parte B)**
- [ ] Drive-Thru: después de la primera cinemática el auto de invitados aparece al lado del Greenwood del host (con ícono azul).
- [ ] Drive-Thru: después de la cinemática del Cluckin' Bell aparece un Greenwood detrás del del host con los invitados adentro (uno maneja, el resto de acompañantes); el de antes desaparece.
- [ ] Drive-Thru: al llegar al último marcador nadie es bajado del auto (si pasa, mandar `CoopAndreas_mirror.log` del invitado: buscar `scene-guest-exit-vehicle` o `rx-scripted-exit`).
- [ ] OG Loc: al sacarlo de la cárcel el auto de invitados aparece con los invitados adentro (uno maneja).
- [ ] Saltear viaje (OG Loc: fracasar después del 2.º marcador, reintentar y aceptar el salto con D-pad derecha): el invitado se teletransporta al host y entra a un asiento libre del auto o a un auto que aparece al lado.
- [ ] Saltear viaje en cualquier otra misión que lo ofrezca (el juego muestra "SKIP_1" / D-pad derecha): lo mismo.
- [ ] Catalyst: aparece una camioneta igual a la de la misión para los invitados; uno la maneja y el otro va de acompañante. Las cajas que caen en ella no cuentan (es así a propósito).

**High Stakes, Low-Rider (2026-11-15, tarde)**
- [ ] Durante la carrera solo se ve la tabla grande "POSICIONES" (abajo a la derecha), sin el cuadrito "6/6 0:04", TAMBIEN en la pantalla del host (arreglo del 15-11 a la tarde: antes solo bajaba el contador y el juego lo seguia dibujando).
- [ ] El título "POSICIONES" se lee bien (letra tipo GTA, no la gótica) y a su derecha hay un reloj que cuenta desde la largada y se congela (celeste) cuando llegás.
- [ ] Invitados que ya estaban en un auto (manejando o de acompañante) siguen adentro después de la cinemática de César (si no: buscar `cutscene-keep-seat` en `CoopAndreas_mirror.log` del invitado).
- [ ] Un invitado maneja y el host va de acompañante: al largar el auto queda derecho en la grilla, mirando como los demás.
- [ ] Si el cuadrito chico vuelve a aparecer: buscar `high-stakes-native-hud-hidden` en el `CoopAndreas_mirror.log` del que manda la carrera.

**Carreras VS / 8-Track (2026-11-15, tarde)**
- [ ] 8-Track y cualquier carrera: al entrar al marcador aparece el menu viejo (ventana arriba al centro, tambien con la pantalla en negro) con 1 = VS contra jugadores y NPC, 2 = VS solo contra jugadores, 3 = solo contra NPC; cada tecla hace eso.
- [ ] VS con NPC (tecla 1) en 8-Track: el segundo jugador aparece detras de la grilla, sobre la pista, no metido en una estructura (si falla: buscar `vs-race-npc-behind` en el `CoopAndreas_mirror.log` de ese jugador).
- [ ] VS con NPC: la tabla POSICIONES muestra tambien a los NPC ("Corredor N", en gris) en su orden real, en la pantalla de todos.
- [ ] Carrera VS (8-Track y cualquier otra): solo se ve la tabla "POSICIONES" con letra tipo GTA y reloj a la derecha (se congela en celeste al llegar); sin el cuadrito "N/total tiempo" del juego, tampoco en la pantalla del que crea la carrera (si sigue: buscar `vs-race-native-hud-hidden` en su log). La pantalla de resultados del final sigue saliendo.

---
**Si crashea:** guardar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si se congela 15 s queda un `hang_*.log`.
