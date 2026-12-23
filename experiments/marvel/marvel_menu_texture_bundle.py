"""Original front-end static TexturePath subset, exact canonical source
and native file hashes with independently verified native RGBA pixels."""
import argparse,struct,sys,subprocess,tempfile
from pathlib import Path
import numpy as np
from PIL import Image
from marvel_original_controller_texture_pack import native_extent,verify_texture
from marvel_controller_texture_bundle import text,sha
KEYS=("Menu/Window/DarkNinePatch","Menu/Cursor/CursorNineSlice","Menu/Icons/Locked","Menu/Window/CountdownNinePatch")
def emit(content,output,manifest,tex3ds,stock_tools):
    sys.path.insert(0,str(stock_tools.resolve()));import xnb
    output.mkdir(parents=True,exist_ok=False)
    if manifest.exists():raise ValueError("private manifest exists")
    rows=[]
    with tempfile.TemporaryDirectory() as tmp:
        png=Path(tmp)/"image.png"
        for source in KEYS:
            src=content/(source+".zxnb");raw=src.read_bytes()
            rgba=xnb.load_texture(str(src));h,w=rgba.shape[:2]
            if rgba.ndim!=3 or rgba.shape[2]!=4:raise ValueError("source not RGBA")
            tile=np.zeros((native_extent(h),native_extent(w),4),np.uint8);tile[:h,:w]=rgba
            key="ui/"+source+".t3x";native=output/key;native.parent.mkdir(parents=True,exist_ok=True)
            Image.fromarray(tile,"RGBA").save(png)
            subprocess.run([str(tex3ds),"-f","rgba8","-z","none","-o",str(native),str(png)],check=True,stdout=subprocess.DEVNULL)
            m=verify_texture(native,tile);art=native.read_bytes()
            rows.append(text(source.replace("/","\\"))+sha(raw)+text(key)+sha(art)+struct.pack("<IIIIIII",
                 w,h,m["width"],m["height"],m["format"],m["decoded_bytes"],m["file_bytes"]))
            print("Original menu texture",source,w,h)
    out=b"MMTX"+struct.pack("<II",1,len(rows))+b"".join(rows);manifest.write_bytes(out)
    print("Private original source menu textures",len(rows),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","output","manifest","tex3ds","stock_tools"):p.add_argument(k,type=Path)
    a=p.parse_args();emit(a.content,a.output,a.manifest,a.tex3ds,a.stock_tools)
