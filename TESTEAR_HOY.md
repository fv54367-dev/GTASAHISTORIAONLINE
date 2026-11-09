# TESTEAR_HOY — qué probar (actualizado 2026-11-09)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora (build 2026-11-09.4, protocolo 0.4.20-alpha)

**Cleaning the Hood**
1. El host sale del interior: la puerta sigue abierta y pueden volver a entrar él y los invitados.

**Drive-Thru**
1. Después del Cluckin' Bell los invitados se suben solos al auto (el primero maneja).

**Nines and AKs**
1. Al volver de Emmet los invitados se suben solos de pasajeros.

**OG Loc**
1. La moto del invitado sale derecha, como la del host, y se sube solo cuando el host ya está en la suya.
2. Después de sacar a OG Loc de la prisión aparece un auto y los invitados se suben solos.

**Tiros**
1. Un jugador quieto en un auto y otro le dispara: el auto no se mueve en ninguna de las dos pantallas.

**Invitado solo (punto 8)**
1. Invitado en F1 entra al marcador de Sweet: arranca la misión siguiente de Sweet.
2. Con Sweet en Cesar Vialpando: el invitado la inicia solo, en coop o en F1, y le avisa que es individual.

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

