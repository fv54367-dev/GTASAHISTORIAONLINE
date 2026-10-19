# coopandreas-server

Instrucciones del proyecto: `E:\juegos\gtasacoopnuevo\CLAUDE.md` (leerlo). Estado: `E:\juegos\gtasacoopnuevo\ESTADO_NOCHE.md`. Tareas: `E:\juegos\gtasacoopnuevo\TAREAS_PENDIENTES.md`.

**Regla de oro:** Claude solo piensa y orquesta. Todo el trabajo pesado (código, SCM, leer archivos largos, escribir/actualizar `.md` y `.txt`) se delega a DeepSeek con `opencode run -m opencode/deepseek-v4.1-flash-free --auto "<tarea>"`. No usar subagentes de Claude salvo necesidad absoluta.

Contexto: este repo es la copia evolucionada del fork de CoopAndreas. Compilar con `xmake build client` / `xmake build server`; las misiones SCM se compilan con `E:\juegos\gtasacoopnuevo\tools\sb4_compile.py` (ver `WORKFLOW.md`).
