# TESTEAR_HOY — qué probar (actualizado 2026-11-08)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora
- [ ] **Paracaidas, animaciones (T22; compilacion local, SIN REVISAR / SIN PROBAR, no instalado)**: con 2 y luego 3-4 jugadores, mirar la copia al girar a ambos lados y frenar (S); comprobar apertura/aterrizaje sin reinicios continuos y cuadro final de animaciones sin loop. Si el juego elimina la asociacion, debe recuperarla. Repetir salto y comprobar limpieza tras muerte/respawn y desconexion; repetir con F1 individual y scripts originales/Coop. Log `CoopAndreas_*.log`.
- [ ] **La puerta no se cierra para el que sigue afuera**: en misiones donde el host entra a un interior y la puerta se cierra enseguida (CAT4, DESERT9, HEIST2, CASINO6), el invitado todavía puede entrar. Log `enex-keep-open`.

## Seguir la historia en scripts originales
> Ya probado OK: Big Smoke, Ryder, Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl y Smoke.
- [ ] **Misiones siguientes**: las que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (log `rule-teleport`) y las de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`). Paramédico hasta el nivel 13: la vida máxima sube también en el invitado.
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), puntaje VS del baile y el lowrider, el ícono de Big Smoke lo ve cada uno.

## A futuro
- [ ] **Vigilante nivel 12**: el invitado recibe la recompensa. Log `rule-oddjob-reward`.
- [ ] **Blips por espejo** en misiones fuera de las primeras (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; desaparecen al terminar o fallar; con F1 no los ve y al volver a coop los recupera. Log `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Pickups de misión** (armas/salud que deja la misión): el invitado los ve; si los agarra él, la misión del host avanza y desaparecen para todos. Log `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.
- [ ] Probar con 3–4 jugadores las reglas de misión (hasta ahora se probó con 2).

## Bugs conocidos
- [I] **CJ de las cinemáticas**: el host ve el CJ estándar; el invitado sigue viendo el CJ del modo libre del host (causa sin encontrar). Preguntar antes de retomar.
- [ ] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`).

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
