"""Private extraction of the exact authorized original embedded FNA AlphaTestEffect only."""
from pathlib import Path
import argparse,hashlib,struct
import dnfile
def sha(b):return hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('fna',type=Path);p.add_argument('private_native_root',type=Path);a=p.parse_args()
source=a.fna.read_bytes()
assert len(source)==785920 and sha(source)=='f5651d461c429f7632297f93889069ec6bf2c2ac426416b495492a7829ef1b55'
key='Microsoft.Xna.Framework.Graphics.Effect.Resources.AlphaTestEffect.fxb'
pe=dnfile.dnPE(str(a.fna))
matches=[m for m in pe.net.mdtables.ManifestResource if str(m.Name)==key]
assert len(matches)==1 and matches[0].Offset==0 and matches[0].Implementation is None
assert pe.net.struct.ResourcesRva==0xa6fd4 and pe.net.struct.ResourcesSize==107840
offset=pe.get_offset_from_rva(pe.net.struct.ResourcesRva+matches[0].Offset)
assert offset==0xa51d4
extent=struct.unpack_from('<I',source,offset)[0]
raw=source[offset+4:offset+4+extent]
assert extent==len(raw)==5592 and sha(raw)=='6db696511b0a5ae52be02cff9c902d28046adbcb7e6c156a09b7e3f630153a48'
resources=[r for r in pe.net.resources if r.name==key]
assert len(resources)==1 and resources[0].rva==0xa6fd8 and resources[0].size==extent and resources[0].data==raw
a.private_native_root.mkdir(exist_ok=False)
out=a.private_native_root/'resources/FNA/AlphaTestEffect.fxb'
out.parent.mkdir(parents=True);out.write_bytes(raw)
assert out.read_bytes()==raw
print('Exact original FNA embedded AlphaTestEffect source bytes',extent,sha(raw),'source assembly',sha(source))
