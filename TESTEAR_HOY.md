# TESTEAR_HOY — qué probar (actualizado 2026-11-19)

**Cómo marcar:** cambiá la cajita de cada línea: `[x]` anda bien · `[N]` no anda · `[I]` anda pero con algo raro · `[ ]` sin probar. Al lado de `[N]`/`[I]` escribí qué pasó (ej. `- [N] El invitado queda afuera en el vacío`).
**Dejá los `[x]` hasta que la IA registre tu confirmación en Git en la rama donde seguís** (ya registradas: [docs/CONFIRMADOS.md](docs/CONFIRMADOS.md)). Si vuelve a fallar en otro build, anotá cuál y qué pasó.

Para probar en esta PC, abrí `PROBAR_SOLO.bat`. El GTA de la izquierda es el host y el de la derecha es el invitado. Para abrir un tercer GTA, usá `JUGADORES=3` en el .bat. Si algo falla, guardá `CoopAndreas_mirror.log` de los dos GTA (junto a `gta_sa.exe`) antes de actualizar.
"Interruptor" = nombre que se pone en `false` en `coopandreas.ini` para volver a como era antes (lista en `INTERRUPTORES.md`). Todo con scripts originales; las pruebas automáticas (`tools/prueba_auto.py`) solo si las pedís.

**Orden:** 1) Misiones de historia, una por una en el orden del juego · 2) Cosas que valen para todas las misiones · 3) Secundarias y minijuegos · 4) Mundo y jugar libre. Lo más nuevo de cada misión va primero y lleva *(nuevo)*.

# 1. MISIONES DE HISTORIA

## Big Smoke
- [ ] Salida de casa (cinemática) con 3-4 jugadores: los sobrantes todavía se ven de pie (falta ocultarlos).

## Los Sepulcros (SWEET7)
- [ ] En la salida aparece un solo Greenwood extra, visible y con ícono, para los invitados a pie.
- [ ] Cementerio: todos ven texto, reloj e íconos; los invitados pueden matar guardias y a Kane y cuenta una vez.
- [ ] Mientras el host espera a alguien en un marcador, el reloj se frena y después sigue.
- [ ] La vuelta a Grove espera al grupo.
- [ ] Si los invitados perdieron el Greenwood y quedaron a pie, cuando el host sale del cementerio con el Admiral aparece un auto compartido para ellos.
- [ ] Al saltar la escena, fallar, morir o desconectarse no quedan autos ni copias congeladas.

## Burning Desire
- [ ] (`mission-pickup-weapon-share`) El invitado agarra el extintor primero: al host también le aparece y la misión sigue.
- [ ] El host agarra el extintor: el invitado también lo recibe y puede apagar fuegos. Lo mismo con el molotov del principio.
- [ ] Al terminar, el invitado no recibe armas del piso que nadie agarró.

## Gray Imports
- [ ] (`coop-gray-imports`) El host se queda atrás y el invitado sigue al jefe de cerca: no se escapa.

## Catalyst (RYDER3)
- [ ] *(nuevo 21-11)* Manejando el Picador de Ryder la cámara **no se mueve sola**: se queda donde la dejás. (El 20-11 se reseteaba cada 3 s por el vigilante de cámara; arreglado en `7cbda26`, falta retest.) Si vuelve: `catalyst-camera restuck` en el `mirror.log` del invitado.
- [ ] Con `mission-catalyst-guest-car=true`, aparece un Picador extra con ícono para los invitados. Uno lo maneja y otro puede acompañarlo. El contador solo sube con las cajas que atrapa Ryder.
- [ ] Con `mission-catalyst-guest-car=false` y `mission-guest-train=true`, el invitado queda arriba del vagón trasero. Al terminar el lanzamiento se despega. Usá esta configuración también para probar el ping y el lanzamiento desde el vagón.
- [ ] Con ~100 de ping: el invitado arriba del vagón trasero va fluido.
- [ ] Lanzar cajas: mantener disparo para cargar y soltar mirando a Ryder; cuenta igual que las del host. Dos invitados pueden lanzar; fuera del tren no deja.
- [ ] (`object-moving-nocollide`) Las cajas del tren ya no chocan ni empujan al invitado ni le frenan el auto mientras corre Catalyst: las copias de objetos de misión no tienen colisión en toda la misión (la física de las cajas es del dueño, donde Ryder las atrapa).
- [ ] (`mission-catalyst-ryder-car`) Al entrar la etapa de las cajas, el Picador de Ryder deja de andar solo: **lo maneja un invitado** y Ryder va arriba (sigue atrapando las cajas que lanza el host).
- [ ] *(nuevo 21-11)* (`mission-catalyst-ryder-car`) Con 4 jugadores (3 invitados) aparecen **dos** Picador 600 extra (uno por cada 2 invitados a pie), no uno por invitado. Chequear `catalyst-ryder-car extra Picador` y `rule-guest-vehicle case=catalyst ... vehicles=N` en el `mirror.log` del host.
- [ ] (`mission-catalyst-ryder-car`) Con 2-3 invitados aparece **un solo** Picador 600 extra al lado del de Ryder (no uno por invitado) y los demás suben ahí.
- [ ] (`mission-catalyst-ryder-car`) El invitado **no** lanza cajas ni queda enganchado al vagón; sólo lanza el host.

