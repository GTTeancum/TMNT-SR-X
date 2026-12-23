"""Convert complete original controller texture family without choosing a
controller or inventing input IDs. Output all original names and exact full
RGBA pixels, native padding never part of source glyph extent. Private only."""
import argparse,hashlib,json,struct,subprocess,sys,tempfile
from pathlib import Path
import numpy as np
from PIL import Image

def digest(b):return hashlib.sha256(b).hexdigest()
def native_extent(n):
    out=8
    while out<n:out*=2
    if out>1024:raise ValueError("source texture too large for single native surface")
    return out

def verify_texture(path,expected):
    b=path.read_bytes();count=int.from_bytes(b[:2],"little");off=5+12*count
    w,h=1<<((b[2]&7)+3),1<<(((b[2]>>3)&7)+3)
    if (h,w)!=expected.shape[:2] or b[3]!=0 or b[4]!=0 or b[off]!=0:
        raise ValueError("not exact native full RGBA8")
    size=int.from_bytes(b[off+1:off+4],"little")
    if size!=w*h*4 or len(b)!=off+4+size:raise ValueError("native raw extent")
    y,x=np.indices((h,w));j=((y//8)*(w//8)+x//8)*64
    for i in range(3):j|=((x>>i)&1)<<(2*i);j|=((y>>i)&1)<<(2*i+1)
    native=np.frombuffer(b[off+4:],np.uint8).reshape(-1,4)[j][:,:,::-1]
    if not np.array_equal(native,expected):raise ValueError("native pixel mismatch")
    return dict(width=w,height=h,format=0,decoded_bytes=size,file_bytes=len(b),native_sha256=digest(b))

def convert(content,family,dest,receipt,tex3ds,stock_tools):
    sys.path.insert(0,str(stock_tools.resolve()));import xnb
    if family not in ("XboxOne","PS4","PS5","Switch","Windows"):raise ValueError("unknown authored family")
    root=content/"Global"/"Controller"/family
    dest.mkdir(parents=True,exist_ok=False)
    if receipt.exists():raise ValueError("private receipt exists")
    output=[]
    with tempfile.TemporaryDirectory() as tmp:
        png=Path(tmp)/"image.png"
        for src in sorted(root.glob("*.zxnb")):
            rgba=xnb.load_texture(str(src));h,w=rgba.shape[:2]
            if rgba.ndim!=3 or rgba.shape[2]!=4:raise ValueError("source not RGBA")
            padded=np.zeros((native_extent(h),native_extent(w),4),np.uint8);padded[:h,:w]=rgba
            source_key=src.relative_to(content).with_suffix("").as_posix()
            key="ui/"+source_key+".t3x";out=dest/key;out.parent.mkdir(parents=True,exist_ok=True)
            Image.fromarray(padded,"RGBA").save(png)
            subprocess.run([str(tex3ds),"-f","rgba8","-z","none","-o",str(out),str(png)],check=True,stdout=subprocess.DEVNULL)
            row=verify_texture(out,padded)
            row.update(source_key=source_key,source_sha256=digest(src.read_bytes()),
                source_pixels_sha256=digest(rgba.tobytes()),source_width=w,source_height=h,native_key=key)
            output.append(row)
    if not output:raise ValueError("no original controller textures")
    receipt.write_text(json.dumps(dict(family=family,entries=output,native_live=False),indent=2)+"\n")
    print("Original controller family",family,"verified exact native textures",len(output),
          "source pixels",sum(i["source_width"]*i["source_height"]*4 for i in output))
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content",type=Path);p.add_argument("family")
    for a in ("dest","receipt","tex3ds","stock_tools"):p.add_argument(a,type=Path)
    a=p.parse_args();convert(a.content,a.family,a.dest,a.receipt,a.tex3ds,a.stock_tools)
