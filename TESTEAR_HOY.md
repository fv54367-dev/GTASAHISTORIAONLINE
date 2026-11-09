# TESTEAR_HOY — qué probar (actualizado 2026-11-08)

- [ ] **T27**: en Cleaning the Hood, invitado golpea/dispara/apunta a Ryder: sin dano ni enojo; host conserva efecto original. Verificar enemigos SWEET1B, calle, F1 individual, 3-4 jugadores y traspaso de IA; `mission-ally-no-guest-damage=false` restaura lo anterior; log `rule-ally-protected` cada 5 s maximo.

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora
- [ ] **T34 (sin instalar)**: disparar a autos a pie y desde el propio auto con 2-4 jugadores/F1; sin empuje remoto, dano/gomas/efectos y NPC intactos; comparar `remote-bullet-no-force=false` en todos y log `bullet-force-cancelled` (dv >0.05, cada 2 s maximo).
- [ ] **T33 (sin instalar)**: Nines and AKs con residuo >=9000 termina con 60 balas en host e invitados (2-4); practica 10/30000 intacta, log `rule-ammo-repair`; control con `mission-nines-ammo-repair=false`, F1 individual y abandono.
- [ ] **Claxon remoto (Lyrax7z, 2026-11-09)**: usar ACTUALIZAR_PR_CLAXON.bat en ambos equipos: candidato 2026-11-09.2, protocolo 0.4.19-alpha; invitados conduciendo autos normales cerca del host, toques cortos y mantener 3 s/soltar (debe parar); invertir host/invitado y repetir con 3-4 jugadores. Probar cambios de conductor, muerte/desconexion, salir del auto, F1 individual, otra area/lejos, moto, sirena y lowrider. Motor y radio deben conservarse. Comparar con `[config] remote-horn-sync=false` en el receptor, reiniciando el juego. Compilado; SIN REVISAR / SIN PROBAR.
- **T30 (no implementado; sin cambio nuevo para probar)**: sigue pendiente aceptar el auto del invitado en Sweet's Girl; antes de implementar, resolver 3-4 participantes + Sweet/Kendl y traspaso del conductor. Futura prueba: auto de 2/3 plazas de pasajeros, asientos 0/1 ocupados, excedentes, F1, distancia/area, muerte/desconexion e interruptor apagado.
- [ ] **T31 (diagnostico, sin instalar)**: invitado F1 individual intenta historia y Cesar con contador propio 6, en coop e individual; conservar solo-launch (script/counter/onmission/authority/individual/opcode/state) antes/durante/despues, tambien con host en mision; aviso unico de Cesar y bloqueo hasta que otro termine, con 2-4 jugadores. No se afirma corregido.
- [ ] **T28 (sin instalar)**: Cleaning the Hood, host sale con Ryder e invitado queda adentro: Ryder aparece afuera y el invitado puede salir (`mission-interior-safety=true`). Repetir entrada/salida con 3-4 jugadores; comprobar F1 individual, muerte/desconexion, ped en auto, y `mission-ally-follow-area=false`; log `rule-ally-follow-area`, maximo un warp por ped/transicion.
- [ ] **T29, Sweet's Girl (sin instalar)**: con 2-4 participantes, invitado llega primero a la zona de enemigos y los activa con host lejos; excluir F1 individual, muerto, desconectado y otra area. Control `mission-any-player-trigger=false`; log `rule-any-player-trigger`; otras condiciones y esperas intactas.
- [ ] **T32, Drive-By (sin instalar)**: con 2-4 jugadores, al quitarse estrellas no aparecen los cilindros grandes de los dos talleres; marcador de 4 m y LOCATE intactos. Control: F1 individual, desconexion y mission-sync-rules=false.
- [ ] **T26, disparos desde auto (sin instalar)**: con 2-4 jugadores, distintas armas/angulos y posiciones desfasadas, comprobar que los autos no salen volando ni giran; comprobar impactos normales en peds y vehiculos, tambien con F1 individual.
- [ ] **T25, Nines and AKs (sin instalar)**: con 2-4 participantes, al final la pistola del invitado recibe el ajuste del host (log `rx-equipment setAmmo=1`); comprobar cero balas, arma ausente/otra en el mismo slot, F1 individual, abandono y `mission-player-equipment=false`.
- [ ] **T24, Drive-Thru (sin instalar)**: invitado llega con auto de misión y host lejos: espera; host cerca y tercer/cuarto participante lejos: sigue esperando incluso sin esfera (`rule-wait-host-guest-car` / `rule-wait`); juntos avanza. Control: F1 individual, host pasajero, radio >20 e interruptor `mission-any-player-in-car=false` conservan comportamiento anterior.
- [ ] **Drive-By**: invitado llega primero en el auto al marcador y espera al host; al acercarse a pie u otro auto avanza. Log `rule-wait-host-guest-car`.
- [ ] **La puerta no se cierra para el que sigue afuera**: en misiones donde el host entra a un interior y la puerta se cierra enseguida (CAT4, DESERT9, HEIST2, CASINO6), el invitado todavía puede entrar. Log `enex-keep-open`.
- [ ] **Vigilante en coop (T19)**: el premio nativo del que hace la misión (p. ej. +50 de chaleco con 055F) les llega también a los incluidos, una vez por misión (log `rule-oddjob-reward`; requiere `coop-side-missions=true`).
- [ ] **Cazadores apagados por defecto (T17)**: en una misión con enemigos, los enemigos ya no atacan "de la nada" a los invitados por defecto; con `mission-hunters = true` en el ini vuelven (antes venía prendido).