## Robbing Uncle Sam
- [ ] Al salir de Grove hay un Greenwood para los invitados al lado de la Mule.
- [ ] (`coop-robbing-uncle-sam`) El invitado recibe SU montacargas al lado del del host; cada jugador de la misión (hasta 4) tiene el suyo, aunque siga dentro del auto al llegar.
- [ ] Al acercar las paletas a una caja, se mueve (no es una pared) y al dejarla en el carrito cuenta.
- [ ] (`coop-robbing-guest-deliver`) El invitado lleva una caja con su montacargas al fondo de la Mule: la caja se va y el contador CAJAS sube (una sola vez).
- [ ] Cuando el host entrega una caja, los invitados no se teletransportan ni les sale una caja propia (si sale, anotar cuándo y dónde).

## OG Loc
- [ ] Al sacarlo de la cárcel el auto de invitados aparece con los invitados adentro (uno maneja).
- [ ] (`coop-og-loc-escape`) El host lejos y el invitado sigue a Freddy: no se escapa.
- [ ] Freddy acelera o frena según el que lo sigue más cerca (host o invitado).
- [ ] Saltear viaje: fracasar después del 2.º marcador, reintentar y aceptar el salto con D-pad derecha: el invitado se teletransporta al host y entra a un asiento libre del auto o a un auto que aparece al lado.

## Running Dog (SMOKE2)
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás (sin auto extra). Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] El auto extra del primer tramo queda estacionado con ícono para el que no entra con Smoke. El marcador de llegada espera al último a 50 m.
- [ ] Si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Persecución: si el host queda lejos pero el invitado sigue al fugitivo, no se pierde.
- [ ] El invitado mata al fugitivo: la misión se gana.

## Wrong Side of the Tracks
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás. Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] Tramo de la moto: de a 2 por moto.
- [ ] En la persecución, si el invitado se pone al volante sale "Solo <host> puede manejar este vehiculo en esta mision".
- [ ] Cuando el tren se escapa, la escena final arranca sin esperar a los demás.

## Just Business
- [ ] Con 2: cuando el host sube con Smoke, el invitado aparece sentado atrás. Con 3-4: dos atrás y el que sobra en un auto propio.
- [ ] El invitado maneja el auto con Smoke y el host va a pie o en otro auto: la misión avanza.
- [ ] Las motos con Grove de los invitados salen apenas detrás de la de Smoke (0,5 s, 1 s, 1,5 s).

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

## Reuniting the Families
- [ ] Con `mission-no-midcar=true`, al subir el host al Greenwood de la misión, los invitados sin asiento siguen a pie. Si aparece un auto extra, anotá en qué tramo pasó.
- [ ] Persecución final: cuando el host está arriba del auto con la AK, el invitado también aparece enganchado y puede disparar; al terminar se suelta solo.
- [ ] Persecución final: el invitado enganchado al auto no se suelta solo a cada rato.

## The Green Sabre
- [ ] (`coop-green-sabre`) Al subir el host al Bravura, un invitado va de acompañante y los demás en un auto compartido.
- [ ] Al terminar, el invitado también queda en Badlands y le aparece el marcador de Badlands.

## Badlands (`coop-badlands`, `vehicle-damage-any-player`)
- [ ] Los dos tienen cámara al empezar la misión.
- [ ] Cuando el testigo escapa en el auto, el invitado le dispara o lo choca y el auto se rompe.
- [ ] Si el invitado sigue al testigo y el host queda lejos o sin verlo, la misión NO falla.
- [ ] Muerto el testigo, el invitado le saca la foto y la misión sigue (marcador para devolver la cámara).
- [ ] Si el host se aleja del cadáver mientras el invitado saca la foto, la misión NO falla.
- [ ] Después de Badlands, al invitado le aparece el marcador de Catalina y puede empezar sus misiones con el host.

