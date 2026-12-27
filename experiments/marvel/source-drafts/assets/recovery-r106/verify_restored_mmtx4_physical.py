"""Re-read exact historical MMTX4 source/native bytes without any runtime lease."""
from pathlib import Path
import argparse,hashlib,struct,sys,subprocess
import numpy as np
from marvel_original_controller_texture_pack import native_extent,verify_texture
p=argparse.ArgumentParser()
for k in ('content','native','manifest','stock_tools','reader'):p.add_argument(k,type=Path)
a=p.parse_args()
sys.path.insert(0,str(a.stock_tools.resolve()))
from xnb import load_texture
sha=lambda b:hashlib.sha256(b).hexdigest()
b=a.manifest.read_bytes()
assert sha(b)=='d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b'
assert b[:4]==b'MMTX' and struct.unpack_from('<II',b,4)==(1,4)
pos=12;rows=[]
def take(n):
    global pos
    assert pos+n<=len(b)
    r=b[pos:pos+n];pos+=n;return r
def text():
    n=struct.unpack('<I',take(4))[0];assert 0<n<256
    x=take(n);assert b'\0' not in x;return x.decode()
for src in ('Menu/Window/DarkNinePatch','Menu/Cursor/CursorNineSlice','Menu/Icons/Locked','Menu/Window/CountdownNinePatch'):
    s=text().replace('\\','/');sh=take(32).hex();k=text();nh=take(32).hex()
    w,h,nw,nt,f,nb,n=struct.unpack('<IIIIIII',take(28))
    assert s==src and k=='ui/'+s+'.t3x' and f==0
    raw=a.content/(s+'.zxnb');art=a.native/k
    assert sha(raw.read_bytes())==sh and sha(art.read_bytes())==nh and art.stat().st_size==n
    rgba=load_texture(str(raw));assert rgba.shape==(h,w,4)
    padded=np.zeros((native_extent(h),native_extent(w),4),np.uint8);padded[:h,:w]=rgba
    m=verify_texture(art,padded);assert (m['width'],m['height'],m['format'],m['decoded_bytes'],m['file_bytes'])==(nw,nt,f,nb,n)
    proof=subprocess.check_output([str(a.reader.resolve()),str(a.native),k,'0'],text=True).strip()
    assert proof==f'SHEET {k} {nw}x{nt} format=0 raw={nb} compressed={n}'
    rows.append((k,nh,n,nb))
    print(s,'source',len(raw.read_bytes()),sh,'logical',w,h,'native',n,nh,nw,nt,'decoded',nb)
assert pos==len(b) and len(rows)==4 and len({r[0] for r in rows})==4
assert {r[0] for r in rows}=={x.relative_to(a.native).as_posix() for x in a.native.rglob('*') if x.is_file()}
inventory=sha(''.join(f'{k}\t{h}\t{n}\n' for k,h,n,_ in sorted(rows)).encode())
print('Exact historical MMTX',len(b),'and independently reread four source/native physical PASS;',sum(r[2] for r in rows),'native file bytes;',sum(r[3] for r in rows),'decoded bytes; inventory SHA256',inventory)
