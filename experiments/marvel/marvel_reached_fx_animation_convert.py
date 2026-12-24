"""Extra exact original reached Stage01 FX Animator resource keys, distinct
from the already retained Garbage/BrickDebris source assets. Private outputs
only; no source pool or effect lifecycle claim.
"""
import argparse
from pathlib import Path
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/Pickup/CosmicCube/Spark/Spark",
      "Animations/Particles/WoodDebris/WoodDebris",
      "Animations/Particles/Stage1AlleyDoorDebris/Stage1AlleyDoorDebris",
      "Animations/Particles/Stage1DailyBugleDoorDebris/Stage1DailyBugleDoorDebris")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
