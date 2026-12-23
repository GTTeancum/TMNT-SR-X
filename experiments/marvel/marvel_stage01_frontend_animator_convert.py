"""Exact original frontend animation set projection. Source-only converter,
private authored/converted assets and verification receipts stay outside Git.
No native presenter or gameplay claim from this conversion alone.
"""
import argparse
from pathlib import Path
from marvel_stage01_enemy_animator_convert import convert
KEYS=(
    "Animations/Menu/Main/Main",
    "Animations/Menu/Panel/Panel",
    "Animations/Menu/Common/Header/Header",
    "Animations/Menu/Common/Arrows/Arrows",
    "Animations/Menu/MissionSelect/MissionSelect",
    "Animations/Menu/Common/Cursor/Cursor",
    "Animations/Menu/CharacterSelect/CharacterSelect",
    "Animations/Menu/CharacterSelect/PlayerCapsule/PlayerCapsule",
    "Animations/Menu/CharacterSelect/HeroGrid/HeroGrid",
    "Animations/HUD/Players/Wolverine/Wolverine",
    "Animations/HUD/Players/SheHulk/SheHulk",
)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for key in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):
        p.add_argument(key,type=Path)
    p.add_argument("--native-manifest",type=Path)
    a=p.parse_args()
    rows=convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,
            a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
    if a.native_manifest:
        from marvel_native_artifact_manifest import produce_native_artifact_manifest
        files=[]
        for row in rows.values():
            files.append(row["set_path"])
            files.extend(sheet["path"] for sheet in row["sheets"])
        closure={"actual_native_root":str(a.private_romfs),"sets":list(rows.values()),
                 "verified_closed_files":files}
        a.native_manifest.write_bytes(produce_native_artifact_manifest([closure]))
