# coopandreas-server

Instrucciones del proyecto: `D:\GTA SERVER\CLAUDE.md` (leerlo). Estado: `D:\GTA SERVER\ESTADO.md`. Tareas: `D:\GTA SERVER\TAREAS_PENDIENTES.md`.

**Regla de oro:** Claude solo piensa y orquesta. Todo el trabajo pesado (código, SCM, leer archivos largos, escribir/actualizar `.md` y `.txt`) se delega a DeepSeek con `opencode run -m deepseek/deepseek-flash --auto "<tarea>"`. No usar subagentes de Claude salvo necesidad absoluta.

Contexto: este repo es la copia evolucionada del fork de CoopAndreas. Compilar con `xmake build client` / `xmake build server`; las misiones SCM se compilan con `D:\GTA SERVER\tools\sb4_compile.py` (ver `WORKFLOW.md`).
