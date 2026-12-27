"""Restore only the two actual original Renderer.CreatePixelTexture source keys."""
from pathlib import Path
import argparse,hashlib,json,zlib,subprocess,tempfile,sys
import numpy as np
from PIL import Image
from marvel_original_controller_texture_pack import native_extent,verify_texture
ROWS=(
    ('Global/pixel',72,'9b020f5bfe79ac47d382fdbf2ea900b4c6022450cae3784e5b84fe8dd889342a',89,'f8392d3f80870b27352dcbfb4abec90f0323693e9d079370b4224613999be173',1,1,'ad95131bc0b799c0b1af477fb14fcf26a6a9f76079e48bf090acb7e8367bfd0e'),
    ('Global/Circle',138,'34b5e48044d53df2dd8960a96eaefe73dd91a645fb13f28e7b892805d4cf6aae',2585,'fcea66f67d85a9c18b33895aa367d39f5b2a030f56d08a681dcc06a566f42ef2',25,25,'d240a8a2f13797a45d35d8dae1ec760e3996ae1bf2bf1c40d63b45920e5689b0'))
def sha(b):return hashlib.sha256(b).hexdigest()
def restore(content,out,tex3ds,stock_tools,reader):
    content,out,tex3ds,stock_tools,reader=map(Path,(content,out,tex3ds,stock_tools,reader))
    sys.path.insert(0,str(stock_tools.resolve()))
    from xnb import load_texture
    receipt=out.with_suffix('.private.json'); assert not receipt.exists()
    out.mkdir(exist_ok=False)
    rows=[]
    for key,n,h,dn,dh,w,t,ph in ROWS:
        source=content/(key+'.zxnb');raw=source.read_bytes()
        assert len(raw)==n and sha(raw)==h
        z=zlib.decompressobj(-15);decoded=z.decompress(raw)
        assert z.eof and not z.unused_data and not z.unconsumed_tail and len(decoded)==dn and sha(decoded)==dh
        rgba=load_texture(str(source));assert rgba.shape==(t,w,4) and sha(rgba.tobytes())==ph
        padded=np.zeros((native_extent(t),native_extent(w),4),np.uint8);padded[:t,:w]=rgba
        nk='ui/'+key+'.t3x';native=out/nk;native.parent.mkdir(parents=True,exist_ok=True)
        with tempfile.TemporaryDirectory() as td:
            png=Path(td)/'texture.png';Image.fromarray(padded,'RGBA').save(png)
            subprocess.run([str(tex3ds.resolve()),'-f','rgba8','-z','none','-o',str(native),str(png)],check=True,stdout=subprocess.DEVNULL)
        m=verify_texture(native,padded)
        proof=subprocess.check_output([str(reader.resolve()),str(out),nk,'0'],text=True).strip()
        art=native.read_bytes();assert proof.startswith('SHEET '+nk+' ') and m['decoded_bytes']==padded.size
        rows.append(dict(source_key=key,source_bytes=n,source_sha256=h,source_decoded_bytes=dn,source_decoded_sha256=dh,source_pixels_sha256=ph,source_extent=[w,t],native_key=nk,native_bytes=len(art),native_sha256=sha(art),native_width=m['width'],native_height=m['height'],native_format=m['format'],native_decoded_bytes=m['decoded_bytes'],native_host_readback=proof))
    assert {p.relative_to(out).as_posix() for p in out.rglob('*') if p.is_file()}=={r['native_key'] for r in rows}
    receipt.write_text(json.dumps(dict(scope='Only original two named Renderer source native physical backings; no MBTX5, typed cache, actual lease or guest',rows=rows),indent=2)+'\n')
    print(receipt.read_text())
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','out','tex3ds','stock_tools','reader'):p.add_argument(k,type=Path)
    a=p.parse_args();restore(a.content,a.out,a.tex3ds,a.stock_tools,a.reader)
