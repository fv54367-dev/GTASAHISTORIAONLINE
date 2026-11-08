# Tarea T9_paracaidas: al abrir el paracaídas la copia queda clavada en el aire
Leé `tareas\COMUN_reglas.md`.

## Causa (reproducido en vivo)
`AttachParachute` (`client/src/CParachuteSync.cpp:181`) hace `pPed->AttachEntityToEntity(pObject, ...)`. `CPhysical::AttachEntityToEntity(entityAttachTo, ...)` engancha `this` al argumento (`_refs\gta-reversed\source\game_sa\Entity\Physical.cpp:4614`): así el ped queda enganchado al objeto fijo. El script hace lo contrario (`Object.AttachToChar`, `PLCHUTE.txt:69`).

## Cambio
`pObject->AttachEntityToEntity(pPed, ...)`, con los argumentos correctos. Revisá que `DestroyParachute` siga bien con esa dirección (referencias, y si hay que desenganchar antes), y que las banderas del objeto no impidan que siga al ped; compará con `COMMAND_ATTACH_OBJECT_TO_CHAR` en gta-reversed. No cambies la sincronización de animaciones.

## Aceptación
Compila el client. Diff acotado. Resumen ≤6 líneas.
