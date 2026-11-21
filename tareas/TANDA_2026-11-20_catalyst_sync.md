# TANDA 2026-11-20b — Catalyst (RYDER3): cámara del invitado, Grove fuera del Picador, cajas/vagón fluidos y animaciones de Ryder

Reporte del dueño (20-11), sobre el build `local-e4d2cba` (el del Picador manejado por un invitado):

1. **Cámara.** «El invitado sigue recibiendo como la cámara del host cuando empieza la parte del tren donde el host tira
   las cajas a Ryder, y hasta que el invitado no se suba manualmente a un auto no se resetea esa cámara.»
2. **Picador.** «Sacá automáticamente al Grove del Picador de Ryder y subí automáticamente a 1 jugador invitado a ese
   Picador para que maneje.»
3. **Cajas y vagones.** «Siguen medio desincronizados: el invitado lo ve como tepeándose en vez de fluido como lo ve el
   host.»
4. **Ryder.** «Desde la cámara del invitado no se ve haciendo las animaciones de agarrar cajas etc. como lo ve el host:
   lo ve simplemente parado y hablando genéricamente.»

Extiende `TANDA_2026-11-20_catalyst_picador_invitado.md` (misma etapa de la misión). Toca protocolo y sync de escena →
requiere crítica de diseño read-only ANTES de codear (AGENTS.md) y los tres targets si cambia el protocolo.

## Evidencia recogida (código + logs, no supuestos)

- **Quién crea qué.** Las opcodes que crean entidades **no** están en la tabla de `COpCodeSync` (no hay
  `create_char`/`create_car`/`create_object`/`create_mission_train`). Entonces en el invitado Ryder, el tren y las cajas
  **no son nativos**: son copias de red (`CNetworkPed`, `CTrainSync`, `CObjectSync`). Eso explica el reporte 4: la
  animación de Ryder tiene que viajar por el espejo de peds, no por el script.
- **Cajas lentas/saltadas.** `shared/network/packets/world.h:254` declara `ObjectSync` en el canal **EVENT**, y
  `shared/network/packet.h:24-30` fija EVENT = **RELIABLE**. `CObjectSync::Process` (`client/src/CObjectSync.cpp:123`)
  manda un paquete por cada objeto cuya posición cambió **más de 2 cm**, sin throttle: con 10 cajas de `110@` + las 3
  atadas al vagón (`ryder3.sc:497-507`) son cientos de paquetes **fiables** por segundo. El canal fiable se atrasa y el
  invitado recibe posiciones viejas en ráfaga → se ve tepeando. Además `HandleSync` reubica la copia de golpe
  (`CWorld::Remove` → escribir matriz → `CWorld::Add`, `CObjectSync.cpp:299-357`): **no hay interpolación**.
- **Animación de Ryder.** `CNetworkPed::SendAnimSet` (`client/src/CNetworkPed.cpp:973`) corta con
  `if (ped->m_nPedFlags.bInVehicle && !motorcycleCop) return;` — un ped **subido o atado a un vehículo no manda sus
  animaciones**. Ryder en la etapa de atrapar está `ATTACH_CHAR_TO_CAR ryder ryders_car 0.0 -0.85 0.65`
  (`ryder3.sc:1853`). En `SendAnimSet` además se saltean las asociaciones con grupo `NAMED_ANIM_GROUP` (0xFFFF), que es
  como quedan las animaciones de tareas de script (mismo caso que el pizzero: `TANDA_2026-11-18_hermes_objetos_interior`).
  Las dos cosas pueden estar tapando `CATCH_BOX` (`ryder3.sc:2156`, `TASK_PICK_UP_OBJECT ... CATCH_BOX BOX`). Falta
  medir cuál de las dos es: el diagnóstico nuevo lo dice sin adivinar.
- **Cámara.** `CCameraMirror::SendHost` (`client/src/CCameraMirror.cpp:229`) manda la cámara del dueño cuando hay
  **barras del script** o un **cámara de script con el control apagado**. En Catalyst la etapa de lanzar restaura el
  control (`ryder3.sc:1976` → `r3_restore_camera`, `:3584`: control ON, barras OFF, `SET_CAMERA_BEHIND_PLAYER`), así que
  el espejo no debería mandar durante el lanzamiento. Pero las opcodes de cámara **sí** están en la tabla
  (`0x015F set_fixed_camera_position`, `0x0160 point_camera_at_point`, `0x02EB restore_camera_jumpcut`,
  `0x0373 set_camera_behind_player`, `COpCodeSync.cpp:99-116`): la escena anterior (subir al tren, `:1746/1904`) le deja
  al invitado una **cámara fija aplicada localmente**, y nada se la devuelve mientras maneja — el único que devuelve
  cámara es `CCameraMirror::RestoreCamera`, y solo si el espejo la había tomado (`ms_bCameraTaken`). Subirse a un auto lo
  resetea porque el juego cambia de cámara por su cuenta. Falta medir qué modo tiene la cámara del invitado en ese
  momento: el diagnóstico nuevo (`catalyst-camera`) lo imprime.

