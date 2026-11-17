Seguimos con el GTA San Andreas coop de historia (2–4 jugadores; fork de CoopAndreas, GPL-3.0; este repo `coopandreas-server`, remoto `origin` = GitHub `fv54367-dev/GTASAHISTORIAONLINE`). Hablo español rioplatense; respondé corto.

**Arrancá así:**
1. Leé lo que pide `AGENTS.md` en "Sesión nueva" (estado, versión y último tag: `ESTADO.md`, no este archivo).
2. **Trabajo ahora:** lo que diga `ESTADO.md` en "Qué sigue" y las `[N]`/`[I]` de `TESTEAR_HOY.md`.
3. Escribís vos o subagentes Claude (Sonnet; Opus solo si te lo habilito), cada uno en su worktree, y revisás lo que devuelven contra `AGENTS.md`. Codex no se usa.
4. **Rama o `main`, y si se integra, lo decido yo:** si no lo dije, preguntame en una línea antes de empezar. Lo mismo con los PR del amigo.
5. Por cada punto: evidencia (gta-reversed, logs, capstone), arreglo de raíz y nativo, compilar, commit + push, `sh tools/publicar.sh`, cerrar GTA/server (leyendo sus logs antes) e instalar con `ACTUALIZAR.bat` `CANAL=main`. **No abras los GTA.** Anotá en `TESTEAR_HOY.md` y en "Pendiente (revisión y prueba)" de `ESTADO.md`, y decime qué quedó **sin probar**.
6. Cuando yo confirme algo en juego: borralo de toda la documentación (queda en git) y poné el tag `probada-AAAA-MM-DD`.
