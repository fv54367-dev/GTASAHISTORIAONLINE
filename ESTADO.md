# ESTADO — gtasacoopnuevo

> **2026-11-16 · protocolo 0.4.56-alpha (`shared/config.h`) · último tag `probada-2026-11-16`.** Todo lo de abajo está instalado en `GTA_JUGADOR1/2/3` y en el server único `GTA_JUGADOR1\SERVIDOR\` (PROBAR_SOLO y CoopSA usan el mismo desde el 16-11), scripts originales (`vanilla-scripts=true`). Historial: `git log` y tags `probada-*`. Rumbo: `docs/PLAN_CPP.md`. Qué probar: `TESTEAR_HOY.md`. Dónde está cada cosa: `docs/INDICE.md`.

## Cómo se prueba
- `PROBAR_SOLO.bat`: server + `GTA_JUGADOR1` (host, izquierda) + `GTA_JUGADOR2` (derecha); `JUGADORES=3` abre el tercero. Chat: T o F6 (`/mision /igualar <jugador> /guardar /guardarsv /municion /actualizar /ayuda`); F1 modo coop/individual; F8 trucos.
- Logs junto a `gta_sa.exe` (se borran al actualizar: **leerlos antes**): `CoopAndreas_mirror.log` (`mission-start/end/blocked`, `mission-fail-check`, `guest-fell`), `CoopAndreas_cutscene.log`, `CoopAndreas_crashes\*.log` + `.dmp`. Memoria viva: `ScriptSpace+1808` contador de Sweet, `+1636` `$onmission`, `+3536` `$created_save_blips` (`tools\leer_estado_vivo.py`).

## Pendiente (revisión y prueba)
> Todo "SIN PROBAR en juego". `rev` = revisión de diff por Claude (falta / ok). Cómo funciona lo hecho y la evidencia técnica: `docs/SISTEMAS.md`; el detalle de cada ítem, en su tanda. Lo confirmado se borra (queda en git y tags). Los crashes de sesión larga no se prueban a propósito (watches `eventpool-peak`, `event-pool-full`, `colmodel-peak` corren solas).

**La misión en Ariane (16-11)** (`tareas/TANDA_2026-11-16_claude_mision_en_ariane.md`): `vivo.txt` cada segundo con F5 prendido; botones TRAER/GUARDAR/QUE_SELECCIONE en `GTA_EDITOR` (`tools/editor/mision_ariane.py`); camionetas en Ariane = autos de invitados. Probado contra Ariane con datos de ejemplo, sin el juego.

**Reglas de misión en datos (16-11)** (`tareas/TANDA_2026-11-16_claude_reglas_datos.md`): `CMissionRulesData` lee `reglas_misiones.txt` (paquete) y `reglas_prueba.txt` (botón de F5); acciones auto_invitado, invitado_baja, invitado_sube, dar_arma, esperar_a_todos por offset o zona; solo el dueño del script, sin protocolo nuevo. Compilado, sin probar.

**Editor de misiones, etapa 1 (16-11)** (`tareas/TANDA_2026-11-16_claude_editor_etapa1.md`): F5 con `mission-editor=true`; panel misión/offset/opcodes/entidades, pausa por time scale 0, cámara libre, marcas y recorridos a `CoopAndreas\editor\`. Compilado, sin abrir en juego.

**Launcher: carpeta de partidas (16-11)** (`tareas/TANDA_2026-11-16_claude_carpeta_partidas.md`): botón carpeta en PARTIDAS; escribe `user-dir` del ini local (la clave que ya leía el cliente), copia `gta_sa.set`/`coopandreas.ini` si faltan. Sin probar.

**Launcher: servidores en tu red (16-11)** (`tareas/TANDA_2026-11-16_claude_launcher_servidores.md`): pantalla SERVIDORES con los servers de la red local; tocar uno conecta. Sin probar con otra PC.

**Launcher: actualizador propio (16-11)** (`tareas/TANDA_2026-11-16_claude_launcher_actualizador.md`): la flecha de CoopSA baja el canal, verifica el sha256, respalda en `_backup_mod`, reemplaza (CoopSA.exe en uso → `.old`) y se reabre; si falla ofrece ACTUALIZAR.bat. Instalación probada contra una carpeta falsa (`cargo test -- --ignored install_main`); sin probar desde la ventana.

**Tanda domingo 16-11** (`tareas/TANDA_domingo_2026-11-16.md`, rama `tanda-domingo`): F1 cinemáticas con un solo CJ o varios (`cutscene-show-others`, local); carreras: tecla 4 sale del marcador, la tabla POSICIONES sigue aunque descalifiquen al otro (tachado en rojo, "DQ") y sale en todas las carreras, también solo contra NPC (`vs-race-board`); Home Invasion: un Greenwood para los invitados que no entran en la camioneta (`coop-home-invasion`). Compilado en el CI público; sin probar.

**Íconos de contacto 15-11 noche:** `contacts-follow-host`: el invitado en coop ve los contactos (ícono + marcador amarillo) del host; arregla el ícono que quedaba de una misión ya pasada en coop y los contactos adelantados; al guardar quedan solo los propios (`TANDA_2026-11-15_claude_contactos_host.md`). Rev falta. Sin probar.

**Pedidos 15-11 noche:** aviso de horario solo abajo (sin la caja de arriba a la izquierda); Home Invasion sin teletransporte (el invitado entra por la puerta `burhous`) y la cámara espejo no se copia si el dueño está en otra área (`camera-mirror-interior-guard`); 8-Track: el invitado que aceptó y cuyo script de carrera no pasó por la retención avisa ARRIVED igual y queda retenido hasta el GO (logs `vs-lobby-tx/rx`, `vs-lobby-arrived-late`); armas del script copiadas a los invitados `mission-guest-weapon-parity` (sin Tec9 inventada en Drive-By/Wrong Side). Causa exacta del 8-Track sin confirmar (no había log del invitado). Sin probar.

**High Stakes 15-11 tarde:** HUD = solo la tabla POSICIONES (Pricedown, con reloj), ocultado del panel nativo más amplio (log `high-stakes-native-hud-hidden`); grilla del invitado con rumbo de un NPC si el host va de acompañante (antes rumbo 0 = auto de costado); `cutscene-keep-seat` general: el invitado vuelve a su asiento tras cualquier cinemática replicada. Sin probar.

**Revisión cruzada del 14-11** (`tareas/REVISION_2026-11-14_claude.md`): 13 arreglos compilados sin probar, más la lista de lo encontrado y no arreglado (causas posibles de `rule-guest-car-miss`, memoria que queda fija).

**Pedidos de Lyrax (rama `peticiones-lyrax` unida a main el 13-11, protocolo 0.4.49)**
- Pedidos de Lyrax: TAB, `/tpm` y `/fijar` confirmados; falta el marcador del auto del invitado `guest-car-blip-hide` (`tareas/TANDA_2026-11-13_claude_lyrax.md`); rev falta (escrito por Claude, sin revisión cruzada).

**Misiones de historia**
- **Testeo del sábado noche (15-11, 5 Sonnet en worktrees, revisado e integrado por Claude):** F2 sin HUD, Home Invasion cámara, garaje y lowrider de César, HUD de High Stakes, blips al terminar Big Smoke/Ryder, auto doble de Tagging Up Turf, cinta de la intro, Drive-Thru, OG Loc, saltear viaje general, Catalyst auto extra y cajas, Robbing Uncle Sam (`TANDA_2026-11-15_claude_testeo_sabado.md`). Sin probar.
- **Testeo del viernes y pedidos del 14-11:** `mission-no-auto-board`, `mission-entry-no-teleport`, `mission-wide-car-on-screen`, `mission-scene-skip-no-control`, `cutscene-table-fallback`, `intro-follow-host`, `random-cops-cap`, `handover-proximity` (server), `npc-driveby-sync`, `npc-synced-pose-keep`, `mod-check` (server, protocolo 0.4.51) y revisión de mods del launcher (`TANDA_2026-11-14_claude_testeo_viernes.md`); rev falta. Sin probar.
- **Misiones del campo (13-11):** contador de Catalina corregido (1956 -> 256), lanzadores CAT y TRU, `coop-countryside` (autos de invitados, cosechadora, plantas); `TANDA_2026-11-13_claude_campo.md` (ahí lo que falta: carreras de César del campo); rev falta. Sin probar.
- **Badlands (13-11):** `coop-badlands` (testigo visto/perseguido por cualquiera) y `vehicle-damage-any-player` (genérico: daño del invitado a autos "solo daño del jugador"); `TANDA_2026-11-13_claude_badlands.md`; rev falta. Sin probar.
- **Pedidos del sábado (14-11, Claude + 5 Sonnet en worktrees, revisado e integrado por Claude):** oferta VS arriba a la izquierda, sin HUD viejo, menú de voz, audio de misión sin repetir (`mission-audio-guard`), subida al auto en Nines and AK's, Tec9 con munición del script, falla si muere la empleada de la tienda, trucos anunciados (`CHEAT_ANNOUNCE`, protocolo 0.4.54), F9 de a dos, barcos (`remote-boat-sync`), reclutas para todos, paramédico con ambulancia del invitado, horario de lanzadores y aviso de espera sin parpadeo, lanzador de Sweet que se perdía al guardar (`TANDA_2026-11-14_claude_sabado.md` y `..._sonnet_*.md`). Sin probar.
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

> Revisión pendiente de propuestas sin aprobar: `tareas/AUDIT_2026-11-10_sync_glm_informe.md`, `tareas/REVISION_GLM_2026-11-10.md` (hallazgos 14/19/22-24).

## Bugs abiertos (en este orden)
- **NPC con posicion NaN (2026-11-12, guardas agregadas el 13-11 sin probar: paquetes con NaN descartados, copia y dueño vuelven a una posición válida; falta la causa de fondo):** en GTA_JUGADOR2 un NPC propio (modelo 19, `c2v573`, creado por el juego) quedo con posicion NaN unos 2 s despues de un teletransporte del jugador (de 2741,-1999 a Grove), mientras el server borraba sus copias viejas y llegaban las de J1 (`ped-copy-fail reason=server-remove` + `ped-copy-created`, mirror.log t=23346). Sospechas: copia que paso a propia por traspaso ya con NaN (extrapolacion/suavizado sin chequeo de finito) o creacion de poblacion en el salto. Desde ahora el export lo lista en `bad_positions` y la prueba `npc` falla si aparece.
1. **FPS que mueren en sesiones largas (SIN arreglar):** dmp 2026-11-08 del amigo: commit privado 562 MB (vanilla 250-320), streaming 216/512 MB (`ms_memoryUsed` mide tamaño de CD, en RAM es 2-3x), PtrNodeSingleLink 74% (52k/70k), KEEP_IN_MEMORY 399 modelos/33 MB. Causa probable: churn de coop (2-4 jugadores) -> fragmentación del heap. Hecho: telemetría `perf-telemetry` y `weapon-model-release`. El exe ya es LARGEADDRESSAWARE (4 GB) en esta PC y 562 MB está lejos del límite de 2 GB, así que no es la causa. Falta: una sesión larga con `perf t=` para ver qué número sube. Modelos y animaciones que el coop deja fijos en memoria: lista en `tareas/REVISION_2026-11-14_claude.md` (autos copia, armas y trenes ya arreglados). Scripts: `crashamigo\analizar_streaming.py`, `memoria_dmp.py`.
2. **Carrera VS:** probar con 3-4 jugadores. Las dos cuentas atrás no están sincronizadas y el HUD está a ojo (revisar resoluciones). Tocar `CPRACE.txt` exige SB4 y misión más grande <= 69000 (hoy 68841). Faltan las carreras del aeropuerto.
3. Otras escenas con ventanas de tiempo como la del teléfono (misiones de Sweet): si algo se traba, muestrear las variables del script.
4. Ped de interior entregado con `interior-handover` apagado queda de pie o atraviesa paredes.
5. Sync de NPC: (a) policías/peatones duplicados: sin evidencia coop (los `dup-ped` eran del mismo cliente); (b) la vida de los NPC viaja en un byte (máx 255); (c) ocupantes de vehículo muertos en la copia y vivos en el dueño no se rearman; el interruptor `ped-damage-authority` no se negocia al conectar. **Aceptado, no retomar:** la copia del NPC que mata el dueño a veces tarda 1-2 s en caer.
6. **Animaciones de NPC copiados (testeo 14-11, medido):** policías agachados "suben y bajan", giran a saltos. Causa: la copia anima por su cuenta y `npc-anim-mirror` le pisa cada 0,1 s lo que no viene del dueño. Plan: modo "títere" (gancho en `CAnimManager::BlendAnimation`/`AddAnimation`). Medición, lo descartado y el plan: `tareas/BUG_2026-11-14_animaciones_npc_copia.md`.
6. Cierre sin log al empezar partida nueva con el otro en la cinemática del prólogo (2026-11-10 16:47 y 16:56; WER `abort()` en la DLL): ahora `abort/terminate` dejan crash log; repetir y mirar.

## Qué sigue
> Actualizado 2026-11-16 (sesión larga: repo público, marca, launcher). Lo de antes de esa fecha quedó en git.

1. **Migrar los nombres viejos** (`CoopAndreas\`, `coopandreas.ini`, `CoopAndreasSA.dll`, `CoopAndreas_crashes`, `CoopAndreas_version.txt`, `coopandreas.zip`) a nombres COOP San Andreas: cliente y proxy leen los dos (nuevo primero), y el actualizador del launcher (`update.rs::install`) renombra lo del jugador. Toca cliente, proxy, CI y ACTUALIZAR.bat.
2. **Lista pública de servers** (los que se anotan en el repo público): el dueño dijo que por ahora alcanza con la red local.
3. README del repo público: lo dicta el usuario (hay uno provisorio en `publico/README.md`). Cambiar la frase "no incluye archivos del juego" (scm/ trae los scripts del juego modificados).
4. Pendientes de prueba en `TESTEAR_HOY.md` (tanda domingo: cinemáticas 1 CJ, carreras, Home Invasion).
5. Editor de misiones tipo Unity/Godot (pedido del dueño 2026-11-16): plan en `docs/PLAN_EDITOR_MISIONES.md` (fork de Ariane + enlace en vivo al GTA + reglas por misión en datos + chat IA). Sigue la etapa 0: el dueño prueba Ariane. El F5 del cliente queda apagado como enchufe del lado del juego.
6. Ideas a futuro hablados con el usuario (sin apuro): reglas de misión como tabla de datos en vez de un `if` por misión; partir `CMissionSyncRules.cpp`; tuneo de vehículos sincronizado; modo libre aparte para 8-16 jugadores.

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