## Diseño

### C1 — Cámara del invitado (interruptor `camera-guest-driver`, default true)
- En `CCameraMirror::UpdateClient`, antes de aplicar: si el jugador local **está al volante** (`ped->m_nPedFlags.bInVehicle`
  + `m_pVehicle->m_pDriver == ped`) y **tiene el control** (`CPad::GetPad(0)->DisablePlayerControls == 0`) y no hay
  cinemática (`CCutsceneMgr::ms_running == false`), no se le saca la cámara: se llama `RestoreCamera()` una vez y se
  loguea `camera-guest-driver keep`.
- Lo mismo cubre el «quedó trabada»: al cumplirse esa condición, `RestoreCamera()` ejecuta
  `RESTORE_CAMERA_JUMPCUT` + `SET_CAMERA_BEHIND_PLAYER`, que es lo que hoy solo pasa al subirse a un auto.
- Diagnóstico nuevo (throttle 1 s): `catalyst-camera mode=%d wide=%d taken=%d active=%d ctrl=%d driver=%d fresh=%d`.
- No se toca el camino de las escenas reales: con barras del host o cinemática se sigue espejando igual.

### C2 — Picador: Grove afuera y un invitado al volante (mismo `mission-catalyst-ryder-car`)
- En `CCatalystRyderCar::Process`, en el mismo instante del handoff (`L(89) >= 10`):
  1. **Sacar al Grove.** Buscar en `CPools::ms_pPedPool` un ped cuyo `m_pVehicle == car` que **no** sea el ped de un
     jugador de red y **no** sea Ryder (`car->m_pPassengers`… es el `ryders_goon1` que el script sienta en `:1805`);
     borrarlo con `Command<DELETE_CHAR>(handle)` en el juego del dueño y loguear
     `catalyst-ryder-car goon removed ped=.. model=..`. El borrado baja solo a los invitados (server-remove).
  2. **Subir a un invitado al volante.** `CCommandPutNetworkPlayersInCar::QueueGuestPassenger(guest, car,
     GUEST_DRIVER_SEAT, script, enabled)` con el primer invitado participante (`ShouldIncludeNetworkPlayer`, vivo). Es el
     mismo camino `PUT_IN_VEHICLE_SCRIPTED` que ya usan los otros autos de misión. Log
     `catalyst-ryder-car boarding guest=%d seat=driver car=%d`.
  3. Si el invitado venía **atado al vagón** (`mission-guest-train`), soltarlo antes (misma función que usa el fin del
     lanzamiento) para que pueda caminar hasta el auto.
- Con `mission-catalyst-guest-car=true` no se duplica nada: el Picador extra de `ParkSharedGuestCar` sigue siendo **uno**
  y lo usan los demás invitados.

### C3 — Cajas y vagón fluidos (protocolo 0.4.61-alpha, interruptor `object-state-smooth`, default true)
- **Separar el estado del movimiento del evento.** `ObjectSync` (EVENT/fiable) queda solo para lo que **no** puede
  perderse: crear la copia, cambiar de modelo, `areaCode`, `visible`, `collision`, `broken`, y borrar. Lo que se mueve va
  por un **paquete nuevo `OBJECT_STATE`** al final de `ePacketType`, canal **SYNC (no fiable)**, con `objectid` + posición
  + right/forward comprimidos.
- `CObjectSync::Process` (dueño) manda `OBJECT_SYNC` solo cuando cambia algo que no sea la posición/rotación y
  `OBJECT_STATE` a lo sumo cada **50 ms por objeto** (y solo si se movió o hay un jugador cerca). Presupuesto acotado:
  como máximo N objetos en movimiento por tick (los más cercanos a un jugador).
- Receptor: guarda `target` por objectid y **interpola** el render (mismo criterio que `CNetworkVehicle`/`NetworkSmoothing`:
  `alpha = 1 - exp(-dt/70)`, corte si el salto es > 10 m). Si no llega estado nuevo en 300 ms, la copia se queda quieta.
