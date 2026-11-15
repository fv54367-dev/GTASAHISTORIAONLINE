# PLAN_COOP.md — Plan de trabajo del mod co-op

## 0. Cómo usar este documento

Este es el plan completo y la única fuente de verdad del trabajo pendiente. Leelo entero antes de empezar. No improvises orden ni alcance: si algo del plan choca con lo que encontrás en el código, pará y reportá antes de desviarte.

Cada fix trae: causa con cita, puerta de referencia, archivos, tareas, criterio de aceptación, interruptor y riesgo. Los criterios de aceptación son obligatorios: un fix sin criterio cumplido no está terminado.

## 1. Objetivo y alcance

Cerrar los cinco síntomas de desincronización y el bug de blips, y después reestructurar únicamente la capa de propiedad y ghosting, que es donde viven esos síntomas. No se reestructura nada más.

Fuera de alcance: refactors cosméticos, renombres, cambios de arquitectura del transporte, cambios en el server más allá de lo que cada fix pida.

## 2. Reglas invariables

- Nada fuera de E:\juegos\gtasacoopnuevo. _refs es solo lectura.
- No se copia de SACoop. Fragmentos de _refs permitidos con cita de archivo:línea, siempre reescritos a la API de SA.
- Big Smoke y Cleaning the Hood no se tocan.
- main.scm solo avisando, porque rompe partidas guardadas.
- Un fix por commit. Mensaje con la causa, no el síntoma.
- Build y prueba entre cada fix. Tag al cerrar cada fase.
- No refactorizar de paso. No tocar archivos que no sean del fix actual.
- Si algo contradice este documento, parar y reportar.

## 3. Arquitectura actual — hechos verificados

- Autoridad por entidad con m_pSyncer asignado por el server (server/src/CNetworkPed.h:20, CNetworkVehicle.h:17). Traspaso por cercanía, claims, conductor, toma del host, desconexión (CHandover.cpp).
- Escritor único validado por el server con RejectNotSyncer (PacketHandlers/peds.cpp:273-296). Excepción: VEHICLE_DRIVER_UPDATE no valida syncer (vehicles.cpp:136-150).
- Cualquier cliente spawnea y registra como propio lo que el juego local agrega (Hooks/WorldHooks.cpp:96-131). Excepción: peds de misión individual (:128-129).
- No es determinista. Es espejo de estado, sin semilla compartida, con el rand del juego corriendo libre.
- El invitado no ejecuta el script de misión: reproduce opcodes del dueño en un script falso "coopand" (COpCodeSync.cpp:1543-1549). Sí existen módulos C++ con lógica propia del invitado.
- IDs: entityid_t = (creador<<32)|contador. Nunca se reusan. Sin tabla ID↔handle, búsqueda lineal en vectores.
- Blips: espejo por polling del radar; la destrucción se infiere de GetActualBlipArrayIndex<0 (CMirrorBlips.cpp:524-536). REMOVE_BLIP no se replica.
- Modelos: se piden y se espera LOADSTATE_LOADED (CNetworkVehicle.cpp:42-51, CNetworkPed.cpp:340-344), pero se marcan deletables apenas cargan (CNetworkVehicle.cpp:41,45-49).
- Sin SetEntityAlpha ni CVisibilityPlugins en client/src. Solo se toca m_bUsesCollision, para ghosts.

## 4. Diagnóstico por síntoma

S5 animaciones en loop o a saltos → CNetworkPed.cpp:1019-1020 pisa m_fBlendAmount y pone m_fBlendDelta=0: corte duro. Envío cortado a 70 m (CNetworkPedManager.cpp:246, CNetworkPed.cpp:855) y cola de reintentos re-aplicando (CNetworkAnimQueue.cpp:14).

S1/S4 desync y oscilación de NPCs → triple escritor sobre la copia: script del host, UseGun inyectado cada frame (CNetworkPed.cpp:1463-1486, :844, :1066) y espejo de animación cada 100 ms pisando (5.3 del informe). Sin arbitraje. CNetworkPedManager::AssignHost comentado entero (:398-412). TaskState máximo 1 por segundo (CNetworkPed.cpp:23) contra ProcessControl a 60 fps.

S2 autos invisibles → modelo deletable tras cargar; descarte silencioso en PacketHandlers/vehicles.cpp:134-147; posible dedupe dejando ghost vivo (5952c18, mission-car-overlap-dedupe en CNetworkVehicleManager); sin log para distinguir inexistente de invisible.

