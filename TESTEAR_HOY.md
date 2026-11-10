# TESTEAR_HOY — qué probar (actualizado 2026-11-10)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora

**Sync visual de NPC (T47, `npc-aim-sync`)** — en modo libre, con ballas o policías armados:
- [ ] **1. El NPC que le dispara al invitado**: el invitado lo ve apuntar con el brazo estirado y hacer la animación de cada tiro (antes se veía quieto, solo con el fogonazo). Mirarlo también cuando le dispara al host.
- [ ] **2. Deja de disparar**: baja el arma y vuelve a caminar o correr normal, sin quedar con el brazo estirado.
- [ ] **3. El daño sigue igual**: al invitado le baja la vida cuando el host ve que le pegan, y no le pegan tiros de más.
- Si algo falla: no cerrar los GTA y avisar. Apagar: `npc-aim-sync = false` en el que lo ve mal.

**CJ propio en las cinemáticas (T48)** — antes las cinemáticas cruzaban los CJ (el invitado veía el del host, ropa bugeada, cuerpo deforme):
- [ ] **1. Caso básico**: entran los dos y arrancan una misión con cinemática: cada uno ve SU propio CJ con SU ropa y SU cuerpo (el host ya no tiene que ver el CJ estándar).
- [ ] **2. El caso gatillo**: el host se compra ropa llamativa y el INVITADO arranca una cinemática enseguida: el invitado tiene que ver su propio CJ, no la ropa nueva del host (esto reproducía el bug).
- [ ] **3. El buzo**: en la misión del traje de buzo se ve "grande" en ambas pantallas, sin cuerpo flaco ni deformaciones.
- Si algo falla: no cerrar los GTA y avisar.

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
- [x] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`). (solucionado)

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
- Las watches corren solas (`eventpool-peak`, `event-pool-full`, `colmodel-peak` en `CoopAndreas_mirror.log`): **no hay que provocar nada ni probar crashes de sesión larga a propósito** (decisión del dueño). Si aparecen en una sesión normal, guardar los logs y pasárselos a la IA.

