# TANDA 2026-11-10 — ideas y código de sa-coop (Karimov-Akbar, MIT)

> **Quién:** Claude orquesta, Codex escribe (`tools\correr_tareas.py`, una tarea = un commit SIN REVISAR hasta la revisión de Claude).
> **Referencia:** `_refs\sa-coop-karimov` (https://github.com/Karimov-Akbar/sa-coop, licencia **MIT**, clonado 2026-11-10). Se puede portar código: citar el origen en el commit (`Portado de sa-coop (Karimov-Akbar, MIT): <archivo>`) y agregar la entrada en `NOTICE.md` (texto de la licencia MIT de ellos, una sola vez). **No confundir con SACoop de Parricidium (sin licencia, solo ideas).**
> **Pedido del dueño (2026-11-10):** "todo lo que veas posible hacelo, siempre y cuando siga nuestras reglas". Pidió explícitamente: César Vialpando y Life's a Beach en coop, billar de a dos, desafíos de a dos (básquet, etc.), GPS con ruta activable desde F1, compañero en las cinemáticas.

## Qué NO se trae (choca con las reglas de `AGENTS.md`)
Su modelo es "la historia es del host": guardan el progreso/dinero/skills del compañero en el host, la población la genera solo el host, `mission-rules` deja que cualquier jugador cumpla los chequeos del host (= "cualquiera avanza"), estrellas compartidas. Nada de eso entra. De su código se toma solo la técnica de cada módulo.

## Decisiones del dueño que cambian requisitos
- **César Vialpando deja de ser solo individual** (antes `docs/REQUISITOS.md` y T45): pasa a coop e individual, con puntaje **en equipo** (los puntos del invitado se suman a los del dueño). El VS de baile/lowrider sigue descartado.
- **Billar de a dos: se retoma** (estaba en "Descartado, no retomar" de `ESTADO.md`).

## Tareas (en este orden; cada una con su interruptor, apagado = comportamiento de hoy)
| # | Tarea | Referencia de ellos | Protocolo |
|---|---|---|---|
| T53 | César Vialpando coop (lowrider en equipo) | `features/story/minigames/Minigames.cpp` | probable |
| T54 | Life's a Beach coop (baile en equipo) | mismo archivo | probable |
| T55 | Billar de a dos (POOL2, modo nativo de 2 pads) | `features/story/pool/` | probable |
| T56 | Desafíos de a dos (básquet y demás) | `features/story/contest/` | sí |
| T57 | GPS con ruta al punto del mapa, interruptor en F1 | `features/waypoint/` | no (salvo ver rutas de otros) |
| T58 | Compañero dentro de las cinemáticas (lugares por toma + clips de escuchar) | `features/story/cutscene-partner`, `cutscene-clips` | sí |
| T59 | Chat de voz por cercanía | `features/voice/` | sí |
| T60 | `/tp` y `/traer` con pedido Y/N; animaciones de a dos | `features/teleport/`, `features/anims/` | sí |
| T61 | Conexión sin VPN (UPnP + NAT punching, código de conexión) | `src/common/api/net`, server | sí |

Trenes: los hizo GLM (`TANDA_2026-11-10_glm_sync_trenes.md`, mismo diseño que `features/trains/Trains.cpp` de ellos); se revisan y commitean aparte. Manejar la copia del tren (su `TRAIN_DRIVE`/`TRAIN_ENTER`) queda para la T5 de esa tanda.

## Protocolo
Las tareas corren de a una. La que cambie el protocolo sube `COOPANDREAS_VERSION` en `shared/config.h` a la siguiente de la que encuentre (los trenes dejan 0.4.23-alpha), agrega los paquetes **al final** de `packet_types.h` y recompila `testbot`.

## Casos borde comunes (cada tarea agrega los suyos)
- 3–4 jugadores: todo diseño escala a 4 (si el original es de 2, como el billar, se dice qué pasa con el 3.º y el 4.º).
- Jugador en individual (F1): no participa ni recibe nada.
- Se desconecta o muere a mitad: regla de `AGENTS.md` (en misión coop, si cae uno falla para todos; abandonar saca solo al que abandona).
- Interior / otra punta del mapa: no se le aplica nada.
- Interruptor apagado: comportamiento exacto de hoy.

## Estado
(cada tarea agrega acá su resumen y críticas)