- **Vagón:** el tren ya lo predice `CTrainSync` por distancia de vía (`CTrainSync.cpp:1175-1183`); lo que saltaba son las 3
  cajas **atadas al vagón** (`ryder3.sc:497-507`), que son objetos y viajan por este mismo canal. El diagnóstico
  `object-state-jitter id=.. d=.. hz=..` confirma si además el tren salta.
- Volver atrás: interruptor apagado → todo por `OBJECT_SYNC` como hoy.

### C4 — Animaciones de Ryder (interruptor `npc-anim-attached`, default true)
- En `SendAnimSet`, no cortar por `bInVehicle` cuando el ped está **atado a un vehículo** (`ped->m_pAttachedTo != nullptr`)
  o cuando la asociación más fuerte **no** es de un grupo de auto/ped (es decir: una animación de tarea como `CATCH_BOX`).
  Los ocupantes normales (conductor/acompañante de calle) siguen como hoy para no ensuciar el canal.
- Incluir las asociaciones **parciales** de tarea en el mismo envío (hoy se descartan las de `NAMED_ANIM_GROUP`; el camino
  nombrado las cubre solo si el bloque IFP se resolvió). Se reutiliza la relajación que ya existe para interiores
  (`FindNamedAssociation(forceInteriorActor)`, `CNetworkPed.cpp:208`).
- Diagnóstico: `ped-anim-attached model=%d invec=%d attached=%d group=%d id=%d blend=%.2f sent=%d`.

## Archivos
- `client/src/CCameraMirror.cpp` (C1), `client/src/CCatalystRyderCar.cpp` (C2),
  `client/src/CObjectSync.cpp` + `shared/network/packets/world.h` + `shared/config.h` (C3),
  `client/src/CNetworkPed.cpp` (C4), `client/src/CConfigLoader.h/.cpp` (interruptores),
  `INTERRUPTORES.md`, `docs/SISTEMAS.md`, `docs/MISIONES_HECHAS.md`, `TESTEAR_HOY.md`.

## Aceptación (para el retest del dueño)
- [ ] Con 1 invitado y `mission-catalyst-ryder-car`: en la etapa de lanzar, el invitado **maneja el Picador con su propia
      cámara** (no ve la del host) y la cámara no queda trabada aunque se baje y suba sin auto.
- [ ] El Grove que manejaba el Picador **no está** (ni en el host ni en el invitado); arriba va Ryder solo.
- [ ] El invitado queda al volante del Picador de Ryder sin tener que subirse a mano.
- [ ] Las cajas que el host tira se ven **fluidas** en el invitado (sin saltos), y las 3 que están sobre el vagón también.
- [ ] Ryder en el invitado hace `CATCH_BOX` al atrapar (no queda parado saludando); el contador sigue igual.
- [ ] Con los tres interruptores nuevos apagados, el comportamiento vuelve al de hoy.

## Riesgos / bordes
- `SetIsStatic(true)` + masa infinita en las copias sigue igual a propósito (evita que las cajas frenen el auto del
  invitado, commit del 20-11): la fluidez se arregla con interpolación, **no** devolviéndoles física.
- Sacar el Grove con `DELETE_CHAR` sobre un ped que el script cree vivo: el script no lo vuelve a usar después de la
  etapa 10 (`:1799` y `:1812` son los únicos usos), pero hay que confirmarlo en el log de la misión completa.
- Si el invitado al volante no puede recibir el auto de misión del dueño (premisa sin probar de la tanda anterior), el
  log `catalyst-ryder-car boarding` dirá si el pedido de embarque se ejecutó aunque el auto no lo acepte.
- El paquete nuevo va al **final** de `ePacketType` y sube `shared/config.h`; hay que recompilar client, server y testbot.

## Ajustes tras la crítica de diseño (read-only, 20-11)

La crítica corrigió tres premisas mías y agregó un bloqueante. Se implementa en este orden (cada punto en su
commit, sin compartir archivos con otro):

1. **C4 corregido.** `ATTACH_CHAR_TO_CAR` **NO** pone `bInVehicle` (`CharacterCommands.cpp:2216-2224`,
   `Ped.cpp:3123-3180`: pone `m_pAttachedTo` y aborta si el ped ya está en un vehículo), así que el corte de
   `CNetworkPed.cpp:979` es inocuo para Ryder: **no se toca**. La causa es una sola: `CATCH_BOX` es una
   asociación **parcial con grupo `NAMED_ANIM_GROUP`** (`BlendAnimation(clump, hierarchy)` →
   `m_AnimGroupId = ANIM_GROUP_NONE`, `AnimBlendAssociation.cpp:32-58`), que `CNetworkPed.cpp:991` descarta, y
   el camino nombrado tampoco la cubre porque `FindNamedAssociation` descarta las parciales fuera de interior
   (`CNetworkPed.cpp:227`). Arreglo: aceptar la parcial nombrada más fuerte cuando el ped está **atado a una
   entidad** (`m_pAttachedTo`) o tiene tarea de hold/pickup, con `blend > 0.5`, y relajar el filtro de
   `FindNamedAssociation` para ese caso. Revisar también el receptor (`ApplyAnimSet`, `CNetworkPed.cpp:1052`).
   Interruptor `npc-anim-attached`, log `ped-anim-attached`.
