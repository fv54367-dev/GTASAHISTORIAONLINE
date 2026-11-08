# Tarea T15_espera_al_entrar: al entrar a un interior, la escena de la misión espera a los invitados
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`.

## Problema (probado en juego)
Cleaning the Hood: el host entra a la casa (LACRAK) y la escena arranca sin esperar; después la puerta se cierra (`SWITCH_ENTRY_EXIT` False) y el invitado no puede entrar. La escena la dispara `Char.LocateAnyMeans3D($scplayer, 319.15, 1120.89, 1082.87, 20, 20, 10)` (`scm/scripts/SWEET1B.txt:~1520`). En `FilterCompareFlag` (`client/src/CMissionSyncRules.cpp:~575`) adentro de un interior solo se espera con LOCATE_STOPPED, a propósito: esperar siempre rompería peleas adentro. Pasa igual en otras misiones que empiezan una escena al entrar.

## Cambio (interruptor `mission-wait-on-entry`, default true, misión de historia de la autoridad)
1. Abrí una **ventana de entrada**: cuando el host pasa de área 0 a un área distinta de 0 durante una misión de historia sincronizada (detectalo por cambio de `m_nAreaCode` en `CMissionSyncRules::Process`), durante 30 s.
2. Dentro de la ventana, relajá la condición de la línea 578: también esperan los LOCATE no STOPPED, con el mismo punto fijo y radio que hoy, si hay jugadores incluidos en otro lugar (`FindPlayersInOtherPlace`). Mismos mensajes "Esperando a que X entre".
3. La ventana termina al estar todos adentro. Si vencen los 30 s y falta alguien, traelo junto al host con `TeleportToHost` (ya manda el área correcta) una sola vez, para que la misión no se trabe.
4. Mientras dure la espera, el marcador de la puerta no debe cerrarse para los que siguen afuera: confirmá que el cierre del script venga después del LOCATE (en SWEET1B sí, línea 1630); si en otra misión es antes, no agregues lógica: listala en el resumen.

## Casos borde
Fuera de la ventana, comportamiento actual: pelear adentro con alguien que salió no espera. Invitado muerto, en individual, tarde o desconectado: no se lo espera (`ShouldIncludeNetworkPlayer`). Host que entra, sale y vuelve: ventana nueva, y al salir se cierra. Dos entradas seguidas a interiores distintos. Misión que termina con la ventana abierta: se limpia. Crítica previa: 3–5 líneas en la tanda sobre qué podría romper.

## Aceptación
Compilan client y server. Diff acotado + `INTERRUPTORES.md` y `TESTEAR_HOY.md`. No instales ni toques los GTA. Resumen ≤10 líneas.
