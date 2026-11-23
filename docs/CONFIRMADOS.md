# CONFIRMADOS — historial de pruebas que anduvieron

Registro de lo que el usuario confirmó **en juego** y por eso sale de la lista activa
([TESTEAR_HOY.md](../TESTEAR_HOY.md)). Es la evidencia que pide `AGENTS.md` > Pruebas en juego: antes de retirar un
`[x]` de la lista activa, la confirmación queda acá en un commit de documentación en la rama donde se sigue.

- Si algo de esta lista vuelve a fallar, **no** se borra de acá: se anota un `[N]`/`[I]` nuevo en `TESTEAR_HOY.md`
  con el build y el síntoma (regla: para reabrir hace falta un reporte nuevo o un cambio que afecte ese caso).
- Fechas = día en que el usuario confirmó. Los tags `probada-AAAA-MM-DD` identifican el build probado.
- Las condiciones y el detalle técnico de cada arreglo siguen en [ESTADO.md](../ESTADO.md) y en
  [docs/MISIONES_HECHAS.md](MISIONES_HECHAS.md); acá queda el registro de «esto funciona» con su fecha.

## 2026-11-22 — Caminata de CJ en escenas guionadas

El dueño confirmó en juego que el CJ remoto dejó de deslizarse rígido al caminar o trotar en la escena probada. Build `local-0e84b13c`, rama `tanda/2026-11-22-cj-escenas`.

## Retirados de la lista activa el 2026-11-21 — Catalyst (prueba de 2 jugadores)

Confirmación verbal del dueño al terminar la prueba: «funciona bastante bien». Sin observaciones sobre estos puntos
(el único defecto que reportó esa sesión fue la cámara, que era nuestra: ver ESTADO > Cámara del invitado que conduce;
arreglado en `7cbda26` y pendiente de retest).

- El **Grove que manejaba** el Picador de Ryder ya no está adentro (ni en el host ni en el invitado): arriba del Picador va
  Ryder solo, y al invitado se lo ve **atrapar** las cajas (no parado saludando). Commits `4069364` + `18f9677`,
  interruptores `mission-catalyst-ryder-car` y `npc-anim-attached`.
- El invitado queda **al volante** del Picador de Ryder solo, sin subirse a mano, con Ryder atrapando mientras el auto se
  mueve (`catalyst-ryder-car boarding` / `state driver=guest`). Commit `4069364`.
- Las cajas que el host tira y las 3 que van sobre el vagón se ven **fluidas** en el invitado, sin saltos. Commit `4261d7c`,
  interruptor `object-state-smooth`.

## Retirados de la lista activa el 2026-11-20

### Big Smoke  (2)

- Salida de casa (cinemática): el CJ invitado sube a un asiento de pasajero libre, casi a la vez que el CJ original, sin quedar al lado del auto.. PENDIENTE aparte: con 3-4 jugadores los sobrantes todavía se ven de pie (falta ocultarlos). — *confirmado 19-11*
- (`intro-follow-host`) Al terminar, al invitado se le va el ícono de CJ y el marcador rojo sobre CJ (y le aparece el de Ryder).

### Ryder  (5)

- *(nuevo 18-11)* Pizzería Well Stacked: el invitado compra y TODOS ven al pizzero hacer la secuencia de atender (bandeja incluida); el invitado ve la pizza de los comensales y la bandeja/caja del pizzero (protocolo 0.4.60, `interior-object-sync` + `interior-service-guest`). Confirmado por el usuario: funciona (la animación del pizzero 'medio raro' pero funciona, marcada). — *confirmado 18-11*
- *(nuevo 18-11)* Pizzería: NO debe verse un pizzero duplicado en la misma caja al entrar los dos (arreglo `76600db`, confirmado por el usuario 18-11): si el dueño del interior parpadea, el keeper nativo se adopta en el record de traspaso por menor distancia y se despublica el duplicado (`interior-dedupe-service` / `interior-adopt-service-visible` en el mirror.log). Los dos empleados en cajas distintas son vanilla (Int_Manager lanza junkfud + FoodBrains). — *confirmado 18-11*
- *(nuevo 18-11)* Dentro de la pizzería Well Stacked (y el barber) el invitado ya cerca del host NO se teletransporta durante las escenas con barras (antes: 6 warps de 1-4 m en el asalto); se queda donde está mirando la escena, a lo sumo desaparece de su pantalla si tapa la cámara. Si se mueve: `scene-guest-place` en el `mirror.log` del invitado. — *confirmado 18-11*
- Mientras el host juega Ryder, al invitado no se le borra el marcador de Ryder después (al terminar o fallar sigue/queda bien).
- Invitado que carga un guardado más adelantado (ej. después de Cleaning the Hood): no aparece la misión Ryder en el mapa.

### Tagging Up Turf  (5)

