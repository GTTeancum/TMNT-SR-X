"""Exact named original nested SpeechBubble Animator2d source backing only."""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
from marvel_retained_anim_bundle import emit
KEY='Animations/HUD/Dialogue/Dialogue'
def main(content,converted,dest,reader,writer_tools,stock_tools,typed_helpers):
    converted=Path(converted);dest=Path(dest);receipt=converted.with_suffix('.json')
    rows=convert(content,converted,receipt,Path(reader).resolve(),writer_tools,stock_tools,typed_helpers,keys=[KEY])
    q=rows[KEY]
    assert len(q['clip_names'])==46 and q['frames']==46 and q['pieces']==46 and q['messages']==0
    assert q['clip_names'][0]=='Balloon' and {'Portraitspiderman','Portraitnova','Portraitworldmind'} <= set(q['clip_names'])
    assert q['variants']==1 and q['palette_rows']==0
    emit(content,dest,dest.with_suffix('.manb'),[(converted,receipt)],Path(reader).resolve(),stock_tools,typed_helpers,only=[KEY])
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','converted','dest','reader','writer_tools','stock_tools','typed_helpers'):p.add_argument(k,type=Path)
    a=p.parse_args();main(a.content,a.converted,a.dest,a.reader,a.writer_tools,a.stock_tools,a.typed_helpers)
