# ESTADO — gtasacoopnuevo

> **2026-11-14 · protocolo 0.4.53-alpha (`shared/config.h`) · último tag `probada-2026-11-13`.** Todo lo de abajo está instalado en `GTA_JUGADOR1/2/3` y `server\`, scripts originales (`vanilla-scripts=true`). Historial: `git log` y tags `probada-*`. Rumbo: `docs/PLAN_CPP.md`. Qué probar: `TESTEAR_HOY.md`. Dónde está cada cosa: `docs/INDICE.md`.

## Cómo se prueba
- `PROBAR_SOLO.bat`: server + `GTA_JUGADOR1` (host, izquierda) + `GTA_JUGADOR2` (derecha); `JUGADORES=3` abre el tercero. Chat: T o F6 (`/mision /igualar <jugador> /guardar /guardarsv /municion /actualizar /ayuda`); F1 modo coop/individual; F8 trucos.
- Logs junto a `gta_sa.exe` (se borran al actualizar: **leerlos antes**): `CoopAndreas_mirror.log` (`mission-start/end/blocked`, `mission-fail-check`, `guest-fell`), `CoopAndreas_cutscene.log`, `CoopAndreas_crashes\*.log` + `.dmp`. Memoria viva: `ScriptSpace+1808` contador de Sweet, `+1636` `$onmission`, `+3536` `$created_save_blips` (`tools\leer_estado_vivo.py`).

## Pendiente (revisión y prueba)
> Todo "SIN PROBAR en juego". `rev` = revisión de diff por Claude (falta / ok). Cómo funciona lo hecho y la evidencia técnica: `docs/SISTEMAS.md`; el detalle de cada ítem, en su tanda. Lo confirmado se borra (queda en git y tags). Los crashes de sesión larga no se prueban a propósito (watches `eventpool-peak`, `event-pool-full`, `colmodel-peak` corren solas).

**Revisión cruzada del 14-11** (`tareas/REVISION_2026-11-14_claude.md`): 13 arreglos compilados sin probar, más la lista de lo encontrado y no arreglado (causas posibles de `rule-guest-car-miss`, memoria que queda fija).

**Pedidos de Lyrax (rama `peticiones-lyrax` unida a main el 13-11, protocolo 0.4.49)**
- Pedidos de Lyrax: TAB, `/tpm` y `/fijar` confirmados; falta el marcador del auto del invitado `guest-car-blip-hide` (`tareas/TANDA_2026-11-13_claude_lyrax.md`); rev falta (escrito por Claude, sin revisión cruzada).

**Misiones de historia**
- **Testeo del viernes y pedidos del 14-11:** `mission-no-auto-board`, `mission-entry-no-teleport`, `mission-wide-car-on-screen`, `mission-scene-skip-no-control`, `cutscene-table-fallback`, `intro-follow-host`, `random-cops-cap`, `handover-proximity` (server), `npc-driveby-sync`, `npc-synced-pose-keep`, `mod-check` (server, protocolo 0.4.51) y revisión de mods del launcher (`TANDA_2026-11-14_claude_testeo_viernes.md`); rev falta. Sin probar.
- **Misiones del campo (13-11):** contador de Catalina corregido (1956 -> 256), lanzadores CAT y TRU, `coop-countryside` (autos de invitados, cosechadora, plantas); `TANDA_2026-11-13_claude_campo.md` (ahí lo que falta: carreras de César del campo); rev falta. Sin probar.
- **Badlands (13-11):** `coop-badlands` (testigo visto/perseguido por cualquiera) y `vehicle-damage-any-player` (genérico: daño del invitado a autos "solo daño del jugador"); `TANDA_2026-11-13_claude_badlands.md`; rev falta. Sin probar.
- **Carrera VS y billar (13-11, Sonnet en worktrees, revisado por Claude):** VS arranca a un instante común del server (`vs-race-sync`), HUD en 640x448, 3-4 corredores. Billar: snapshot robusto y logs `pool-view-*`; corrección Qoder del 14-11 para cámara/inicio, canal de estado de VIEW, inputs fiables consecutivos y matriz completa de bolas (`TANDA_2026-11-14_qoder_billar.md`, protocolo 0.4.53). Compilado y testbot PASS; sin probar en juego.
- **Los Santos (13-11 noche):** armas de pickups compartidas, Madd Dogg bicis, Management Issues autos, Gray Imports y OG Loc persecución, Green Sabre autos y paso a Badlands, Reuniting artilleros, auto compartido al llenarse el del host, lanzadores CRASH/CESAR/LA1FIN/BCRASH (`TANDA_2026-11-13_claude_los_santos.md`, ahí está lo que falta); rev falta. Registro por misión: `docs/MISIONES_HECHAS.md`.
- Drive-By SWEET4 `coop-drive-by` (T92), Los Sepulcros SWEET7 `coop-los-sepulcros` (T93), Running Dog SMOKE2 `coop-running-dog` (T94): `tareas/TANDA_2026-11-10_codex_T92.md` .. `T94.md`; rev falta. Wrong Side y Just Business probadas el 13-11 (falta solo: escena del tren que se escapa sin espera, `rule-wait-scene-skip`; escolta a 0,5 s).
- Autos de invitados (T98 `veh` + T97 por tramo + "al mínimo"): `mission-guest-vehicles-self-board`, `mission-host-driver-hint`, `mission-guest-car-host-reach`, `music1-garage-host-driver`, `mission-guest-car-sections`; `ParkSharedGuestCar` en las reglas T92-T96. Sin tanda propia (`INTERRUPTORES.md`, `TANDA_2026-11-11_claude_beach.md`); rev falta. **Abierto:** por qué el invitado al volante no cuenta (log `rule-guest-car-miss`).
- Life's a Beach MUSIC1: baile coop `coop-dance` (T54, `TANDA_2026-11-10_codex_t54.md`), `fade-guard` (T89), `dance-guest-story`, `music1-beach-arrival`, `mission-audio-zones` (`TANDA_2026-11-11_claude_beach.md`), `dance-side-by-side`, puntaje de equipo `dance-team-score` (`TANDA_2026-11-12_codex_dance_team_score.md`); rev falta salvo lo de 11-12.
- César SWEET6 `coop-lowrider` (T53 `TANDA_2026-11-10_codex_t53.md`, T88 `TANDA_2026-11-10_sonnet_T88.md`); rev falta.
- Home Invasion GUNS1 `coop-home-invasion` (T64/T69/T71/T74/T91: cajas por portador, ruido único, entrega; `TANDA_2026-11-10_sonnet_T91.md`) + `teleport-load-interior`, `mission-hold-on-entry` (11-12). Rev falta en T64-T91. T64 es parcial hasta probar T71. Garaje confirmado.
- Máquinas `coop-mission-machines` (T67 Air Raid / Supply Lines, T70 Robbing Uncle Sam, T75 New Model Army / Up Up and Away, Cop Wheels HEIST4 en `TANDA_2026-11-12_claude_abiertos.md`); rev falta salvo Cop Wheels. **Sin hacer:** cabrestante del Leviathan, grúa de Customs Fast Track (falta volcar memoria con el juego abierto), cajas de botín que se abren a tiros.
- Esperas y escenas: `mission-wait-scenes`, `mission-scene-prelude`, `scene-guest-end-near-host`, `mission-guest-train` (Catalyst arriba del tren), `train-sync-rail`; acciones con botón `mission-guest-actions` (T66: HEIST2, WUZI2, Catalyst); rev ok (11-12) / falta (T66).
- Lo del invitado cuenta `mission-guest-counts` (T63: Black Project, Green Goo, Vertical Bird, disparo/apuntado) y fotos `coop-photos` (T65: BCRASH1, SYN1, HEIST1); rev falta.
- Lanzadores y avisos: `guest-launcher` (T43/T44), progreso distinto, "cada uno guarda el suyo", `native-hints`, `mission-wait-notices`, `sync-local-text-vars`; esperas a 12 m; rev falta (sin tanda propia, ver `INTERRUPTORES.md`).
- Viejos del 2026-11-08, rev falta: T23 marcador de auto espera al host, T25 `SET_CHAR_AMMO`, T26 bala remota, T28 aliados `mission-ally-follow-area`, T18 puerta abierta `mission-interior-safety` (`T18_puerta_abierta_al_entrar.md`), T19 Vigilante (`T19_recompensa_vigilante.md`), T17 `mission-hunters=false`. T20 ambulancia: investigada, NO implementada (bug abierto). Paramédico: recompensa de salud para invitados, sin probar.
- Reclutas ambientales de Grove (G/H, `TANDA_2026-11-12_codex_pendientes_coop.md`, `..._recruit_dismiss.md`, `..._recruit_garage.md`, protocolo 0.4.45); rev falta.

**Cinemáticas**
- Compañeros `cutscene-partners` (T58) + `cutscene-partner-smooth` (11-12) + reglas por escena T86 + `scene-guests-visible` (T98 escenas) + puerta del mapa `cutscene-hide-extras` (T87): `TANDA_2026-11-10_codex_t58.md`, `..._T86.md`, `..._T87.md`; rev falta.
- CJ propio con su ropa: T48 (`TANDA_2026-11-10_cinematicas.md`), T84, `player-full-rebuild`. Intro independiente `intro-independent` (T81). NPC de misión visibles (T82). Rev falta.

**NPC / sync**
- NPC: `npc-anim-mirror` (T49), `emergency-dedupe` y `spawn-watch` (T50), `ped-damage-any-player`, interiores `interior-population-sync` (T83; pizzería arreglada 13-11, el que atiende se esconde solo detrás del del dueño). Rev falta salvo T76-T79 y 11-12 (ok).
- Jugador remoto: `player-anim-mirror`, `/actualizar` + `remote-revive-auto`, `own-static-blips` (cada uno conserva sus íconos del mapa), telemetría `perf-telemetry` (líneas `perf t=` cada 60 s en mirror.log). Rev ok (11-12) salvo `/actualizar` (falta).
- Crash VehicleStruct 127/127 (0x4C8F24): `TANDA_2026-11-12_codex_vehicle_struct_pool.md`; crashes del 2026-11-08 (GET_CHAR_AREA_VISIBLE 0x47B15F, pool de eventos): ver `docs/SISTEMAS.md`.

**Mundo y extras**
- Trenes `train-sync` (T62/T76/T80; el invitado aún no conduce), billar F7 `pool-two-players` (T55 + corrección 14-11; compilado, sin probar en juego), desafíos U/Y `activity-challenge` (T56), voz F4 `voice-chat` (T59), UPnP/código `upnp` (T61). Tandas `TANDA_2026-11-10_codex_t55.md`..`t62.md`; rev falta salvo T76-T79 y 11-12.

**Herramientas / launcher**
- Launcher CoopSA en Rust (`launcher/`: Jugar, identidad COOP SA, botón de actualización `update.rs` que corre ACTUALIZAR.bat con `CANAL`/`COOPSA_LANZADOR=1`): `TANDA_2026-11-11_glm_launcher_rust.md`, `..._codex_launcher_identidad.md`. Probado completo (13-11), incluida la flecha de actualización.

> Revisión pendiente de propuestas sin aprobar: `tareas/AUDIT_2026-11-10_sync_glm_informe.md`, `tareas/REVISION_GLM_2026-11-10.md` (hallazgos 14/19/22-24).

## Bugs abiertos (en este orden)
- **NPC con posicion NaN (2026-11-12, guardas agregadas el 13-11 sin probar: paquetes con NaN descartados, copia y dueño vuelven a una posición válida; falta la causa de fondo):** en GTA_JUGADOR2 un NPC propio (modelo 19, `c2v573`, creado por el juego) quedo con posicion NaN unos 2 s despues de un teletransporte del jugador (de 2741,-1999 a Grove), mientras el server borraba sus copias viejas y llegaban las de J1 (`ped-copy-fail reason=server-remove` + `ped-copy-created`, mirror.log t=23346). Sospechas: copia que paso a propia por traspaso ya con NaN (extrapolacion/suavizado sin chequeo de finito) o creacion de poblacion en el salto. Desde ahora el export lo lista en `bad_positions` y la prueba `npc` falla si aparece.
1. **FPS que mueren en sesiones largas (SIN arreglar):** dmp 2026-11-08 del amigo: commit privado 562 MB (vanilla 250-320), streaming 216/512 MB (`ms_memoryUsed` mide tamaño de CD, en RAM es 2-3x), PtrNodeSingleLink 74% (52k/70k), KEEP_IN_MEMORY 399 modelos/33 MB. Causa probable: churn de coop (2-4 jugadores) -> fragmentación del heap. Hecho: telemetría `perf-telemetry` y `weapon-model-release`. El exe ya es LARGEADDRESSAWARE (4 GB) en esta PC y 562 MB está lejos del límite de 2 GB, así que no es la causa. Falta: una sesión larga con `perf t=` para ver qué número sube. Modelos y animaciones que el coop deja fijos en memoria: lista en `tareas/REVISION_2026-11-14_claude.md` (autos copia, armas y trenes ya arreglados). Scripts: `crashamigo\analizar_streaming.py`, `memoria_dmp.py`.
2. **Carrera VS:** probar con 3-4 jugadores. Las dos cuentas atrás no están sincronizadas y el HUD está a ojo (revisar resoluciones). Tocar `CPRACE.txt` exige SB4 y misión más grande <= 69000 (hoy 68841). Faltan las carreras del aeropuerto.
3. Otras escenas con ventanas de tiempo como la del teléfono (misiones de Sweet): si algo se traba, muestrear las variables del script.
4. Ped de interior entregado con `interior-handover` apagado queda de pie o atraviesa paredes.
5. Sync de NPC: (a) policías/peatones duplicados: sin evidencia coop (los `dup-ped` eran del mismo cliente); (b) la vida de los NPC viaja en un byte (máx 255); (c) ocupantes de vehículo muertos en la copia y vivos en el dueño no se rearman; el interruptor `ped-damage-authority` no se negocia al conectar. **Aceptado, no retomar:** la copia del NPC que mata el dueño a veces tarda 1-2 s en caer.
6. **Animaciones de NPC copiados (testeo 14-11, medido):** policías agachados disparando "suben y bajan", giran a saltos, la animación "se repite". Medido con `tools/anim_grabar.py <pid> <segundos> <salida.jsonl>` en los dos juegos a la vez, `tools/anim_resumen.py` y `tools/anim_linea.py` (capturas en `build/logs_2026-11-14_anim/`, j = versión de main, k = experimento). En la copia (J1) la animación principal cambia 2-6 veces más que en el dueño (J2). Causa: la copia anima por su cuenta y `npc-anim-mirror` le pisa cada 0,1 s lo que no viene del dueño: la tarea del arma (`npc-aim-sync`) congela el disparo (COLT_COP 225) en 0,20 y lo reinicia contra el disparo y la recarga (227) del dueño; los giros de rumbo disparan TURN_R/L (DEFAULT 138) propios; el agacharse propio (WEAPON_CROUCH 55 / GUNCROUCHFWD 56). Probados y descartados el 14-11: suavizar el rumbo y mandar el agacharse de la IA (`npc-crouch-turn-sync`, revertido: peor la huida), y apagar la tarea del arma mientras llegan animaciones del arma (no subido: quedaron solos los giros y se veía peor). **Plan:** modo "títere" para copias con set reciente: que no se creen animaciones propias en la copia fuera de `ApplyAnimSet` (gancho en `CAnimManager::BlendAnimation` / `AddAnimation` que devuelva una asociación a peso 0 en vez de crearla, sin devolver nulo porque las tareas la usan), con los fogonazos por `PED_SHOT_SYNC` como hoy. Medir antes y después con las mismas herramientas.
6. Cierre sin log al empezar partida nueva con el otro en la cinemática del prólogo (2026-11-10 16:47 y 16:56; WER `abort()` en la DLL): ahora `abort/terminate` dejan crash log; repetir y mirar.

## Qué sigue
1. Que el dueño pruebe en el orden de `TESTEAR_HOY.md` (arriba lo más nuevo: tandas `claude_abiertos` y `claude_prompts`).
2. Seguir la historia en scripts originales según lo que se pruebe (estado por misión: `docs/MISIONES_MODO.md`). Las cadenas de San Fierro en adelante no tienen lanzador para invitados.
3. Cabrestante del Leviathan y grúa de Customs: volcar memoria con el juego abierto y hacerlas.
4. Launcher a futuro (decidido con el dueño 14-11): buscador e instalación de mods por instancias de GTA y descarga automática de dependencias. Espera a tener popularidad y la autorización de MixMods para usar su dominio; nunca distribuir archivos de Rockstar ni resubir mods sin permiso del autor. Hoy el launcher solo revisa y avisa (`launcher/src/mods.rs`).

## Decisiones del dueño
- **Descartado, no retomar:** Ryder u otro seguidor que suba al auto del invitado, puntaje VS de baile y lowrider (en equipo sí), Freddy (TWAR7) reaccionando a los invitados. T30 (auto de 4 puertas en Sweet's Girl) y T45 (ver a Cesar Vialpando de otro jugador): se dejan como están. Vigilante nivel 12: muy a futuro. Nines and AKs: subida/bajada del invitado y paracaídas rígido, aceptados.
- César Vialpando pasa a coop (puntaje en equipo) e individual. Barras y contadores de una misión coop son **uno solo para todos** (ej. ruido de Home Invasion). De sa-coop (MIT) solo lo que no rompe las reglas (nada de guardar el progreso del invitado en el host).
- Anotado para más adelante: indicaciones distintas por invitado ("volvé a subirte a tu bici" solo al que se bajó).
- Decisiones fijas (dinero/estrellas propios, abandonar, mundo sin pausa, etc.): `AGENTS.md`.

## Lecciones
- Trampas generales (CRLF, asm, SB4, offsets de `main.scm`, minúsculas en nombres de script, `GetAsyncKeyState`, `FailCurrentMission`...): ver AGENTS.md > Trampas.
- **Eventos de plugin-sdk antes de `CCore::Init`:** el primer `+=` instala el gancho; si después un `RedirectCall` pisa la misma dirección (`PatchSCM` 0x748CFB), el evento no corre nunca (pasó con `initGameEvent`: nadie se conectaba). Registrarlo solo después de `CCore::Init`.
- Un guardado con `$onmission = 1` y sin el script `PSAVE1` esperando deja al jugador "en misión" para siempre. El progreso de historia es **por jugador**; la misión que arranca en coop la elige el contador del host.
- **Depurar scripts desde afuera:** variables locales de misión = `LocalVariablesForCurrentMission` (0xA48960, `n@` = índice n); scripts activos desde `CTheScripts::pActiveScripts` (0xA8B42C; nombre +8, IP +0x14, base +0x10). Muestrear cada 20 ms con `ReadProcessMemory`. En `.dmp`: Memory64List, `ScriptParams` (0xA43C78), pool de peds (0xB74490; bit 0x80 = libre).
- `PROBAR_SOLO` tiene un solo CJ de cinemática por proceso (objeto CSPLAY, modelo 1) y el ped local oculto; modelos 0 y 1 comparten el TXD `player`.
- Entidades remotas que "no se ven pero chocan": comparar `m_nAreaCode` con el del jugador local (el estadio de carreras es el 7).
- Un script de misión puede mandar su estado por `MINIGAME_VS_SCORE` con un `gameId` propio (200 = progreso de carrera) leyendo sus variables, sin tocar el script.
