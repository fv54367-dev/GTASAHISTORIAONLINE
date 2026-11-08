# Tarea H2 — Aplicar los arreglos de la auditoría

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server`. Auditoría: `E:\juegos\gtasacoopnuevo\AUDITORIA_NOCHE.md` (leela entera; los números de línea pueden estar corridos: ubicá el código por nombre de función).

## Reglas
Solo dentro del repo, CRLF preservado, estilo existente, sin commit. Cambios mínimos: arreglá exactamente lo que describe cada hallazgo, sin refactors.

## Aplicar (en este orden)
- **#1** `CCoopMission.cpp` (cliente): antes de usar `choice.pScript` en `ResolveWaitingChoices` (y en cualquier otro lugar que lo desreferencie), descartar el choice si el script ya no está corriendo (reusá la misma verificación que usa `PruneChoices`).
- **#2** `CNetworkPed.cpp` `RetryPendingTaskState`: agregar el guard `m_pPed == nullptr || !m_pPed->IsVTableValid() || m_pPed->m_pIntelligence == nullptr → return` como en las otras entradas.
- **#3** `CCoopMission.cpp` `EnableScriptSyncing`: no escribir en `COpCodeSync::ms_aszSyncedScripts` si `ms_iFreeSyncedScript` llegó al tamaño del array; además, si el nombre ya está en la tabla, no agregarlo de nuevo.
- **#4** server `PacketHandlers/scripts.cpp` (OPCODE_SYNC) / `CCoopMission::Relay`: reenviar solo si `CCoopMission::IsScriptAuthority(pSender)`; si no, descartar. (Verificá con `grep` en `client/src` que el cliente solo manda OPCODE_SYNC cuando es autoridad, para no romper nada; si encontrás un envío legítimo de un no-autoridad, NO apliques este punto y explicalo.)
- **#5** `CCoopMission.cpp` (cliente), fallback del `CHOICE_WAITING` por timeout local: decidir por el estado espejado del server: si el espejo está en oferta o en curso, seguir esperando / resolver COOP cuando llegue RUNNING; pasar a INDIVIDUAL solo si el espejo está libre (FREE). Poné además un tope de seguridad (p.ej. 30 s) tras el cual se pasa a INDIVIDUAL y se manda `COOP_MISSION_END` para que el server libere el lugar.
- **#6 + #12** server `PacketHandlers/players.cpp` (`PLAYER_PERSIST_STATE`): llamar a `CSaveManager::NotifySaved` también cuando `hasData == false`; y quitar del pendiente a un jugador que se desconecta durante un guardado. Cliente `CPersistenceSync.cpp`: si llega el pedido de guardado y `CanApplyOrCollect()` es falso, contestar enseguida con `hasData = false`.
- **#7** cliente `PacketHandlers/peds.cpp` (takeover): la rama "interior" (stand still) solo si el ped tiene área no nula Y es igual al área local; un ped de la calle (`m_nAreaCode == 0`) siempre wander.
- **#9** server `CServerConsole.cpp`: no dejar el hilo `detach`; al salir del loop principal del server, terminar limpio (si `std::getline` bloquea y no se puede interrumpir de forma portable, al menos no destruir objetos que el hilo usa: alcanza con no hacer join y llamar a `std::quick_exit`/`_exit(0)` al final de `main` después de cerrar ENet — elegí lo más simple y seguro y explicalo).
- **#11** `CInteriorOwnership.cpp` `BecomeOwner`: `s_bGotTakeover = false`.

## Verificación
`xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`). Después `E:\juegos\gtasacoopnuevo\tools\correr_testbot.bat` tiene que dar TODO PASS.

## Respuesta
≤12 líneas: qué aplicaste por número, qué no y por qué, compilación y testbot.
