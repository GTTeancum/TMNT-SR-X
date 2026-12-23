"""Exact default font page-to-native texture-slice conversion.
Preserves original pixel bytes, full glyph/source page coordinates; no
glyph subset, flattening, replacement font or eager resident GPU claim.
Private output is a distinct resource tree and complete per-slice receipt.
"""
import argparse,hashlib,json,struct,subprocess,sys,tempfile,zlib
from pathlib import Path
import numpy as np
from PIL import Image

TILE=512
FONT_TAG=b"ParisSerializer.GameFontReadWriter"
LIST_TAG=b"ParisSerializer.FontListReadWriter"
ITEM_TAG=b"ParisSerializer.FontListItemReadWriter"
def sha(b): return hashlib.sha256(b).hexdigest()
def source_bytes(path):
    z=zlib.decompressobj(-15); raw=z.decompress(path.read_bytes(),128*1024*1024)
    if not z.eof or z.unused_data or z.unconsumed_tail:
        raise ValueError("incomplete original compressed asset")
    return raw
class R:
    def __init__(self,data):self.d=data;self.i=0
    def take(self,n):
        if n<0 or self.i+n>len(self.d):raise ValueError("truncated typed font")
        b=self.d[self.i:self.i+n];self.i+=n;return b
    def i32(self):return struct.unpack("<i",self.take(4))[0]
    def text(self):
        n=0
        for shift in range(0,35,7):
            v=self.take(1)[0];n|=(v&127)<<shift
            if not v&128:return self.take(n)
        raise ValueError("invalid typed string")
    def tag(self,t):
        if self.text()!=t:raise ValueError("unexpected reader")
    def end(self):
        if self.i!=len(self.d):raise ValueError("trailing typed font bytes")
def resolved(root,key,suffix):
    p=Path(key.decode("utf-8").replace("\\","/"))
    if p.is_absolute() or ".." in p.parts:raise ValueError("unsafe source key")
    return root/(str(p)+suffix)
def parse_font_list(data):
    r=R(data);r.tag(LIST_TAG);n=r.i32()
    if not 0<n<=4096:raise ValueError("invalid font list count")
    paths=[]
    for _ in range(n):r.tag(ITEM_TAG);paths.append(r.text())
    r.end();return paths
def parse_font(data):
    r=R(data);r.tag(FONT_TAG);spacing,size,count=(r.i32(),r.i32(),r.i32())
    if not 0<count<=65536:raise ValueError("unsupported font glyph extent")
    fields=np.frombuffer(r.take(count*72),dtype="<i4").reshape(count,18)
    if len(np.unique(fields[:,0]))!=count:raise ValueError("duplicate font glyph")
    space,prefix=r.i32(),r.text();r.end()
    ids=fields[:,[1,7,9]]
    if np.min(ids)<0:raise ValueError("invalid source texture ordinal")
    return fields,spacing,size,space,prefix,int(np.max(ids))+1
