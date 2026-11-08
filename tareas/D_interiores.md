# Tarea D — Cliente: animaciones de NPCs en interiores + traspaso al salir el dueño

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (cliente `client/src`, GTA SA 1.0 US, plugin-sdk).
Diseño (LEER ENTERO): `E:\juegos\gtasacoopnuevo\docs\DISENO_BCD_POBLACION.md` sección **D**. Las direcciones citadas ahí (0x4D3990 GetAnimationBlockIndex, 0x4D39F0 GetAnimation, 0x4D4330 AddAnimation, 0x4D3A30 GetAnimBlockName) fueron verificadas; igual usá las funciones de plugin-sdk (`CAnimManager.h`) cuando existan en vez de llamar direcciones a mano.
La etapa B ya está hecha: el cliente suelta NPCs ambiente con `CNetworkPed::Release()` (en `client/src/Hooks/WorldHooks.cpp`) y toma el mando en el handler `ASSIGN_PED` con `takeover`. Mirá `git log -3` y `git show HEAD --stat` para ver qué se cambió.

## Problema que reporta el usuario
El dueño de un interior ve a los NPCs normales (bailando, en la barra, etc.), pero los otros jugadores los ven quietos, sin animación. Y cuando el dueño sale del interior, de golpe todos los NPCs cambian.

## Reglas
- Solo dentro del repo, CRLF preservado, estilo existente, sin commit.
- Interruptores en `coopandreas.ini` (`client/src/CConfigLoader.cpp`): `npc-named-anim-sync` (default true) e `interior-handover` (default true). Apagados → exactamente como hoy.
- Campos nuevos de paquetes: al FINAL del struct y serializados de forma condicional como dice el diseño.

## Qué implementar
1. **Animaciones con nombre** (diseño 1): campos nuevos en `PedTaskState` (`shared/network/packets/peds.h`), emisor en `FindRelevantAssociation`/`UpdateTaskSync` (`CNetworkPed.cpp`), receptor en `ApplyTaskState` con estado pendiente mientras el bloque carga (reintento en `CNetworkPedManager::Process` o equivalente). Enmascarar en el receptor los bits de flags de "translate" para que el ped no se mueva de su posición sincronizada.
2. **Bug 2**: índice del bloque por nombre en vez de `m_pAnimBlock` (que es nullptr si este juego nunca cargó el bloque); si no está cargado, pedirlo y dejar el estado pendiente en vez de descartarlo.
3. **Bug 3**: el dueño reenvía el estado completo cada 3 s mientras el ped tiene animación (solo peds a < 60 m de algún jugador de red); el receptor guarda el último estado en el record y lo aplica al hacer stream-in.
4. **Traspaso al salir el dueño** (diseño 2): fijate primero si la tarea B2 ya cambió `CInteriorOwnership.cpp` (puede haber dejado un `// TODO handover interiores`). Implementá el período de gracia de 3 s (`s_nHandoverGraceUntil`, `s_bGotTakeover`) en `BecomeOwner(false)`, y al recibir un takeover de un ped de interior: si su última anim era en loop → reproducirla en loop (`plugin::Command<COMMAND_TASK_PLAY_ANIM>` o la API de plugin-sdk); si no → quedarse quieto (no usar wander dentro de interiores).

## Verificación
`xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).

## Respuesta
≤12 líneas: qué hiciste por punto, qué quedó como TODO, compilación.
