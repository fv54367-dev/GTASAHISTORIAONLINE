# TESTEAR_HOY — qué probar (actualizado 2026-11-14)

**Cómo marcar:** cambiá la cajita de cada línea: `[x]` anda bien · `[N]` no anda · `[I]` anda pero con algo raro · `[ ]` sin probar. Al lado de `[N]`/`[I]` escribí qué pasó (ej. `- [N] El invitado queda afuera en el vacío`).
En la sesión siguiente Claude borra las `[x]`, arregla las `[N]`/`[I]` y deja las `[ ]`. Si algo falla, pasá `CoopAndreas_mirror.log` de los dos GTA (al lado de `gta_sa.exe`).
"Interruptor" = nombre que se pone en `false` en `coopandreas.ini` para volver a como era antes (lista en `INTERRUPTORES.md`). Todo con scripts originales; las pruebas automáticas (`tools/prueba_auto.py`) solo si las pedís.

---

## 0i. Testeo del sábado noche (15-11; abajo también Robbing Uncle Sam, Catalyst, Drive-Thru, OG Loc y saltear viaje)
- [ ] F2: se oculta TODO (radar, vida, dinero, textos, contadores, nombres de jugadores, chat, tablas); F2 otra vez y vuelve todo. Con el chat abierto no hace nada.
- [ ] Home Invasion: al entrar a la casa el invitado sigue con su propia cámara (no toma la del host).
- [ ] César: con un invitado adentro del garaje, al host le sale "Garaje ocupado. Espera afuera tu turno" y no entra.
- [ ] César: al terminar, el invitado conserva su lowrider.
- [ ] High Stakes Lowrider: ya no aparece el cartel "4 /6" y el tiempo abajo; queda solo nuestra tabla (y la cuenta regresiva sigue saliendo).
- [ ] Big Smoke y Ryder: al terminar, al invitado no le queda el marcador rojo sobre CJ ni el ícono en el radar.
- [ ] Tagging Up Turf: después de la primera cinemática los dos ven un solo auto.
- [ ] Partida nueva: en la cinemática del principio la cinta transportadora y lo demás se ven.
- [ ] Big Smoke: el Voodoo de los Ballas en la primera parte (NO se tocó: probar de nuevo y, si salta, pasar `CoopAndreas_mirror.log` del invitado).

## 0h. Pedidos del sábado (14-11)
- [ ] 8-Track: el que ofrece elige con 1 (VS jugadores), 2 (VS con NPC y jugadores) o 3 (solo); el invitado responde 1 = sí, 2 = no.
- [ ] 8-Track modo 2: el host corre con sus NPC; el invitado ve esos mismos NPC y arranca detrás de la grilla.
- [ ] 8-Track: si todos rechazan o nadie llega al marcador, la carrera no arranca (vuelve al lado del marcador) y al invitado que esperaba le pasa lo mismo.
- [ ] Carrera VS: la oferta (Y aceptar / N solo) sale en una caja negra arriba a la izquierda, también para el invitado y con 3-4 jugadores.
- [ ] Carrera VS: ya no aparece el cartel viejo de puesto/vueltas abajo a la derecha; la tabla POSICIONES y la de resultados sí.
- [ ] F1 > Configurar chat de voz: elegir micrófono, volumen del micrófono, volumen de las voces y "F4 enciende y apaga"; se guarda al cerrar el juego.
- [ ] Nines and AK's: los diálogos suenan una sola vez en el invitado, sin cortes.
- [ ] Nines and AK's: al terminar la práctica de tiro el invitado aparece junto a la puerta del auto de Smoke y sube caminando.
- [ ] Drive-By y Wrong Side: el invitado recibe la Tec9 con unas 100 balas, no 1000.
- [ ] Tienda de ropa en misión: si matan a la empleada (o al peluquero en la barbería), la misión falla para todos y nadie queda trabado.
- [ ] Trucos: tecleado o con F8, todos ven en el chat "<nombre> activó <truco>" y vos "Vos activó ...".
- [ ] F9 de a dos, a menos de 4 m, a pie y sin misión: ya no rechaza; si rechaza, el texto dice el motivo.
- [ ] Barcos: el otro ve tu barco avanzar suave con estela, el timón y la hélice; barcos de NPC también; los anclados quedan quietos.
- [ ] La R de Ryder fuera de horario (Home Invasion de 12 a 20): sale el aviso del horario en la caja de arriba a la izquierda.
- [ ] Parado en el marcador esperando al otro: el "Esperando a..." ya no parpadea y se va apenas arranca la misión.

