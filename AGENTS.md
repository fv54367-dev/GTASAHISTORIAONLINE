# AGENTS.md — reglas canónicas del proyecto (todas las IAs y personas)

> Codex lo lee automáticamente al arrancar en este repo. Claude Code entra por `CLAUDE.md` (que apunta acá) y cualquier otra IA debe empezar por este archivo.
> **Sesión nueva:** leé este archivo, `ESTADO.md`, `docs/REQUISITOS.md`, `docs/PLAN_CPP.md` y la tanda más nueva (`tareas/TANDA_*.md`). El resto, solo cuando la tarea lo pida (tabla al final).

## Proyecto
GTA San Andreas modo historia en **cooperativo de 2 a 4 jugadores** (PC, 1.0 US, `gta_sa.exe` 14.383.616 bytes). Fork propio de CoopAndreas (GPL-3.0, autor original Tornamic; ENet + plugin-sdk). Server con autoridad: dueños de entidades, traspaso, guardado central, modo prueba de 2 instancias en la misma PC.
- **Objetivo del usuario: un buen GTA SA coop.** Si hace falta REESCRIBIR lo hecho antes, se reescribe — evaluando con evidencia, no por capricho.
- Licencia GPL-3.0; sin archivos de Rockstar. Crédito a Tornamic/CoopAndreas en `NOTICE.md`.
- Cada cliente corre su `main.scm`; el script de misión corre en el **dueño** y con `Coop.EnableSyncingThisScript()` replica sus opcodes (`client/src/COpCodeSync.cpp`). La capa espejo C++ (`CMissionMirror`, `CMirrorBlips`, `CMirrorPickups`, `CCameraMirror`, `CMissionAreaMarkers`) y las reglas de misión (`CMissionSyncRules`, `CSideMissionRules`) hacen el resto. Rumbo estratégico: `docs/PLAN_CPP.md` (fases 0–6, volver al `main.scm` original).

