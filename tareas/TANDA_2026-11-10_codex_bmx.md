# Tanda 2026-11-10 Codex: crash al sacar al jugador de una BMX (0.4.24-alpha)

Objetivo: corregir la tarea nativa de robo para bicicletas, motos y quads sin desactivar player-jack-native. Pedido del dueño: version 0.4.24-alpha. Base main 519c91f; rama codex/fix-bmx-jack-crash. No instalar mientras el dueño juega.

Archivos: client/src/CJackSync.cpp, shared/config.h (unico dueño de version en esta tanda), ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md, docs/SISTEMAS.md y esta tanda. CRLF en C++/headers. No modificar SCM ni paquetes. No tocar ramas ajenas. Compilar cliente/server/testbot y ejecutar testbot. Resultado SIN REVISAR hasta revision cruzada por Claude; juego a cargo del dueño. Resumen <=10 lineas.

Evidencia: dump 2026-11-10_04-32-43, build main-519c91f: 0x4D41C5 lee [edi+0xB] con edi=0. Tarea 0x1504F0F0 vtable 0x86EF0C (CarSlowBeDraggedOut), vehiculo 0x0489AA38 modelo 481 BMX, puerta 10, animacion 378/grupo 97 sin jerarquia. Ultimo log player-jacked native seat=-1 door=0. La conversion de puerta es valida para auto, pero la tarea no es la de bicicleta.

Referencias: gta-reversed TaskComplexEnterCar.cpp (CreateNextSubTask_AfterSimpleCarAlign, rama Bike/Quad y new CTaskSimpleBikeJacked), TaskSimpleBikeJacked.cpp ctor 0x648B90 y ProcessPed 0x64C970; TaskSimpleCarSlowBeDraggedOut.cpp StartAnim 0x64C190. Verificar firma/tamano contra exe del dump antes de llamar.

Critica previa (solo lectura, Codex): excluir BMX de la tarea de auto no alcanza si luego cae en una animacion de auto o si el mismo error sigue en NPC; seleccionar una tarea nativa comun para ambas rutas. BikeJacked debe detectarse como tarea ya activa para no reiniciarla con paquetes repetidos. La tarea de bicicleta debe conservar su knockout, referencias y liberacion originales.

Casos borde:
- 3-4 jugadores: mismo selector en victima/copia y NPC; paquetes repetidos no reemplazan una tarea activa.
- F1 individual y Cesar: el robo conserva sus reglas actuales, no modifica scripts ni dinero/estrellas.
- Muerte/desconexion/stream-out: referencias nativas de tarea y filtros existentes; sin nuevas colas.
- Interior/lejos: no crear tarea sin vehiculo/ped validos y asiento actual; preservar filtros.
- BMX/motos/quad conductor y pasajero: tarea BikeJacked; autos conservan CarSlowBeDraggedOut.
- player-jack-native=false mantiene el camino anterior; no se cambia el valor del interruptor.

Estado: investigacion y preparacion. Cliente/servidor deben usar 0.4.24-alpha; wire format sin cambios.

## Resultado
- Selector comun implementado: BikeJacked para BMX/motos/quads; CarSlowBeDraggedOut para autos. Ambos caminos (jugador y NPC) lo usan; BikeJacked se reconoce como tarea activa.
- Exe verificado: 0x63FF6C reserva 0x2C; 0x63FF94 llama ctor 0x648B90 con cinco argumentos, que registra vehiculo/autor y retorna ret 0x14. Se llama el codigo original, no se copia su implementacion. Constructor tolera autor null; tiempo 0 como valor inicial nativo.
- Version solicitada 0.4.24-alpha; paquetes y SCM sin cambios, BUILD sin tocar (lo estampa CI).
- Client 61.094 s, server 8.703 s, testbot -r 3.203 s OK. Testbot a/b/c/e: 19/19; d: 3/3. Servidor de prueba aislado puerto 26767, detenido al finalizar.
- CRLF preservado (CJackSync.cpp/config.h sin LF sueltos), git diff --check OK.
- SIN REVISAR por Claude / SIN PROBAR en juego / SIN INSTALAR: el dueño esta jugando. No cerrar su GTA.
