# Tanda (plan) — Editor de misiones, etapa 1: ver, frenar y marcar

> **Estado: HECHO (compilado), sin probar en juego.** Cambios contra el plan: un solo archivo `Editor/CMissionEditor.cpp`;
> pausa = `CTimer::ms_fTimeScale` 0 (avanzar 1 s / 5 s en vez de opcode por opcode); la "foto para la IA" no saca captura
> (la saca Claude con el MCP `gta-sa`); cerrar el panel quita pausa y cámara libre (para poder caminar mientras graba);
> `CCameraMirror` no manda la cámara libre a los invitados. Idea original: Idea del dueño (2026-11-16): un entorno para ver la misión en vivo, pausarla y agregar
> comportamientos (autos, esperas, subir/bajar al invitado, recorridos en cinemáticas) sin que la IA tenga que adivinar.
> Etapas: 1 ver y marcar (esta) · 2 el cliente aplica lo marcado · 3 recorridos en cinemáticas · 4 objetos en interiores.

## Dónde vive
En **este repo, dentro del cliente** (`client/src/Editor/`), no como proyecto aparte: necesita los hooks del cliente,
el estado de la misión (`CRunningScript`, `CMissionSyncRules`), ImGui (ya está en `third_party/imgui` y `UI/CImGui`) y,
en la etapa 2, que el mismo cliente lea los archivos. Un proyecto aparte duplicaría todo eso.
Agregar `add_files("client/src/Editor/*.cpp")` en `xmake.lua`.

## Interruptor
`mission-editor` en el `coopandreas.ini` del jugador, **apagado por defecto**. Apagado = no se registra nada (ni tecla, ni hooks).
Se distribuye en el paquete normal pero nadie lo ve si no lo prende.

## Qué hace (etapa 1)
1. **Tecla F5** (libre: hoy se usan F1, F2, F4, F6-F11) abre/cierra el panel del editor (ImGui, con mouse).
2. **Panel "Misión":** script de misión activo (nombre + hash como en `CMissionSyncRules.cpp:612`), **offset actual del
   script** (`m_pCurrentIP - m_pBaseIP`), los últimos ~30 opcodes ejecutados (del hook de `COpCodeSync`) y lo que creó la
   misión: autos, personajes, blips, marcadores y checkpoints, con id, modelo y posición. Clic = la cámara va ahí.
3. **Pausa:** congelar el mundo y el script (`CTimer` time scale 0; ojo: `CPatch.cpp:134` anula `StartUserPause` a
   propósito, hay que usar otro camino). **Solo en modo prueba o sin invitados conectados**: con otros jugadores frenaría
   la misión del host para todos y desincroniza. Avance paso a paso: "seguir hasta el próximo opcode de espera (`wait`)".
4. **Cámara libre:** WASD + mouse, sin mover al CJ; al cerrar vuelve la cámara normal.
5. **Marcar** (desde la cámara libre o parado con el CJ), cada marca guarda: tipo, posición, rumbo, interior, modelo del
   auto si estás en uno, **script + offset del momento** y una nota libre. Tipos:
   `auto_invitado`, `esperar_a_todos`, `no_esperar`, `invitado_sube`, `invitado_baja`, `dar_arma`, `nota`.
6. **Grabar recorrido:** tecla para empezar/parar; guarda posición y rumbo cada 100 ms (para las cinemáticas de la etapa 3).
7. **Ver lo marcado:** las marcas se dibujan en el mundo (esfera + texto) y en el panel; se pueden borrar o editar la nota.
8. **Guardar:** un archivo por misión, `<juego>\CoopAndreas\editor\<SCRIPT>.txt` (texto simple, una marca por línea,
   ASCII). Botón "Foto para la IA": escribe además `<SCRIPT>_estado.txt` con el panel Misión completo + captura.

En la etapa 1 **el juego todavía no aplica nada**: el archivo sirve para que el dueño le diga a Claude "acá, en este
momento, pasa esto" con datos exactos (script, offset, posición) en vez de explicarlo con palabras.

## Casos borde
- 3-4 jugadores: el editor es local; las marcas no se mandan por red. La pausa se bloquea si hay invitados (punto 3).
- F1 / individual: funciona igual (es como jugar solo).
- La misión termina, falla o el jugador muere mientras graba: se cierra el recorrido con lo que hay y se guarda.
- Interior u otra punta del mapa: la marca guarda el interior; la cámara libre no carga zonas lejanas (limitarla a ~300 m).
- Sin misión activa: se puede marcar igual, con script `NINGUNO` (sirve para interiores/mundo en la etapa 4).
- Interruptor apagado: comportamiento idéntico al de hoy.

## Archivos
Nuevos: `client/src/Editor/CMissionEditor.{cpp,h}` (panel y tecla), `CEditorFreeCam.{cpp,h}`, `CEditorMarks.{cpp,h}`
(marcas, recorridos, archivo). Tocar: `xmake.lua`, `CConfigLoader.{h,cpp}` (interruptor), `COpCodeSync.cpp` (anillo de
últimos opcodes, solo lectura), `INTERRUPTORES.md`, `TESTEAR_HOY.md`, `ESTADO.md`. Sin cambio de protocolo.

## Antes de codear
- gta-reversed: `CTimer` (pausa sin el menú), `CCamera` (modo fijo / cámara de debug), `CTheScripts` (lista de scripts,
  entidades de misión: `MissionCleanUp`), `C3dMarkers` y `CCheckpoints` (marcadores visibles).
- Ver si `Debug/MissionRunner.cpp` y `CDebugExport.cpp` ya resuelven parte del panel Misión o de la "foto para la IA".

## Criterio de aceptación
Con el interruptor prendido, en una misión (p. ej. Drive-Thru): F5 abre el panel, muestra script y offset que cambian,
la pausa congela todo en modo prueba, la cámara libre se mueve y vuelve, se marcan 3 cosas y se graba un recorrido, y
el archivo queda en `CoopAndreas\editor\` con datos que Claude puede leer. Apagado: nada cambia.

## Tamaño estimado
Chico-medio: unas 3 tandas de trabajo (panel + pausa · cámara libre + marcas · recorridos + archivo + foto).
