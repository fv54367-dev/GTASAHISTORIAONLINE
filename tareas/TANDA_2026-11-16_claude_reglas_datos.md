# Tanda 2026-11-16 (Claude) — Editor de misiones, etapa 1: reglas por misión en datos

Plan general: `docs/PLAN_EDITOR_MISIONES.md`. Esta tanda: el mod aplica reglas escritas en un archivo, sin compilar.

**Archivos:** nuevo `client/src/CMissionRulesData.{h,cpp}`; `CConfigLoader.{h,cpp}` (interruptor), `CCore.cpp` (Init),
`COpCodeSync.cpp` (aviso por comando), `Editor/CMissionEditor.cpp` (botón "probar como reglas"), `scm/reglas_misiones.txt`
(nuevo, va en el paquete), `.github/scripts/compilar_y_publicar.ps1` y `dist/ACTUALIZAR.bat` (copiarlo a `CoopAndreas\`),
docs. **Sin cambio de protocolo:** usa paquetes que ya existen (`MissionScriptedExit`, `MissionPlayerEquipment`, el aviso
de espera y los autos de invitados de `CCommandPutNetworkPlayersInCar`).

**Formato** (el mismo de las marcas de F5, una regla por línea):
`tipo=<acción> script=<misión> offset=<n> pos=x,y,z rumbo=<grados> modelo=<id> [radio=<m>] [arma=<id> balas=<n>] nota=...`
- Cuándo: con `offset` ≥ 0, cuando el script de la misión llega a ese comando; si no, cuando el dueño de la misión entra
  a `radio` metros (6 por defecto) de `pos`. Una vez por misión.
- Acciones: `auto_invitado` (auto con ícono azul en `pos`/`rumbo`, `modelo` o Greenwood), `invitado_baja`,
  `invitado_sube` (a los asientos libres del auto del dueño), `dar_arma`, `esperar_a_todos` (frena el script hasta que
  todos estén a `radio` (12) de `pos`, con el aviso "Esperando a X"; 120 s como máximo). `no_esperar`, `nota` y
  `recorrido` se ignoran por ahora.
- Archivos: `CoopAndreas\reglas_misiones.txt` (del paquete) y, con `mission-editor=true`, `CoopAndreas\reglas_prueba.txt`
  (local, lo llena el botón de F5).

**Casos borde:** solo actúa el dueño del script (`CCoopMission::IsScriptAuthority`); invitados = los de la misión
(`ShouldIncludeNetworkPlayer`), con 3-4 jugadores cada uno recibe lo suyo; jugando solo no hace nada (no hay invitados) y
`esperar_a_todos` no espera a nadie; si un invitado se desconecta durante una espera, deja de contarse; regla mal escrita =
se ignora con log; la misión termina o falla = se olvidan las reglas disparadas; interruptor `mission-rules-data=false` =
no se lee nada.

**Estado:** hecho, sin probar en juego.
