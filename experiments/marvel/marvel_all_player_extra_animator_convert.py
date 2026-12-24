"""Exact original all-player eager class Init additional source art.
Native output private; no class Init or omitted particle behavior claim.
"""
import argparse
from pathlib import Path
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/Players/CosmicGhostRider/ChainPull/ChainPull",
      "Animations/Players/Venom/WebPull/WebPull",
      "Animations/Players/Rocket/Rocket/Rocket",
      "Animations/FX/Fumes/Fumes")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
