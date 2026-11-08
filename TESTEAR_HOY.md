# TESTEAR_HOY — qué probar (actualizado 2026-11-07)

## T4: salida por guion (2026-11-08) ? SIN REVISAR / SIN PROBAR, pendiente instalar
- [ ] Scripts originales, 2?4 participantes: SWEET1/INTRO2, al ordenar el guion salir a CJ todos bajan con animacion, tanto pasajeros como conductores de copias alejadas. Log autoridad `rule-scripted-exit opcode=05CD/0633`, receptor `rx-scripted-exit`.
- [ ] SWEET3 WARP (0362): invitado en su auto sale inmediatamente antes de reunirse junto al host; no queda sentado ni arrastra el auto. Comprobar vehiculo previo sin ocupante fantasma, separacion e interior correctos. LEAVE_IMMEDIATELY (0622) tambien baja inmediatamente.
- [ ] Invitado ya a pie no cambia; si tenia subida T3 pendiente, no lo sienta despues. Host bajando manualmente y ordenes sobre NPC no expulsan a nadie.
- [ ] Individual F1, tardio, otros scripts, abandono, muerte, fin/fallo y desconexion quedan excluidos; no quedan salidas pendientes. Probar participante lejos/en otro interior y repetir con scripts coop.
- [ ] `mission-scripted-exit=false` en autoridad o receptor conserva la salida anterior; con `mission-sync-rules=false` no aplica la regla.

> Probar con `PROBAR_SOLO.bat` (Jugador1 = izquierda/host, Jugador2 = derecha; `JUGADORES=3` abre un tercero). Todo está instalado (**0.4.16-alpha + fix del 2026-11-07 22:28**: el amigo tiene que actualizar con `ACTUALIZAR.bat`). Si algo falla, no cierres los GTA y avisá: Claude lee los `CoopAndreas_*.log` y `CoopAndreas_crashes` antes de que se borren.

## T3: subida con NPC (2026-11-08) — SIN REVISAR; pendiente instalar DLL

- [ ] Nines and AKs (SWEET2), scripts originales, 2–4 jugadores: regreso con Smoke; esperar su subida, invitados a pie a plazas libres; con tres invitados, dos pasajeros y una copia estacionada con blip. Autoridad: `rule-boarding vehicle=<modelo> seats=<n> copies=<n>` una vez por subida, sin `rule-teleport` de esa subida.
- [ ] Drive-Thru (SWEET3): Greenwood lleno con Smoke, Sweet y Ryder, una copia por invitado a pie, separadas y con blip; subir a mano a cada copia. Invitado conduciendo otro auto conserva el suyo. Si el auto remoto tarda, espera hasta 1,5 s antes de crear copia.
- [ ] Host baja y vuelve a subir: nuevo reparto; quedarse dentro no lo repite. Auto sin NPC de mision y bici de Big Smoke conservan su conducta. NPC aun entrando mantiene su plaza; repetir con scripts coop sin duplicar el reparto del opcode Coop.PutNetworkPlayersInCar.
- [ ] F1 individual, tardios, otros scripts, abandono, desconexion, muerte/fallo y fin durante la espera: sin ordenes pendientes ni copias posteriores. Invitados en otra area/interior quedan excluidos; los lejanos de la misma area siguen incluidos.
- [ ] `mission-scripted-boarding=false` en los clientes restaura la conducta anterior; comprobar tambien `mission-sync-rules=false`. Blip/copia se liberan al subir o terminar la mision. No se probo en juego.

## T2: visibilidad compartida (2026-11-08) — pendiente instalar DLL
- [ ] Big Smoke (INTRO1), scripts originales, 2–4 participantes: mirar el Voodoo Ballas con el invitado mientras queda fuera de pantalla y lejos del host; no debe reacomodarse mientras algún participante esté a menos de 120 m. Autoridad: log `rule-on-screen opcode=02CA near=<nombre>` como máximo cada 5 s.
- [ ] Sin participantes cercanos vuelve el resultado nativo. Probar F1 individual, tardío, otros scripts, abandono/desconexión y otro interior: no cuentan. Repetir con scripts coop.
- [ ] En otras historias comprobar IS_CHAR_ON_SCREEN e IS_OBJECT_ON_SCREEN (logs 02CB/02CC): no borrar/recrear la entidad cerca de un participante; resultados verdaderos nativos intactos.
- [ ] `mission-shared-on-screen=false` en autoridad restaura la conducta anterior; individual y secundarias siguen como antes. Pendiente revisión de Claude y prueba en juego.

