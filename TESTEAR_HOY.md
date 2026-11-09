# TESTEAR_HOY — qué probar (actualizado 2026-11-09)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora (build 2026-11-09.3)

**Cleaning the Hood**
- T39 (sin instalar): entrar a LACRAK, salir esperando invitados y comprobar que todos pueden volver a entrar; repetir con mission-hood-door-open=false para comparar.
1. Ryder sale del interior con el host.

**Drive-Thru**
- T40 (sin instalar): tras Cluckin' Bell, auto en suelo firme y orientado como el del host; 1-3 invitados suben solos, primero conductor y resto pasajeros.

**Nines and AKs**
1. Al terminar, host e invitado quedan con balas normales (60 si venían con casi infinitas).

**OG Loc**
- T40 (sin instalar): escena y salteo de prision dan un auto compartido con subida automatica; al perseguir a Freddy, motos orientadas igual al host (una cada dos invitados), suben solos cuando el host monta.

**En general**
- T42 (sin instalar): disparar a un auto con otro jugador de conductor o pasajero; comprobar que no se mueve en la pantalla del tirador y aparece bullet-force-cancelled; comparar con auto vacio/NPC y remote-bullet-no-force=false.
1. Disparar desde un auto o a un auto ajeno: el auto no se mueve ni sale volando.

**Pendientes de antes**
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


- T41: Nines and AKs, volver de Emmet con invitado a >=25 m: debe subir de pasajero sin quitar asiento a Smoke; probar 3-4 jugadores, cercano y mission-nines-far-boarding=false (comportamiento anterior).

- T43: invitado sin hilo SWEET, host en Cesar: revisar guest-launcher, iniciar solo en F1 y Cesar; en coop normal solo inicia el host; comprobar sin blips duplicados, con progreso adelantado y guest-story-launchers=false.