def readback_t3x(path,expected):
    b=path.read_bytes();subcount=b[0]+(b[1]<<8);head=5+12*subcount
    w,h=1<<((b[2]&7)+3),1<<(((b[2]>>3)&7)+3)
    if (h,w)!=(TILE,TILE) or b[3]!=0 or b[4]!=0 or b[head]!=0:
        raise ValueError("unexpected native full RGBA8 tile")
    raw_size=int.from_bytes(b[head+1:head+4],"little")
    if raw_size!=TILE*TILE*4 or len(b)!=head+4+raw_size:
        raise ValueError("unexpected full raw native tile extent")
    raw=np.frombuffer(b[head+4:],np.uint8).reshape(-1,4)
    y,x=np.indices((TILE,TILE));j=((y//8)*(TILE//8)+x//8)*64
    for i in range(3):
        j|=((x>>i)&1)<<(2*i);j|=((y>>i)&1)<<(2*i+1)
    # tex3ds stores ABGR8 byte order. Default source font art is equal
    # channel grayscale; explicitly compare the ABGR reversal to source.
    actual=raw[j][:,:,::-1]
    if not np.array_equal(actual,expected):
        raise ValueError("native unswizzle pixel mismatch")
    return dict(sha256=sha(b),bytes=len(b),decoded_bytes=raw_size,width=w,height=h,format=0)
def convert(content,dest,receipt,tex3ds,stock_tools,font_index=0):
    sys.path.insert(0,str(Path(stock_tools).resolve()));import xnb
    root,dest,receipt=map(lambda p:Path(p).resolve(),(content,dest,receipt))
    dest.mkdir(parents=True,exist_ok=False)
    if receipt.exists():raise ValueError("receipt already exists")
    font_list=source_bytes(root/"Global/Fonts.zpbn")
    paths=parse_font_list(font_list)
    if not 0<=font_index<len(paths):raise ValueError("source FontList index out of range")
    font_path=resolved(root,paths[font_index],".zpbn")
    font=source_bytes(font_path);glyphs,spacing,size,space,prefix,count=parse_font(font)
    rows=[];prefix_text=prefix.decode("utf-8").replace("\\","/")
    with tempfile.TemporaryDirectory() as td:
        png=Path(td)/"tile.png"
        for page in range(count):
            src=resolved(root,prefix+str(page).encode(),".zxnb")
            image=xnb.load_texture(str(src));h,w=image.shape[:2]
            if image.shape[2]!=4:raise ValueError("source texture is not RGBA")
            for kind,idx,xy in (("gradient",1,2),("outline",9,10),("main",7,14)):
                a=glyphs[glyphs[:,idx]==page,xy:xy+4];x,y,ww,hh=a.T
                if np.any(a<0) or np.any(x.astype("i8")+ww>w) or np.any(y.astype("i8")+hh>h):
                    raise ValueError("original glyph "+kind+" rect outside page")
            page_row=dict(page=page,width=w,height=h,source_key=prefix_text+str(page),
                source_sha256=sha(src.read_bytes()),source_decoded_pixel_sha256=sha(image.tobytes()),slices=[])
            for y in range(0,h,TILE):
                for x in range(0,w,TILE):
                    sw,sh=min(TILE,w-x),min(TILE,h-y)
                    tile=np.zeros((TILE,TILE,4),np.uint8);tile[:sh,:sw]=image[y:y+sh,x:x+sw]
                    key=f"font/{prefix_text}{page}_{x//TILE}_{y//TILE}.t3x"
                    output=dest/key;output.parent.mkdir(parents=True,exist_ok=True)
                    Image.fromarray(tile,"RGBA").save(png)
                    subprocess.run([str(tex3ds),"-f","rgba8","-z","none","-o",str(output),str(png)],
                                   check=True,stdout=subprocess.DEVNULL)
                    row=readback_t3x(output,tile)
                    row.update(key=key,x=x,y=y,source_width=sw,source_height=sh,
                               source_pixel_sha256=sha(tile[:sh,:sw].tobytes()))
                    page_row["slices"].append(row)
            rows.append(page_row);print("Verified all native slice pixels for page",page,flush=True)
    out=dict(source_font_list_sha256=sha(font_list),source_font_key=paths[font_index].decode(),source_font_index=font_index,
             source_font_decoded_sha256=sha(font),glyph_count=len(glyphs),spacing=spacing,size=size,space=space,
             page_count=count,slice_size=TILE,pages=rows,native_live_backing=False)
    receipt.write_text(json.dumps(out,indent=2)+"\n");return out
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content_root","private_romfs","private_receipt","tex3ds","stock_tools"):p.add_argument(k,type=Path)
    p.add_argument("--font-index",type=int,default=0)
    a=p.parse_args();convert(a.content_root,a.private_romfs,a.private_receipt,a.tex3ds,a.stock_tools,a.font_index)