## T1: armas para cada participante (2026-11-08) — pendiente instalar 0.4.17-alpha
- [ ] Scripts originales, 2–4 jugadores: Tagging Up Turf (SWEET1), todos reciben spray y lo equipan cuando lo ordena la misión; Nines and AKs (SWEET2), también reciben la pistola y su munición. Log autoridad `rule-equipment`, invitados `rx-equipment`: una entrega por evento, sin duplicar balas al equipar.
- [ ] Un jugador en F1 individual, tardío, con otros scripts o que abandonó no recibe equipo; desconectar/reconectar no vuelve a entregar. Repetir con un participante lejos/en otro interior.
- [ ] Armas dadas a NPC solo afectan a ese NPC. Con arma previa del mismo slot se conserva la sustitución/acumulación nativa de GiveWeapon; no se restaura al terminar.
- [ ] `mission-player-equipment=false` en autoridad o invitado conserva la conducta anterior. Scripts coop con equipo explícito por jugador no duplican entregas.

## Ryder: la escena de la pizzería espera a todos adentro (2026-11-08) — solo DLL
- [ ] **Pizzería de Ryder** (scripts originales): el host entra a la pizzería y el Jugador2 se queda afuera. El host compra la comida → la escena del robo **no arranca**; en el chat del host cada 5 s: "Esperando a que Jugador2 entre para seguir la mision". Cuando el Jugador2 entra, arranca la escena con los dos adentro. Log host: `rule-wait-place opcode=.. area=5 missing=..`.
- [ ] Que siga igual la salida de la peluquería (host sale primero → "Esperando a que X salga", log `rule-wait-interior`) y que el resto de Ryder no se trabe. Si alguna misión queda trabada con ese mensaje sin motivo, avisá cuál: apagar con `mission-wait-same-place = false` (cliente).

## Crash de sesión larga arreglado (2026-11-07, 22:28) — solo DLL
- [ ] **Sesión larga sin crash**: jugar una sesión larga (una hora o más, con misiones con muchos textos y teletransportes, ej. Drive-By): nadie debe crashear con write AV en `CoopAndreasSA.dll+0x14271A` (antes: `textParamCount` creía llegar a 18516 y el `strncpy_s` escribía fuera del buffer). Los textos de misión tienen que seguir llegando igual al invitado (no se perdió ningún envío: solo se arregla la fuga del contador). Si vuelve, dejar el `.log` y el `.dmp`.
> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`, quedaron así desde el 2026-10-25) → lo que corresponde probar ahora es la sección **"Scripts ORIGINALES del juego (fase 6)"**, de acá abajo. Las demás secciones son del **modo scripts coop**: para probarlas hay que volver con `MODO_SCRIPTS_COOP.bat`. Si el host y el invitado usan modos distintos, sale en rojo en el chat "X usa los scripts ORIGINALES/COOP y vos no" y la misión no lo espera ni le manda nada.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir. Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`); última depuración 2026-11-07 (borró lo probado el 2026-10-25, incluida la prueba grande de fase 6).

## Scripts ORIGINALES del juego (fase 6, 2026-10-25, noche) — MODO ACTUAL de los GTA
Con `MODO_SCRIPTS_ORIGINALES.bat` (en la carpeta del proyecto) los GTA de prueba usan el `main.scm` original del juego y el coop lo hace el C++. Las partidas van en otra carpeta (`UserFilesOriginal`): **empezar partida nueva**. Para volver: `MODO_SCRIPTS_COOP.bat` (tus partidas de siempre, intactas). Es la prueba grande: anotar todo lo raro.
> Ya probado OK en este modo (2026-10-25/11-07, queda en git): la intro y Big Smoke (bici propia por invitado, `rule-vehicle`), Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl, Ryder y Smoke: el invitado ve textos/blips/cilindros, aparece detrás del host en cinemáticas, los cilindros esperan a todos y la misión arranca solo con todos en el marcador.
- [ ] **Seguir la historia más adelante en coop** (después de las primeras misiones ya probadas): las misiones que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (teletransportes, log `rule-teleport`), y las misiones de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`).
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`).
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), puntaje VS del baile y el lowrider, recompensa de Vigilante nivel 12 para el invitado, el ícono de Big Smoke lo ve cada uno.