## Regla dura de rutas
- **Nunca escribir fuera de `E:\juegos\gtasacoopnuevo`.** No tocar `D:\GTA SERVER`, `C:\Users\nose2\Desktop\claude code\CoopAndreas`, ni el repo `porahoranoname` (solo lectura).
- **Toda la documentación del proyecto vive dentro de este repo** (`AGENTS.md`, `CLAUDE.md`, `ESTADO.md`, `WORKFLOW.md`, `TESTEAR_HOY.md`, `INTERRUPTORES.md`, `PROMPT_NUEVA_SESION.md`, `docs/`, `tareas/`). **No** crear ni editar `.md` del proyecto en la raíz `E:\juegos\gtasacoopnuevo` (ahí solo quedaron stubs y cosas de esta PC).
- Fuera del repo quedan (específicos de esta PC): `tools\` (build/instalación/SB4), los `.bat`, `.claude\`, `.mcp.json`, los GTA de prueba `GTA_JUGADOR*\`, `_refs\`, `respaldos\`, `parches\`, `server\`.
- `_refs\` = repos de referencia **solo lectura**. No commitear ni leer entero `build\`, `third_party\`, `GTA_JUGADOR*\`.

## Quién hace qué (multi-IA, actualizado 2026-11-07)
- **Claude Code (Opus): orquestador.** Decide, escribe las tareas, revisa diffs, compila, instala, verifica. No escribe a mano el código pesado salvo algo rápido o delicado (CRLF, hooks, protocolo).
- **Codex: escritor** (desde 2026-11-03). Tareas con `tools\correr_tareas.py` (motor codex por defecto; `MOTOR=opencode` de respaldo) y resúmenes de crashes con `tools\codex_resumen.py`. Todo lo que sale queda **SIN REVISAR** hasta que el orquestador revisa el diff.
- **GLM/ZCode: tercer par de ojos** (verificado 2026-11-07): revisión cruzada de diffs, segundas opiniones de crashes, hallazgos que los otros dos no vieron. Nunca decide solo. Tres formas:
  - **ZCode CLI headless** (usa la suscripción de Z.ai ya logueada en esta PC): `node "C:\Users\nose2\AppData\Local\Programs\ZCode\resources\glm\zcode.cjs" -p "pregunta" --mode plan --cwd <carpeta>` (`--mode plan` = solo lectura, ideal para revisar). Requiere haber elegido un modelo default UNA vez en la TUI de ZCode (`/model`); sin eso falla con "Select a model before sending a message" y v0.17.1 no tiene flag `--model`. En el Coding Plan consume 1.5x créditos.
  - **opencode con GLM gratis** (sin key): `opencode run -m opencode/glm-5.3-flash-free "tarea"` (ya está en la lista de respaldo de `tools\correr_tareas.py`). Con key del plan: `opencode auth login` → "Z.AI Coding Plan" → `opencode run -m zai-coding-plan/glm-5.3 "tarea"`.
  - **`tools\preguntar_glm.py`** (script propio): `python -I tools\preguntar_glm.py "pregunta" [--archivo <ruta>]`. Requiere key en `GLM_API_KEY` o `%USERPROFILE%\.zai_plan_key` (nunca en el repo). Ojo: el Coding Plan está restringido a herramientas oficiales (Claude Code, Codex, opencode, ZCode); un script propio es zona gris — para eso está ZCode CLI u opencode.
- **El amigo (su PC, su Codex):** trabaja en su clon siguiendo la convención anti-pisada. No puede probar con 2 GTA (eso lo hace el dueño de esta PC con `PROBAR_SOLO.bat`).
- Subagentes de Claude Code (Explore, general-purpose) permitidos y recomendados para paralelizar; **revisar siempre lo que devuelven contra estas reglas** (el 2026-10-25 un port rompía los blips por jugador y se detectó en la revisión).

## Convención anti-pisada (tandas)
1. **Una tanda = un archivo** `tareas/TANDA_<fecha>_<quien>.md` con: objetivo, lista exacta de archivos a tocar, restricciones (CRLF, no tocar X), criterio de aceptación y "respondé con un resumen de ≤10 líneas". **Antes de tocar código, crear el archivo de la tanda**: quien no está en la tanda, no toca esos archivos (si hay solapamiento, se coordina en el archivo).
2. **`main` siempre compila** (cliente y server). Un commit por punto (para revertir uno solo), mensajes en español con prefijo `feat:`/`fix:`/`refactor:`/`net:`/`docs:`. Push chico y frecuente; `git pull --rebase` antes de pushear.
3. **El amigo trabaja en rama** `tanda/<fecha>-<nombre>` y manda PR (o lo mergea el orquestador). `main` es siempre la instalable.
4. **`dist\` solo con cosas probadas en juego.** El que prueba es el dueño de esta PC. Un commit `dist:` = nueva versión que el amigo baja con `ACTUALIZAR.bat`.
5. **Protocolo (`shared/network`): un solo dueño por tanda.** Quien cambia el protocolo sube la versión de `shared/config.h`, lo anuncia en su tanda, y el otro rebasea antes de seguir tocando.
6. Al terminar cada punto: anotarlo en la tanda, en `TESTEAR_HOY.md` (cómo probar) y en "Hecho SIN PROBAR" de `ESTADO.md`. Lo que el usuario confirma **se borra** de toda la documentación (queda en git y en el tag `probada-AAAA-MM-DD`); no hay sección de "confirmado".

## Cómo trabajar
0. **Usar MUCHO `_refs\gta-reversed`** (pedido del usuario): es el C++ reescrito del exe. Antes de parchear por dirección, de hookear o de inventar, buscar la función real (`grep -rn <dirección|nombre> _refs\gta-reversed\source`), su semántica e invariantes. Preferir copiar o llamar la función del propio juego antes que dibujar/simular algo nuestro. Citarlo en commits y en `ESTADO.md`.
1. **Evidencia primero:** un crash se investiga con el log (`GTA_JUGADOR*\CoopAndreas_crashes\*.log`, backtrace y base de nuestra DLL), el desensamblado (`capstone`/`pefile`) y gta-reversed. Dos veces se nombró mal una función por no mirarlo.
2. **Estado vivo:** con los GTA abiertos se lee su memoria (`ReadProcessMemory`; `tools\leer_memoria.py`, `tools\leer_estado_vivo.py`). Volcados `.dmp`: parsear Memory64List; EIP en `0x015xxxxx` es función protegida del exe: mirar la dirección de retorno del llamador.
3. **Un cambio chico, una prueba:** bisecar con commits. No apilar tareas de Codex sin revisar entre medio.
4. **Antes de parchear un síntoma, preguntar si el diseño es el correcto** (ej.: sincronizar opcode por opcode vs. la capa espejo).
5. **Todo sistema nuevo lleva interruptor** (server `server-config.ini`, cliente `UserFiles\coopandreas.ini` o el ini de modo prueba): apagado = comportamiento anterior. Documentarlo en `INTERRUPTORES.md`.
6. "Compilado" no es "arreglado": contarlo siempre tal cual, y decir qué quedó sin probar.

## Código
- C++20, VS 2022+, xmake. **Seguir el estilo del código vecino** (camelCase, `m_`, Hungarian, `CXxx`). Comentarios en inglés, cortos.
- **CRLF** en `.cpp/.h` y `scm/scripts/*.txt`: editar con Python `open(..., newline='')` preservando `\r\n`; **nunca `sed -i`**.
- Agregar sincronización: `shared/network/packet_types.h` → `shared/network/packets/<area>.h` → hook en `client/src/Hooks/` → `client/src/PacketHandlers/<area>.cpp` → `server/src/PacketHandlers/<area>.cpp`. Paquetes nuevos al final de `packet_types.h`. Si cambia el protocolo, subir la versión de `shared/config.h` (cliente y server tienen que coincidir; recompilar también el `testbot`).
- Commits: la atribución `Co-Authored-By:` es de la IA que realmente escribió el cambio (nunca poner una que no participó).
- Hooks de plugin-sdk: preferir call-site hooks (no pisar otros plugins).
- Licencias: **SACoop (Parricidium) NO tiene licencia: NUNCA copiar código, solo ideas.** `project_gta_sa_coop` (GPL-3.0) sí se puede portar citando (`NOTICE.md`). Si se reutiliza código GPL, citar origen en el commit.
- Opcode `Coop.*` nuevo: entrada en `sa_coop.json` **y** `sa_coop.db`, en `tools\sb4\data\sa_sbl_coopandreas\` **y** en `coopandreas-server\sdk\Sanny Builder 4\data\sa_sbl_coopandreas\`; reiniciar SB4 (`taskkill /IM sanny.exe /F`). Implementación en `client/src/Commands/Commands/` y registro en `CCustomCommandRegistrar.h`.

## Decisiones fijas (no volver a preguntar)
- **Dinero y estrellas: SIEMPRE de cada jugador.** No sincronizar pickups fijos, sobornos ni propiedades. **Coleccionables** (graffitis, herraduras, ostras, fotos): compartidos solo entre jugadores en modo coop del F1 (`CCollectibleSync`).
- No aplicar `MAX_SERVER_VEHICLES/PEDS` (255). **El mundo NUNCA se pausa** (`CTimer::StartUserPause` anulado, también al perder foco).
- **Si cae (muere o lo arrestan) cualquier jugador de una misión coop, la misión falla para todos.** Abandonar (mantener `2`) saca solo al que abandona.
- Descartado para siempre (de otros proyectos): un solo jugador arranca/avanza la misión para todos, el host que se teletransporta al invitado, estrellas compartidas, guardado del host copiado a todos.
- Solo donaciones voluntarias, sin ventajas. El token del amigo nunca va en documentos, memoria ni commits.
- Los scripts de MAIN se pueden tocar si hace falta (autorizado 2026-10-21), pero avisar antes: corren offsets y las partidas guardadas viejas crashean al cargar.

## Reglas de contexto (no reventar la ventana)
- Nunca leer entero un `scm/scripts/*.txt` (3.000–5.000 líneas) ni un `.cpp` grande: `rg`/`grep` + ±80 líneas de contexto, o resumen con `tools\codex_resumen.py`.
- No leer `build/`, `third_party/`, `.git/`, `opcodes.txt`, ni `_refs\` entero (buscar con grep).
- `git diff --stat` y solo los archivos tocados. Un build a la vez; si un build tardó ~1 s, `xmake build -r client` (~25 s).
- No releer lo ya leído ni repetir el contenido de estos `.md`.
- (Solo Claude Code tiene hook automático de lectura; las demás IAs aplican estas reglas a mano.)

## Trampas que cuestan caro
- **CRLF** (ver arriba). También: escribir `\n` dentro de un literal C++ desde Python con `chr(92)+'n'`.
- **Inline asm MSVC:** una `constexpr` dentro de `__asm` se toma como variable propia, no como valor: usar literales.
- **Heredocs de Bash** con comillas/backslashes/backticks fallan: escribir el archivo con Write (o un script Python).
- **xmake** a veces no recompila un archivo editado (1 s): usar `-r`.
- **SB4:** orden de parámetros de `Char.LocateAnyMeans3D` (la esfera va en 2º lugar; con el orden equivocado compila y nunca da verdadero). F6 siempre con `main.txt` activo; el modal "Report" bloquea F6. Misión más grande: máx 69000. Tras compilar: `python -I tools\check_main_layout.py` debe decir OK (si falla, las partidas guardadas se rompen).
- **Offsets de `main.scm` usados desde C++** (valen mientras MAIN no cambie): `$flag_sweet_mission_counter` 1808, `$onmission` 1636, `$created_save_blips` 3536, `$number_of_save_icons` 3540, `$grove_save_pickup[0]` 3460. Los nombres de scripts de MAIN llegan en minúsculas en `m_szName`: comparar sin distinguir mayúsculas.
- **Merge de upstream:** `scm/main.scm` (binario) siempre choca; quedarse con el nuestro.
- **Depurar el exe:** `capstone` y `pefile` instalados. Funciones protegidas saltan a ~0x15xxxxx: enganchar en el sitio de llamada. Bajo un depurador el juego se comporta distinto; probar lanzándolo normal (`Start-Process`). El exe sale "limpio" (exit 0) si falla el dispositivo gráfico.
- **Punteros colgantes** (`RegisterReference`) corrompen el heap y dan crashes "al azar": sospechar de esto cuando varios crashes no se parecen.
- **`GetAsyncKeyState` es global:** con 2 GTA en una PC lo ven los dos (usar `CTestMode::IsGameWindowFocused`).
- `small` es una macro de Windows (`char`): no usarla como nombre de variable. En strings C++ con `\xC2\xA1` seguido de letra hex (`a`..`f`), cortar el literal.
- `tools\actualizar_copiar.ps1` se llama desde PowerShell (desde bash se rompen las barras). Cerrar `server`, `testbot` y `gta_sa` antes de instalar; el testbot deja `server.exe` abierto.
- `FailCurrentMission` solo actúa en scripts "únicos"; para fallar la misión del dueño se usa el camino de muerte (`CCoopMission::RequestMissionFail` → hook `DoDeatharrestCheck`).

## Compilar y probar (detalle en `WORKFLOW.md`)
- Repo: `xmake build client` / `server` / `testbot` → salida `build\windows\x86\release`. Filtrar errores: `xmake build client 2>&1 | Select-String "error|warning C"`.
- SCM: `python -I "E:\juegos\gtasacoopnuevo\tools\sb4_compile.py" <capturas> --compile` (la CLI de SB4 se cuelga: va por la GUI) → `check_main_layout.py` OK → mirar `sb4_report0.png` (máx 69000).
- Testbot del server: `tools\correr_testbot.bat` → **TODO PASS**.
- Instalar: `tools\actualizar_copiar.ps1 -Base E:\juegos\gtasacoopnuevo` (copia a `GTA_JUGADOR1/2/3`, `server\` y `coopandreas-server\dist\`, borra los `CoopAndreas_*.log`).
- Probar: `PROBAR_SOLO.bat` (server + `GTA_JUGADOR1` izquierda/host + `GTA_JUGADOR2` derecha; `JUGADORES=3` abre el tercero). **Las IAs no juegan: todo queda "compilado, sin probar" hasta que el usuario confirme.**
- Push: `origin` = GitHub `fv54367-dev/GTASAHISTORIAONLINE` (privado, rama `main`). El amigo baja con `ACTUALIZAR.bat` + `token.txt` (ambos en la raíz, fuera del repo; el token nunca se commitea).
- Chat en juego: T o F6 (`/traer /ir /tp x y /caminar /mision /igualar <jugador> /guardar /guardarsv /municion /ayuda`); F1 modo coop/individual; F8 trucos.

## Cuándo leer cada archivo
| Archivo | Cuándo |
|---|---|
| `ESTADO.md` | siempre al empezar (qué está hecho, bugs abiertos, lecciones, qué sigue) |
| `docs/REQUISITOS.md` | siempre al empezar (lo que el usuario quiere; manda sobre el código) |
| `docs/PLAN_CPP.md` | hacia dónde va el proyecto (fases 0–6, scripts originales) |
| `tareas/TANDA_*.md` más nueva | lo que hay que hacer ahora |
| `WORKFLOW.md` | correr tareas con Codex, compilar SCM, testbot, flujo de sesión |
| `TESTEAR_HOY.md` | qué prueba el usuario / al agregar pruebas |
| `INTERRUPTORES.md` | qué interruptor apagar para volver al comportamiento anterior |
| `docs/MISIONES_MODO.md` | tabla misión → modos y estado por misión en coop |
| `docs/FASE4_ANALISIS.md` | análisis de las reglas de misión en C++ |
| `docs/REFERENCIAS_OPENSOURCE.md` | cómo lo resuelven otros proyectos (licencias) |
| `docs/DISENO_BCD_POBLACION.md` / `docs/DISENO_F_SECUNDARIAS.md` | traspaso/zonas/policía/interiores · secundarias coop |
| `tareas/AUDIT_*_informe.md` | hallazgos de auditorías (robo de vehículos, misiones) |

## Referencias (en `_refs\`, solo lectura; verificar offsets contra el binario)
| Repo | Licencia | Para qué |
|---|---|---|
| `gta-reversed` | GPL-3.0 | C++ reescrito del exe: nombre/semántica de funciones por dirección. **La más usada** |
| `project_gta_sa_coop` (sametozbalkan) | GPL-3.0 (citar) | Fork del mismo CoopAndreas: mirror layer, world-state, mission-porting. Leer antes de diseñar sync de misiones |
| `plugin-sdk-sa` (Dryxio) | ver LICENSE | SDK con layouts/offsets verificados |
| `reagent` (Dryxio) | MIT | Agente de RE para reconstruir/validar funciones |
| `sa-mcp` (dntAtMe) | MIT | MCP para N instancias: desync, screenshots, memoria |
| `satk-gta` (qxlies) | MIT | Toolkit/MCP de análisis de crashes, opcodes |
| `sacoop` (Parricidium) | **SIN LICENCIA: no copiar código** | Solo ideas |
| `koltrbtw`, `mtasa`, `gtarev` | ver cada uno | Otro fork de CoopAndreas, MTA, reversing |
