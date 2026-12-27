"""Read back historical original MSFX metadata and exact private raw source copies."""
from pathlib import Path
import argparse,hashlib,struct
p=argparse.ArgumentParser()
p.add_argument('content',type=Path);p.add_argument('private_root',type=Path);a=p.parse_args()
sha=lambda b:hashlib.sha256(b).hexdigest()
m=a.private_root/'MarvelNative/manifest/OriginalEffects.msfx';b=m.read_bytes()
assert len(b)==603 and sha(b)=='d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e'
assert b[:4]==b'MSFX' and struct.unpack_from('<II',b,4)==(1,9)
names=('IndexedEffect','SimpleShaderEffect','GradientFontEffect','InnerOutlineFontEffect','InnerGlowFontEffect','TintedFlashEffect','IndexedTintedFlashEffect','OutlineEffect','CRTFilterEffect')
pos=12;rows=[]
for name in names:
 n=struct.unpack_from('<I',b,pos)[0];pos+=4
 key=b[pos:pos+n].decode();pos+=n
 assert key=='Shaders\\'+name
 extent=struct.unpack_from('<I',b,pos)[0];pos+=4
 h=b[pos:pos+32].hex();pos+=32
 raw=a.content/'Shaders'/(name+'.fxb');target=a.private_root/'Marvel/Shaders'/(name+'.fxb')
 x=raw.read_bytes();y=target.read_bytes()
 assert x==y and len(y)==extent and sha(y)==h
 rows.append(('Marvel/Shaders/'+name+'.fxb',h,extent))
assert pos==len(b)
rows.append(('MarvelNative/manifest/OriginalEffects.msfx',sha(b),len(b)))
assert {r[0] for r in rows}=={f.relative_to(a.private_root).as_posix() for f in a.private_root.rglob('*') if f.is_file()}
print('Exact historical MSFX9+9 original unchanged source FXB physical readback PASS; files',len(rows),'bytes',sum(r[2] for r in rows),'inventory SHA',sha(''.join(f'{k}\t{h}\t{n}\n' for k,h,n in sorted(rows)).encode()))
