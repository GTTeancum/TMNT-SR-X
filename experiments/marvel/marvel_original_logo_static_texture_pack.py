"""Exact original static FMOD-logo texture from LogoScreen constructor.
Private native texture/manifest only; no source context or legal/input claim.
"""
import argparse,struct,subprocess,sys,tempfile
from pathlib import Path
import numpy as np
from PIL import Image
from marvel_original_controller_texture_pack import native_extent,verify_texture
from marvel_controller_texture_bundle import text,sha
SOURCE="Global/Logos/fmod-logo"
KEY="ui/"+SOURCE+".t3x"
def emit(content,dest,manifest,tex3ds,stock_tools,reader):
    sys.path.insert(0,str(stock_tools.resolve()));import xnb
    if dest.exists() or manifest.exists():raise ValueError("private output exists")
    src=content/(SOURCE+".zxnb");raw=src.read_bytes()
    rgba=xnb.load_texture(str(src));h,w=rgba.shape[:2]
    if rgba.ndim!=3 or rgba.shape[2]!=4:raise ValueError("source not RGBA")
    padded=np.zeros((native_extent(h),native_extent(w),4),np.uint8);padded[:h,:w]=rgba
    native=dest/KEY;native.parent.mkdir(parents=True)
    with tempfile.TemporaryDirectory() as tmp:
        png=Path(tmp)/"logo.png";Image.fromarray(padded,"RGBA").save(png)
        subprocess.run([str(tex3ds),"-f","rgba8","-z","none","-o",str(native),str(png)],check=True,stdout=subprocess.DEVNULL)
    m=verify_texture(native,padded)
    readback=subprocess.check_output([str(reader),str(dest),KEY,"0"],text=True)
    art=native.read_bytes()
    out=b"MLTX"+struct.pack("<II",1,1)+text(SOURCE.replace("/","\\"))+sha(raw)+text(KEY)+sha(art)+struct.pack("<IIIIIII",w,h,m["width"],m["height"],m["format"],m["decoded_bytes"],m["file_bytes"])
    manifest.write_bytes(out)
    print("Actual original logo exact RGBA",w,h,"native",m["width"],m["height"],"manifest SHA",sha(out).hex())
    print(readback.strip())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for key in ("content","dest","manifest","tex3ds","stock_tools","reader"):p.add_argument(key,type=Path)
    a=p.parse_args();emit(a.content,a.dest,a.manifest,a.tex3ds,a.stock_tools,a.reader)
