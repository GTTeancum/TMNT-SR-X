"""Exact one named original plain SwarmerBiterTexture; separate from derivative atlas."""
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
    source_key='Animations/Enemies/SwarmerBiter/SwarmerBiterTexture'
    source=content/(source_key+'.zxnb');raw=source.read_bytes()
    assert len(raw)==29163 and sha(raw)=='c4e4671a73be480d9a19ace604787f8fb858252b285529692859643e0ed695b5'
    z=zlib.decompressobj(-15);decoded=z.decompress(raw)
    assert z.eof and not z.unused_data and not z.unconsumed_tail and len(decoded)==574649
    assert sha(decoded)=='e53bd5d57f61ef99b04d19e7a62f66bdf3f4a38f7311261b87a69ecdbea99e05'
    rgba=load_texture(str(source));assert rgba.shape==(379,379,4)
    assert sha(rgba.tobytes())=='d9d9cdfa844f6fc25913a9f0f2adc18114f83adb907186433d9ffbd6190f6cdb'
    padded=np.zeros((native_extent(379),native_extent(379),4),np.uint8);padded[:379,:379]=rgba
    out.mkdir(exist_ok=False);key='ui/'+source_key+'.t3x';native=out/key;native.parent.mkdir(parents=True)
    with tempfile.TemporaryDirectory() as td:
        png=Path(td)/'texture.png';Image.fromarray(padded,'RGBA').save(png)
        subprocess.run([str(tex3ds.resolve()),'-f','rgba8','-z','none','-o',str(native),str(png)],check=True,stdout=subprocess.DEVNULL)
    m=verify_texture(native,padded);proof=subprocess.check_output([str(reader.resolve()),str(out),key,'0'],text=True).strip()
    art=native.read_bytes();assert proof.startswith('SHEET '+key+' ') and m['width']==512 and m['height']==512 and m['format']==0 and m['decoded_bytes']==1048576
    receipt=dict(scope='Exact original named plain Texture2D physical backing, distinct from derived ANM atlas; no typed source object native lease or guest',source_key=source_key,source_bytes=len(raw),source_sha256=sha(raw),source_decoded_bytes=len(decoded),source_decoded_sha256=sha(decoded),source_pixel_sha256=sha(rgba.tobytes()),source_extent=[379,379],native_key=key,native_bytes=len(art),native_sha256=sha(art),native_width=512,native_height=512,native_format=0,native_decoded_bytes=1048576,native_host_readback=proof)
    output=out.with_suffix('.private.json');assert not output.exists();output.write_text(json.dumps(receipt,indent=2)+'\n')
    assert {p.relative_to(out).as_posix() for p in out.rglob('*') if p.is_file()}=={key}
    print(output.read_text())
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','out','tex3ds','stock_tools','reader'):p.add_argument(k,type=Path)
    a=p.parse_args();restore(a.content,a.out,a.tex3ds,a.stock_tools,a.reader)
