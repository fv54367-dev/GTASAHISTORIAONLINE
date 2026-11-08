# TESTEAR_HOY — qué probar (actualizado 2026-11-08)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Todo lo de acá se prueba en ese modo. Si el host y el invitado usan modos distintos, sale en rojo en el chat "X usa los scripts ORIGINALES/COOP y vos no" y la misión no lo espera ni le manda nada.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir. Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Última depuración 2026-11-08: se sacaron las pruebas del modo scripts coop ya cubiertas por lo jugado en scripts originales.

## Tanda 2026-11-08b: objetos, auto de los Ballas, subir y bajar de autos — **0.4.17: el amigo tiene que actualizar** (cambia el protocolo)
Scripts originales, 2 jugadores (con 3 mejor). Log del host: `CoopAndreas_*.log`. Cada punto tiene interruptor en el `coopandreas.ini` (ver `INTERRUPTORES.md`).
- [ ] **Spray en Tagging Up Turf** (y armas que da la misión): cuando el host recibe el spray, el invitado también lo recibe y lo tiene en la mano; puede grafitear. Con la pistola de Nines and AKs igual. Log host `rule-equipment`, invitado `rx-equipment`. Apagar: `mission-player-equipment = false`.
- [ ] **Auto de los Ballas en Big Smoke** (el Voodoo violeta): mientras el invitado está cerca (menos de 120 m) ya no se teletransporta detrás del host. Si los dos se alejan mucho de él, el juego lo vuelve a acercar como siempre. Log host `rule-on-screen`. Apagar: `mission-shared-on-screen = false`.
- [ ] **Subir al auto con un NPC**: sin espera fija cuando el host y el NPC ya están sentados; solo espera al NPC que aún está subiendo, hasta 3 s desde que subió el host. Cerca (menos de 25 m), el invitado sube caminando; lejos no se teletransporta y recibe copia con blip solo si ya no queda lugar tras repartir a los cercanos. Probar Nines and AKs y Drive-Thru, también con 3–4 jugadores y uno lejos primero en la lista. Quien ya está en otro auto, muerto, en individual, otra área o fuera de la misión no recibe orden. Si el auto no llega en 1,5 s o se ocupa el asiento, no hay warp ni copia de respaldo. Auto sin NPC: nada. Log host `rule-boarding ... walk= ... copies= ... far=`, invitado `rx-boarding walk=1 seat=...`. Apagar: `mission-scripted-boarding = false`.
- [ ] **Bajar en las escenas**: cuando la escena baja al host del auto (Sweet & Kendl, Ryder, Drive-Thru), el invitado también se baja del suyo. Log host `rule-scripted-exit`, invitado `rx-scripted-exit`. Apagar: `mission-scripted-exit = false`.
- [ ] Con un jugador en individual (F1) nada de esto le pasa a él.
- [ ] **Puerta doble en la escena de Drive-Thru**: al llegar a la escena del principio, no saltearla ni cerrar los GTA y avisar a Claude para leer los dos juegos en vivo.

## Ryder: la escena de la pizzería espera a todos adentro (2026-11-08) — solo DLL
- [ ] **Pizzería de Ryder**: el host entra a la pizzería y el Jugador2 se queda afuera. El host compra la comida → la escena del robo **no arranca**; en el chat del host cada 5 s: "Esperando a que Jugador2 entre para seguir la mision". Cuando el Jugador2 entra, arranca la escena con los dos adentro. Log host: `rule-wait-place opcode=.. area=5 missing=..`.
- [ ] Que siga igual la salida de la peluquería (host sale primero → "Esperando a que X salga", log `rule-wait-interior`) y que el resto de Ryder no se trabe. Si alguna misión queda trabada con ese mensaje sin motivo, avisá cuál: apagar con `mission-wait-same-place = false` (cliente).

## Tanda 2026-11-08c: bugs de la prueba del 2026-11-08 (scripts originales)
- **T7 compilada, SIN REVISAR / SIN PROBAR, sin instalar**: en las dos pruebas de Cleaning the Hood de abajo, verificar log invitado `interior-mission-ped-keep` (`suppressed=1` indica recuperación). Repetir con 3–4 jugadores, uno en F1 individual, abandono y otro modo de scripts: los excluidos no ganan la nueva excepción de peds.
- [ ] **T7 cierre pendiente**: host sale primero; recibir varios cierres mientras el invitado espera adentro no le impide salir. Al exterior aplica el último estado; otras puertas y flags siguen sincronizados. Caída/desconexión y reconexión no aplican pendientes de la sesión anterior. Comparar ambos bugs con `mission-interior-safety=false`.

