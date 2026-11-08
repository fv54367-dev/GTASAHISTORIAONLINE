# T3 - subida con NPC de mision (Codex, 2026-11-08)

Objetivo: ejecutar tareas/T3_subida.md. Archivos: client/src/CMissionSyncRules.cpp,
client/src/Commands/Commands/CCommandPutNetworkPlayersInCar.cpp y .h,
client/src/PacketHandlers/scripts.cpp, client/src/CConfigLoader.cpp y .h,
ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md, tareas/TANDA_2026-11-08b.md y esta tanda.
Restricciones: CRLF; sin SCM, hooks nuevos, protocolo, instalacion ni dist.
Aceptacion: client/server compilan; resumen <=10 lineas. SIN REVISAR hasta Claude.

## Critica previa y casos borde
- La regla nueva incluye subida manual: reemplaza la propuesta restrictiva del informe, punto 5.
- Esperar 3 s antes de repartir: un NPC puede no haberse sentado aun. Reservar su asiento por tarea nativa si sigue entrando.
- 2-4 participantes: solo invitados a pie elegibles; F1 individual, tardios, otros scripts y abandonos excluidos.
- Fin/fallo, muerte, desconexion o cambio de autoridad cancelan pendientes. Usar handles, no guardar punteros de entidades.
- Una subida por transicion; bajar y subir permite repetir. Sin NPC dentro no se reparte; interior distinto no debe provocar warp entre areas.
- Con scripts coop, evitar que PutNetworkPlayersInCar repita el reparto nuevo; con interruptor apagado queda la conducta anterior.
- Copias estacionadas con blip, nunca warp al conductor; no dar una plaza de NPC a un invitado. No duplicar rule-teleport de WARP_CHAR_INTO_CAR.

Estado: en implementacion. Referencias: gta-reversed TaskComplexEnterCarAsPassenger.cpp (0x640340), TaskComplexEnterCar.h y CarEnterExit.cpp (0x64F1E0).


Resultado: implementado SIN REVISAR / SIN PROBAR. Client OK (20.719 s tras corregir el nombre PED_MISSION no expuesto por SDK; build final incremental 2.078 s recompilo los tres .cpp modificados), server -r OK (8.64 s). El reparto omite invitados de otra area; evita crear copias entre interiores. El receptor usa los paquetes existentes (sin protocolo nuevo) y se cancela tambien al limpiar la mision. Los scripts coop delegan el reparto al sondeo solo si cumplen las mismas validaciones de historia. Sin instalacion ni dist. Pendiente revision de Claude y pruebas de TESTEAR_HOY.

Revision propia final: exclusion explicita de peds de jugadores de red del conteo/reserva NPC; client recompilo ese .cpp y enlazo OK (1.344 s). git diff --check y CRLF OK. Commit pendiente: git add denegado al crear .git/index.lock (Permission denied). Mensaje propuesto: feat: repartir pasajeros y copias al subir con NPC de mision (gta-reversed 0x640340 / 0x64F1E0).
