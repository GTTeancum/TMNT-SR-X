"""One exact authored FontList ordinal only; historic source/native identity."""
import argparse,hashlib,json,concurrent.futures
from pathlib import Path
from marvel_default_font_slice_convert import convert
from marvel_default_font_bundle import emit
from marvel_font_lossless_tile_prototype import prototype
from marvel_font_lossless_repack import invariant_manifest
RAW_SHA='6cfefe076e58c72d3d41498d9ebd2d3d02de0839ede7fa63709580479e981281'
LZ_SHA='45da836354340ecd26a91fa40724c42d1f557e9d3804f5169e83c21eba795ca3'
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def recover(content,old,new,tex3ds,stock_tools,native_compare):
    content,old,new,tex3ds,stock_tools,native_compare=map(Path,(content,old,new,tex3ds,stock_tools,native_compare))
    assert not old.exists() and not new.exists()
    r=convert(content,old,old.with_suffix('.json'),tex3ds,stock_tools,font_index=5)
    emit(content,old,old.with_suffix('.json'),old.with_suffix('.mfnb'))
    assert sha(old.with_suffix('.mfnb'))==RAW_SHA
    assert r['source_font_index']==5 and r['source_font_key']==r'Fonts\PommeTiltThinSettings'
    assert r['glyph_count']==32797 and r['page_count']==1
    slices=[s for p in r['pages'] for s in p['slices']]
    assert len(slices)==48 and len({s['key'] for s in slices})==48
    new.mkdir(exist_ok=False)
    def one(s):
        src=old/s['key'];dest=new/s['key']
        assert src.stat().st_size==s['bytes'] and sha(src)==s['sha256']
        prototype(src,dest,tex3ds,native_compare)
        assert src.stat().st_size==s['bytes'] and sha(src)==s['sha256']
        s['bytes']=dest.stat().st_size;s['sha256']=sha(dest)
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:list(pool.map(one,slices))
    receipt=new.with_suffix('.json');receipt.write_text(json.dumps(r,indent=2)+'\n')
    mf=new.with_suffix('.mfnb');emit(content,new,receipt,mf)
    assert invariant_manifest(old.with_suffix('.mfnb'))==invariant_manifest(mf)
    assert sha(mf)==LZ_SHA and len(list(new.rglob('*.t3x')))==48
    print('Exact named historic font manifest and all source/native tiles verified, no live owner.')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','old','new','tex3ds','stock_tools','native_compare'):p.add_argument(k,type=Path)
    a=p.parse_args();recover(a.content,a.old,a.new,a.tex3ds,a.stock_tools,a.native_compare)
