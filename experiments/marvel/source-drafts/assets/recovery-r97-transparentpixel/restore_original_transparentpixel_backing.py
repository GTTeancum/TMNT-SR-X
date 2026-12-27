"""Exact one named original source texture only; existing per-key boot recipe."""
from pathlib import Path
import argparse,hashlib,json,zlib,subprocess,tempfile,sys
import numpy as np
from PIL import Image
from marvel_original_controller_texture_pack import native_extent,verify_texture
def sha(b):return hashlib.sha256(b).hexdigest()
def restore(content,out,tex3ds,stock_tools,reader):
    content,out,tex3ds,stock_tools,reader=map(Path,(content,out,tex3ds,stock_tools,reader))
    sys.path.insert(0,str(stock_tools.resolve()))
    from xnb import load_texture
    source=content/'Global/transparentpixel.zxnb';raw=source.read_bytes()
    assert len(raw)==71 and sha(raw)=='61e3864c87f2845d5872a40343aa8d5fe32e90d5f71717109e24366a1e7fb51b'
    z=zlib.decompressobj(-15);decoded=z.decompress(raw)
    assert z.eof and not z.unused_data and not z.unconsumed_tail and len(decoded)==89
    assert sha(decoded)=='cddfabb8ea06e5fb1066b18f95028afa8e1542b4340272de965e77aae9aa8a77'
    rgba=load_texture(str(source));assert rgba.shape==(1,1,4) and int(rgba[0,0,3])==0
    # Exact prior boot texture converter's padding and official tex3ds invocation.
    padded=np.zeros((native_extent(1),native_extent(1),4),np.uint8);padded[:1,:1]=rgba
    out.mkdir(exist_ok=False);key='ui/Global/transparentpixel.t3x';native=out/key;native.parent.mkdir(parents=True)
    with tempfile.TemporaryDirectory() as td:
        png=Path(td)/'texture.png';Image.fromarray(padded,'RGBA').save(png)
        subprocess.run([str(tex3ds.resolve()),'-f','rgba8','-z','none','-o',str(native),str(png)],check=True,stdout=subprocess.DEVNULL)
    m=verify_texture(native,padded);proof=subprocess.check_output([str(reader.resolve()),str(out),key,'0'],text=True).strip()
    art=native.read_bytes();assert proof.startswith('SHEET '+key+' ') and len(art)==277 and sha(art)=='2da58ecad65308a176c8bc5ac7773afe8b644aa3ff198ae4371f6580f7a03ef4'
    assert m['width']==8 and m['height']==8 and m['format']==0 and m['decoded_bytes']==256
    receipt=dict(scope='Exact original one named transparentpixel raw and native physical backing only; no MBTX5, logical typed cache, live lease or guest',source_key='Global/transparentpixel',source_bytes=len(raw),source_sha256=sha(raw),source_decoded_bytes=len(decoded),source_decoded_sha256=sha(decoded),source_pixel_sha256=sha(rgba.tobytes()),source_extent=[1,1],source_alpha=int(rgba[0,0,3]),native_key=key,native_bytes=len(art),native_sha256=sha(art),native_width=8,native_height=8,native_format=0,native_decoded_bytes=256,native_host_readback=proof)
    output=out.with_suffix('.private.json');assert not output.exists()
    output.write_text(json.dumps(receipt,indent=2)+'\n')
    assert {p.relative_to(out).as_posix() for p in out.rglob('*') if p.is_file()}=={key}
    print('Exact original private single source backing verified; no MBTX5 or live cache')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','out','tex3ds','stock_tools','reader'):p.add_argument(k,type=Path)
    a=p.parse_args();restore(a.content,a.out,a.tex3ds,a.stock_tools,a.reader)
