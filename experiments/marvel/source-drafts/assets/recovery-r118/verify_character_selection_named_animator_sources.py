"""Exact original #2090/#1716 named source dependencies; no native conversion."""
from pathlib import Path
import argparse,zlib,sys
from marvel_animator_original_inputs import complete_marvel_animator_inputs
p=argparse.ArgumentParser();p.add_argument('content',type=Path);p.add_argument('typed_info_names',type=Path);p.add_argument('stock_tools',type=Path);a=p.parse_args()
sys.path.insert(0,str(a.stock_tools.resolve()))
from xnb import load_texture
def extent(p):
 z=zlib.decompressobj(-15);d=z.decompress(p.read_bytes(),128*1024*1024);assert z.eof and not z.unused_data and not z.unconsumed_tail
 x=load_texture(str(p));return x.shape[1],x.shape[0]
rows=[x.split('\t') for x in a.typed_info_names.read_text().splitlines()]
assert len(rows)==15 and len({r[0] for r in rows})==15
for name,primary in rows:
    q=complete_marvel_animator_inputs(a.content,f'Animations/HUD/Players/{name}/{name}',extent)
    lookup={x['name'].lower():x for x in q['animations']}
    assert q['textureExtents']==[(17,26)]
    for k in ('heroid','heroidsmall'):
        assert len(lookup[k]['frames'])==1 and not lookup[k]['frames'][0]['messages']
    q=complete_marvel_animator_inputs(a.content,primary,extent)
    clip=next(x for x in q['animations'] if x['name'].lower()=='selectscreenstart')
    print(name,'Selectscreenstart',len(clip['frames']),sum(len(f['messages']) for f in clip['frames']),'first message count',len(clip['frames'][0]['messages']))
grid=complete_marvel_animator_inputs(a.content,'Animations/Menu/CharacterSelect/HeroGrid/HeroGrid',extent)
lookup={x['name'].lower():x for x in grid['animations']}
assert len(lookup)==18 and grid['textureExtents']==[(224,186)]
for k in [r[0] for r in rows]+['DropShadow','Locked','RecommendedShadow']:
    clip=lookup[k.lower()];assert len(clip['frames'])==(40 if k=='RecommendedShadow' else 1) and all(not f['messages'] for f in clip['frames'])
print('Exact original 15 HUD plus 15 actual CharacterInfo primary metadata and shared HeroGrid dependencies source typed read PASS; no conversion or runtime.')
