"""Mission editor, stage 2 (docs/PLAN_EDITOR_MISIONES.md): the running mission in Ariane.

Run with the Python of Ariane's agent bundle (it has ariane_agent_tools), with ARIANE_ENGINE_TCP_PORT/TOKEN set:
  traer    the mission of the game (CoopAndreas\\editor\\vivo.txt, written by F5's module every second) and its coop rules
           (reglas_prueba.txt) become objects of the scratch layer ariane/coop_mision.ipl: mission markers = cylinder
           (1317), what the mission created = arrow (1318), guest car of a rule = pickup wreck (12957), other rules =
           cylinder. The camera goes there.
  guardar  what was moved, turned, added (a new pickup wreck = a new guest car) or deleted goes back to reglas_prueba.txt
           of every test game.
  donde    what is selected in Ariane, in words (for the user and for Claude).
Nothing is written to the map: the layer is a scratch file of GTA_EDITOR.
"""
import json
import os
import re
import sys
from pathlib import Path

from ariane_agent_tools.ariane_ipc import ArianeClient

BASE = Path(r"E:\juegos\gtasacoopnuevo")
GAMES = [BASE / f"GTA_JUGADOR{n}" for n in (1, 2, 3)]
EDITOR = BASE / "GTA_EDITOR"
LAYER = EDITOR / "coop_mision.ipl"
MAP_FILE = EDITOR / "_descargas" / "coop_mision_mapa.json"

MODEL_MARKER = 1317     # Cylinder
MODEL_ENTITY = 1318     # arrow
MODEL_GUEST_CAR = 12957  # sw_pickupwreck01

KIND_NAMES = {"auto": "un auto de la mision", "personaje": "un personaje de la mision", "objeto": "un objeto de la mision"}


def parse_vec(text):
    try:
        x, y, z = (float(v) for v in text.split(",")[:3])
        return [x, y, z]
    except ValueError:
        return None


def read_live(game):
    path = game / "CoopAndreas" / "editor" / "vivo.txt"
    if not path.exists():
        return None
    live = {"mission": "ninguno", "offset": -1, "entities": [], "markers": [], "player": None, "path": str(path)}
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        fields = dict(f.split("=", 1) for f in line.split() if "=" in f)
        if line.startswith("mision="):
            live["mission"] = fields.get("mision", "ninguno")
            live["offset"] = int(fields.get("offset", -1))
        elif line.startswith("jugador "):
            live["player"] = parse_vec(fields.get("pos", ""))
        elif line.split(" ", 1)[0] in KIND_NAMES:
            pos = parse_vec(fields.get("pos", ""))
            if pos:
                live["entities"].append({"kind": line.split(" ", 1)[0], "model": int(fields.get("modelo", -1)), "pos": pos,
                                         "handle": int(fields.get("handle", 0))})
        elif line.startswith("blip="):
            pos = parse_vec(fields.get("pos", ""))
            kind = int(fields.get("tipo", 0))
            # 4 = marker on coords, 5 = contact point; entity blips follow their entity (listed above)
            if pos and kind in (4, 5) and any(abs(v) > 0.01 for v in pos):
                live["markers"].append({"blip": int(fields["blip"]), "type": kind, "pos": pos})
    return live


def rules_file(game):
    return game / "CoopAndreas" / "reglas_prueba.txt"


def read_rules(mission):
    path = rules_file(GAMES[0])
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines() if path.exists() else []
    return lines, [i for i, line in enumerate(lines) if f" script={mission} " in f" {line} " and not line.startswith("#")]


def rule_field(line, key, default=""):
    m = re.search(rf"(?:^| ){key}=(\S+)", line.split(" nota=")[0])
    return m.group(1) if m else default


def set_rule_field(line, key, value):
    head, sep, note = line.partition(" nota=")
    if re.search(rf"(?:^| ){key}=\S+", head):
        head = re.sub(rf"((?:^| ){key}=)\S+", lambda m: m.group(1) + value, head)
    else:
        head += f" {key}={value}"
    return head + sep + note


def write_rules(lines):
    for game in GAMES:
        if (game / "CoopAndreas").exists():
            rules_file(game).write_text("\n".join(lines) + ("\n" if lines else ""), encoding="utf-8")


def client():
    return ArianeClient(timeout=30.0)


