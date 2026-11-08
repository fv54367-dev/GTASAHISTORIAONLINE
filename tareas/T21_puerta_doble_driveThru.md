# Tarea T21_puerta_doble_driveThru: investigar la puerta doble en la escena SWEET2A
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08d.md`.

## Problema
En la escena inicial de Drive-Thru (cutscene `SWEET2A`, frente a la casa de Sweet, 2515,-1673) una puerta se ve cerrada y abierta a la vez, en las dos pantallas. No se pudo capturar en vivo.

## Hipótesis a comprobar, solo lectura primero
La escena trae su propia puerta animada y debe ocultar la del mapa (`CCutsceneMgr` en `_refs\gta-reversed\source\game_sa\CutsceneMgr.cpp`: `ms_crToHideItems`, `HideRequestedObjects`, ~:273 y ~:687). Revisá: qué modelos oculta `SWEET2A.cut` (dentro de `GTA_JUGADOR1\anim\cuts.img`, solo leer), si la puerta del mapa es un objeto dinámico o está sincronizada por `CObjectSync`, y si algún hook o parche del mod (`client/src/Hooks/GameHooks.cpp`, `CPatch.cpp`, `CObjectSync.cpp`) impide ocultarla o la recrea. Compará con cómo funciona sin el mod según gta-reversed.

## Cambio
Solo si la causa queda demostrada y el arreglo es acotado. Si no, no toques código: dejá en la tanda la causa más probable y qué dato en vivo la confirmaría.

## Aceptación
Compilan client y server si hubo código. Resumen ≤8 líneas.