## Fase 4: reglas de misión en C++ (2026-10-25, noche) — modo scripts coop
Apagar: `mission-sync-rules = false` (vuelve a lo de los scripts). Solo en misiones de historia (las secundarias siguen como antes). No aplican en COPCAR, DRUGS1, INTRO1, INTRO2, SMOKE2, SWEET1, SWEET1B, SWEET2, SWEET3, SWEET4, TWAR7 (siguen como antes).
- [ ] **Esperar a todos en los cilindros rojos** (cambio de juego): en cualquier otra misión de historia en coop, el host llega a un cilindro rojo y la misión NO avanza hasta que el invitado también esté cerca (a pie o en auto, ~12 m o 3 veces el radio). En el chat del host sale "Esperando a X para seguir la misión" cada 5 s. Probar también que una misión que dice "te alejaste" no falle por esto. Log `rule-wait`.
- [ ] **Teletransporte al host**: cuando la misión mueve al host (al empezar/terminar una cinemática, al cambiar de lugar o meterlo en un auto), el invitado aparece detrás de él, mirando para el mismo lado y en el mismo interior. Probar una misión que entra a un interior (ej. una de las del casino, o Madd Dogg's). Log `rule-teleport`.

## Marcadores de inicio de misión (2026-10-25, noche) — modo scripts coop
- [ ] **Arrancar misiones de las otras cadenas en coop** (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie, etc.; Sweet sigue como siempre): en coop solo el host puede arrancarla, y solo con todos los de la misión a menos de 4 m de él en el marcador; si falta alguien, en el chat del host sale "Esperando a X en el marcador para empezar la misión". El invitado parado solo en el marcador no la arranca. En individual (F1) cada uno la arranca solo, como el juego. Si otro juega esa misión de historia, sale el cartel de bloqueo. Log `rule-start-wait`. Apagar: `mission-sync-rules = false`.

## Jugador congelado para el otro (2026-10-25, 16:30) — modo scripts coop
- [ ] Jugar misiones con cinemáticas y cámaras (Drive-Thru, Drive-By, etc.): ninguno de los dos queda "congelado" en la pantalla del otro. Antes, el Jugador2 dejaba de mandar todo y el Jugador1 lo veía quieto en el auto mientras él seguía jugando.
- Log de los dos: buscar `script-guard-broken` (dice qué comando escribió fuera de lugar: pasarle esa línea a Claude) y `net-auth-restored` (se recuperó solo). Si aparece cualquiera de las dos, avisar aunque el juego siga bien.

## Drive-By: textos del final (2026-10-25, 15:50) — modo scripts coop
- [ ] Drive-By: después de matar a los últimos Ballas del parque, en el Jugador2 el texto "llevá el auto a pintar" / "perdé a la policía" queda fijo en pantalla (no parpadea ni desaparece). Log J2: `rx-text op=00BB key=SWE4_12 time=1500`.

## Drive-Thru: invitado a pie en el Cluckin' Bell (2026-10-25, 15:20) — modo scripts coop
- [ ] Drive-Thru: Jugador1 sube al auto de Sweet; Jugador2 queda a pie → igual le aparece el cilindro rojo del Cluckin' Bell y el texto "andá al Cluckin' Bell". Jugador2 llega caminando al punto rojo, Jugador1 llega en el auto → la misión sigue (la escena del drive-thru).

## Peluquería: uno a la vez (2026-10-25, 15:00) — modo scripts coop
- [ ] Misión de Ryder (o cualquier peluquería): Jugador1 se sienta a cortarse el pelo; Jugador2 se para en el círculo rojo → no se sienta, en su chat sale "[Peluqueria] Silla ocupada: uno a la vez, espera tu turno". Cuando Jugador1 se levanta y sale del círculo, Jugador2 entra y se corta normal.
- Si los dos pisan el círculo a la vez, los dos esperan: que uno salga del círculo y el otro entra.
- Después de que los dos se corten, salir: la misión sigue a la pizzería como antes.

## FPS del Jugador2 en Big Smoke al subir a la bici (2026-10-25, 14:40) — modo scripts coop
- [ ] Big Smoke (INTRO2): Jugador1 se sube a su bici → el Jugador2 NO pierde FPS; los textos "subí a la bici"/"seguí a Smoke" aparecen y se borran igual que antes.
- Causa: la misión borra sus textos (`03D5 CLEAR_THIS_PRINT` INTRO2E/INTRO2G) cada frame y el host lo mandaba cada vez (17.000 en 2 min); el invitado lo procesaba y escribía una línea por cada uno en `CoopAndreas_mirror.log`. Ahora el host solo manda el borrado si salió algún texto desde el último borrado de esa clave.
- Log: en `GTA_JUGADOR2\CoopAndreas_mirror.log` tiene que haber pocas líneas `rx-text op=03D5`.
- [ ] Diálogos que aparecen y desaparecen: en Big Smoke (y en COPCAR, HOODS5, INTRO2, SMOKE2, SWEET1/1B/2/3/4, TWAR7) el Jugador2 ve los subtítulos completos y solo SU objetivo ("seguí a Sweet" cuando ÉL está lejos), no el del host. Causa: el host mandaba también su propio "seguí a Sweet"/"subí a la bici", que reemplaza el texto en pantalla. Ahora, si la misión ya manda ese texto a cada jugador (`Coop.*ForNetworkPlayer`), la copia del host no sale. Log del host: `tx-text ... dropped=per-player`.

## 0. Arreglos del 2026-10-25 (tarde) — modo scripts coop
- [ ] **Blips rojos y conos de los enemigos en el invitado**: (a) **Sweet's Girl** (HOODS5, blips por espejo): llegar a la casa de Seville con el invitado: los 5 Ballas tienen blip rojo en el radar y cono encima en las dos pantallas. Si en el invitado no aparecen, NO cerrar y avisar: ahora `CoopAndreas_mirror.log` guarda hasta 20000 líneas (antes 512 y se llenaba antes de la misión) y anota `rx-new handle=.. kind=.. form=..` por cada blip que llega. Si lo vio tu amigo, pedirle su `CoopAndreas_mirror.log`. (b) **Drive-By** (SWEET4, blips por jugador): los Ballas que aparecen en el camino tienen blip y cono en el invitado (antes el blip se mandaba en el mismo frame en que se creaba el ped, sin id de red, y se perdía).
- [ ] **Crash al guardar desde las copias de peds** (Jugador1 06:57): jugar un rato con muchos NPC del otro jugador cerca: no crashea. De paso la animación base de las copias ahora sí se aplica (antes la llamada iba a `CPed::Save`): mirar si los NPC del host ya no quedan duros o deslizándose en el invitado. Log `ped-base-anim`.
- [N] **NPC muertos en el invitado**: un NPC que mata el host (o muere en su juego) cae y queda tirado en el invitado, no parado. También si te alejás y volvés. Log `ped-remote-death` en `CoopAndreas_mirror.log`.
- [N] **Enemigos van por el invitado sin que los ataque**: en una misión con enemigos (Drive-By, Tagging Up Turf), el host lejos y el invitado se acerca (a menos de 25 m, a la vista): lo atacan solos. Con el host cerca siguen yendo por él. Log `hunter-engage`. Apagar: `mission-hunters = false`. > eliminar nomas, no importa por ahora

## 0b. Tanda del 2026-10-25 (mañana) — modo scripts coop
- [ ] **Pickups de misión**: en una misión coop con un pickup para agarrar (ej. la lata de spray de Tagging Up Turf, armas/salud que deja la misión), el invitado lo ve; si lo agarra él, la misión del host avanza igual que si lo hubiera agarrado el host, y desaparece para todos. Si lo agarra el host, desaparece para el invitado. Con F1 en individual el invitado no lo ve. Log: `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.

## 1. Nuevo del 2026-10-25 (antes de la tanda) — modo scripts coop
- [ ] **Blips por espejo** (en misiones que NO son COPCAR, DRUGS1, INTRO1, INTRO2, SMOKE2, SWEET1, SWEET1B, SWEET2, SWEET3, SWEET4, TWAR7; ej. Burning Desire, una secundaria coop): >a  probar a futuro
  - el invitado ve los mismos blips que el host (destino, enemigos, autos), sin repetidos;
  - el blip pasa a seguir al auto/ped cuando éste aparece cerca del invitado;
  - desaparecen al terminar o fallar la misión;
  - con F1 en individual el invitado no ve nada; al volver a coop los recupera;
  - en las 11 misiones de la lista, todo igual que antes.
  Log: líneas `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Vigilante de congelamientos**: solo si el juego se congela (no responde 15 s): tiene que aparecer `GTA_JUGADORx\CoopAndreas_crashes\hang_<fecha>.log`. Pasárselo a Claude.

## 2. Pendiente de antes (cualquier modo)
- [ ] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`).
- [ ] **Paramédico coop hasta el nivel 13**: la vida máxima sube también en el invitado (probar junto con el punto de pacientes).
- [ ] **Misiones coop de historia, una por una**: anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [I] **CJ de las cinemáticas**: el host ve el CJ estándar; el invitado sigue viendo el CJ del modo libre del host (causa sin encontrar). Es el punto 6 de la tanda: preguntar antes de retomar.
- [ ] **Crashes vigilados** (si vuelven, dejar `.log` y `.dmp`): recoger a Sweet y su chica (`local-player-ped-deleted`), pool de colisiones lleno (`colmodel-peak` en el log: si sube sin parar en una sesión larga, avisar), Drive-By al borrarse autos lejanos.

## 3. Crashes
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si se congela, el `hang_*.log` de la misma carpeta. Conocidos: sombras de estencil (parchado), partículas al cargar partida (parchado), peds sin animación (causa de fondo arreglada el 2026-10-25, parches de respaldo siguen).
