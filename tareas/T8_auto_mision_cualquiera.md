# Tarea T8_auto_mision_cualquiera: que el invitado en el auto de la misión también haga avanzar la misión
Leé `tareas\COMUN_reglas.md` y `tareas\TANDA_2026-11-08c.md`, y `scm/scripts/INTRO2.txt:481-620`.

## Pedido
Si un invitado de la misión se sube al auto de Ryder (auto de misión), la misión avanza aunque el host no esté adentro; y que valga para las misiones en general sin romperlas.

## Cambio
En `FilterCompareFlag`, con las validaciones de autoridad y misión de historia sincronizada, e interruptor `mission-any-player-in-car` (default true):
1. `IS_CHAR_IN_CAR` (0x00DB) sobre el ped del jugador local con resultado falso: devolvé verdadero si ese vehículo es de misión (`m_nCreatedBy`, confirmalo en gta-reversed) y hay un jugador incluido por `ShouldIncludeNetworkPlayer` sentado en él. Solo vehículo concreto: **no** toques `IS_CHAR_IN_ANY_CAR` ni `IS_CHAR_IN_MODEL`, porque los scripts piden después el auto del char y se romperían.
2. Recordá ese vehículo mientras el invitado siga adentro. Para los LOCATE "en auto" sobre el ped local (buscá en `eScriptCommands.h` los `LOCATE_*CHAR_IN_CAR_2D/3D`, también los STOPPED) con resultado falso, evaluá la misma zona con la posición de ese vehículo; si está dentro, dejá pasar y que siga aplicando la espera de todos ya existente. No toques otros LOCATE.
3. El auto copia estacionado no cuenta. Log `rule-any-player-in-car opcode= vehicle= player=` limitado a uno cada 5 s.
4. Documentá el interruptor en `INTERRUPTORES.md`. Si encontrás un script donde esto rompa la lógica, listalo en el resumen.

## Aceptación
Compila el client. Diff acotado. Resumen ≤10 líneas.
