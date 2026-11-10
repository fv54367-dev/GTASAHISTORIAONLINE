# TESTEAR_HOY — qué probar (actualizado 2026-11-10)

> **Modo actual de los GTA: SCRIPTS ORIGINALES** (`vanilla-scripts=true`, partidas en `UserFilesOriginal`). Lo confirmado se **borra** de acá (queda en git y en los tags `probada-*`). Los crashes difíciles de repetir no se anotan: se arreglan cuando salen.
> `[x]` probado y funciona · `[N]` probado y no funciona · `[I]` funciona con cosas por corregir.

## Probar ahora

**Sync de NPC, tanda del 2026-11-10 (T49-T51)** — modo libre, dos jugadores cerca:
- [x] **1. Pelea cuerpo a cuerpo de NPC** (pegarle a un balla desde el host y mirar desde el invitado, y al revés): los dos ven la pose de pelea, los pasos adelante y atrás y los golpes; el NPC no se desliza.
- [x] **2. NPC en general**: caminar, correr, girar, agacharse, huir con las manos arriba: se ve igual en los dos. Anotar cualquier NPC que quede en pose rara (brazos abiertos) o que parpadee entre dos animaciones.
- [x] **3. Bomberos y ambulancias**: prender fuego un auto o dejar un muerto en la calle con los dos jugadores cerca: llega un solo camión o una sola ambulancia (log `emergency-skip` en el que no lo genera).
- [N] **4. Robo de vehículo entre jugadores**: el invitado le saca el auto al host y al revés: a la víctima la sacan por la puerta, cae y se levanta, sin saltos. Probar también de acompañante. (se tpean ahora afuera al jugador que lo quieren sacar del vehiculo)
- [ ] **5. Policías y peatones duplicados**: no hay arreglo todavía, solo registro. Jugar normal con estrellas; si ves duplicados, avisar y no cerrar los GTA (logs `dup-ped`, `dup-vehicle`, `cop-watch`). (sacar nomas, lo arreglaremos mucho mas a futuro)
- Si algo se ve peor que antes, apagar de a uno en `coopandreas.ini`: `npc-anim-mirror`, `emergency-dedupe`, `player-jack-native` (= false).

**Pendientes de antes**
- [ ] **La puerta no se cierra para el que sigue afuera**: en misiones donde el host entra a un interior y la puerta se cierra enseguida (CAT4, DESERT9, HEIST2, CASINO6), el invitado todavía puede entrar. Log `enex-keep-open`.
- [ ] **Vigilante en coop (T19)**: el premio nativo del que hace la misión (p. ej. +50 de chaleco con 055F) les llega también a los incluidos, una vez por misión (log `rule-oddjob-reward`; requiere `coop-side-missions=true`).
- [ ] **Cazadores apagados por defecto (T17)**: en una misión con enemigos, los enemigos ya no atacan "de la nada" a los invitados por defecto; con `mission-hunters = true` en el ini vuelven (antes venía prendido). (sacar ya de aca) 

- [ ] **Trenes T62 (sin instalar)**: con dos clientes y `train-sync=true`, ver el mismo tren completo y subir/bajar; conectar al invitado con el tren ya circulando. Al borrar/descarrilar no quedan ocupantes ni referencias al techo; si vuelve a los rieles se reconstruye. Con `train-sync=false` en ambos, cada juego conserva sus randoms y los blips siguen por posición. El invitado todavía no conduce.

