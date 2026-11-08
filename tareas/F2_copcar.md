# Tarea F2 — Vigilante (COPCAR) con el bloque nuevo + opcode 1D2A

Repo: `E:\juegos\gtasacoopnuevo\coopandreas-server`. Contexto: `E:\juegos\gtasacoopnuevo\docs\DISENO_F_SECUNDARIAS.md` (2.3) y la tarea anterior `E:\juegos\gtasacoopnuevo\tareas\F1_scm.md`. 20 secundarias ya usan `Coop.ChooseSideMissionMode` (1D29, `client/src/Commands/Commands/CCommandChooseSideMissionMode.cpp`, `client/src/CCoopMission.*`). COPCAR no se convirtió porque usa el local `280@` (=1 si es coop) en ~9 lugares.

## Reglas
CRLF preservado (Python `open(..., newline='')`), estilo existente, sin commit. No leas COPCAR.txt entero: buscá y leé fragmentos. No tocar POOL2. Backup de COPCAR.txt en `E:\juegos\gtasacoopnuevo\tareas\backup_scm\COPCAR.f2.txt` antes de modificarlo.

## Qué hacer
1. **Opcode `1D2A Coop.IsCoopMission()`** (condición, sin parámetros): verdadero si el script que lo ejecuta es la misión coop activa (es decir, `CCoopMission` está en curso y este `CRunningScript` es el que se renombró/sincronizó en `ChooseSideMissionMode`; si es más simple y equivalente: el script está sincronizado — mirá cómo `COpCodeSync` sabe si un script es sincronizado). Clase nueva `client/src/Commands/Commands/CCommandIsCoopMission.cpp/.h` imitando `CCommandIsHost`, registrada en `CCustomCommandRegistrar.h`, y la entrada en `sa_coop.json` y `sa_coop.db` de las DOS carpetas (`E:\juegos\gtasacoopnuevo\tools\sb4\data\sa_sbl_coopandreas\` y `sdk\Sanny Builder 4\data\sa_sbl_coopandreas\` del repo), copiando el formato exacto de la entrada `IsHost`/`ChooseSideMissionMode` (en el .db: `IsCoopMission,1D2A,1,0,()` si `IsHost` tiene esa forma).
2. **COPCAR.txt**: reemplazar el bloque viejo de elección (desde `280@ = 0` previo al `if Coop.IsHost()` hasta el `end` que sigue a `Modo individual")`, alrededor de las líneas 30-70) por:
```
280@ = 0
:COPCAR_COOP_CHOOSE
wait 0
if 
  Coop.ChooseSideMissionMode('COPCAR', "Vigilante")
goto_if_false @COPCAR_COOP_CHOOSE
$NETWORK_PLAYER[0], $NETWORK_PLAYER[1], $NETWORK_PLAYER[2] = Coop.CollectNetworkPlayersForTheMission()
if 
  Coop.IsCoopMission()
then
    280@ = 1
end
```
   (con el mismo estilo de `if ` con espacio final que usan los otros 20 convertidos; mirá `scm/scripts/TAXIODD.txt` líneas 23-35). Verificá que el resto de los usos de `280@`-`285@` sigan teniendo sentido (que el bloque viejo no inicializara otros locales que se usen después: si inicializaba `281@`..`285@`, conservá esas inicializaciones).
3. `python -I "E:\juegos\gtasacoopnuevo\tools\check_scm_inserts.py"` sin problemas en COPCAR.
4. `xmake build client` y `xmake build server` sin errores (si tarda ~1 s, `-r`).

## Respuesta
≤10 líneas: qué hiciste, cómo decide 1D2A, compilación. NO compiles con Sanny Builder.
