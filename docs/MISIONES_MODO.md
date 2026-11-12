# MISIONES_MODO — qué modos permite cada misión

> Fuente: pedidos del usuario (`prompts\misionescoopynocoop.txt`, 2026-10-20) y `docs/REQUISITOS.md`. Los ids son los de `DEFINE MISSION` en `scm/main.txt`; el código los clasifica en `shared/mission_ids.h` (`IsSideMissionId`).

## Reglas generales
- **Historia** (ids no secundarios): modo individual o coop. Bloqueo por id: nadie más inicia la misma hasta que termine/falle/se vaya el dueño (`CMissionLock`).
- **Secundarias** (ids 3–9, 35, 71, 83, 113–134): **no se bloquean**; cada jugador puede hacer la misma a la vez en individual. Al iniciar en coop, la juegan los que aceptan.
- **Coop**: si un participante muere o lo arrestan falla para todos; si abandona (mantener `2`) se va solo él; si el dueño cancela, termina para todos y se avisa en el chat.
- **Individual**: solo afecta a quien la juega; el resto no ve textos ni "misión iniciada/terminada".
- Valor por defecto de una misión nueva: individual y coop.

## Tabla de modos
| Misión | Script (id) | Modos permitidos | Notas |
|---|---|---|---|
| Paramédico | AMBULAN (122) | coop e individual | el paciente sube a la ambulancia de cualquier jugador de la misión |
| Vigilante | COPCAR (124) | coop e individual | |
| Taxi | TAXIODD (121) | **solo individual** | |
| Chulo (Proxeneta) | PIMP (127) | **solo individual** | |
| Autoescuela de coches | DSKOOL (71) | **solo individual** | 360, 180, derrape y parada, pinchazo y control, vuelta rápida, esquiva los conos, el 90, a dos ruedas, gira y sigue, técnica de detención, alley oop, paseo por la ciudad |
| Autoescuela de motos | BSKOOL (120) | **solo individual** | |
| Autoescuela náutica | BOAT (119) | **solo individual** | |
| Autoescuela de aviación | DESERT5 (83) | **solo individual** | despegue, aterrizaje, vuelta a la pista, destruir objetivos, rizo, túnel, paracaídas |
| Carreras (LS, SF, LV, aeropuerto) | CPRACE (35) | individual **o batalla VS** (lobby con invitación) | en VS solo participan los que aceptan, **sin NPCs**; cada uno corre su copia (`CVsLobby`, `CVsRace`) |
| Air Raid (ZERO1) | coop e individual | igual | T67 SIN REVISAR / SIN PROBAR: coop-mission-machines=true, ametralladora propia por invitado junto a la del dueño; los derribos del invitado cuentan en el dueño (InflictDamage). Apagado: espectador como hoy |
| Supply Lines... (ZERO2) | coop e individual | igual | T67 SIN REVISAR / SIN PROBAR: RC Baron propio por invitado en el mismo techo; el daño a las metas compartidas cuenta en el dueño. Apagado: espectador como hoy |
| Robbing Uncle Sam (RYDER2) | coop e individual | igual | T70 SIN REVISAR / SIN PROBAR: coop-mission-machines=true, carretilla propia por invitado; las cajas que mueve cuentan en el dueño por el canal de objeto movido (GUEST_OBJECT_MOVE). Las cajas de botín a tiros siguen sin contar para invitados |
| New Model Army (ZERO4) | coop e individual | igual | T75 SIN REVISAR / SIN PROBAR: coop-mission-machines=true, RC Goblin con imán propio por invitado sobre la mesa (interior area 10, `CMissionWarTable`); los barriles y tablas que lleva mueven el objeto real del dueño (GUEST_OBJECT_MOVE + `released`) y la misión cuenta sola. La bomba sigue del dueño |
| Up, Up and Away! (HEIST5) | coop e individual | igual | T75 SIN REVISAR / SIN PROBAR: la minigun del depósito da puesto propio a cada invitado (como ZERO1, mismo TURRET); los Hunter derribados cuentan en el dueño. El Leviathan con el furgón sigue del dueño (un solo helicóptero, `Char.IsInCar($scplayer, 34@)`) |
| Customs Fast Track (STEAL4) | coop e individual | igual | Fuera: la grúa es local de cada juego (tanda 2026-11-12, "D: resultado") |
| Cop Wheels (HEIST4) | coop e individual | igual | D (2026-11-12) SIN REVISAR / SIN PROBAR: el invitado que lleva una moto de misión a la rampa del Packer la carga y cuenta en el dueño (CMissionGuestCounts + attach replicado); depende de que el invitado pueda subirse a la moto |
| Cesar Vialpando | SWEET6 (19) | **coop (puntaje en equipo) e individual** | T53 SIN REVISAR / SIN PROBAR: coop-lowrider=true, concurso local de cada invitado y suma al dueño; apagado conserva individual y CMissionLock |
| Life's a Beach | MUSIC1 | coop (baile en equipo) e individual | T54 SIN REVISAR / SIN PROBAR: coop-dance=true, DANCE local por invitado y suma al dueño; clubes intactos |
| Resto de la historia | — | coop e individual | revisar caso por caso las que no se puedan en coop |

