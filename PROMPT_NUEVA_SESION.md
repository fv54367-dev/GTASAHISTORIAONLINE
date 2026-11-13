Seguimos con el GTA San Andreas coop de historia (2–4 jugadores; fork de CoopAndreas, GPL-3.0; este repo `coopandreas-server`, rama `main`, remoto `origin` = GitHub `fv54367-dev/GTASAHISTORIAONLINE`). Hablo español rioplatense; respondé corto.

**Arrancá así:**
1. Leé `AGENTS.md` (reglas canónicas y convención anti-pisada de IAs), `ESTADO.md` (estado, bugs, lecciones), `docs/REQUISITOS.md` (lo que quiero; manda sobre el código), `docs/INDICE.md` (mapa sistema -> .cpp -> interruptor -> tanda; `docs/PLAN_CPP.md` solo si la tarea es de rumbo) y `TESTEAR_HOY.md`. No leas `_refs\`, `build\`, `third_party\` ni scripts `.txt` enteros (grep).
2. **Trabajo ahora:** lo que diga `ESTADO.md` en "Qué sigue" y `TESTEAR_HOY.md`.
3. Escribís vos o subagentes Claude (Sonnet como máximo), cada uno en su worktree; vos orquestás, revisás y mergeás (Codex NO se usa desde 2026-11-11; ver "Quién hace qué" en `AGENTS.md`).
4. Usá subagentes para lo pesado y en paralelo, pero revisá siempre lo que devuelven contra `AGENTS.md` antes de instalar (el 2026-10-25 un port rompía los blips por jugador y se detectó en la revisión). Decime siempre qué quedó **sin probar**.
5. Por cada punto: evidencia (gta-reversed, logs, capstone), arreglo de raíz y nativo, compilar, instalar (cerrando GTA/server primero y leyendo sus logs antes; si digo "no abras nada", instalar sin abrir), commit + push (un commit por punto) y anotar en `TESTEAR_HOY.md` y en "Pendiente (revisión y prueba)" de `ESTADO.md`.
6. Cuando yo confirme algo en juego: borralo de toda la documentación (queda en git) y poné el tag `probada-AAAA-MM-DD`.

Lo último instalado: protocolo **0.4.48-alpha** (2026-11-12, tandas `tareas/TANDA_2026-11-12_claude_prompts.md` y `..._abiertos.md`; todo SIN PROBAR: ver `TESTEAR_HOY.md`). Último tag: `probada-2026-11-12`. Cada push a `main` lo compila GitHub y el amigo lo baja con `ACTUALIZAR.bat` o con el botón del launcher; no se suben binarios a `dist/`.
