# coopandreas-server

Instrucciones del proyecto: `E:\juegos\gtasacoopnuevo\CLAUDE.md` (leerlo). Estado y qué sigue: `E:\juegos\gtasacoopnuevo\ESTADO.md`.

**Regla de oro (actualizada 2026-10-20):** Claude dirige y verifica. El trabajo pesado (código, SCM, leer archivos largos, escribir `.md`/`.txt`) puede ir a DeepSeek con `opencode run -m opencode/deepseek-v4.1-flash-free --auto "<tarea>"` **y también a subagentes de Claude** (Agent), en paralelo cuando las tareas son independientes. Revisar siempre el resultado. **Usar mucho `_refs\gta-reversed`** para entender y arreglar el motor (ver `CLAUDE.md` de la raíz, punto 0 de "Cómo trabajar").

Contexto: este repo es la copia evolucionada del fork de CoopAndreas. Compilar con `xmake build client` / `xmake build server`; las misiones SCM se compilan con `E:\juegos\gtasacoopnuevo\tools\sb4_compile.py` (ver `WORKFLOW.md`).