S3 barcos y aeronaves → CBoat correcto, física divergente. Copia ABANDONED anclada con gas y timón en 0. FreeRemoteBoat sin probar. Tipos no previstos caen a CAutomobile (CNetworkVehicle.cpp:54-87).

S6 blips que sobreviven → CMirrorBlips.cpp:1040 saltea los bRemain en OnHostMissionEnded; OP_REMOVED perdido deja el blip colgado (:946-988); CMarker no lo cubre nadie.

Extra: radar hostHandle y pickup hostHandle viajan crudos (mirror_blips.h:40, mirror_pickups.h:25). Sin chequeo de SilentPatch ni versión de exe (7.7 del informe).

## 5. Orden y puertas de referencia

Fase 0  infraestructura y referencias     sin referencia
Fase A  F1, F2, F5, F3A, F9              sin referencia
Fase B  F4, F3B, F6                      sa_gtasrc obligatorio; gta_v solo donde se indica
Fase C  F7, F8, F10                      sin referencia

Puerta de referencia: si un fix marca sa_gtasrc, hay que leer el digest correspondiente antes de escribir código. Si marca gta_v, solo se consulta lo listado, con tope de 3 búsquedas y digest de 30 líneas. GTA V nunca se usa en Fase A.

GTA V es referencia de diseño, no código portable: RAGE, tipos templados, no compila en SA. El parcial de SA es la referencia primaria. La fuente de misiones de la Definitive Edition sirve solo para lógica de misión, y difiere de 1.0 US: siempre diffear contra el main.scm propio.

## 6. Fase 0 — infraestructura

F0.1 Crear .ignore y .rgignore en la raíz con _refs/ y la ruta de GTA V, para que rg normal no las crawlee.
F0.2 Crear _refs/INDICE_REF.md con rutas por tema y rutas excluidas. En GTA V limitar a src/dev_ng/game/network/, src/dev_ng/game/sync/ y src/dev_ng/game/streaming/; rage/ afuera salvo pedido explícito.
F0.3 Crear _refs/digests/ con README de formato: patrón, archivo:línea, qué tomar, qué descartar por diferencia de motor. Máximo 40 líneas.
F0.4 En CLAUDE.md, sección "Consulta de referencias": rg -l primero; siempre rg -m 5 --max-columns 120 --max-filesize 2M; máximo 3 archivos por pregunta; archivo de más de 2.000 líneas por rango con sed -n; fragmento máximo 60 líneas; prohibido buildear GTA V; toda consulta deja digest y se lee el digest; un tema por sesión.
F0.5 En AGENTS.md, política de copia faltante: fragmentos chicos citando origen, reescritos a API de SA, prohibido portar archivos completos.
F0.6 Inventario de _refs/sa_gtasrc: listar los archivos de red disponibles. Si no hay netcode, reportarlo y avisar que Fase B cambia de puerta.

Criterio de aceptación F0: rg sin argumentos desde la raíz no devuelve resultados de _refs. INDICE_REF.md existe y lista el netcode del parcial.

## 7. Fase A — señal y fixes baratos

### F1 — Blips que sobreviven a la misión
Causa: ver S6.
Referencia: ninguna.
Archivos: CMirrorBlips.cpp, shared/network/packets/mirror_blips.h, mirror_pickups.h, COpCodeSync, RadarHooks.cpp.
Tareas:
1. Sacar el salteo de bRemain en CMirrorBlips.cpp:1040: en fin de misión se borra todo.
2. Replicar REMOVE_BLIP (0x0164) como opcode con handle resuelto por entityid_t.
3. Enganchar CRadar::SetBlipSprite y CRadar::ClearBlip para emitir evento de creación y de borrado, en vez de escanear índices en :515-578.
4. Reconciliación en el invitado: todo blip ausente del último FULL se destruye.
5. Pasar hostHandle de mirror_blips.h:40 y mirror_pickups.h:25 a entityid_t.
6. Cubrir CMarker: listar los opcodes de marcador de mundo que usa el mod y replicarlos con create/destroy explícito.
Criterio: misión con blips bRemain y con marcadores de mundo deja la pantalla del invitado limpia, sin reconectar, 3 veces seguidas; repetir con sim-loss-percent 20 y tampoco quedan colgados.
Interruptor: mirror-blips ya existe; agregar sub-switch mirror-markers.
Riesgo: blips legítimamente persistentes entre misiones. Verificar cuáles y marcarlos como clase persistente, no por bRemain.