- *(nuevo 18-11 tarde)* La misión del host NO espera a nadie: los diálogos/escenas de los graffitis arrancan cuando llega el host aunque el invitado esté pintando lejos (ya no sale "Esperando a Jugador2"). Si espera igual: `rule-wait-scene` en el `mirror.log` del host. — *confirmado 18-11*
- *(nuevo 18-11 tarde)* Al invitado NO lo teletransportan a las escenas: sigue pintando donde estaba y la escena le llega igual (antes lo subían a los techos desde 46-71 m). Log: `scene-guest-keep reason=sweet1-free` en el invitado. — *confirmado 18-11*
- *(nuevo 18-11 tarde)* Invitado manejando el Greenwood: al bajarse en "vos marcá por acá", Sweet arranca con el auto (antes quedaba quieto para siempre). Server: `[vehicle] mission car`, invitado: `exit-packet-scripted`. — *confirmado 18-11*
- El graffiti que pintó el invitado NO se despinta cuando al host le llega la escena de los Ballas (no hay que repintar).
- (`mission-scene-skip-no-control`) Pintar el último graffiti con los dos lejos: la escena de Sweet arranca sola, nadie queda congelado.

### Drive-Thru  (3)

- Después de la cinemática del Cluckin' Bell aparece un Greenwood detrás del del host con los invitados adentro (uno maneja, el resto de acompañantes); el de antes desaparece. — *confirmado 19-11*
- Entrando en auto a la cinemática, el auto del invitado queda detrás; a pie, escondido. Sin autos duplicados al final. — *confirmado 19-11*
- Al llegar al último marcador nadie es bajado del auto (si pasa, `mirror.log` del invitado: buscar `scene-guest-exit-vehicle` o `rx-scripted-exit`). — *confirmado 19-11*

### Drive-By (SWEET4)  (2)

- El auto extra queda estacionado en un lugar accesible y los invitados suben por su cuenta. Quien ya tiene vehículo lo conserva. — *confirmado 19-11*
- Un solo auto extra para todos los invitados, con ícono, al lado del Greenwood. — *confirmado 19-11*

### Cesar Vialpando  (8)

- Con Lyrax de host: después de actualizar, cargar su partida; en Grove Street aparece el marcador de Sweet y la misión arranca en coop con los dos en el círculo. Guardar y volver a cargar: el marcador sigue estando. — *confirmado 19-11*
- El invitado ve el subtítulo de César y el panel "Apuesta". — *confirmado 19-11*
- Cuando le dan el lowrider al host, el invitado recibe uno igual al lado; sale "Subi a tu lowrider (icono azul)". — *confirmado 19-11*
- En el garaje Loco Low Co. entra uno a la vez: con un invitado adentro, al host le sale "Garaje ocupado. Espera afuera tu turno" y no entra. — *confirmado 19-11*
- El host llega al garaje y entra primero aunque haya un invitado al lado. — *confirmado 19-11*
- El host pone pausa (Esc) unos 5 s durante la preparación o el concurso: el lowrider del invitado no desaparece. — *confirmado 19-11*
- En los saltos cada uno con su auto y chica; los dos suman contra el rival. — *confirmado 19-11*
- Al terminar, el invitado conserva su lowrider. — *confirmado 19-11*

### Catalyst (RYDER3)  (3)

- Primera cinemática: con el invitado a unos metros, el host no arranca hasta que llega ("Esperando a X"). A los 90 s sigue sola.
- Mini cinemáticas (barras negras): esperan al que quedó atrás o en otro interior.
- Después de la mini cinemática de los Ballas, el invitado cerca y a la vista NO se teletransporta.

### High Stakes, Low-Rider  (4)

- Durante la carrera se ve solo la tabla «POSICIONES» abajo a la derecha, también en el GTA del host. La cuenta regresiva sigue saliendo. — *confirmado 19-11*
- El título "POSICIONES" se lee bien (letra tipo GTA, no la gótica) y a su derecha hay un reloj que cuenta desde la largada y se congela (celeste) cuando llegás.
- Invitados que ya estaban en un auto (manejando o de acompañante) siguen adentro después de la cinemática de César (si no: `cutscene-keep-seat` en el `mirror.log` del invitado).
- Un invitado maneja y el host va de acompañante: al largar el auto queda derecho en la grilla, mirando como los demás.

### 2. EN TODAS LAS MISIONES  (2)

- *(nuevo)* F1 → "Cinemáticas" = "Un solo CJ": en NINGUNA cinemática ves a los otros CJ, tampoco en las de Drive-By, Los Sepulcros, Running Dog, Wrong Side, Just Business ni en las escenas con barras dentro del juego. Con "Varios CJ", como siempre. — *confirmado 19-11*
- (`phone-call-keeps-onmission`) La llamada de Hernández llega al host y termina normalmente. En el intento anterior se cortaba y volvía a sonar. — *confirmado 18-11*

### Carreras: 8-Track y carreras VS  (5)

