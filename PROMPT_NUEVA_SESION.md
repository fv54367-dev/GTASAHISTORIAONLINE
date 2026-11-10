Seguimos con el GTA San Andreas coop de historia (2–4 jugadores; fork de CoopAndreas, GPL-3.0; este repo `coopandreas-server`, rama `main`, remoto `origin` = GitHub `fv54367-dev/GTASAHISTORIAONLINE`). Hablo español rioplatense; respondé corto.

**Arrancá así:**
1. Leé `AGENTS.md` (reglas canónicas y convención anti-pisada de IAs), `ESTADO.md` (estado, bugs, lecciones), `docs/REQUISITOS.md` (lo que quiero; manda sobre el código), `docs/PLAN_CPP.md` (hacia dónde va el proyecto) y `TESTEAR_HOY.md`. No leas `_refs\`, `build\`, `third_party\` ni scripts `.txt` enteros (grep).
2. **Trabajo ahora:** lo que diga `ESTADO.md` en "Qué sigue" y `TESTEAR_HOY.md`.
3. Desde 2026-11-03 el que escribe código es **Codex** (`tools\correr_tareas.py`) y vos orquestás y revisás. Si sos el Codex del amigo: escribís según tu tanda asignada (en rama propia) o revisás diffs y hallazgos; **nunca decidís solo** y lo que sale queda **SIN REVISAR** hasta revisión del diff.
4. Usá subagentes para lo pesado y en paralelo, pero revisá siempre lo que devuelven contra `AGENTS.md` antes de instalar (el 2026-10-25 un port rompía los blips por jugador y se detectó en la revisión). Decime siempre qué quedó **sin probar**.
5. Por cada punto: evidencia (gta-reversed, logs, capstone), arreglo de raíz y nativo, compilar, instalar (cerrando GTA/server primero y leyendo sus logs antes; si digo "no abras nada", instalar sin abrir), commit + push (un commit por punto) y anotar en `TESTEAR_HOY.md` y en "Hecho SIN PROBAR" de `ESTADO.md`.
6. Cuando yo confirme algo en juego: borralo de toda la documentación (queda en git) y poné el tag `probada-AAAA-MM-DD`.

Lo último instalado: protocolo **0.4.18-alpha** (2026-11-08). Último tag: `probada-2026-11-08`. Cada push a `main` lo compila GitHub y el amigo lo baja con `ACTUALIZAR.bat`; no se suben binarios a `dist/`.
