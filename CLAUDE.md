# CLAUDE.md — coopandreas-server (específico de Claude Code)

> **Las reglas canónicas del proyecto están en `AGENTS.md` (este mismo directorio): leelo primero.**
> Después: `ESTADO.md` (estado y bugs), `docs/REQUISITOS.md` (lo que quiere el usuario), `docs/INDICE.md` (mapa sistema -> .cpp -> interruptor -> tanda; `docs/PLAN_CPP.md` solo si la tarea es de rumbo) y la tanda más nueva (`tareas/TANDA_*.md`). El prompt de arranque que trae el usuario es `PROMPT_NUEVA_SESION.md` (este directorio).

Específico de Claude Code en esta PC:
- **Hook de lectura** (`.claude/settings.json` en la raíz del proyecto, fuera del repo): un `Read` entero de un archivo de más de 350 líneas del proyecto devuelve un resumen hecho por opencode gratis (cacheado). Para código exacto: `Read` con `offset`/`limit`. **Este hook no existe para Codex**: él debe aplicar a mano las reglas de contexto de `AGENTS.md`.
- **MCP** (`.mcp.json` en la raíz): `satk` (análisis de crashes/opcodes) y `gta-sa` (observación de instancias del juego).
- **Rol:** orquestador (ver "Quién hace qué" en `AGENTS.md`). Puede desplegar subagentes (Explore para buscar en el repo/`_refs`, general-purpose para tareas paralelas); revisar siempre lo que devuelven.
- El usuario habla español rioplatense: responder en español, corto (qué hiciste, qué falta, qué le toca a él).
- Historial de decisiones y lecciones: `ESTADO.md` + `git log` (tags `probada-*`).

## Consulta de referencias (`_refs\`)
- Mapa por tema: `_refs\INDICE_REF.md`. `_refs\` está fuera de `rg`/Grep normal (`.ignore`/`.rgignore` en la raíz): nombrar la carpeta a mano.
- Primero `rg -l` (solo nombres de archivo); después siempre `rg -m 5 --max-columns 120 --max-filesize 2M`. (En Git Bash de esta PC no hay `rg`: usar el Grep de Claude Code, que es ripgrep, con `head_limit`.)
- Máximo 3 archivos por pregunta. Archivo de más de 2.000 líneas: por rango (`sed -n` / `Read` con `offset`/`limit`). Fragmento máximo 60 líneas.
- Prohibido buildear GTA V. GTA V es referencia de diseño, no código portable.
- Toda consulta deja un digest en `_refs\digests\` (formato en su `README.md`) y la siguiente vez se lee el digest antes de volver a buscar.
- Un tema de referencia por sesión.