## Estado por misión en coop (completar con lo que confirme el usuario)
| Misión | Coop | Individual | Notas |
|---|---|---|---|
| Sweet's Girl (HOODS5) | OK (2026-10-21) | | wanted 0,2 sincronizado |
| Cesar Vialpando | - | falla inicio invitado (reporte 2026-11-09) | T43 sin revisar / sin probar: faltaba hilo SWEET en invitado; guest-story-launchers lo recupera, conserva lock; T53 agrega concurso coop con interruptor |
| Taxi | — | OK (2026-10-21) | siempre individual |
| Vigilante | OK (iniciado por el host) | OK | |
| Paramédico | OK (falta la recompensa de salud del invitado) | OK | |
| Carrera VS (CPRACE) | VS con 2 OK | OK | tabla de resultados sin probar; carreras del aeropuerto y VS con 3-4 pendientes |
| Chulo, escuelas | — | sin probar | siempre individuales (`IsIndividualOnlyScript` en `shared/mission_ids.h`) |
| Los Sepulcros (SWEET7, 20) | T93 sin revisar / sin probar | sin cambios | coop-los-sepulcros=true: autos T40 por invitado a pie (492/445), marcadores a 50 m, SWEET7A rutas/mocap, camaras fijas fuera de plano; dano/bajas T63/T46; proximidad tactica a Kane sigue del dueno |
| Just Business (DRUGS1, 30) | T96 sin revisar / sin probar | sin cambios | coop-just-business=true: 466/581 propios T40, cola antes de playback, convoy inicial 50 m, warp no quita motos; equipo/T63/T46 existentes, SMOKE4A rutas/mocap y escenas por script ocultas en exterior/interior 18; validar retraso y saltos de motos libres |
| Wrong Side of the Tracks (SMOKE3, 29) | T95 sin revisar / sin probar | sin cambios | coop-wrong-side-tracks=true: 466/Sanchez propios T40, Tec9, llegadas a 50 m, perdida del tren considera invitados; bajas T46, SMOKE3A rutas/mocap u ocultos, escenas por script fuera de plano |
| Running Dog (SMOKE2, 28) | T94 sin revisar / sin probar | sin cambios | coop-running-dog=true: autos T40 por invitado a pie, destino a 50 m, persecucion 300 m considera invitados, bajas T46; SMOKE2A/B rutas/mocap u ocultos; camaras por script fuera de plano |
| Drive-By (SWEET4, 17) | T92 sin revisar / sin probar | sin cambios | coop-drive-by=true: auto por invitado cercano a pie, Tec9; bajas por T46, espera minima 50 m salvo taller; SWEET4A rutas/mocap y GDB_CAR/GDB_CAR2 fuera de plano; sin protocolo/SCM |
| Drive-Thru (SWEET3, 15) | T40 sin revisar / sin probar | sin cambios | mission-drive-thru-guest-car=true: un auto de red compartido para 1-3 invitados tras Cluckin Bell; subida automatica (conductor + pasajeros), blip por mirror y liberacion al terminar |
| OG Loc (TWAR7, 27) | T40 sin revisar / sin probar | sin cambios | mission-og-loc-bikes=true: 1 moto por cada 2 invitados tras heading final; suben cuando monta el host. mission-og-loc-guest-car=true: auto compartido tras prision, escena o salteo, con subida automatica |
| Resto de misiones de historia | en prueba | invitado no inicia (reporte 2026-11-09) | T44 sin revisar / sin probar / sin instalar: recupera SWEET, RYDER (Sweet >=5), SMOKE (Sweet >=4) y STRAP/OG Loc (Smoke >=1); contador del host conocido, nunca baja el propio; conserva F1, bloqueo y horarios nativos, sin blips propios; otras cadenas pendientes |

