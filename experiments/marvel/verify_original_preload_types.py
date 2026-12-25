#!/usr/bin/env python3
"""Verify exact original source custom IPreloadable metadata census.
No source artifact is emitted or distributed. User-supplied original PE only.
Requires dnfile (the existing private source IL metadata toolchain).
"""
import hashlib
import sys
from pathlib import Path
import dnfile

EXPECTED = (
    (31, 3, "Paris.Game.GameInfoPreloadables", (203, 204, 205)),
    (95, 8, "Paris.Game.Attacks.AttackListPreload", (908, 909, 910)),
    (106, 11, "Paris.Game.System.CharacterManagerPreload", (1114, 1115, 1116)),
    (368, 52, "Paris.Game.Actor.SpawnSequenceListPreload", (8544, 8545, 8546)),
)
DIGEST = "4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58"

def main(path: Path) -> None:
    data = path.read_bytes()
    assert hashlib.sha256(data).hexdigest() == DIGEST, "original Game.exe generation mismatch"
    pe = dnfile.dnPE(data=data)
    tables = pe.net.mdtables
    iface = tables.TypeRef.rows[109]
    assert (str(iface.TypeNamespace), str(iface.TypeName)) == ("Paris.Engine", "IPreloadable")
    assert iface.ResolutionScope.table.name == "AssemblyRef"
    assert iface.ResolutionScope.row_index == 5 and str(iface.ResolutionScope.row.Name) == "ParisEngine"
    census = []
    for i, row in enumerate(tables.InterfaceImpl.rows, 1):
        if row.Interface.table.name != "TypeRef" or row.Interface.row_index != 110:
            continue
        c = row.Class.row
        assert tuple(str(method.row.Name) for method in c.MethodList) == ("get_Preloaded", "Preload", ".ctor")
        census.append((row.Class.row_index, i, f"{c.TypeNamespace}.{c.TypeName}",
                       tuple(method.row_index for method in c.MethodList)))
    # Actual GetTypes enumeration order (TypeDef) is source authority;
    # InterfaceImpl order is independently checked, not used as substitute.
    census.sort(key=lambda item: item[0])
    assert tuple(census) == EXPECTED, census
    for c in census:
        print(c)
    print("PASS actual original Game.exe IPreloadable TypeDef order: 4")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("verify_original_preload_types.py ORIGINAL_GAME.EXE")
    main(Path(sys.argv[1]))
