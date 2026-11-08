# T1 — equipo de misión (Codex, 2026-11-08)

Objetivo: ejecutar tareas/T1_equipo.md; entrega y selección de armas sobre CJ para cada participante, conservando la réplica visual.
Archivos autorizados: client/src/CMissionSyncRules.cpp, client/src/CConfigLoader.h, client/src/CConfigLoader.cpp, client/src/PacketHandlers/scripts.cpp, server/src/PacketHandlers/scripts.cpp, shared/network/packet_types.h, shared/network/packets/scripts.h, shared/config.h, ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md, tareas/TANDA_2026-11-08b.md y esta tanda.
Restricciones: CRLF en C++; sin SCM, hooks nuevos, instalación ni dist. Protocolo propiedad de T1: 0.4.17-alpha. Código SIN REVISAR hasta revisión de Claude.
Aceptación: compilar client/server/testbot; diff acotado; resumen de ≤10 líneas.

## Crítica previa y casos borde
- 2–4 jugadores: un envío dirigido por participante; transporte SCRIPT fiable y ordenado, sin colas ni reenvíos propios.
- F1 individual, tardíos, abandonos y modos de scripts distintos: filtrar en origen, servidor y receptor; desconectados no conservan eventos.
- Solo misión de historia sincronizada de la autoridad; nunca opcodes recibidos ni armas dadas a NPC.
- Misiones coop con entregas explícitas: respetar la exclusión existente IsPerPlayerMissionRunning para evitar doble munición; originales usan la regla.
- Dar/equipar son operaciones distintas: equipar no entrega munición ni inventa un arma ausente. GiveWeapon conserva su semántica nativa de sustitución/acumulación; no restaurar inventario al terminar.
- Interior/distancia no excluyen participantes. Interruptor apagado en origen o destino conserva conducta anterior.
- Fuera de alcance: ADD_AMMO, SET_CHAR_AMMO, retiro de armas; son operaciones distintas no pedidas en T1.

Estado: implementado SIN REVISAR / SIN PROBAR en juego. Client, server y testbot compilados. Testbot: a/b/c/e (19 chequeos) y d (3 chequeos), TODO PASS; valida regresiones del servidor, no la entrega en el juego. Sin instalación ni cambios a dist. Referencias: gta-reversed Entity/Ped/Ped.cpp:2532 (GiveWeapon), Scripts/Commands/CharacterCommands.cpp (SetCurrentCharWeapon).

Commit pendiente: el entorno denegó crear `.git/index.lock` al ejecutar git add (Permission denied); los cambios quedan en el árbol de trabajo para revisión de Claude. Mensaje propuesto: `feat: entregar equipo de misión a cada participante` (referencia gta-reversed Ped.cpp:2532 y SetCurrentCharWeapon).