- [ ] **Salir de la peluquería, primero el invitado y después el host**: la escena se ve bien y el invitado no queda cayendo al vacío. Log invitado `teleport-area`.
- [ ] **Silla de la peluquería, uno a la vez**: con uno sentado, el otro se para en el círculo y no se sienta; en su chat sale que espere el turno. Cuando el primero se va, entra el segundo. Apagar: `mission-shop-one-at-a-time = false`.
- [ ] **Cleaning the Hood (casa de los Ballas), invitado entra primero**: después de la mini escena el invitado ve a los Ballas y puede pelear.
- [ ] **Cleaning the Hood, host sale primero**: el invitado que quedó adentro puede salir por la puerta aunque el marcador ya se haya apagado para el host.
- [ ] **T12 auto de Ryder, SIN REVISAR / SIN PROBAR, sin instalar**: el invitado maneja el Picador con Ryder; host a pie cerca, llegar a peluqueria y al marcador final sin que el host suba. Repetir con 3-4 jugadores y uno lejos: conservar las esperas de los marcadores. El log del host debe admitir `opcode=0448`.
- [ ] **T12 limites y limpieza**: despues de consultar el auto concreto, probar LOCATE ANY_MEANS y areas 2D/3D (esquinas invertidas, borde, radios X/Y distintos), parado/en movimiento. Sin consulta previa a ese auto no cambia el resultado; ON_FOOT sigue pidiendo al host a pie. Si el invitado baja antes de llegar, muere, pasa a individual o se desconecta, no cumple el marcador. Otra area, tardios y otros scripts no cuentan; repetir scripts Coop y con `mission-any-player-in-car=false`. Las misiones excluidas en la tanda siguen necesitando al host.
- [ ] **Auto de Ryder**: si el invitado sube al auto de la misión y el host no, la misión avanza igual. Vale para autos de misión en general. Apagar: `mission-any-player-in-car = false`.
- [ ] **T8, sin instalar / SIN REVISAR**: probar con 3–4 jugadores; el auto concreto ocupado por un invitado avanza el objetivo, su copia estacionada no. LOCATE en auto respeta radios X/Y/Z y STOPPED no acepta movimiento; los marcadores siguen esperando a los demás. Al bajar el último participante, morir, abandonar, F1, desconectarse o cambiar de misión no queda un auto recordado. Individual, tardío, otro modo de scripts y otra área no cuentan. Comparar con interruptor apagado; repetir scripts Coop. CAT4/GARAG1/GUNS1/MANSIO2/RYDER2/SYN1/SYN2 conservan requisito de host por consultas a su auto.
- [ ] **T9 Paracaidas, compilado sin instalar / SIN REVISAR / SIN PROBAR**: al abrirlo, los demas te ven bajar y girar con el paracaidas hasta el suelo. Repetir saltos y aterrizajes; morir, desconectarse y reaparecer en el aire no deja objetos ni crashes. Probar con 3-4 jugadores, F1 individual, scripts originales y Coop.
- [ ] **T10 Trucos, compilado sin instalar / SIN REVISAR / SIN PROBAR**: teclear ZEIIVG en uno y YLTEICZ casi a la vez en otro: ambos estados llegan; repetir con 3-4 jugadores y F1 individual. Alternar BGLUAWML/FOOOXFT/BAGOWPG y LLQPFBN/IOWDLAC: sin ecos ni divergencias. Conectar un tercero con temas activos y otros desactivados; conservar el estado completo. Repetir con scripts originales y Coop, desconexion/reconexion y dos activaciones rapidas en frames distintos.
- [ ] **T10 F8**: spawn en exterior crea el vehiculo; en interior o si el juego rechaza el spawn hay aviso. Hotring crea un Hotring. Reparar a pie avisa; dentro repara. Gordo/flaco/musculo conduciendo avisan que las estadisticas cambiaron y se debe repetir a pie para ver el aspecto. Vida/dinero/estrellas/armas siguen personales. Clima F8 del host se replica; tecleado en invitado lo vuelve a imponer el host en hasta 2 s. Si falla otro: anotar boton/codigo exacto, quien lo activo/quien no lo vio, pantalla, vehiculo/interior y aviso/efecto observado (el cartel nativo aparece antes de ejecutar y no prueba exito).
- [ ] **T11 subida caminando, SIN REVISAR / SIN PROBAR, sin instalar**: alejar o borrar el auto durante la subida cancela solo la tarea de pasajero activa; una tarea que la reemplazo no se borra. Orden de bajar o ClearPendingBoarding mientras camina cancela la tarea nativa. Probar muerte, F1 individual, desconexion, 3-4 jugadores, interiores y scripts originales/Coop; esperar mas de 12 s y comprobar que no borra tareas posteriores. Comparar con mission-scripted-boarding=false. Los tiempos de subida usan el reloj del juego.

