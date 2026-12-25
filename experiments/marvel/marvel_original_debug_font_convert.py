"""Convert only exact original Renderer.LoadFonts AddGameFont(DebugSettings).
This source key is NOT in original FontList; preserve separate typed
source receipt. Actual runtime must separately own explicit AddGameFont.
"""
import argparse,json,subprocess,sys,tempfile
from pathlib import Path
import numpy as np
from PIL import Image
from marvel_default_font_slice_convert import (
    TILE,sha,source_bytes,parse_font_list,parse_font,resolved,readback_t3x)
SOURCE=b"Fonts\\DebugSettings"
def convert(content,dest,receipt,tex3ds,stock_tools):
    sys.path.insert(0,str(stock_tools.resolve()));import xnb
    dest.mkdir(parents=True,exist_ok=False)
    if receipt.exists():raise ValueError("private destination exists")
    fl=source_bytes(content/"Global/Fonts.zpbn")
    paths=parse_font_list(fl)
    if len(paths)!=8 or SOURCE in paths:raise ValueError("actual explicit Debug font must not be an authored FontList row")
    data=source_bytes(resolved(content,SOURCE,".zpbn"))
    glyphs,spacing,size,space,prefix,count=parse_font(data)
    if count!=1 or prefix!=b"Fonts/DebugTexture" or len(glyphs)!=3200:raise ValueError("changed original exact Debug font")
    rows=[];prefix_text=prefix.decode().replace("\\","/")
    with tempfile.TemporaryDirectory() as td:
        png=Path(td)/"tile.png"
        for page in range(count):
            src=resolved(content,prefix+str(page).encode(),".zxnb");image=xnb.load_texture(str(src));h,w=image.shape[:2]
            if image.shape[2]!=4:raise ValueError("actual source texture not RGBA")
            for kind,idx,xy in (("gradient",1,2),("outline",9,10),("main",7,14)):
                a=glyphs[glyphs[:,idx]==page,xy:xy+4];x,y,ww,hh=a.T
                if np.any(a<0) or np.any(x.astype("i8")+ww>w) or np.any(y.astype("i8")+hh>h):
                    raise ValueError("source Debug glyph rectangle outside actual page")
            q=dict(page=page,width=w,height=h,source_key=prefix_text+str(page),source_sha256=sha(src.read_bytes()),source_decoded_pixel_sha256=sha(image.tobytes()),slices=[])
            for y in range(0,h,TILE):
                for x in range(0,w,TILE):
                    sw,sh=min(TILE,w-x),min(TILE,h-y);tile=np.zeros((TILE,TILE,4),np.uint8);tile[:sh,:sw]=image[y:y+sh,x:x+sw]
                    key=f"font/{prefix_text}{page}_{x//TILE}_{y//TILE}.t3x";out=dest/key;out.parent.mkdir(parents=True,exist_ok=True)
                    Image.fromarray(tile,"RGBA").save(png);subprocess.run([str(tex3ds),"-f","rgba8","-z","none","-o",str(out),str(png)],check=True,stdout=subprocess.DEVNULL)
                    row=readback_t3x(out,tile);row.update(key=key,x=x,y=y,source_width=sw,source_height=sh,source_pixel_sha256=sha(tile[:sh,:sw].tobytes()));q["slices"].append(row)
            rows.append(q)
    r=dict(source_font_list_sha256=sha(fl),source_font_key=SOURCE.decode(),source_font_index=None,explicit_original_debug_add=True,source_font_decoded_sha256=sha(data),glyph_count=len(glyphs),spacing=spacing,size=size,space=space,page_count=count,slice_size=TILE,pages=rows,native_live_backing=False)
    receipt.write_text(json.dumps(r,indent=2)+"\n")
    print("Original explicit Debug font",len(glyphs),"glyphs",sum(len(q["slices"]) for q in rows),"native slices exact physical pixel readback")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("content","dest","receipt","tex3ds","stock_tools"):p.add_argument(n,type=Path)
    a=p.parse_args();convert(a.content,a.dest,a.receipt,a.tex3ds,a.stock_tools)