- Al entrar al marcador aparece el menú viejo (ventana arriba al centro, también con la pantalla en negro) con 1 = VS contra jugadores y NPC, 2 = VS solo contra jugadores, 3 = solo contra NPC; cada tecla hace eso. El invitado responde 1 = sí, 2 = no. La oferta sale también para el invitado y con 3-4 jugadores.
- Si todos rechazan o nadie llega al marcador, la carrera no arranca (vuelve al lado del marcador) y al invitado que esperaba le pasa lo mismo.
- VS con NPC (tecla 1): el host corre con sus NPC; el invitado ve esos mismos NPC y arranca detrás de la grilla, sobre la pista, no metido en una estructura (si falla: `vs-race-npc-behind` en el `mirror.log` de ese jugador).
- VS con NPC: la tabla POSICIONES muestra también a los NPC ("Corredor N", en gris) en su orden real, en la pantalla de todos.
- Solo se ve la tabla "POSICIONES" con letra tipo GTA y reloj a la derecha (se congela en celeste al llegar); sin el cuadrito "N/total tiempo" ni el cartel viejo de puesto/vueltas, tampoco en la pantalla del que crea la carrera (si sigue: `vs-race-native-hud-hidden` en su log). La pantalla de resultados del final sigue saliendo.

### Billar (`pool-two-players`, F7)  (13)

- *(nuevo)* Arrancá el billar desde el GTA derecho y uní el izquierdo con F7. Repetí invirtiendo quién lo inicia. Cuando aparezca «Información» por primera vez, la ventana que recibe el HUD sigue abierta y muestra el panel. — *confirmado 19-11*
- El crash del GTA 2 al recibir el primer panel «Información» (0x573F08) NO vuelve: el billar funciona completo. — *confirmado 19-11*
- *(nuevo)* En ambos GTA aparecen las mismas ayudas para colocar la blanca, apuntar y tirar. El aviso de Espacio sigue el turno y se borra al avanzar. — *confirmado 19-11*
- *(nuevo)* Los dos ven la blanca y el punto donde pega el taco, en la misma esquina y moviéndose juntos. Al embocar una bola, ambos paneles muestran el número (por ejemplo, «Bola metida 9»), las lisas o rayadas y, si la hubo, la misma falta. — *confirmado 19-11*
- Tras una falta, el invitado vio el aviso de Espacio y los grupos de bolas, y pudo avanzar y apuntar durante más de 5 s sin que se cortara la partida. Ambos jugaron varios turnos. — *confirmado 18-11*
- *(nuevo)* Salí con F7 desde el invitado mientras apunta. Los dos quedan de pie dentro del bar y recuperan el control. Si el host cae al vacío, guardá las líneas `pool-stop` y `pool-owner-restore`. — *confirmado 19-11*
- *(nuevo)* Cuando cambia el turno, el invitado ve «TU TURNO» y el host «TURNO DEL RIVAL». Al invitado le llega la toma desde su lado de la mesa y ve a su CJ apuntar. — *confirmado 19-11*
- *(nuevo)* En el turno del invitado, llevá el taco hacia atrás y empujalo hacia adelante. La postura de CJ y el movimiento del taco muestran la preparación. Probá un golpe suave y uno fuerte y mirá cómo salen las bolas. — *confirmado 19-11*
- Al aceptar con F7, el billar por fin arranca y el host puede tirar. — *confirmado 18-11*
- El turno del invitado ya muestra aviso, toma clara y animación de cargar el taco: el billar funciona completo. — *confirmado 19-11*
- Al romper el triángulo se mueven las mismas bolas en las dos pantallas; siguen la tirada sin saltos grandes y terminan en la misma posición. — *confirmado 19-11*
- En el turno del invitado, sus controles apuntan y tiran (también pulsaciones cortas seguidas); en el del dueño no mueve nada. F7 devuelve el control y la cámara a los dos. — *confirmado 19-11*
- Si una bola no aparece o vuelve a desincronizarse: guardar las líneas `pool-view-tx/rx/invalid` y `pool-ball-view` del `mirror.log` de ambos. — *confirmado 19-11*

### Crashes  (1)

- *(nuevo)* (`anim-destroy-notify`) Jugar libre un rato largo con los dos (autos, agacharse, peleas, entrar/salir de autos): no vuelve el crash del invitado al aparecer un auto (`0x81214A`, `RpMatFXMaterialGetEffects`). Si aparece `anim-destroy-notify` en el `mirror.log`, pasámelo aunque no crashee.

### Reclutas de Grove  (3)

- El invitado (no el host) recluta un Grove apuntando y con el botón de reclutar; lo sigue; el host lo ve seguir al invitado; H lo despide.
- Reclutar, G para que te siga y alejarse: sigue. H lo despide (se va el ícono).
- Con 3-4, dos reclutando a la vez no se pisan.

### Vehículos  (1)

- Barcos: el otro ve tu barco avanzar suave con estela, el timón y la hélice; barcos de NPC también; los anclados quedan quietos. — *confirmado 19-11*

### Conexión y actualizar  (1)

- Tu amigo actualiza con ACTUALIZAR.bat y abre el GTA: si sale un cartel de CoopSA pidiendo reiniciar, reinicia una vez y no vuelve a salir.
