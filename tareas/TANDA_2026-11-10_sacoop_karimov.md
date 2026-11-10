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

### T59 - alcance y crítica previa (Codex amigo)
Archivos: shared/config.h, shared/network/packet{,_types}.h, shared/network/packets/voice.h; client/src/CVoice.*, CVoiceAdpcm.h, CConfigLoader.*, Main.cpp, Debug/CImGui.cpp, UI/CModeMenu.cpp, PacketHandlers/voice.cpp; server/src/ConfigManager.*, CNetwork.cpp, CNetworkPlayer.h, PacketHandlers/voice.cpp; NOTICE.md, ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md y esta tanda.
Crítica: negociar permiso del servidor antes de abrir micrófono; nunca confiar en identidad/rango enviados por el cliente. Limitar tramas y colas; descartar audio viejo al soltar, desconectar o cambiar de área.
Casos: 3-4 voces se mezclan; individual F1 queda excluido según esta tanda; desconexión/muerte cierran captura; áreas distintas y posiciones viejas no se reenvían. Alt-tab y pausa cierran micrófono incluso sin frames del juego. Apagado no abre micrófono ni envía voz. Sin dispositivo avisa una vez.

Alcance adicional T59: client/src/CPacketBuffer.cpp (voz inmediata, sin cola de interpolación del mundo).

### T59 - Estado final (Codex amigo, SIN REVISION CRUZADA / SIN PROBAR)
- Hecho: voz mono 16 kHz/20 ms con IMA ADPCM MIT, WinMM en hilo propio; mezcla 3-4 voces, colas acotadas y rechazo de secuencias repetidas/viejas.
- F4 mantenida para hablar (reservada frente al menu de trucos); F1 silencio general y nombres de hablantes en HUD. Sin microfono abierto automatico.
- Servidor: voice-chat=true, voice-range=50 (1-500 m), misma area, posiciones recientes, identidad impuesta y limite 60 tramas/s; clientes no capturan antes de negociar permiso. Individual excluido por regla comun de esta tanda.
- Cliente: voice-chat=true; apagado/mute/muerte/arresto/desconexion bloquean voz. Foco, tecla fisica y latido del juego comprobados por el hilo de audio; pausa/alt-tab cierran captura. Sin dispositivo/permisos avisa una vez.
- Protocolo 0.4.40-alpha; VOICE_SETTINGS/VOICE_FRAME al final del enum, canal VOICE no confiable. NOTICE.md conserva MIT completa y atribucion del port.
- Compilan client (-r, 32.657 s), server (-r, 7.844 s) y testbot (-r, 2.657 s); CRLF y git diff --check OK. Sin instalar, abrir GTA, reservar tablero ni escribir con git.
- Criticas/limites: area = m_nAreaCode del SDK + distancia (no hay identidad adicional de interiores). Mezcla con saturacion PCM; calidad, latencia, eco/realimentacion y compatibilidad de drivers WinMM requieren prueba real, no quedaron validados por compilar. La referencia tiene siempre-abierto configurable; aca se conserva solo pulsar para hablar, como pide T59.
- Pendiente: Claude revisa diff y commitea; usuario prueba los casos agregados a TESTEAR_HOY.md. No se ejecuto testbot contra servidor ni se probaron dispositivos de audio.

### T61 - alcance y critica previa (Codex amigo)
Archivos: server/src/CInternet.{cpp,h}, ConfigManager.{cpp,h}, Main.cpp, CNetwork.cpp; shared/ConnectionCode.h; client/src/CNetwork.{cpp,h}, CConfigLoader.cpp; NOTICE.md, ESTADO.md, TESTEAR_HOY.md, INTERRUPTORES.md y esta tanda.
Critica: no aceptar lease permanente; no reemplazar mappings ajenos; renovar con lease finito y limpiar antes de quick_exit. IP privada/CGNAT no garantiza acceso. Punching necesita se?alizacion externa: fase 2 con TURN.
Casos: 3-4 jugadores/F1/muerte/interiores no cambian transporte; desconectar no cierra puerto del server. Test-commands o puertos 6799/6800 omiten UPnP; apagado conserva VPN/IP. Sin router o conflicto se avisa y sigue por IP. No cambia protocolo.

Alcance adicional T61: client/src/CCustomMenuManager.cpp (entrada de letras/guiones y direccion:puerto, hasta 32 caracteres).

Alcance adicional T61: tools/tests/connection_code.cpp (regresion aislada del codec, sin red/GTA).

### T61 - Estado final (Codex amigo, SIN REVISION CRUZADA / SIN PRUEBA REAL)
- Hecho: UPnP IGD SSDP/SOAP en hilo propio; upnp=true por defecto, puerto UDP propio y lease 3600 s renovado cada 30 min. Sin fallback permanente, sin dependencias nuevas. IP externa consultada al router, sin servicios de terceros.
- Mappings existentes no se reemplazan: exige GetSpecificPortMappingEntry=714 antes de crear. Identificador por proceso/arranque e IP/puerto internos se verifican antes de renovar/borrar. Stop se invoca antes de quick_exit (Ctrl+C/cierre de consola); crash depende del lease del router.
- Test local (test-commands=true, puertos 6799/6800) y upnp=false no intentan descubrimiento. Fallo de router/conflicto/CGNAT se anuncia y ENet sigue disponible por VPN/IP.
- Cliente: menu IP / code y clave ip del ini admiten codigo base32 XXXX-XXXX-XXXX, prefijo SA-, IPv4 y IPv4:puerto. Entrada de hasta 32 caracteres; codigo/endpoint imponen su puerto incluso con casilla port=0. El codigo revela direccion, no autentica ni cifra.
- Sin cambios de paquetes/version: conserva 0.4.40-alpha de T59. Port MIT de src/common/api/nat-traversal/NatTraversal.{cpp,h}, referencia local C:/Users/lucia/refs/sa-coop-karimov; NOTICE.md actualizado. No gta-reversed en esta PC; no se agregan hooks/offsets.
- Compilaciones completas -r: client 31.625 s, server 8.015 s y testbot 2.640 s OK. Test aislado tools/tests/connection_code.cpp: PASS (9999 endpoints y rechazo de entradas malformadas/version/puerto o IP cero/key ajena). CRLF en todos los cpp/h y git diff --check OK.
- Fase 2: NAT punching necesita intercambio de endpoints/senalizacion (la referencia usa pub/sub externo); TURN necesita relay y credenciales. No entran limpios sin infraestructura externa: quedan sin implementar, no se promete salvar CGNAT/doble NAT.
- Criticas/limites: IPv4 y HTTP simple del router; solo endpoints de control numericos, descubrimiento por interfaz de ruta predeterminada. Routers sin consulta de mappings/lease finito se rechazan. IGD puede no respetar su lease: hay que medir expiracion real; cierre forzado puede interrumpir limpieza. Cambios de IP WAN requieren reiniciar para emitir codigo nuevo. No probados routers, firewall, acceso externo, renovacion ni cierre real.
- Pendiente del orquestador: revisar diff y commitear. Usuario prueba TESTEAR_HOY.md. No instalado, no GTA abierto, no testbot ejecutado contra server, no reservas ni escrituras con git.
