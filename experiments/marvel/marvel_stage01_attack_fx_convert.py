"""Exact original AttackList.Init reached FX native animator conversion.
Only the three source-proven typed Actor2d FX inputs, preserving their
actual AnimationSet keys; CosmicHold actor points to Cosmic, not the
different same-named CosmeticHold animation directory.
"""
import argparse
from pathlib import Path
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/FX/Status/Slowed/Slowed",
      "Animations/FX/Status/Webbed/Webbed",
      "Animations/FX/Status/Cosmic/Cosmic")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):
        p.add_argument(k,type=Path)
    a=p.parse_args()
    convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,
            a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
