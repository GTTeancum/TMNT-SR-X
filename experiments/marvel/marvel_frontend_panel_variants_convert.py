"""Exact original CharacterSelect SetupPanelAnims #1721/#1722 variants.
Panel index0 uses authored base PlayerCapsule; indices1..3 append P2/P3/P4.
No P1 substitution, forced hero, or source-native menu readiness claim.
"""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
KEYS=tuple(f"Animations/Menu/CharacterSelect/PlayerCapsule/PlayerCapsuleP{i}" for i in (2,3,4))
if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
