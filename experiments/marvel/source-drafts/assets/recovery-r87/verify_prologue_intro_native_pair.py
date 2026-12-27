"""Exact two original Intro named native source backing only, private output."""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
from marvel_retained_anim_bundle import emit
KEYS=['Animations/CutsceneIllustrated/Prologue/Prologue','Animations/CutsceneIllustrated/Stage02Intro/Stage02Intro']
def main(content,converted,dest,reader,writer_tools,stock_tools,typed_helpers):
    converted=Path(converted);dest=Path(dest);receipt=converted.with_suffix('.json');manb=dest.with_suffix('.manb')
    rows=convert(content,converted,receipt,Path(reader).resolve(),writer_tools,stock_tools,typed_helpers,keys=KEYS)
    assert [rows[k]['clip_names'] for k in KEYS]==[['Bg','Holoscreen','Nova'],['Bg','Frame','Storm','Wolverine','Xavier']]
    assert all(rows[k]['messages']==0 and rows[k]['variants']==1 and rows[k]['palette_rows']==0 and rows[k]['frames']==len(rows[k]['clip_names']) for k in KEYS)
    emit(content,dest,manb,[(converted,receipt)],Path(reader).resolve(),stock_tools,typed_helpers,only=KEYS)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','converted','dest','reader','writer_tools','stock_tools','typed_helpers'):p.add_argument(k,type=Path)
    a=p.parse_args(); main(a.content,a.converted,a.dest,a.reader,a.writer_tools,a.stock_tools,a.typed_helpers)
