# T2 - visibilidad compartida (Codex, 2026-11-08)

Objetivo: ejecutar tareas/T2_en_pantalla.md; impedir reposicionamientos/borrados visibles para participantes cercanos.
Archivos autorizados: client/src/CMissionSyncRules.cpp, client/src/CConfigLoader.h, client/src/CConfigLoader.cpp, ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md, tareas/TANDA_2026-11-08b.md y esta tanda.
Restricciones: CRLF en C++; sin SCM, protocolo, hooks nuevos, instalacion ni dist. SIN REVISAR hasta revision de Claude.
Aceptacion: client/server compilan; resumen de <=10 lineas.

## Critica previa y casos borde
- El plan no distingue interiores: exigir mismo m_nAreaCode evita contar jugadores que no podrian ver la entidad.
- 2-4 jugadores: basta un participante a menos de 120 m en 3D; sin participantes cercanos se conserva el resultado nativo.
- F1 individual, tardios, otros scripts y abandonos: ShouldIncludeNetworkPlayer filtra; sin ped o desconectados no cuentan. Sin colas ni referencias retenidas.
- Solo historia sincronizada en autoridad conectada; nunca bProcessingNetworkOpcode ni secundarias. Scripts originales y coop usan la misma regla.
- Handle invalido o resultado ya verdadero: intactos; falso pasa a verdadero antes del NOT nativo.
- Muertes/fallo siguen el flujo existente de mision, sin ordenes pendientes. Entidades personales fuera de mision no se modifican.
- Interruptor mission-shared-on-screen=false o mission-sync-rules=false conserva el comportamiento anterior.

Estado: implementado SIN REVISAR / SIN PROBAR en juego. Client compilado (28.344 s inicial; 2.156 s tras ajustar el log); server recompilado con -r (8.797 s), ambos OK. git diff --check y CRLF OK. Sin instalacion ni cambios a dist. Referencias: gta-reversed Enums/eScriptCommands.h (02CA-02CC), Scripts/RunningScript.cpp:843 (NOT despues del filtro).

Commit pendiente: git add denegado al crear .git/index.lock (Permission denied); cambios en el arbol de trabajo para revision de Claude. Mensaje propuesto: feat: compartir visibilidad de entidades entre participantes (gta-reversed eScriptCommands.h y RunningScript.cpp:843).
