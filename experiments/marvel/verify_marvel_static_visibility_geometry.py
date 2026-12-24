"""Read actual user original five textures + actual writer Stage/append
receipt; independently verify the source TextureGameObject.GetVisibilityZone
uses FULL original texture geometry, not atlas padding or trimming.
Private assets only; no generated image or source context occurrence."""
import argparse,struct,uuid
from pathlib import Path
from xnb import load_texture
from marvel_level01_static_texture_source_receipts import capture_level01_static_textures,capture_level01_source_pair
from marvel_level01_paired_stage_art_closure import read_actual_native_stage_art
def verify(content,stage,append):
    root=Path(content)
    def extent(k):
        a=load_texture(str(root/(k.replace("\\","/")+".zxnb")))
        return int(a.shape[1]),int(a.shape[0])
    source=capture_level01_static_textures(root,extent)
    source_groups=capture_level01_source_pair(root).groups
    b=Path(stage).read_bytes();tables=read_actual_native_stage_art(b)
    hdr=struct.unpack_from("<IHHHHIIIIIIHH4BIIHHHHHH",b)
    _,_,sheets,priorities,sets,images,pieces,sprites,*_=hdr
    groups=hdr[-2];at=64+sheets*4
    if groups:at+=groups*1024+sheets+(-sheets%4)
    at+=priorities*8+sets*4
    image_at=at;sprite_at=image_at+images*12+pieces*16
    rows=[]
    for line in Path(append).read_text().splitlines():
        role,ix,ordinal,off,g=line.split()
        if int(role)==0:rows.append((int(ix),int(ordinal),int(off),uuid.UUID(g).bytes))
    if len(rows)!=tables.sprite_count or len(rows)!=len(source.textures) or sprites!=5:raise ValueError("source static count")
    by={source.main_order.index(t.occurrence.guid):t for t in source.textures}
    for expected,(ix,ordinal,off,g) in enumerate(rows):
        t=by[ordinal]
        if expected!=ix or off!=sprite_at+ix*40 or g!=t.occurrence.guid or t.original["crop"]!=(0.,0.,0.,0.) or any(g in gr.members for gr in source_groups):raise ValueError("source static append/crop")
        im,x,y,z,ox,oy,parx,pary,priority,flags,reserved,*rgba=struct.unpack_from("<I7fBBH4B",b,off)
        if (t.original["base_rgba"]!=tuple(rgba) or tuple(rgba)!=(255,)*4 or
            t.triggered_rgba!=tuple(rgba) or not t.original["start_active"] or
            t.original["horizontal_flip"] or t.original["vertical_flip"] or
            t.original["translucent"] or t.original["rotation"] or
            flags&15 or (parx,pary)!=t.original["parallax"]):
            raise ValueError("source Texture Reset neutral native representation")
        if im>=images or (x,y,z)!=t.original["position"] or (ox,oy)!=t.original["origin"]:raise ValueError("source static position")
        _,_,_,w,h=struct.unpack_from("<IHHHH",b,image_at+im*12)
        if (w,h)!=t.image_extent or (w,h)!=t.effective_crop[2:]:raise ValueError("source texture full size differs")
        print("actual original texture",ordinal,"native sprite",ix,"source visibility rect",(int(x-ox),int(y-oy),w,h))
    # Actual reverse original list interleave, not a fixed list of native slots.
    # Source fixture has 417 authored rows and 412 physical native rows.
    # The 5 real static carriers belong at source reverse ordinal positions
    # between actual neighbouring physical rows, including the trailing 2/1/0.
    texture_ordinals=set(by)
    reverse=[(i,i in texture_ordinals) for i in range(len(source.main_order)-1,-1,-1)]
    if len(reverse)!=417 or sum(not t for _,t in reverse)!=412 or [i for i,t in reverse if t]!=[164,163,2,1,0]:
        raise ValueError("source exact reverse texture interleave")
    print("PASS 5 actual source texture geometry/neutral Reset fields and exact 417 reverse source interleave match native writer append")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");p.add_argument("stage");p.add_argument("append");a=p.parse_args();verify(a.content,a.stage,a.append)