### F2 — Blend de animación
Causa: ver S5.
Referencia: ninguna.
Archivos: CNetworkPed.cpp, CNetworkPedManager.cpp, CNetworkAnimQueue.cpp.
Tareas:
1. No escribir m_fBlendAmount a mano; dejar que BlendAnimation(...,4.0f) haga el fundido y derivar m_fBlendDelta del delta de tiempo.
2. Mantener el umbral de corrección de tiempo en 0,15 s.
3. Fuera de rango: mantener el último estado y reanudar con fundido, en vez de congelar.
4. CNetworkAnimQueue.cpp:14: evitar re-aplicar una animación ya vigente.
Criterio: ped caminando y cambiando de animación a 20 m se ve fluido 5 minutos, sin saltos ni loops. Grabar con tools/anim_grabar.py antes y después.
Riesgo: animaciones que dependen del corte seco para leerse (muertes, golpes). Revisar esas y no aplicarles fundido largo.

### F5 — VEHICLE_DRIVER_UPDATE sin chequeo de syncer
Causa: vehicles.cpp:136-150 acepta update de conductor sin validar syncer; dos clientes pelean la física.
Referencia: ninguna.
Tareas: agregar validación de syncer además de IsSeatTakenByOther.
Criterio: con dos clientes intentando conducir el mismo vehículo, la física no oscila.
Riesgo: bloquear un traspaso legítimo de conductor. Probar el flujo normal de robo de auto (CJackSync).

### F3A — Señal de vehículos invisibles
Causa: ver S2. Sin señal no se puede clasificar.
Referencia: ninguna.
Archivos: CDebugExport.cpp, PacketHandlers/vehicles.cpp, CNetworkVehicle.cpp, CStreamingSync.cpp.
Tareas:
1. Log de fallo de copia de vehículo con reason/area/local-area/visible, calcado de CNetworkPed.cpp:250-271.
2. Loguear el descarte de vehicles.cpp:134-147 y el resultado de ShouldCreateVehicleAt.
3. NO cambiar todavía el comportamiento: solo instrumentar.
Criterio: sesión de 20 minutos con tráfico normal produce logs que clasifican cada auto invisible en inexistente o invisible, sin ambigüedad.
Riesgo: volumen de log. Usar categoría propia con tope, como hace el mirror.

### F9 — Detector de divergencia
Causa: no existe hash de estado, comparación host-cliente ni replay. Todo lo de Fase B se valida a ojo sin esto.
Referencia: ninguna.
Tareas:
1. Hash por tick sobre posiciones cuantizadas de entidades en red, estado de tareas, estado de vehículos y variables de misión.
2. Canal lateral para comparar host y cliente; el server hace de comparador.
3. En divergencia: búsqueda binaria hacia atrás hasta el primer tick distinto, volcado completo de ese tick con inputs.
4. Grabación de inputs para replay.
5. Enganchar en el bucle de client/src/Main.cpp, junto al envío de SYNC.
Criterio: un desync inducido a mano (spawn forzado con CDebugVehicleSpawner más sim-loss-percent) se localiza en un tick concreto y se reproduce con el replay.
Riesgo: costo de CPU del hash. Cuantizar agresivo y correr cada 5 ticks, no cada uno.

Tag al cerrar Fase A.

## 8. Fase B — reestructuración de propiedad y ghosting

Antes de empezar: leer los digests de sa_gtasrc sobre autoridad (Parte 1) y ghosting (Parte 2). Sin esos digests no se arranca.

### F4 — Etiquetado de entidad y modo títere
Causa: ver S1/S4. Triple escritor sin arbitraje.
Referencia: sa_gtasrc obligatorio (autoridad y objeto remoto). gta_v opcional, solo estas consultas: cómo se define un proxy que no corre IA (netObject, IsLocal, netObjOwner, CNetObjPed), qué se invalida al transferir propiedad, cómo interpola un proxy.
Tareas:
1. Flag isScriptOwned en el spawn cuando createdBy es el que corre el script y el spawn vino con MISSION_CHAR o MISSION_VEHICLE.
2. Para entidades con isScriptOwned: no inyectar UseGun, no correr espejo de animación, no aplicar agachado local. Solo posición/rotación y el task state del dueño como passthrough.
3. Reactivar CNetworkPedManager::AssignHost (:398-412).
4. PED_TAKE_HOST no puede robar un ped de script a mitad de tarea, o el take arrastra el snapshot de tarea.
Criterio: en una misión con NPCs, ningún ped oscila; el detector de F9 no marca divergencia en peds de misión durante 3 minutos de juego continuo.
Riesgo: peds de misión que hoy dependen de la inyección para algo puntual. Revisar caso por caso antes de apagar cada inyección, de a una.