## Seguir la historia en scripts originales
> Ya probado OK: Big Smoke, Ryder, Sweet & Kendl, Tagging Up Turf, Cleaning the Hood, Drive-Thru, Nines and AKs, Drive-By, Sweet's Girl y Smoke.
- [ ] **Misiones siguientes**: las que entran a interiores (casino, Madd Dogg's), las que mueven al host en medio (log `rule-teleport`) y las de las otras cadenas (Smoke, Ryder, OG Loc, Tenpenny, Catalina, Truth, Woozie): arrancan solo con todos en el marcador (log `rule-start-wait`). Anotar cuáles funcionan en `docs/MISIONES_MODO.md`; las que fallen, con `.log`/`.dmp` y qué pasó.
- [ ] **Secundarias en coop**: Paramédico, Vigilante, Bombero, Mensajero (BMX en Los Santos): sale la oferta coop/individual como siempre (log `side-hold` / `side-release`); en coop el invitado juega; en el Mensajero el invitado ve los checkpoints de carrera (log `rx-race-checkpoint`). Paramédico hasta el nivel 13: la vida máxima sube también en el invitado.
- [ ] **Falta en este modo** (conocido, no anotar como bug): textos que solo veía el invitado ("subí al auto"), el ícono de Big Smoke lo ve cada uno.

## A futuro
- [ ] **Blips por espejo** en misiones fuera de las primeras (ej. Burning Desire): el invitado ve los mismos blips que el host, sin repetidos; desaparecen al terminar o fallar; con F1 no los ve y al volver a coop los recupera. Log `blips` en `CoopAndreas_mirror.log`. Apagar: `mirror-blips = false`.
- [ ] **Pickups de misión** (armas/salud que deja la misión): el invitado los ve; si los agarra él, la misión del host avanza y desaparecen para todos. Log `pickups own/copy/collected/collected-by-guest`. Apagar: `mirror-pickups = false`.

## Bugs conocidos
- [x] **Drive-By, subtítulos que aparecen y desaparecen** en el invitado: causa sin encontrar; si pasa, NO cerrar los GTA y avisar (logs `rx-text`, `rx-message`, `table-load`). (solucionado, quitar ya de aca)

## Crashes y congelamientos
- Si crashea, dejar el `.log` y el `.dmp` de `GTA_JUGADORx\CoopAndreas_crashes`. Si el juego no responde 15 s, queda un `hang_*.log` en la misma carpeta: pasárselo a Claude.
- Las watches corren solas (`eventpool-peak`, `event-pool-full`, `colmodel-peak` en `CoopAndreas_mirror.log`): **no hay que provocar nada ni probar crashes de sesión larga a propósito** (decisión del dueño). Si aparecen en una sesión normal, guardar los logs y pasárselos a la IA.


## T59 - voz por cercanía (SIN PROBAR / SIN INSTALAR)
- Dos clientes cooperativos: mantener F4 y comprobar voz y nombre en pantalla; soltar cierra micrófono. Alejarse: volumen baja linealmente hasta silencio a 50 m. Cambiar `voice-range` del servidor y reiniciarlo para verificar el límite nuevo.
- Tres/cuatro jugadores hablando juntos: se mezclan sin colas crecientes. Probar pérdida de paquetes: las siguientes tramas deben seguir decodificando.
- Otra área/interior, distancia mayor al rango, F1 individual, muerte o desconexión: no escuchar voz de ese jugador; al reconectar funciona de nuevo. Interiores con el mismo código de área siguen la identificación del juego.
- F1 -> silenciar a todos: silencio inmediato y micrófono cerrado. Reactivar y probar. Cliente `voice-chat=false` y servidor `voice-chat=false`, por separado (reiniciar): ni captura ni envío de voz; el resto funciona.
- Mantener F4, alt-tab, soltar afuera y volver; también pausa/chat/F1/F8: micrófono cerrado, sin audio viejo al volver. Sin micrófono/permisos: un aviso en chat, sin crash.
- Pendiente revisión de Claude y prueba real de calidad/latencia con Windows/3-4 micrófonos. Compilar no valida audio.

## T61 - conexion sin VPN (SIN INSTALAR / SIN PROBAR EN RED REAL)
- [ ] Router con UPnP: server con `upnp=true`, `test-commands=false`, puerto normal libre. Ver lease y codigo; otro jugador fuera de la LAN entra pegandolo en `IP / code` y luego desde `ip` del ini. Probar 3-4 clientes, y comprobar que puerto del codigo prevalece sobre `port`.
- [ ] Probar IPv4 y IPv4:puerto, codigo en minusculas, copiar/pegar y editar/borrar letras y guiones. Rechazar codigo largo/invalido/puerto 0 sin conectar. Comprobar menu con 32 caracteres.
- [ ] Router sin UPnP, lease permanente solamente, puerto ya mapeado por otro proceso, CGNAT/doble NAT: aviso claro y VPN/IP sigue funcionando; no reemplaza reglas existentes.
- [ ] Dos servers con puertos distintos: cada uno crea/renueva/borra solo su regla. Con `upnp=false`, `test-commands=true`, 6799 o 6800 no hace descubrimiento ni mapping.
- [ ] Cerrar con Ctrl+C y cerrar consola: desaparece su regla. Forzar crash y verificar expiracion en <=3600 s; dejar vivo >30 min para verificar renovacion. Comprobar que una regla reemplazada por otro programa no se renueve ni borre.
- Prueba automatica del codec: `tools/tests/connection_code.cpp`, compilar con MSVC /EHsc /std:c++17 /Ishared; ejecutada: PASS (9999 roundtrips y entradas malformadas). No se ejecuto testbot contra server ni se abrieron puertos reales.
