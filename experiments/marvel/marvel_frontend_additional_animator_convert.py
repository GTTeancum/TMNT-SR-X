"""Exact extra source frontend Popup/SpeechBubble/new menu animator keys."""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
KEYS=("Animations/HUD/Dialogue/Dialogue","Animations/HUD/Players/Players","Animations/Menu/Common/PartyWidget/PartyWidget","Animations/CutsceneIllustrated/Stage01Intro/Stage01Intro")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):p.add_argument(k,type=Path)
 a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers,keys=KEYS)