## 0e. SkyGFX, SilentPatch y Open Limit Adjuster (14-11)
- [ ] Con `MAINsegmentSize = 0` y `MissionSize = 0` en `III.VC.SA.LimitAdjuster.ini` (los dos PC), Nines and AKs: el invitado aparece en las cinemáticas y no ve sus propios iconos ni marcadores durante la misión.
- [ ] Tu amigo actualiza con ACTUALIZAR.bat y abre el GTA: si sale un cartel de CoopSA pidiendo reiniciar, reinicia una vez y no vuelve a salir (el coop puso solo esas dos líneas en su ini).
- [ ] Con SilentPatch (GTA_JUGADOR1), el juego usa la carpeta de `user-dir` (UserFilesOriginal / UserFiles) y no Documentos: partidas y `gta_sa.set` son los de esa carpeta.
- [ ] SkyGFX Deferred (GTA_JUGADOR1) se nota (nubes, colores, luces) e Insert abre su menú; antes el coop le apagaba el arranque.
- [ ] Siguen abriendo dos GTA a la vez en la misma PC (con y sin SilentPatch).
- [ ] Con "Saltar tutorial de muerte y arresto" (F1): la primera muerte/arresto no muestra los textos del hospital/comisaría (al amigo no le anduvo; si falla, `mirror.log`: buscar `death-help`, dice skip=0/1).

## 0g. Revisión del 14-11 (arreglos chicos)
- [ ] Ryder: el invitado solo en el marcador de Ryder (el host lejos): al invitado le sale que espera al host y al host que lo esperan.
- [ ] Con Ryder pendiente (o ya hecho), pasar por la puerta de la casa de CJ: no sale "esperando a...".
- [ ] Mientras el host juega Ryder, al invitado no se le borra el marcador de Ryder después (al terminar o fallar sigue/queda bien).
- [ ] Home Invasion con los dos adentro de la casa: la barra de ruido sube como cuando juega uno solo, no el doble.
- [ ] Pizzería o peluquería: entrar y salir varias veces los dos; el que atiende sigue ahí y se puede comprar.
- [ ] César: el host pone pausa (Esc) unos 5 s durante la preparación o el concurso; el lowrider del invitado no desaparece.
- [ ] Reuniting the Families, persecución final: el invitado enganchado al auto no se suelta solo a cada rato.
- [ ] Al terminar una misión con armas en el piso (ej. Burning Desire), el invitado no recibe armas que nadie agarró.

- [ ] Cesar Vialpando con Lyrax de host: después de actualizar, cargar su partida; en Grove Street aparece el marcador de Sweet y la misión arranca en coop con los dos en el círculo. Guardar y volver a cargar: el marcador sigue estando.
- [ ] Cesar Vialpando (y cualquier misión): el invitado parado en el marcador y el host al lado pero fuera del círculo: al invitado le sale "Esperando a <host> en el marcador" y al host que lo esperan; cuando el host pisa el círculo arranca para los dos.

## 0f. Helicópteros (14-11)
- [x] (protocolo 0.4.52: actualizar los dos) De noche y con estrellas (3 o más), el helicóptero de la policía con el foco prendido: el otro jugador también ve el foco (el haz de luz y el círculo en el piso).
- [x] Un jugador maneja un helicóptero de policía (Police Maverick) de noche y prende el foco: el otro lo ve.
- [x] Con estrellas, el helicóptero de la policía (o de noticias) que ve uno: el otro también lo ve con hélices girando y luces prendidas.
- [x] Uno maneja un helicóptero (ej. Maverick) y despega: el otro ve las hélices girando (arrancan despacio y aceleran) y las luces; al bajarse se frenan. Si no, `mirror.log` del que miraba (líneas `heli-rotor`).

