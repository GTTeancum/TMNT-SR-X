"""Level01 writer input arrays from authentic ordered cooked occurrences."""

from collections import namedtuple
from copy import deepcopy
import math

SOURCE = "Level/Scene2d/Level01/Level01"
Prepared = namedtuple("Prepared", "guid destination row")
PreparedStage = namedtuple("PreparedStage", "document texture_guids anim_guids object_guids")
_DESTS = ("textures", "anims", "objects")


def _guid(value):
    return type(value) is bytes and len(value) == 16 and any(value)


def _common(value, layers):
    if type(value) is not dict or type(value.get("priority")) is not str:
        return False
    p = value.get("pos")
    return (value["priority"] in layers and type(value.get("type")) is str and
            type(value.get("name")) is str and type(value.get("startActive")) is bool and
            type(p) in (list, tuple) and len(p) == 3 and
            all(type(n) in (int, float) and abs(n) <= 3.4028234663852886e38 and
                math.isfinite(n) for n in p))


def prepare_level01_stage_arrays(shell, expected_guids, actual_rows):
    """Return independent native writer input and matching ID sidecars.

    shell is the authentic non-object writer input (including exact
    priorities). expected_guids is the complete original chosen typed
    cooked main-room traversal in the actual writer's admitted mode;
    do not concatenate Level01Art or reconstruct IDs from shape.
    Each authentic row already has its proved type and correct prepared
    native fields. Destination None and row None together positively
    identify an original row outside this writer projection (never a
    shortcut for unsupported or unknown required artwork).
    These are inputs, only actual successful append can seal ordinals.
    """
    if (type(shell) is not dict or shell.get("source") != SOURCE or
            any(name in shell for name in _DESTS) or
            type(expected_guids) is not tuple or not expected_guids or
            type(actual_rows) is not tuple or len(actual_rows) != len(expected_guids) or
            not all(_guid(guid) for guid in expected_guids) or
            len(set(expected_guids)) != len(expected_guids)):
        return None
    priorities = shell.get("priorities")
    if type(priorities) is not list or not 0 < len(priorities) <= 256:
        return None
    layers = set()
    for p in priorities:
        if (type(p) is not dict or type(p.get("name")) is not str or not p["name"] or
                p["name"] in layers or type(p.get("background")) is not bool):
            return None
        layers.add(p["name"])
    if "Default" not in layers:  # existing writer expects that named key
        return None

    rows = {name: [] for name in _DESTS}
    ids = {name: [] for name in _DESTS}
    for expected, value in zip(expected_guids, actual_rows):
        if type(value) is not Prepared or not _guid(value.guid) or value.guid != expected:
            return None
        dest, row = value.destination, value.row
        if dest is None and row is None:
            continue
        if type(dest) is not str or dest not in rows or type(row) is not dict:
            return None
        fields = row if dest == "objects" else row.get("common")
        if not _common(fields, layers):
            return None
        if dest in ("textures", "anims"):
            key = row.get("texture" if dest == "textures" else "set")
            if type(key) is not str or not key:
                return None
        rows[dest].append(deepcopy(row))
        ids[dest].append(expected)

    doc = deepcopy(shell)
    doc.update(rows)
    return PreparedStage(doc, *(tuple(ids[name]) for name in _DESTS))
