# Tanda 2026-11-09 (Claude orquesta, Codex escribe)
Reporte del dueño jugando la historia en scripts ORIGINALES. Sin abrir ni instalar en los GTA (lo hace el orquestador). Dueño del protocolo en esta tanda: T25 (sube a **0.4.19-alpha**; la versión se sube una sola vez).
El amigo trabaja con su Codex en una rama aparte: nada de esta tanda se hace en ramas ajenas.

## Casos borde (para todas)
3–4 jugadores; uno en individual (F1), tarde u otro modo de scripts no recibe ni cuenta; desconexión o muerte a mitad sin pendientes colgados; interior u otra punta del mapa; interruptor apagado = comportamiento actual; nunca durante `COpCodeSync::bProcessingNetworkOpcode`. Ante la duda sobre romper una misión: no implementar y explicarlo en el resumen.

## Puntos
| # reporte | Tarea | Estado |
|---|---|---|
| 2 marcador con auto no espera al host | T24 | implementado; compilado; sin revisar/probar/instalar |
| 4 pistola con munición infinita | T25 | pendiente |
| 9 el auto sale volando al disparar | T26 | pendiente |
| 3 aliado enojado si le pega un invitado | T27 | pendiente |
| 1 Ryder no sale del interior | T28 | pendiente |
| 6 enemigos de Sweet's Girl lejos del host | T29 | pendiente |
| 7 auto de 4 puertas con invitado al volante | T30 | pendiente |
| 8 individual de invitados y Cesar | T31 | pendiente |
| 8b ver la misión individual de otro | fuera de esta tanda | los actores de una misión individual son locales a propósito (`WorldHooks.cpp:121`); necesita diseño propio |
| 5 cilindro rojo que debería ser invisible | sin tarea | falta saber en qué misión y en qué pantalla salió |

## Crítica previa y resultados
(cada tarea agrega acá sus 3–5 líneas)

### T24 - critica previa (Codex)
- LOCATE_CAR verdadero debe esperar sin IS_CHAR_IN_CAR previo ni CanUseGuestCar (incluye requiresHostCar).
- Con 3-4 participantes, exigir cercania incluso sin esfera; F1 individual y desconectados conservan el filtro existente.
- Reutilizar T23 con el auto consultado, conservando tolerancia/area, host muerto/arrestado, radio >20 e interruptor apagado.
- Mantener resultado crudo: gta-reversed RunningScript.cpp, UpdateCompareFlag (0x4859D0), aplica NOT despues del filtro.

Archivos T24 reservados: client/src/CMissionSyncRules.cpp, TESTEAR_HOY.md, ESTADO.md y esta tanda. Sin protocolo, instalacion ni cambios en GTA. Aceptacion: client/server compilados, CRLF, diff acotado; resumen <=6 lineas.

Resultado T24: implementado, CRLF conservado y git diff --check OK; client 7.5 s, server -r 7.8 s. SIN REVISAR / SIN PROBAR / SIN INSTALAR.
Inicio: FilterMissionStart bloquea al invitado coop salvo salidas previas bAlone: Cesar (sweetCounter==6), F1 individual, todos los demas individuales o mision individual local. Cesar puede iniciar aunque F1 diga coop; informado sin modificar (fuera de T24).
