# Tarea T7_interiores_mision: Ballas invisibles y puerta cerrada para el invitado (Cleaning the Hood)
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`. Mirá `scm/scripts/SWEET1B.txt` (LACRAK).

## Bug A: el invitado entra primero y no ve a los Ballas
`CInteriorOwnership::ShouldSuppressRemotePed` (`client/src/CInteriorOwnership.cpp`, ~:338) suprime peds ajenos si el local es Owner del interior. La excepción de peds de misión es `networkPed->m_nCreatedBy == MISSION_CHAR && COpCodeSync::IsSyncedMissionRunning()`, pero `IsSyncedMissionRunning` recorre los scripts locales: en scripts originales el invitado no corre la misión, da falso y suprime a los Ballas del host. Corregilo para que cuente también el invitado que participa de la misión coop de la autoridad (`CCoopMission`/`CMissionMode`; no al que está en individual u otro modo, ver `IsOutOfHostMission` en `PacketHandlers/scripts.cpp:29`). Revisá también `IsMissionPed` y similares del mismo archivo por la misma causa. Un ped ya suprimido (`m_bSuppressedDuplicate`) tiene que volver a aparecer. Log `interior-mission-ped-keep` limitado.

## Bug B: el host sale primero y el invitado queda encerrado
El host cierra la salida (`World.SwitchEntryExit('LACRAK', False)`, `SWEET1B.txt:2884`), `CEntryExitMarkerSync` manda los flags y `Receive` (`client/src/CEntryExitMarkerSync.cpp`) los pisa en todos. Confirmá en `_refs\gta-reversed` qué bit de `m_nFlags` usa `SWITCH_ENTRY_EXIT`. Cambio: en `Receive`, si el jugador local está en un interior, no apagues ese bit en la entrada o salida que corresponde a su interior (`m_nArea` y `m_pLink`, según cómo funcione) mientras siga adentro; al quedar con área 0 aplicá el último estado (`ms_lastData`). Lo demás se aplica como hoy.

## Aceptación
Compila el client. Diff acotado. Resumen ≤10 líneas.
