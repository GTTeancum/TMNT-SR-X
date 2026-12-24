"""Exact Stage01 authored 11 spawner and 12 GarbageCan breakable
source keys in original typed Scene. No stock object fallback or source
actor admission implied by regenerated native files.
"""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
KEYS=tuple(f"Animations/Spawn/{x}/{x}" for x in ("DailyBugleVan","DoorAlley","DoorDailyBugle","Dumpster","Hole1","HolePoster","GarbageCan"))
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
