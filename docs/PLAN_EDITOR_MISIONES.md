# Plan — Editor de misiones (tipo Unity / Godot)

> Pedido del dueño (2026-11-16): "un editor literalmente, un programa aparte" donde se ve la misión, se pausa en un
> momento, se arrastran y giran autos y marcadores, se dice "justo en este momento se bajan", y un **chat de IA al
> costado** que lo programa ("selecciono este marcador y le digo: hacé que haga X"). También para interiores.
> El F5 del cliente (`Editor/CMissionEditor.cpp`, etapa 1 vieja) NO es esto: queda apagado y pasa a ser el enchufe del
> lado del juego.

## La idea en un dibujo

```
┌──────────────── EDITOR (programa aparte) ─────────────────┐    ┌──── GTA ────┐
│ Pasos de la mision (.sc)  │ Vista 3D del mapa             │    │ "Play":      │
│  ▶ SWEET2 salir de Grove  │   [auto] ← arrastrar/girar    │◄──►│ la mision    │
│    ir al Cluckin' Bell    │   (●) marcador seleccionado   │    │ corre aca y  │
│  ● cinematica (pausado)   │                               │    │ se ve en vivo│
├───────────────────────────┼───────────────────────────────┤    └─────────────┘
│ Propiedades               │ Chat IA                       │
│  Greenwood, rumbo 90      │ > cuando el host llegue a     │
│  aparece: en este paso    │   este marcador, el invitado  │
│                           │   se baja solo                │
└───────────────────────────┴───────────────────────────────┘
```

**Lo que no se puede:** correr la misión sin el GTA. El script necesita el motor del juego. El editor funciona como
Unity: el editor es una ventana y el GTA es el "play", conectados en vivo.

## Piezas que ya existen (no se empieza de cero)

| Pieza | Qué da | Estado |
|---|---|---|
| **Ariane** (github.com/Dryxio/ariane) | Editor 3D del mapa de SA: vista 3D, seleccionar, mover y girar con flechas (gizmos), deshacer, buscador de objetos, "probar en el juego" y recarga en caliente con `ariane.asi`, versión con MCP para IA (Agent Alpha). **GPL** (dice el README), compatible con nuestro GPL-3.0: se puede hacer un fork con crédito. C/C++ sobre librw. | No está instalado acá. satk tiene un fork local para su visor. |
| **Interiores y objetos del mapa** | Ariane ya lo hace: poner, mover y girar objetos, prefabs, guardar en IPL/IMG. | Resuelto por Ariane (etapa 0). |
| **Fuentes `.sc` originales** (`_refs/UndefinifiedGrove/main/`) | Las misiones con los nombres y comentarios de Rockstar: la "línea de tiempo" legible. | Solo lectura. |
| **Puente al juego vivo** | `_refs/sa-mcp` (`sa_bridge.asi`: JSON por 127.0.0.1, corre en el hilo del juego) y nuestro F5: pausa, cámara libre, script y offset, lo que creó la misión. | Existe. Falta exponerlo por socket desde nuestro cliente. |
| **Reglas coop por misión** | `CMissionSyncRules` ya sabe dar autos, esperar, subir y bajar invitados, dar armas, y más. | Existe como código. Falta pasarlo a datos. |

## Los `.sc`: leer sí, modificar no

Se podrían recompilar a un `main.scm` nuevo, pero **no**: rompe las partidas guardadas, el amigo necesitaría el mismo
archivo, son archivos de Rockstar (el mod no distribuye nada de Rockstar modificado) y la decisión del proyecto es
scripts originales + todo lo coop en C++ (`AGENTS.md`). El editor los usa para **mostrar** los pasos y ubicar el
momento. Lo que se crea son **reglas** que el mod aplica arriba del script original.

Ubicar un paso del `.sc` en el script compilado: anclas que están en los dos lados (claves de texto como `SWE2_A` de
cada `PRINT_NOW`, nombres de cinemáticas, modelos y coordenadas). Ese mapeo es el **riesgo técnico principal** de la
etapa 3. Si no alcanza, se compilan los `.sc` solo para sacar la tabla etiqueta→offset (sin usar ese `main.scm`).

## Arquitectura