## 0c. Testeo del viernes (14-11)
**Autos en misiones** (`mission-no-auto-board`)
- [ ] Ryder: cuando el host sube al auto con Ryder, al invitado NO lo meten en ningún auto; aparece un Greenwood cerca con ícono azul y se sube solo.
- [ ] Cleaning the Hood: al salir de la casa y subirse el host a un auto, al invitado no le aparece otro auto ni lo suben.
- [ ] Drive-Thru: el auto del invitado aparece solo al empezar; después de la escena del Cluckin' Bell no aparece otro.
- [ ] Si el invitado se sube él mismo a un asiento libre del auto del host, la misión sigue igual.
- [ ] (pasó en todas) Invitado al volante del auto de la misión del host (Ryder, Sweet, etc.): la misión avanza. Si no, `mirror.log` **del host** (`rule-guest-car-miss`, `-near` o `-twin`; `-twin` = el invitado iba en su copia del auto, no en el de la misión). Anotar si el auto tenía ícono azul (el del invitado) o no.

**Interiores** (`mission-entry-no-teleport`)
- [ ] Ryder (barbería y pizzería), Cleaning the Hood (casa de los Ballas), Nines and AKs (tienda): el host entra y el invitado NO es teletransportado; la misión espera con "esperando a que X entre" hasta que entra por la puerta.
- [ ] Al salir, el invitado aparece en la misma puerta por la que entró.
- [ ] Home Invasion: sigue igual que antes (ahí sí trae al invitado).

**Escenas, íconos y subtítulos**
- [ ] Big Smoke (`mission-wide-car-on-screen`): con el host adelantado, el auto de los Ballas ya no se teletransporta delante del invitado.
- [ ] Tagging Up Turf (`mission-scene-skip-no-control`): pintar el último graffiti con los dos lejos: la escena de Sweet arranca sola, nadie queda congelado.
- [ ] Ryder y otras (`cutscene-table-fallback`): el invitado ve los subtítulos de la cinemática. Si no, `mirror.log` del invitado.
- [ ] Terminar Big Smoke (`intro-follow-host`): al invitado se le va el ícono de CJ y el marcador rojo (y le aparece el de Ryder).
- [ ] Terminar Ryder: al invitado se le van los íconos del intro.
- [ ] Invitado que carga un guardado más adelantado (ej. después de Cleaning the Hood): no aparece la misión Ryder en el mapa.

**NPC**
- [ ] (`handover-proximity`, server) Separarse 100 m y acercarse a gente que generó el otro: al rato pasa a ser tuya (consola del server: `[handover] proximity`). Pegarle, empujarla o chocarla responde sin retraso.
- [ ] Los dos juntos: los NPC no cambian de dueño a cada rato (nada de tirones ni gente que se da vuelta sola).
- [ ] Durante una misión del host: los NPC de la misión siguen igual.
- [ ] (`npc-driveby-sync`) Un NPC hace drive-by: los demás lo ven asomado apuntando y disparando, no solo balas saliendo del auto. El daño sigue igual (una vez).
- [ ] (`npc-synced-pose-keep`) Entra uno a un restaurante/bar con gente sentada y después el otro: el segundo también los ve sentados. Si no, `mirror.log` de los dos (`interior-anim-owner` / `interior-anim-copy`).
- [ ] (`random-cops-cap`) Sin estrellas por Los Santos (separados y juntos): como mucho un patrullero cerca, como en el juego normal. Con estrellas, igual que antes.

