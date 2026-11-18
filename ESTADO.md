# ESTADO — contexto técnico

Para saber qué se prueba y qué reportó el usuario, consultá [TESTEAR_HOY.md](TESTEAR_HOY.md) en la rama activa. Las notas de este archivo sirven para diagnosticar y orientar el trabajo pedido. Para buscar sistemas, ver [docs/INDICE.md](docs/INDICE.md).

## Entorno

- El mod usa scripts originales (`vanilla-scripts=true`). `PROBAR_SOLO.bat` y CoopSA usan el server de `GTA_JUGADOR1\SERVIDOR\` (configuración local desde el 16-11).
- Chequeá la rama y los cambios locales con `git status -sb`. La versión del protocolo del código está en `shared/config.h`. El historial de builds probados está en los tags `probada-*`. Para verificar el build instalado, mirá la etiqueta de CoopSA o `CoopAndreas_version.txt` en la instalación correspondiente.
- Los logs se guardan al lado de `gta_sa.exe`. Consultá `CoopAndreas_mirror.log`, `CoopAndreas_cutscene.log` y `CoopAndreas_crashes\` antes de actualizar. El detalle del entorno y de publicación está en [WORKFLOW.md](WORKFLOW.md).

## Diagnósticos técnicos

- **Crash del HUD nativo (18-11 19:30, local-e453b50).** El GTA 2 cerró al dibujar la réplica de «Información». El volcado ubica el fallo en `CMenuManager::DrawWindow`, `0x573F08`. La instrucción intenta leer la clave GXT y recibe en EDI `0x43E17285`, que era una coordenada del rectángulo pasada por valor. El ejecutable espera una referencia a `CRect` como primer argumento. Se llama con la firma explícita. El volcado original está en `GTA_JUGADOR2/CoopAndreas_crashes/2026-11-18_19-30-02.dmp`.

- **HUD del billar (capturas del 18-11).** El build local-43376c3 permitió varios tiros de ambos y mantuvo la mesa sincronizada. En la vista del invitado faltaban ayudas, el indicador de impacto y los números de bolas embocadas. La [tanda de HUD](tareas/TANDA_2026-11-18_billar_hud.md) transmite dibujos y claves admitidos de POOL2 y usa los recursos locales para mostrarlos con el protocolo 0.4.59-alpha.

- **Cierre de billar observado en vivo (18-11, local-3d2a6c4).** En el turno 1, POOL2 baja al tirador para ocultarlo durante la vista de apuntado. La posición real quedó a 8,1 m de la mesa y el filtro descartó las vistas a partir de `t=12758656`. El invitado agotó el tiempo de espera y cerró en `t=12763656`. El host recibió END, saltó a la limpieza nativa desde la etapa 5 y quedó en el vacío. La [tanda de continuidad](tareas/TANDA_2026-11-18_billar_continuidad.md) representa el tirador oculto sin bajar al invitado, restaura al dueño tras la salida forzada y transmite la ayuda y el estado de la mesa en protocolo 0.4.58-alpha.

- **Billar de a dos (18-11, `local-e1d5e01` en ambos GTA).** F7 llega al dueño (`pool-join-rx ok=1`). `pool-start` en `t=10467140` confirma que POOL2 entró en modo de dos jugadores. El invitado recibe la vista primero con 17 objetos y 0 copias, pide los modelos y luego registra `balls=18 mirrors=18 table=1` en `t=10469171`. El campo `balls` cuenta objetos de la mesa, incluidos tacos. El dueño termina POOL2 en `t=10470140`, a los tres segundos y con el último turno publicado en 0. Los logs no identifican quién inició la salida ni si las copias se dibujaron. La [tanda de arranque](tareas/TANDA_2026-11-18_billar_arranque.md) conserva el par tras START y agrega registros del motivo de salida, la etapa y la visibilidad de la bola blanca. `b992ea2` adaptó partes de `Pool.cpp` de sa-coop (MIT) sobre T55. Acá F7 arranca desde la pantalla de apuesta y la vista incluye mesa y objetos en el mismo paquete. La referencia espera la confirmación del dueño, sincroniza la mesa y los objetos por separado y usa opcodes nativos para aplicar área y visibilidad.

- **Well Stacked (Ryder).** Causa raíz confirmada (18-11, `8caa22d`): el script ambiental PCHAIR reproduce las poses FF_Sit_* del bloque FOOD con el opcode 0x0812 (TASK_PLAY_ANIM_NON_INTERRUPTABLE), que deja una asociación PARCIAL (grupo -1) sin task en la cadena primaria (log del host: task=200, slots primarios vacíos, el idle parado como animación de cuerpo entero más fuerte). El publicador exigía un task de anim nombrada para aceptar parciales y la pose nunca se enviaba (has=0 named=0). El barman anda porque BARGUY usa 0x0605, que sí deja task. `f4449ad` relajó m_bPlaying pero no era la causa. `8caa22d` acepta la parcial nombrada con blend > 0.5 para actores de interior haya task o no; diagnóstico nuevo `interior-anim-owner-part`. CONFIRMADO en juego por el usuario (18-11, build local con `8caa22d`, tag `probada-2026-11-18`): los comensales se ven sentados también en el invitado. Evidencia: `images/npcs`, commits `0d2fc60`, `e1d5e01`.
- **NPC con posición NaN.** El 12-11, tras un teletransporte a Grove, el NPC `c2v573` tomó una posición inválida. Las guardas del 13-11 descartan paquetes inválidos y recuperan coordenadas válidas. El export de diagnóstico los lista en `bad_positions`. La causa de fondo sigue por identificar.
- **Caída de FPS en sesiones largas.** El volcado del 08-11 registró 562 MB privados, streaming 216/512 MB y PtrNodeSingleLink al 74 %. El ejecutable local ya admite 4 GB. La fragmentación sigue siendo una hipótesis. Para investigar, comparar `perf t=` en una sesión afectada y consultar [la revisión del 14-11](tareas/REVISION_2026-11-14_claude.md).
- **Animaciones de copias de NPC.** El 14-11 se registraron policías agachados que suben y bajan y giros a saltos. La copia anima localmente y `npc-anim-mirror` corrige su estado cada 0,1 s. Evidencia y propuesta en [el informe del 14-11](tareas/BUG_2026-11-14_animaciones_npc_copia.md).
- **Traspaso en interiores.** Con `interior-handover` apagado se observó que una copia transferida quedaba de pie o atravesaba paredes. En otros reportes, las líneas `dup-ped` correspondían al mismo cliente. La vida de NPC viaja en un byte, los ocupantes de copia que murieron antes que los del dueño no se rearman y `ped-damage-authority` se configura por cliente.
- **Crash y cierre temprano.** `anim-destroy-notify` deja evidencia de callbacks de animación al destruir un clump (caso Merit, `0x81214A`). El cierre del prólogo del 10-11 era un `abort()` en la DLL. El gancho de `abort/terminate` ahora deja log. Ante un reporte nuevo, comparar el código de excepción y los logs de ambos GTA.
- **Carreras.** La prueba de 3–4 está en la lista activa. La sincronización del arranque usa `vs-race-sync`. Si hay que modificar `CPRACE.txt`, revisar el límite SCM de 69.000 bytes en `WORKFLOW.md`.
- **Lobby de 8-Track y vehículos de misión.** Para investigar una llegada que no cuenta en el lobby, buscar `vs-lobby-tx/rx` y `vs-lobby-arrived-late`. Si el invitado va al volante y el vehículo no cuenta para la misión, buscar `rule-guest-car-miss` en el log de la autoridad.
- **Ryder directo en una partida de prueba.** Con `$flag_intro_mission_counter = 1`, el script `INT` habilita INTRO2 en el marcador de la casa de Ryder (2459.55, -1687.75).

- **Visión del invitado en billar.** El build local-6a91bfd llegó al turno 1 y registró las etapas 5, 7 y 8. La [tanda de turnos](tareas/TANDA_2026-11-18_billar_turnos.md) muestra de quién es el turno y sincroniza el retroceso sobre la animación que controla el script nativo.

## Decisiones y trabajo a futuro

- `story-help-ask=false` desde el 17-11. Con progresos distintos se mantiene el bloqueo en el lanzador. El diseño de la oferta opcional está en [su tanda](tareas/TANDA_2026-11-17_claude_ayudar_opcional.md).
- El dueño eligió mantener la lista de servidores del launcher en la red local por ahora. Quedan como temas para cuando los pida la migración de nombres internos a COOP San Andreas y el README público que quiere dictar.
- Ideas de más adelante: reglas de misión basadas en datos, dividir `CMissionSyncRules.cpp`, tuneo sincronizado, indicaciones particulares por invitado y modo libre para 8–16.
- Referencias de revisión técnica: [revisión del 14-11](tareas/REVISION_2026-11-14_claude.md), [auditoría de sync](tareas/AUDIT_2026-11-10_sync_glm_informe.md) y [revisión GLM](tareas/REVISION_GLM_2026-11-10.md). Las tandas describen el trabajo y la evidencia de su fecha.

## Otras decisiones del dueño
- **Descartado, no retomar:** Ryder u otro seguidor que suba al auto del invitado, puntaje VS de baile y lowrider (en equipo sí), Freddy (TWAR7) reaccionando a los invitados. T30 (auto de 4 puertas en Sweet's Girl) y T45 (ver a Cesar Vialpando de otro jugador): se dejan como están. Vigilante nivel 12: muy a futuro. Nines and AKs: subida/bajada del invitado y paracaídas rígido, aceptados.
- César Vialpando pasa a coop (puntaje en equipo) e individual. Barras y contadores de una misión coop son **uno solo para todos** (ej. ruido de Home Invasion). De sa-coop (MIT) solo lo que no rompe las reglas (nada de guardar el progreso del invitado en el host).
- Decisiones fijas (dinero/estrellas propios, abandonar, mundo sin pausa, etc.): `AGENTS.md`.

## Lecciones
- Trampas generales (CRLF, asm, SB4, offsets de `main.scm`, minúsculas en nombres de script, `GetAsyncKeyState`, `FailCurrentMission`...): ver AGENTS.md > Trampas.
- **Eventos de plugin-sdk antes de `CCore::Init`:** el primer `+=` instala el gancho; si después un `RedirectCall` pisa la misma dirección (`PatchSCM` 0x748CFB), el evento no corre nunca (pasó con `initGameEvent`: nadie se conectaba). Registrarlo solo después de `CCore::Init`.
- Un guardado con `$onmission = 1` y sin el script `PSAVE1` esperando deja al jugador "en misión" para siempre. El progreso de historia es **por jugador**; la misión que arranca en coop la elige el contador del host.
- **Depurar scripts desde afuera:** variables locales de misión = `LocalVariablesForCurrentMission` (0xA48960, `n@` = índice n); scripts activos desde `CTheScripts::pActiveScripts` (0xA8B42C; nombre +8, IP +0x14, base +0x10). Muestrear cada 20 ms con `ReadProcessMemory`. En `.dmp`: Memory64List, `ScriptParams` (0xA43C78), pool de peds (0xB74490; bit 0x80 = libre).
- `PROBAR_SOLO` tiene un solo CJ de cinemática por proceso (objeto CSPLAY, modelo 1) y el ped local oculto; modelos 0 y 1 comparten el TXD `player`.
- Entidades remotas que "no se ven pero chocan": comparar `m_nAreaCode` con el del jugador local (el estadio de carreras es el 7).
- Un script de misión puede mandar su estado por `MINIGAME_VS_SCORE` con un `gameId` propio (200 = progreso de carrera) leyendo sus variables, sin tocar el script.
