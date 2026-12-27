"""Exact single original Saving source Animator2dData native atlas backing only."""
from pathlib import Path
import argparse,hashlib
from marvel_stage01_enemy_animator_convert import convert
from marvel_retained_anim_bundle import emit
KEY='Animations/Menu/Saving/Saving'
def sha(b):return hashlib.sha256(b).hexdigest()
def main(content,converted,dest,reader,writer_tools,stock_tools,typed_helpers):
    content=Path(content);converted=Path(converted);dest=Path(dest);receipt=converted.with_suffix('.json')
    raw=(content/(KEY+'.zpbn')).read_bytes();sheet=(content/'Animations/Menu/Saving/SavingTexture.zxnb').read_bytes()
    assert len(raw)==243 and sha(raw)=='a0cf957fe2a57fa2b25e6a50516f5926ba3db60da0f1d2b75f682ec2f6ed6b5e'
    assert len(sheet)==713 and sha(sheet)=='a311660a97e66fbce8421acec22cb5df32f159d24acf9f10618962c8f8062bb4'
    rows=convert(content,converted,receipt,Path(reader).resolve(),writer_tools,stock_tools,typed_helpers,keys=[KEY])
    q=rows[KEY];assert q['clip_names']==['Saving'] and q['frames']==28 and q['messages']==0
    assert q['variants']==1 and q['palette_rows']==0
    emit(content,dest,dest.with_suffix('.manb'),[(converted,receipt)],Path(reader).resolve(),stock_tools,typed_helpers,only=[KEY])
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','converted','dest','reader','writer_tools','stock_tools','typed_helpers'):p.add_argument(k,type=Path)
    a=p.parse_args();main(a.content,a.converted,a.dest,a.reader,a.writer_tools,a.stock_tools,a.typed_helpers)