**Mods distintos al host** (`mod-check`, server, protocolo 0.4.51: actualizar los dos)
- [ ] Mismos mods que el host: entra normal; consola del server `[mod-check] ... same mods as the host`.
- [ ] Con un auto agregado o reemplazado que el host no tiene: no entra; el chat dice cuál falta / sobra / cambió, y al host le llega "X no pudo entrar".
- [ ] Con otro handling.cfg o un CLEO/ASI que el host no tiene: entra igual y el chat avisa la diferencia.
- [ ] Launcher (`CoopSA.exe`): con mods riesgosos o un `main.scm` en modloader, al tocar Jugar sale la lista y pregunta "¿Jugar igual?". Sin nada raro arranca directo.
- [ ] En el juego, con CLEO dentro de `modloader\`: si el host no los tiene, el aviso de mod-check los nombra.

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
- [ ] Negocios de a uno (`mission-shop-one-at-a-time`): pizzería, Cluckin' Bell, Burger Shot, Ammu-Nation, ropa, tatuajes y peluquería: mientras uno compra, el otro no puede entrar al marcador ("[Negocio] Ocupado: atienden de a uno").
- [ ] Pizzería, Cluckin' Bell y Burger Shot: se ve al que atiende en los dos GTA; compran por turnos sin que se rompa nada.
- [ ] Animaciones del otro jugador (`player-anim-mirror`): al terminar vuelve a quieto/caminar sin quedar en T.
- [ ] Wrong Side: cuando el tren se escapa, la escena final arranca sin esperar a los demás.
- [ ] Just Business: las motos con Grove de los invitados salen apenas detrás de la de Smoke (0,5 s, 1 s, 1,5 s).
- [ ] Home Invasion (`teleport-load-interior`, `mission-hold-on-entry`): el host entra y en ~1 s el invitado aparece ADENTRO y ve la casa normal.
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
- [x] Sweet's Girl: cuando las chicas suben al auto del host, los invitados que no entran tienen UN auto compartido.
- [ ] Lanzadores: el invitado con la partida atrasada ve y puede entrar a Tenpenny (Burning Desire), César (High Stakes) y Reuniting the Families junto con el host.
- [ ] César: el host llega al garaje Loco Low Co. y entra primero aunque haya un invitado al lado.
- [ ] César: cuando aparece el lowrider del invitado sale "Subi a tu lowrider (icono azul)".
- [ ] Los Sepulcros: si el invitado perdió su Greenwood, cuando el host sale con el Admiral del cementerio aparece un auto para él.
- [ ] Drive-By: todos los invitados tienen la Tec9 aunque hayan estado lejos.
- [ ] Los Sepulcros (y misiones con reloj): mientras el host espera a alguien en un marcador, el reloj se frena y después sigue.

## 2. Pedido de Lyrax
- [x] Marcador del auto del invitado (`guest-car-blip-hide`): en Drive-By, Los Sepulcros o Just Business, al subirse el invitado a su auto, el ícono y la flecha desaparecen (para él y el host); al bajarse vuelven.

## 3. Jugar libre
- [x] Íconos propios (`own-static-blips`): el host carga una partida DISTINTA. Fuera de misión el invitado sigue viendo SUS contactos; en misión coop ve los de la misión y al terminar se van.
- [x] Sin escribir nada, el que se ve tirado se arregla solo a los 4 s.
- [ ] Sesión de 1 hora o más con 2-4 cambiando de zona: no se cierra; mandar el `mirror.log` (líneas `perf t=`, para ver por qué caen los FPS). Si se cierra, el `.log` y `.dmp`.

## 4. Misiones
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
- [x] Invitados matan Ballas de los cuatro grupos: el contador baja una vez por cada uno.
- [x] El host repinta el auto sin meter todos los autos al taller. Las estrellas de cada uno son propias.
- [x] Si alguien muere o lo arrestan, falla para todos. Si uno se desconecta, los demás siguen.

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
- [x] En todas: terminar, saltar, morir o desconectarse no deja copias ni autos congelados.

## 6. Mundo y extras
- [x] Carrera VS: aparece el cuadro "POSICIONES" con los jugadores en orden, la vuelta de cada uno y "META" al llegar; tu fila en celeste.
- [x] Carrera VS con 2: ambos entran al marcador, el dueño dice Y, y la cuenta 3-2-1 arranca a la vez en las dos pantallas (grabar o contar en voz alta).
- [ ] Carrera VS con 3-4: cada uno en su lugar de la parrilla, el puesto "N/total" es correcto y la tabla final muestra a todos en orden de llegada.
- [x] Carrera VS a 1280x720, 1920x1080 y pantalla ancha: el cuadro de puesto/tiempo/vuelta queda abajo a la derecha y la tabla de resultados arriba al centro, sin cortarse.
- [x] Carrera VS: uno abandona a mitad y desaparece de la tabla de los demás.
- [ ] Trenes: los dos ven el mismo tren completo, sin copias quietas ni trenes de más; subirse, bajarse y descarrilar sin crash.
- [ ] Desafíos de a dos (U ofrecer, Y aceptar, N rechazar): básquet, blackjack, ruleta, Kickstart, Blood Ring, triatlón.
- [x] Voz (mantener F4): más bajo cuanto más lejos, a 50 m nada. Sin micrófono: un aviso, sin crash.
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