Transversal, ya probado: bloqueo solo en historia (cartel de 5 s), avisos de salida/caída/cancelación, HUD limpio al salir, menú F1, individual sin transmitir la misión, progreso de misión coop pasada, aviso de progreso distinto, `/mision` y `/igualar`. Pendiente: contadores de progreso de otras cadenas además de Sweet.

**Lista completa de las 135 misiones (id, nombre, script, si está adaptada y columnas Coop/Individual para ir anotando): `docs/MISIONES_COOP_CHECKLIST.md` (pendiente de crear; anotar por ahora en la tabla de arriba).** 99 scripts están adaptados (sincronizan opcodes); de historia faltan Initial 1/2, Intro, Beefy Baron (ZERO5); César Vialpando pasa a coop con T53 (sin probar).

## Home Invasion / GUNS1 — T64 / T69 / T71
T69 + T71, `coop-home-invasion=true`, protocolo 0.4.35-alpha: blips contra objetos, balaclava/sigilo y ruido propios del invitado. Caja única con portador confirmado por el dueño de misión: tarea nativa después de confirmación, seguimiento en espectadores y entrega por el portador mediante condiciones originales de furgoneta/botón (UpdateCompareFlag). Una reserva para 2–4 jugadores; F1/muerte/fallo/desconexión la liberan. Sin cola T68 ni SCM. Con dueño afuera el ruido del invitado no despierta al coronel: limitación aceptada. SIN REVISAR / SIN PROBAR / SIN INSTALAR; falta revisión y prueba en juego.

## T65 — fotos de misión (SIN REVISAR / SIN PROBAR)
| Misi?n | Coop | Individual | Pendiente |
|---|---|---|---|
| Badlands (BCRASH1) | fotos del invitado con coop-photos | original | cadáver fotografiado por invitado avanza objetivo |
| Photo Opportunity (SYN1) | fotos del invitado con coop-photos | original | cada objetivo; reintento tras foto mala y condiciones extra de zoom/dirección del script |
| Architectural Espionage (HEIST1) | fotos de la copia de planos con coop-photos | original | aplicar marca al objeto original |
Sin copia no cuenta. Sistema general de flags nativos, sin parches por nombre ni SCM. Protocolo 0.4.31-alpha; pruebas en TESTEAR_HOY.

## T66 — acciones de invitados (SIN REVISAR / SIN PROBAR)
| Misión | Coop con mission-guest-actions | Individual |
|---|---|---|
| Dam and Blast / HEIST2 | Invitado coloca cualquiera de las cinco cargas; reserva y contador único en dueño, secuencia nativa por actor | Original |
| Amphibious Assault / WUZI2 | Invitado activa el micrófono; animación de colocar y continuación original, sin objeto adicional | Original |
| Catalyst / RYDER3 | Invitados sobre el vagón lanzan con potencia y cámara propias; cajas y captura/contador nativos en dueño | Original |
Default true, apagado comportamiento anterior; colocaciones de invitados serializadas, no cambia esperas de todos ni lanzadores. Protocolo 0.4.32-alpha; pruebas y bordes en TESTEAR_HOY y tanda T66.

T68 (2026-11-10): detenida por la salida prevista en la tarea; serializacion no implementada. Puerta 60@/51@ anterior al LOCATE y WAIT dentro del borrado requieren estado persistente y propiedad de caja. Evidencia y continuacion: `tareas/TANDA_2026-11-10_codex_t68.md`, `tools/inspect_t68.py`. T64 sigue parcial; ropa/ruido/entrega pendientes.