## Misiones del campo (`coop-countryside`)
- [ ] Local Liquor Store: cuando el host sube al quad, aparece un quad para el invitado al lado.
- [ ] Small Town Bank: al salir del banco hay una moto para el invitado al lado de la del host.
- [ ] Tanker Commander: al lado del camión hay un auto para el invitado.
- [ ] King in Exile: al invitado le sigue apareciendo el marcador de Catalina después.
- [ ] Body Harvest: hay un auto para el invitado cerca de la cosechadora, y si el invitado la maneja la misión sigue igual.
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
- [ ] Lanzadores: el invitado ve el marcador que corresponde a su partida. Si tiene la misma misión pendiente que el host, puede entrar con él a Tenpenny (Burning Desire), César (High Stakes) y Reuniting the Families.
- [ ] Con `story-help-ask=false`, si el host y el invitado llegan al lanzador de High Stakes con distinto progreso de César, sale «Progreso distinto... F1» y la misión no arranca.
- [ ] Saltear viaje en cualquier misión que lo ofrezca (el juego muestra "SKIP_1" / D-pad derecha): el invitado se teletransporta al host y entra a un asiento libre o a un auto al lado.
- [ ] Íconos de misión (ej. Burning Desire): el invitado ve los mismos que el host, sin repetidos; al terminar se van.
- [ ] Pickups de misión: el invitado los ve; si los agarra él, avanza la misión y desaparecen para todos.

# 3. SECUNDARIAS Y MINIJUEGOS

## Carreras: 8-Track y carreras VS
- [ ] Con 3-4: cada uno en su lugar de la parrilla, el puesto es correcto y la tabla final muestra a todos en orden de llegada.

## Desafíos de a dos (U ofrecer, Y aceptar, N rechazar)
- [ ] Básquet, blackjack, ruleta, Kickstart, Blood Ring, triatlón.

## Paramédico, Vigilante, Bombero, Mensajero
- [ ] Paramédico coop: el dueño lejos del herido y el invitado llega con SU ambulancia: el herido sube (animación normal), cuenta como pasajero y al llegar al hospital el invitado cuenta la entrega.
- [ ] Vigilante en coop: el chaleco de premio también llega a los demás, una vez por misión.
- [ ] Secundarias en coop (Paramédico, Vigilante, Bombero, Mensajero BMX): el invitado juega; en el Mensajero ve los checkpoints.

# 4. MUNDO Y JUGAR LIBRE

## Animaciones de los otros jugadores — PENDIENTE, sin resolver (19-11)
- [N] El CJ del otro jugador se ve **duro / sin ninguna animación** mientras camina o trota, y también en las cinemáticas: el cuerpo se desplaza quieto, como un muñeco. Cada uno se ve bien a sí mismo y mal al otro, y pasa **a veces**. Se probaron tres arreglos en la rama `tanda/2026-11-19-anim-copias-main` (corregir el clip de locomoción, no arrastrar la posición cuando la escena controla la copia, y espejar animaciones durante la cinemática) y el síntoma siguió igual, así que quedó **sin integrar**: `main` se comporta como siempre. Diagnóstico completo en ESTADO > Animaciones de copias de jugador.
- [ ] *(nuevo)* NPC de misión agachado y disparando: el invitado lo ve agachado y disparando sin alternar entre parado y agachado (interruptor `npc-aim-mirror-exclusive`; con `false` vuelve el parpadeo).
- [ ] *(nuevo)* Copia del CJ caminando/trotando: guardar `CoopAndreas_mirror.log` del invitado. El log trae `player-anim-slide` cada 2 s con `pose=` y `poseRange=` (distancia entre hueso de la cabeza y pie: solo depende de la pose, nunca del lugar donde está el ped), más `off=`, `dont=`, `clipSpeed=` y `speed=`. `poseRange` casi 0 con el ped moviéndose = esqueleto congelado; `poseRange` normal con `clipSpeed` fijo en 1.00 y `speed` alto = patinaje (el ciclo no se escala a la velocidad).

## Conexión y actualizar
- [ ] Conexión sin VPN: server con `upnp=true`, el otro entra pegando el código en `IP / code`.

---
**Si crashea:** guardar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si se congela 15 s queda un `hang_*.log`.