## Seguir la historia en scripts originales
> Ya probado OK: Big Smoke, Ryder, Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl y Smoke.
- [ ] **Misiones siguientes**: las que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (log `rule-teleport`) y las de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`). Paramédico hasta el nivel 13: la vida máxima sube también en el invitado.
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), el ícono de Big Smoke lo ve cada uno.

## A futuro
- [ ] **Blips por espejo** en misiones fuera de las primeras (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; desaparecen al terminar o fallar; con F1 no los ve y al volver a coop los recupera. Log `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Pickups de misión** (armas/salud que deja la misión): el invitado los ve; si los agarra él, la misión del host avanza y desaparecen para todos. Log `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.

## Bugs conocidos
- [I] **CJ de las cinemáticas**: el host ve el CJ estándar; el invitado sigue viendo el CJ del modo libre del host (causa sin encontrar). Preguntar antes de retomar.
- [x] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`). (solucionado)

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
- Las watches corren solas (`eventpool-peak`, `event-pool-full`, `colmodel-peak` en `CoopAndreas_mirror.log`): **no hay que provocar nada ni probar crashes de sesión larga a propósito** (decisión del dueño). Si aparecen en una sesión normal, guardar los logs y pasárselos a la IA.

- T35: OG Loc coop con 1/2/3 invitados: aparecen 1/1/2 motos al salir a perseguir a Freddy, visibles entre clientes; subir y terminar limpia blip/copia; repetir, F1 individual y mission-og-loc-bikes=false.

- [ ] **T36 (sin instalar)**: Cleaning the Hood, Ryder entra y sale con el host; repetir con 2-4 jugadores, F1 y mission-ally-follow-area=false; si sale del grupo en una escena no moverlo; conservar logs change/warp.

- T37/T38 (sin instalar): Drive-Thru con 2-4 jugadores: tras Cluckin Bell (tambien salteando/repetiendo escena), un solo auto para invitados, mismo modelo/colores, blip en todos, a <=12 m atras/al costado del host ya girado a 267.3, tres suelos parejos, sin pared ni colisiones y >10 m del enemigo; log con posicion o cars=0 reason=no-spot si no hay lugar seguro; al terminar se libera; mission-drive-thru-guest-car=false conserva lo anterior.