2. **C2 corregido.** Bloqueante real: `QueueGuestPassenger` sale con `seat < 0`
   (`CCommandPutNetworkPlayersInCar.cpp:523`) y `GUEST_DRIVER_SEAT = -3` sólo se usaba para las copias propias.
   Primera línea: aceptar `seat == GUEST_DRIVER_SEAT`. Identificar al Grove por `car->m_pDriver` (no
   `m_pVehicle`) con `m_nCreatedBy == MISSION_CHAR`. **No borrarlo de una**: el script lo vuelve a crear
   sentado si lo ve muerto en el mismo bloque (`ryder3.sc:1810-1812`) y lo sigue usando en `:2278`, `:2365`,
   `:2594-2601`; se lo saca con `TASK_LEAVE_CAR`/warp a la vereda y se encola al invitado **reintentando cada
   frame** hasta que `car->m_pDriver` sea el invitado (sin latch único), con ventana de 8 s. Sin paquete:
   con `mission-catalyst-ryder-car` el invitado no está atado al vagón (`CMissionGuestActions.cpp:206`), así
   que el paso «soltarlo del tren» se elimina del diseño.
3. **C1 corregido.** El guard propuesto estaba en el camino equivocado: con control encendido el espejo ya no
   manda (`CCameraMirror.cpp:69-71`), y `RestoreCamera` sólo corre si `ms_bCameraTaken` (`:356-366`). La causa
   más probable es `ForgetCamera()` al terminar una escena durante una cutscene del invitado (`:360-366`,
   `:437-445`): no restaura nada y la cámara fija del espejo queda hasta que el juego cambia de modo (subirse
   a un auto). Arreglo, las dos puntas:
   - **Watchdog por frame** en `CCameraMirror::Process`: si no hay espejo activo ni barras, no hay cutscene, el
     jugador local **tiene control**, no hay barras locales, no es Pool/Lowrider/High Stakes/WarTable y el modo
     de la cámara activa es de script (`IsScriptControlledCamMode` o vector/persist), restaurar una vez por
     episodio con cooldown 2-3 s y dwell 500 ms. **Excluye** explícitamente `m_bWideScreenOn`/`ms_bHostWide`.
   - **Filtro de replay** `SkipRemoteCamera(opcode)` como ya hacen Lowrider/Home Invasion
     (`COpCodeSync.cpp:1636`): descartar 0x015F/0x0160/0x0373/0x02EB y las de cámara apuntada
     (`COpCodeSync.cpp:113-116`) cuando el jugador local conduce con control y sin barras.
   Interruptor `camera-guest-driver`, log `catalyst-camera`.
4. **C3 corregido.** `ObjectSync` (EVENT) **conserva la transformada** porque es el paquete de creación y el
   snapshot de `ResendAll`; el estado periódico va por `OBJECT_STATE` (SYNC, no fiable). El movimiento medido
   (`movedNow`/`SMovingCopy`) y los gates `IsClaimed`/`IsCarried`/`m_pAttachedTo` se alimentan desde el
   handler del state, y el interpolador **no** toca copias reclamadas, llevadas o atadas. La interpolación va
   en un `CObjectSync::FrameUpdate()` propio (precedente `CInteriorObjectSync::FrameUpdate`,
   `CNetworkPedManager.cpp:499`), con el patrón ya probado de `CCoopPool` (from/to + `t` contra el
   `serverTime`, snap si el salto > 1 m), **no** con el suavizado de la cámara. `Process` corre a 100 ms
   (`Main.cpp:412-418`): el estado periódico sale desde el `FrameUpdate`, no desde `Process`.
   Protocolo: barra faltante en `packet_types.h:163`, handler en `server/src/PacketHandlers/world.cpp` (mismo
   guard y `Relay(..., true)` que `OBJECT_SYNC`), handler en `client/src/PacketHandlers/world.cpp`, recompilar
   el testbot por la versión, y **no** pasar `OBJECT_STATE` por el registro de `CPacketFactory` (deque de 60 s)
   por costo.
