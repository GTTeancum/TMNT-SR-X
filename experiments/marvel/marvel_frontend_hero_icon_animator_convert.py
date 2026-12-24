"""Exact source normal CharacterSelectionPanel original eager control art.
All actual15 CharacterInfo entries supply HUD hero icon and body Animator
paths. Existing two HUD and two primary hero artifacts retained separately.
No unlocked/selected player or native live menu state inferred.
"""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
ALL=("BetaRayBill","BlackPanther","CaptainAmerica","CosmicGhostRider","Ironman","Nova","Phoenix","PhylaVell","Rocket","SheHulk","SilverSurfer","Spiderman","Storm","Venom","Wolverine")
HUD=tuple(f"Animations/HUD/Players/{x}/{x}" for x in ALL if x not in ("Wolverine","SheHulk"))
BODY=tuple(f"Animations/Players/{x}/{x}" for x in ALL if x not in ("Nova","Spiderman"))
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 p.add_argument("--body",action="store_true")
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=BODY if a.body else HUD)
