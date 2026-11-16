# Tanda 2026-11-16 (Claude) — Editor de misiones, etapa 2 (versión simple): la misión en Ariane

Pedido del dueño: "no la hagas complicada": mirar o seleccionar un marcador y decirle a la IA qué corregir, y poner yo
mismo dónde aparecen los autos de los invitados.

**Hecho:**
- Cliente (`Editor/CMissionEditor.cpp`): con `mission-editor=true` escribe `CoopAndreas\editor\vivo.txt` cada segundo
  (misión, offset, lo que creó, marcadores).
- `CMissionRulesData`: un `auto_invitado` sin offset ni radio aparece apenas arranca la misión (si hay invitados).
- `tools/editor/mision_ariane.py` (corre con el Python del Agent Alpha de Ariane) y tres botones en `GTA_EDITOR`:
  `TRAER_MISION.bat` (la misión en una capa de prueba de Ariane: cilindro = marcador, flecha = cosa de la misión,
  camioneta = auto de invitados), `GUARDAR_MISION.bat` (lo movido, girado, agregado o borrado vuelve a
  `reglas_prueba.txt` de los GTA de prueba), `QUE_SELECCIONE.bat` (qué es lo seleccionado, en palabras).
- La "IA al costado" por ahora es Claude Code: lee la selección de Ariane (`donde` o el MCP `ariane`) y el estado vivo.

**Casos borde:** sin `vivo.txt` (juego cerrado o sin F5 prendido) TRAER avisa; lo traído fuera de una misión no se guarda
como regla; GUARDAR solo toca las reglas de esa misión en `reglas_prueba.txt` (las del paquete no); la capa es un
archivo de `GTA_EDITOR`, no el mapa.

**Probado:** ida y vuelta contra Ariane con un estado de ejemplo (traer, mover y girar, agregar camioneta, guardar).
**Sin probar** con el juego real.
