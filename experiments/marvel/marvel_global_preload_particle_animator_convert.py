"""Actual original GameInfoPreloadables four ParticleHit project source
Animator dependencies and FallenHero inherited Dummy source, no inferred variants or native actor readiness.
All binary output/receipts in a new private source-owned tree, not Git.
"""
import argparse
from pathlib import Path
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/FX/Hit/Hit",
      "Animations/Particles/Explosions/Explosions",
      "Animations/Particles/Electric/Electric",
      "Animations/Particles/Flames/Flames",
      "Animations/Particles/Hitspark/Hitspark",
      "Animations/Dummy/Dummy")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
