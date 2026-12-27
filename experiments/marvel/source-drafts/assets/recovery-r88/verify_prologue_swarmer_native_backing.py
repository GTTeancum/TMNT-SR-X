"""Exact original Prologue EnemyRusher #7940 named backing, private output only."""
from pathlib import Path
import argparse
from marvel_stage01_enemy_animator_convert import convert
from marvel_retained_anim_bundle import emit
KEY='Animations/Enemies/SwarmerBiter/SwarmerBiter'
def main(content,converted,dest,reader,writer_tools,stock_tools,typed_helpers):
    converted=Path(converted);dest=Path(dest);receipt=converted.with_suffix('.json')
    rows=convert(content,converted,receipt,Path(reader).resolve(),writer_tools,stock_tools,typed_helpers,keys=[KEY])
    q=rows[KEY]
    assert q['clip_names']==['Attack1','Idle','Kd','Walk','Fall','Land','Down','Downbounce']
    assert q['frames']==65 and q['messages']==5 and q['pieces']==171 and q['only_once_count']==4
    assert q['variants']==1 and q['palette_rows']==0 and len(q['sheets'])==1
    emit(content,dest,dest.with_suffix('.manb'),[(converted,receipt)],Path(reader).resolve(),stock_tools,typed_helpers,only=[KEY])
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','converted','dest','reader','writer_tools','stock_tools','typed_helpers'):p.add_argument(k,type=Path)
    a=p.parse_args();main(a.content,a.converted,a.dest,a.reader,a.writer_tools,a.stock_tools,a.typed_helpers)