### F3B — Modelo no-evictable y ciclo de ghost
Causa: ver S2.
Referencia: sa_gtasrc obligatorio (streaming barrier). gta_v solo para el ciclo de vida del ghost: CNetGhostManager, netGhost, CNetworkObjectMgr, cuándo se libera el modelo.
Tareas:
1. Mantener el modelo no-evictable mientras la entidad tenga presencia de red; liberar en Remove.
2. Resolver el dedupe de 5952c18: que no pueda quedar el ghost vivo sin promover.
3. Promoción explícita de ghost a entidad real cuando entra en rango de render.
Criterio: 20 minutos de tráfico con el detector de F9 activo, cero autos en estado invisible sin promoción.
Riesgo: memoria por modelos retenidos. Medir con la línea perf t=.

### F6 — Barcos y aeronaves remotos
Causa: ver S3.
Referencia: sa_gtasrc obligatorio (vehículos remotos). gta_v solo para empuje y sustentación de proxies: CNetObjBoat, CNetObjPlane, CNetObjVehicle, manejo de inputs remotos.
Tareas:
1. Vehículos remotos a cinemáticos: apagar integración física, escribir transform desde la interpolación.
2. Barcos primero, después aviones y helicópteros.
3. Revisar el fallback a CAutomobile de CNetworkVehicle.cpp:54-87: tipos no previstos deben mapear a la clase correcta.
Criterio: barco manejado por otro jugador se ve en la posición y orientación correctas, sin arrastre ni hundimiento, 2 minutos seguidos.
Riesgo: colisión apagada en cinemáticos. Verificar que el jugador local pueda seguir subiendo.

Tag al cerrar Fase B.

## 9. Fase C — determinismo y limpieza

F7 Cuantización simétrica: el emisor redondea antes de guardar su propio valor (serializable_types.h:34-51), no solo al serializar. Criterio: emisor y receptor coinciden bit a bit en el valor almacenado.
F8 Handles crudos a entityid_t: barrido de todos los paquetes que mandan handle. Criterio: ningún handle de CPools cruza la red.
F10 Limpieza: eliminar caminos viejos que quedaron detrás de interruptores, una vez probadas las fases A y B. Un commit por interruptor retirado.

## 10. Protocolo de prueba

- Build limpio.
- PROBAR_SOLO.bat con 2 o 3 clientes.
- 5 minutos de la prueba específica del criterio.
- Con F9 activo desde Fase A en adelante, revisar divergencia siempre.
- Para condiciones forzadas: sim-latency-ms, sim-jitter-ms, sim-loss-percent, CDebugVehicleSpawner.
- Adjuntar mirror.log, crash logs y salida del detector.

## 11. Protocolo de reporte

Al cerrar cada fix: causa, archivos tocados, diff, resultado de la prueba, criterio cumplido o no, y pendientes. Si el criterio no se cumple, el fix no está terminado y no se pasa al siguiente.

## 12. Condiciones de parada

Parar y reportar sin seguir si:
- Algo contradice el diagnóstico de la sección 4.
- Un criterio de aceptación falla dos veces.
- Aparece un sexto síntoma no listado.
- Un fix necesita tocar main.scm.
- El parcial de SA no tiene netcode y hay que rehacer la puerta de Fase B.

## 13. Preguntas abiertas

¿Los autos invisibles existen o no? F3A las responde. ¿5952c18 es causa de los fantasmas? F3B. ¿Cuántos blips tienen bRemain en las misiones que fallan? F1. Desfase de doc: ESTADO.md dice 0.4.54 y shared/config.h:5 está en 0.4.55, corregir.

## 14. Estado actual

_refs/sa_gtasrc ya está descargado y colocado. Falta el inventario de F0.6. Diagnóstico cerrado y aceptado. Nada implementado todavía.