1. **Enlace juego↔editor** (cliente, `mission-editor=true`): socket local `127.0.0.1:47400+N` con líneas JSON.
   - Juego→editor: misión, offset y paso; entidades (autos, personajes, objetos, marcadores, íconos) con posición,
     rumbo y modelo; posición de los jugadores.
   - Editor→juego: pausar y avanzar, mover o girar una entidad para previsualizar, crear una vista previa,
     cargar o recargar reglas.
2. **Reglas por misión en datos**: `data/mission_rules/<script>.json`, en el paquete y para todos los jugadores.
   - Cada regla = **cuándo** + **qué**.
   - Cuándo: "al llegar al paso X", "cuando el host entra al marcador N", "al empezar la cinemática Y".
   - Qué: el vocabulario que el mod ya sabe hacer.
   - El cliente las aplica con la maquinaria de `CMissionSyncRules` y lleva interruptor, como todo lo demás.
3. **Editor = fork de Ariane + modo "Misiones"**: panel de pasos, propiedades y chat. En la vista 3D se ven las
   entidades vivas de la misión. Se arrastran y giran con los gizmos de Ariane y se guardan como regla.
4. **Chat IA**: el panel le pasa a la IA lo seleccionado, el paso actual, el `.sc` de ese paso y el estado vivo.
   - Camino preferido: correr **Claude Code en modo headless** (`claude -p`, con los MCP del editor y del juego). Usa
     la cuenta del dueño, sin API aparte. Hay que confirmar en la etapa 4 que esto entra en el plan y en sus límites.
   - Alternativa: API key de Claude, que se paga por uso, aparte.
   - La IA escribe la regla. Si hace falta una acción nueva, la deja anotada y Claude la programa en C++ una vez, y
     después sirve para todas las misiones.

## Etapas

| # | Qué tenés al final | Tamaño |
|---|---|---|
| 0 | **Probar Ariane tal cual** en una copia limpia del GTA: ver si la vista 3D y los gizmos te gustan. Ya sirve para interiores. Decidir el fork. | 1 sesión (vos lo abrís) |
| 1 | **Reglas en datos: HECHO 16-11, sin probar** (`CMissionRulesData`, tanda `TANDA_2026-11-16_claude_reglas_datos.md`). **Enlace juego↔editor: falta.** Detalle original: el cliente carga `mission_rules/*.json` y aplica el vocabulario existente; el socket responde estado y entidades. Se prueba sin editor: Claude escribe reglas a mano. | medio |
| 2 | **Versión simple HECHA 16-11, sin probar con el juego** (botones TRAER/GUARDAR/QUE_SELECCIONE en `GTA_EDITOR`, `tools/editor/mision_ariane.py`, tanda `TANDA_2026-11-16_claude_mision_en_ariane.md`; sin fork). Lo que falta del plan original: entidades vivas en 3D, pausar y avanzar, seleccionar, arrastrar y girar con vista previa en el juego, guardar como regla. | grande |
| 3 | **Línea de tiempo `.sc`**: lista de pasos con nombres reales, paso actual resaltado, "pausar al llegar acá". | medio-grande (riesgo: mapeo) |
| 4 | **Chat IA** en el panel. | medio |
| 5 | **Recorridos del invitado en cinemáticas**: grabar o dibujar el camino en 3D, con tiempos. | grande |

Total: meses. Cada etapa sirve sola. La 1 ya acelera arreglar misiones, aunque todavía no haya ventana.

## Casos borde (para cuando se codee)

- Con 3-4 jugadores las reglas valen para todos, porque las aplica el mod con el mismo paso para cada uno. El editor
  solo se conecta a una instancia.
- F1 / individual: las reglas de coop no aplican; el editor puede pausar solo sin otros jugadores o en modo prueba.
- Regla rota o de otra versión del archivo: se ignora con aviso en el log, sin cortar la misión.
- Interruptor apagado: sin socket y sin reglas de datos, el mod se comporta como hoy.
- El amigo no necesita el editor: las reglas viajan en el paquete.

## Qué le toca al dueño

Etapa 0: bajar Ariane (release estable), ponerlo en una **copia limpia** del GTA (no en `GTA_JUGADOR*`), abrirlo y
decir si es el tipo de editor que buscás.
