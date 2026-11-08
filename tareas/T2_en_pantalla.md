# Tarea T2_en_pantalla: "está en pantalla" cuenta también para los demás jugadores de la misión

Leé primero `tareas\COMUN_reglas.md`, `tareas\TANDA_2026-11-08b.md` (casos borde) y el punto 2 de `tareas\TANDA_2026-11-08b_informe.md`.

## Problema
`scm/scripts/INTRO1.txt:2122-2132` (Big Smoke, persecución del Voodoo de los Ballas `51@`): si el auto está a más de 50 m de CJ **y** `not Car.IsOnScreen(51@)` (IS_CAR_ON_SCREEN), el script lo teletransporta 40 m detrás de CJ. Solo mira la cámara del host, así que el invitado (que lo está viendo) lo ve teletransportarse cada rato. Lo ven los dos, más el invitado.

## Cambio
1. En la autoridad, para una misión de historia sincronizada (mismas validaciones que `FilterCompareFlag` en `client/src/CMissionSyncRules.cpp`: `m_bIsMission`, `IsScriptAuthority`, `IsScriptSynced`, `IsStoryScript`, conectado), los comandos `IS_CAR_ON_SCREEN` (0x02CA), `IS_CHAR_ON_SCREEN` (0x02CB) e `IS_OBJECT_ON_SCREEN` (0x02CC) — verificá los números en `_refs\gta-reversed\source\game_sa\Enums\eScriptCommands.h` — devuelven **verdadero** también si la entidad está a menos de `ON_SCREEN_SHARED_RADIUS` (empezar con 120.0f, constante con comentario) de algún jugador de la misión (`CCoopMission::ShouldIncludeNetworkPlayer`, posición de `networkPlayer->m_pPed`). No conocemos la cámara del invitado: la distancia es la aproximación conservadora ("podría verlo").
2. Ojo: `FilterCompareFlag` hoy sale enseguida si `!state` (l.257). Este caso convierte un falso en verdadero: agregá la rama ANTES de ese `return`, solo para esos opcodes. El resultado llega antes del NOT (gancho `UpdateCompareFlag` 0x4859D0, gta-reversed `RunningScript.cpp`): devolver verdadero hace que `not IsOnScreen` sea falso, que es lo que queremos (no reacomodar).
3. Leé la entidad desde `ScriptParams[0]` con `CPools::GetVehicle/GetPed/GetObject`; si no existe, no tocar nada.
4. Log una vez cada 5 s: `rule-on-screen opcode=.. near=<nombre>` con `CMissionMirror::LogEventf`.
5. Interruptor `mission-shared-on-screen` (cliente, `CConfigLoader`, default true). Apagado = como hoy.

## Casos borde a considerar en el código
- Ningún otro jugador en la misión → igual que hoy.
- El resto de las misiones también usan IS_*_ON_SCREEN para borrar/crear cosas "sin que se vea": con esta regla no las borra mientras un invitado está cerca, que es lo correcto en coop.

## Aceptación
Compilan client y server. Resumen ≤10 líneas.
