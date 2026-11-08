# Tarea F0 — Blips de misión fuera del snapshot estático

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server` (mod coop GTA SA: cliente `client/src`, server `server/src`, paquetes `shared/network`).
Diseño (LEER las secciones indicadas antes de tocar): `E:\juegos\gtasacoopnuevo\docs\DISENO_F_SECUNDARIAS.md`.
Reglas: solo dentro del repo; CRLF preservado; estilo existente; paquetes nuevos al FINAL del enum de `shared/network/packet_types.h` (y en su tabla de nombres si existe); sin commit. Interruptor de cliente/server `coop-side-missions` (default true): apagado = comportamiento de hoy.
Verificación obligatoria: `xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).
Respuesta: ≤12 líneas con qué hiciste, TODOs y compilación.

Implementá la **Fase 0** (sección 5, punto 1, y sección 2.4 "Blips estáticos"): marcar los blips creados mientras el script que corre es una misión (hooks en `client/src/Hooks/RadarHooks.cpp` / `client/src/CNetworkStaticBlip.cpp`), que el host no los mande en el snapshot del mundo y que `Create()` no borre los marcados localmente. Leé las secciones 1 y 2.4 del diseño. Esto arregla que el snapshot del host borre los blips de la misión individual de otro jugador y que muestre a todos los de la misión individual del host.
