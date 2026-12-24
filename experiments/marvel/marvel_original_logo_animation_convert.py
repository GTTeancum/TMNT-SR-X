"""Actual original LogoScreen static ctor animated resource keys.
Private original/native asset closure only; no source logo context navigation.
"""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/Global/Tribute/Tribute","Animations/Global/Dotemu/Dotemu")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
