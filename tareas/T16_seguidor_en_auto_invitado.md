# Tarea T16_seguidor_en_auto_invitado: Ryder también sube si maneja el invitado
Leé `tareas\COMUN_reglas.md`, `tareas\TANDA_2026-11-08c.md` y `scm/scripts/SWEET1B.txt` (Ryder entra al grupo con `Group.SetMember($ryder, $Players_Group)`, líneas 244, 1255 y otras).

## Problema (probado en juego)
Cleaning the Hood: el invitado maneja el auto y Ryder no se sube si no maneja el host. No es una condición del script: Ryder sigue al líder de su grupo (el host), y es la IA de grupo la que lo hace subir al auto del líder.

## Investigación obligatoria antes de codear
En `_refs\gta-reversed` (`TaskComplexFollowLeaderAnyMeans`, `PedGroupIntelligence` y afines), confirmá qué hace un seguidor cuando el líder está a pie: ¿lo baja del auto al seguidor que subió por una tarea de script? ¿Se puede evitar sin sacarlo del grupo? **Si no hay una forma limpia y segura, no implementes nada**: explicá en el resumen por qué y qué alternativa ves.

## Cambio, solo si es seguro (interruptor `mission-follower-guest-car`, default true)
En la autoridad, misión de historia sincronizada, fuera de la lista `requiresHostCar` (`CanUseGuestCar`): si el host está a pie y un invitado incluido maneja un vehículo a menos de 25 m de un seguidor de misión del grupo del host que está a pie, y hay asiento libre no reservado, darle al seguidor la subida nativa como pasajero (`TASK_ENTER_CAR_AS_PASSENGER`, sin warp), una sola orden por vehículo. Log `rule-follower-guest-car`.

## Casos borde
Seguidor muerto o ya en auto; invitado que arranca o se aleja antes (sin warp al vencer: cancelá como `ProcessWalkingBoarding`); host que sube a un auto: vuelve la IA normal. No toques seguidores comunes reclutados fuera de misión.

## Aceptación
Compilan client y server. Diff acotado + `INTERRUPTORES.md`/`TESTEAR_HOY.md` si se implementa. No instales ni toques los GTA. Resumen ≤10 líneas.