def traer():
    live = read_live(GAMES[0])
    if not live:
        print("No hay estado del juego: abri el GTA con mission-editor=true (F5) y entra a una mision.")
        return 1
    mission = live["mission"]
    lines, own = read_rules(mission)
    c = client()
    c.command("scene", "ariane/coop_mision.ipl", str(LAYER))
    try:
        c.command("session_begin", "coop")
    except Exception:
        pass
    c.command("clear")
    mapping = {"mission": mission, "objects": {}}

    def place(model, pos, heading, snap, info):
        reply = c.command("place", model, pos[0], pos[1], pos[2], heading, int(snap))
        mapping["objects"][str(reply["instance_id"])] = info

    for m in live["markers"]:
        place(MODEL_MARKER, [m["pos"][0], m["pos"][1], m["pos"][2] - 1.0], 0.0, False,
              {"what": "marcador", "blip": m["blip"], "type": m["type"], "pos": m["pos"]})
    for e in live["entities"]:
        place(MODEL_ENTITY, [e["pos"][0], e["pos"][1], e["pos"][2] + 2.5], 0.0, False,
              {"what": e["kind"], "model": e["model"], "handle": e["handle"], "pos": e["pos"]})
    for index in own:
        line = lines[index]
        pos = parse_vec(rule_field(line, "pos"))
        if not pos:
            continue
        kind = rule_field(line, "tipo")
        heading = float(rule_field(line, "rumbo", "0") or 0)
        place(MODEL_GUEST_CAR if kind == "auto_invitado" else MODEL_MARKER, pos, heading, kind == "auto_invitado",
              {"what": "regla", "rule": line, "type": kind})
    MAP_FILE.write_text(json.dumps(mapping, indent=1), encoding="utf-8")

    points = [o.get("pos") or parse_vec(rule_field(o.get("rule", ""), "pos")) for o in mapping["objects"].values()]
    points = [p for p in points if p] or ([live["player"]] if live["player"] else [])
    if points:
        cx = sum(p[0] for p in points) / len(points)
        cy = sum(p[1] for p in points) / len(points)
        cz = sum(p[2] for p in points) / len(points)
        c.command("camera", cx, cy - 60.0, cz + 70.0, cx, cy, cz, 70.0)
    print(f"Mision {mission} (offset {live['offset']}): {len(live['markers'])} marcadores, {len(live['entities'])} cosas de la "
          f"mision, {len(own)} reglas de prueba en Ariane.")
    print("Cilindro = marcador de la mision; flecha = auto/personaje/objeto de la mision; camioneta = auto para invitados.")
    return 0


def guardar():
    if not MAP_FILE.exists():
        print("Primero TRAER_MISION.")
        return 1
    mapping = json.loads(MAP_FILE.read_text(encoding="utf-8"))
    mission = mapping["mission"]
    if mission == "ninguno":
        print("Lo que se trajo no era de una mision: las reglas son por mision.")
        return 1
    lines, own = read_rules(mission)
    keep = [line for i, line in enumerate(lines) if i not in own]
    instances = client().command("list").get("instances", [])
    seen = set()
    new_rules = []
    for inst in instances:
        info = mapping["objects"].get(str(inst["instance_id"]))
        pos = ",".join(f"{v:.2f}" for v in inst["position"])
        heading = f"{inst['rotation'][2]:.0f}"
        if info and info["what"] == "regla":
            seen.add(str(inst["instance_id"]))
            line = set_rule_field(set_rule_field(info["rule"], "pos", pos), "rumbo", heading)
            new_rules.append(line)
        elif not info and inst["model_id"] == MODEL_GUEST_CAR:
            new_rules.append(f"tipo=auto_invitado script={mission} offset=-1 pos={pos} rumbo={heading} interior=0 modelo=-1 "
                             f"nota=agregado en Ariane")
    removed = sum(1 for k, o in mapping["objects"].items() if o["what"] == "regla" and k not in seen)
    write_rules(keep + new_rules)
    print(f"Reglas de {mission} guardadas en reglas_prueba.txt: {len(new_rules)} (borradas: {removed}). "
          f"Reinicia la mision para probarlas.")
    return 0


def donde():
    selection = client().command("selection")
    mapping = json.loads(MAP_FILE.read_text(encoding="utf-8")) if MAP_FILE.exists() else {"objects": {}}
    items = [i if isinstance(i, dict) else {"instance_id": i} for i in selection.get("items", [])]
    if not items:
        print("No hay nada seleccionado en Ariane.")
        return 0
    for item in items:
        key = str(item.get("instance_id", item.get("id")))
        info = mapping["objects"].get(key)
        where = item.get("position")
        if not info:
            print(f"{key}: {item.get('name', '?')} (objeto del mapa) en {where}")
        elif info["what"] == "marcador":
            print(f"{key}: marcador de la mision {mapping.get('mission')} (blip {info['blip']}) en {info['pos']}")
        elif info["what"] == "regla":
            print(f"{key}: regla {info['type']}: {info['rule']}")
        else:
            print(f"{key}: {KIND_NAMES[info['what']]} (modelo {info['model']}) en {info['pos']}")
    return 0


if __name__ == "__main__":
    command = sys.argv[1] if len(sys.argv) > 1 else ""
    actions = {"traer": traer, "guardar": guardar, "donde": donde}
    if command not in actions:
        print(__doc__)
        sys.exit(2)
    sys.exit(actions[command]())
