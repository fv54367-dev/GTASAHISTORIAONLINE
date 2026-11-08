# Tarea B2 — Cliente: soltar NPCs/autos en vez de borrarlos + tomar el mando

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (cliente = `client/src`, DLL inyectada en GTA SA 1.0 US con plugin-sdk).
Contexto: `E:\juegos\gtasacoopnuevo\docs\DISENO_BCD_POBLACION.md` sección B. La tarea B1 (ya hecha) agregó en `shared/` los paquetes `PED_RELEASE`, `VEHICLE_RELEASE` y los campos `takeover/pos/heading` al final de `AssignPedSyncer`/`AssignVehicleSyncer`; el server ya decide a quién pasarle cada entidad.

## Reglas
- Escribí solo dentro del repo. CRLF: conservá los finales de línea de cada archivo. Estilo del código existente.
- No hagas commit. Nada de direcciones de memoria nuevas salvo las que se indican acá.
- Todo detrás del interruptor de cliente `handover` (en `coopandreas.ini`; mirá cómo se lee una opción booleana en `client/src/CConfigLoader.cpp`, default `true`). Con `handover=false` el comportamiento tiene que ser EXACTAMENTE el de hoy.

## 1. Soltar en vez de borrar (`client/src/Hooks/WorldHooks.cpp`, `CWorld__Remove_Hook`)
Hoy, si el juego borra una entidad que este cliente sincroniza (`m_bSyncing`), se hace `delete` del record y el destructor manda `PED_REMOVE`/`VEHICLE_REMOVE`: desaparece para todos.
Nuevo: si `handover` está activo y la entidad es **ambiente** y **sigue viva**, en vez de borrar el record llamá a un método nuevo `Release()`:
- Ped ambiente = `m_nCreatedBy != MISSION_CHAR` (2), `m_fHealth > 0`, no es jugador. (Reutilizá `IsAmbientPed` de `client/src/CStreamingSync.cpp` si conviene exponerla.)
- Auto ambiente = creado por `RANDOM_VEHICLE` o `PARKED_VEHICLE` (ver `IsAmbientVehicle` en `CStreamingSync.cpp`), no destruido (`m_nStatus != STATUS_WRECKED` / salud > 0), y sin ningún jugador (local o de red) adentro.
- Si no cumple → como hoy (delete + REMOVE).

`CNetworkPed::Release()` (nuevo, en `CNetworkPed.cpp/.h`):
1. Mandar `PED_RELEASE { pedid, pos = posición actual, heading, health, areaCode = m_pPed->m_nAreaCode, reason = 0 }`.
2. Liberar la referencia al ped del juego sin destruirlo (el juego lo va a borrar él mismo justo después): `m_pPed->CleanUpOldReference((CEntity**)&m_pPed)`, liberar el bloque de anim sincronizada si lo tiene (`ReleaseSyncedAnimBlock`), y el blip si hay. Mirá el destructor y `StreamOut` para copiar lo que haga falta, PERO sin llamar a `CWorld::Remove`/`delete` del ped.
3. Dejar el record como copia remota fuera del mundo: `m_pPed = nullptr`, `m_bSyncing = false`, `m_bStreamedOut = true`, `m_vecLastPos = pos`, `m_fHealth = health`.
El record queda en `CNetworkPedManager` (NO se borra). Después, el server manda `ASSIGN_PED` a otro jugador o `PED_REMOVE` a todos (incluido este cliente, que entonces borra el record con el handler que ya existe).

`CNetworkVehicle::Release()` igual para autos con `VEHICLE_RELEASE` (mirá `CNetworkVehicle.cpp`: destructor, stream out, `m_vecLastPos` o equivalente). Los ocupantes NPC del auto se sueltan solos porque el juego también los borra (pasan por el mismo hook).

Ojo: el hook se llama ANTES de `CWorld::Remove(entity)`; no cambies esa llamada final.

## 2. Tomar el mando (`client/src/PacketHandlers/peds.cpp` handler `ASSIGN_PED`, y el de `ASSIGN_VEHICLE` en `PacketHandlers/vehicles.cpp`)
En la rama donde pasamos a sincronizar (`else`, `m_bSyncing` false → true), si `takeover == true`:
- Antes de `StreamIn()`, poner `m_vecLastPos = pos` del paquete (y heading si el record lo guarda), para crearlo donde lo dejó el dueño anterior.
- Si después de `StreamIn()` no hay `m_pPed` (no se pudo crear) → mandar `PED_RELEASE { reason = 1 }` con la pos del paquete, volver `m_bSyncing = false` y salir.
- Si se creó: además de lo que ya hace (`SetCharCreatedBy(m_nCreatedBy)`):
  - Restaurar la IA que `CreateGamePed` neutraliza para las copias (mirá `CNetworkPed.cpp` ~líneas 235-250: decision maker -1, rangos 30, etc.). Para un ped ambiente usá los valores por defecto del juego: decision maker por defecto según el tipo de ped (si plugin-sdk tiene algo como `CDecisionMakerTypes`/`ped->GetIntelligence()->SetPedDecisionMakerType(...)`; si no hay una forma clara, dejá un `// TODO` y no inventes direcciones).
  - Keep-alive: `ped->field_54C = CTimer::m_snTimeInMilliseconds + 10000;` (campo `m_nTimeTillWeNeedThisPed`, ya se usa así en `CNetworkPed::CreateHosted`), para que el juego nuevo no lo borre enseguida.
  - Tarea ambiente si va a pie: `plugin::Command<COMMAND_TASK_WANDER_STANDARD>(CPools::GetPedRef(ped));` (buscá cómo se usan otros `plugin::Command<COMMAND_...>` en el repo y copiá el patrón).
- Para autos en `ASSIGN_VEHICLE` con takeover: crear en la pos, `SetVehicleCreatedBy(RANDOM_VEHICLE)` si era ambiente, `vehicle->m_nTimeTillWeNeedThisCar` (o el campo equivalente de plugin-sdk; buscalo en `third_party`/sdk) = ahora + 10000, y si tiene chofer NPC: `plugin::Command<COMMAND_TASK_CAR_DRIVE_WANDER>(pedRef, vehRef, 10.0f, 0 /*DRIVINGMODE_STOPFORCARS*/);`. Si no podés crear el auto → `VEHICLE_RELEASE { reason = 1 }`.

## 3. Interiores (salida del dueño)
En `client/src/CInteriorOwnership.cpp` (~línea 128) al salir el dueño hoy se manda `PED_REMOVE` y el invitado muestra sus propios NPCs ocultos. Con `handover` activo: los NPCs del dueño que sale se sueltan con `Release()` (no REMOVE), y el invitado que queda mantiene ocultos sus NPCs locales al menos 3 s más (para no duplicar). Si la lógica actual no permite esto de forma simple y segura, NO lo cambies: dejá un comentario `// TODO handover interiores` y explicalo en tu respuesta.

## Verificación obligatoria
`xmake build client` y `xmake build server` desde el repo (si tarda ~1 s: `xmake build -r client`). Sin errores.

## Respuesta
≤12 líneas: archivos tocados, qué no pudiste hacer y por qué, resultado de las compilaciones.
