# Tarea C — Cliente: población por zonas + policía por jugador

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (cliente `client/src`, GTA SA 1.0 US, plugin-sdk).
Diseño (LEER ENTERO antes de tocar): `E:\juegos\gtasacoopnuevo\docs\DISENO_BCD_POBLACION.md` secciones **C1** y **C2**, y la tabla de direcciones del inicio.
Referencia de solo lectura con una implementación parecida que ya funciona: `E:\juegos\gtasacoopnuevo\_refs\koltrbtw` (buscá `CSectorManager`, `CRadialPopulation`, hooks en 0x614B1C / 0x615C0D / 0x430455). No copies su `CWantedSync` (iguala estrellas: PROHIBIDO, las estrellas y el dinero son de cada jugador) ni su límite de patrulleros por sector.

## Reglas
- Solo dentro del repo, CRLF preservado, estilo existente, sin commit.
- Interruptores de cliente en `coopandreas.ini` (ver `client/src/CConfigLoader.cpp`): `zone-population` (default true), `zone-ped-budget` (default 25), `police-per-player` (default true). Con cada uno apagado, el comportamiento es EXACTAMENTE el de hoy.
- **Firmas de funciones del juego:** usá la declaración de plugin-sdk (buscá `CPathFind.h`, `CPopulation.h`, `CCarCtrl.h` en el repo, probablemente bajo `third_party` o `sdk`). Si una firma no está en plugin-sdk ni en `_refs\koltrbtw` con la misma dirección, NO enganches esa función: dejá `// TODO` y explicalo en la respuesta. Un argumento mal puesto crashea el juego.
- Para redirigir llamadas usá el mismo mecanismo que ya usa el repo (`patch::RedirectCall`, ver `client/src/Hooks/PedHooks.cpp` y `VehicleHooks.cpp`).

## C1 — Población por zonas
1. `CStreamingSync::IsPointMine(const CVector& p)`: verdadero si, entre los jugadores de red con ped válido y misma área que yo (`m_nAreaCode`), yo soy el más cercano a `p` en 2D; dentro de ±5 m de empate gana el id menor. Fuera de área 0 (interiores) devuelve true (los interiores los maneja `CInteriorOwnership`).
2. Con `zone-population` activo: `PedHooks.cpp` (`CPopulation__Update_Hook`) y `VehicleHooks.cpp` (~línea 385) **dejan de usar** `IsOtherPlayerGeneratingNearby`: todos generan.
3. Filtro por punto en los call-sites del diseño: peatones 0x614B1C (`GeneratePedCreationCoors`, devolver false si el punto no es mío), attractors 0x615C0D (`AddPedAtAttractor`, devolver nullptr/false si no es mío), autos 0x430455 (`GenerateCarCreationCoors2`), y enganchar también 0x434251 con el hook existente de `GenerateOneRandomCar`. Para cada uno, verificá la firma como dicen las reglas.
4. Densidad: en `CPopulation__Update_Hook`, contar peds no-jugador (locales y copias de red) a < 80 m del jugador local; si `>= zone-ped-budget` → `generate = false`.

## C2 — Policía por jugador
1. En el hook de `GenerateOneRandomCar`: si el filtro (300 m o zona) bloquearía la generación PERO el jugador local tiene estrellas (`FindPlayerWanted(0)->m_nWantedLevel > 0`) y `police-per-player` está activo, llamar al original con una bandera `s_bPoliceOnly = true`. Un wrapper en el call-site de `ChooseModel` 0x43022A devuelve `-1` cuando `s_bPoliceOnly` (así solo sale el camino de policía en 0x43020E). El filtro de zona de 0x430455 no aplica cuando `s_bPoliceOnly`.
2. Reemplazar el `SetInt(0x969098, 0)` de `VehicleHooks.cpp` (~línea 414, `NumLawEnforcerCars`) por el conteo real de autos de policía que ESTE cliente sincroniza (`m_bSyncing`) a < 200 m (modelos de policía: usá `CModelInfo`/`IsLawEnforcementVehicle` de plugin-sdk si existe). Con `police-per-player` apagado, dejá el 0 como hoy.
3. **Nunca soltar policías** en el traspaso de la etapa B: en `client/src/Hooks/WorldHooks.cpp` (`CWorld__Remove_Hook`, donde ahora se llama `Release()`), excluir peds con `m_nPedType == PED_TYPE_COP` (y SWAT/FBI/ARMY si existen en el enum) y autos de policía: esos se borran como antes.

## Verificación
`xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).

## Respuesta
≤12 líneas: qué enganchaste (dirección + firma usada + de dónde la sacaste), qué dejaste como TODO y por qué, resultado de compilación.