## Crash de sesión larga arreglado (2026-11-07, 22:28) — solo DLL
- [ ] **Sesión larga sin crash**: jugar una hora o más, con misiones con muchos textos y teletransportes (ej. Drive-By): nadie debe crashear con write AV en `CoopAndreasSA.dll+0x14271A`. Los textos de misión tienen que seguir llegando igual al invitado. Si vuelve, dejar el `.log` y el `.dmp`.

## Seguir la historia en scripts originales
> Ya probado OK (2026-10-25/11-07, queda en git): la intro y Big Smoke (bici propia por invitado, `rule-vehicle`), Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl, Ryder y Smoke: el invitado ve textos/blips/cilindros, aparece detrás del host en cinemáticas, los cilindros esperan a todos y la misión arranca solo con todos en el marcador.
- [ ] **Misiones siguientes**: las que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (log `rule-teleport`) y las de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`). Paramédico hasta el nivel 13: la vida máxima sube también en el invitado.
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), puntaje VS del baile y el lowrider, recompensa de Vigilante nivel 12 para el invitado, el ícono de Big Smoke lo ve cada uno.

## A futuro
- [ ] **Blips por espejo** en misiones fuera de las primeras (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; desaparecen al terminar o fallar; con F1 no los ve y al volver a coop los recupera. Log `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Pickups de misión** (armas/salud que deja la misión): el invitado los ve; si los agarra él, la misión del host avanza y desaparecen para todos. Log `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.

## Bugs conocidos
- [I] **CJ de las cinemáticas**: el host ve el CJ estándar; el invitado sigue viendo el CJ del modo libre del host (causa sin encontrar). Preguntar antes de retomar.
- [ ] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`).

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
- Vigilados (si vuelven, avisar): recoger a Sweet y su chica (`local-player-ped-deleted`), pool de colisiones lleno (`colmodel-peak` en el log, si sube sin parar en una sesión larga), Drive-By al borrarse autos lejanos, guardar con muchos NPC del otro jugador cerca.
- Un jugador congelado en la pantalla del otro: buscar `script-guard-broken` o `net-auth-restored` en los logs de los dos y pasarle la línea a Claude.
- Conocidos: sombras de estencil (parchado), partículas al cargar partida (parchado), peds sin animación (causa de fondo arreglada el 2026-10-25, parches de respaldo siguen).

## T5: área del teletransporte (SIN REVISAR / SIN PROBAR)
- [ ] Ryder: invitado sale primero de peluquería/pizzería; host sale después. Invitado permanece afuera, sin caer. Log `teleport-area from=... to=... source=packet` cuando cambia el área.
- [ ] Transición de área tardía: a los 1200 ms corrige una sola vez y vuelve al destino recibido si el ped de la autoridad indica otra área; log `source=recheck`. Sin diferencia no vuelve a mover.
- [ ] Repetir con 3–4 jugadores, F1 individual/otro modo de scripts, muerte/arresto, abandono, desconexión y fin de misión dentro de esos 1200 ms: ningún traslado pendiente posterior. Otro teleport reemplaza al anterior; subir a un auto cancela el recheck.
- [ ] `mission-sync-rules=false`: sin recheck tardío; los teleports Coop existentes conservan el área explícita del paquete. Probar scripts originales y Coop; cliente/server deben recompilarse juntos (paquete cambiado, versión retenida por tanda c).


## T6: silla de peluqueria (SIN REVISAR / SIN PROBAR)
- [ ] Scripts originales: uno sentado y otro en el marcador espera; un solo aviso por espera y log `rule-shop-wait`. Al salir el primero, el segundo puede sentarse.
- [ ] Ambos llegan juntos: ambos esperan; uno se aparta y el otro puede entrar. Salir del marcador y volver permite un nuevo aviso.
- [ ] Repetir con 3-4 jugadores y uno individual F1 (tambien ocupa); muerto/desconectado libera, otra area conocida o lejos no bloquea. Se conserva la regla Coop para area remota 0 aun desconocida.
- [ ] `mission-shop-one-at-a-time=false`: comportamiento anterior; `vanilla-scripts=false`: bloqueo del SCM Coop sin duplicar mensajes. Con vanilla=true y mission-sync-rules=false, la silla sigue protegida por su interruptor propio.
