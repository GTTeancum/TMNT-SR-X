"""Actual authored Level01 static texture native atlas producer.

Uses the existing stock Atlas.add/write/piece functions, but only the
independently decoded actual original TextureGameObject source rows.
Provisional sheet/image/placement inputs are not TSTG append receipts:
the real Stage writer must emit and read back these same native tables
and append identities. Private texture pixels/palettes never enter Git.
"""
from collections import namedtuple
from pathlib import Path
import struct

from marvel_level01_static_texture_source_receipts import (
    capture_level01_static_textures, project_static_writer_row,
)
from marvel_level01_render_priority_source import load_original_render_priorities
from marvel_level01_static_sprite_crop_sheets import level01_static_sprite_crop_and_sheets
from marvel_level01_native_decor_receipts import _sheet_info

StaticCandidate = namedtuple("StaticCandidate", "guid ordinal stage_input image_index source_crop native_extent")
StaticAtlas = namedtuple("StaticAtlas", "sheet_paths sheet_info images pieces palettes sheet_groups placements")
PREFIX = "stage/Level/Scene2d/Level01/Level01"

def produce_level01_static_atlas(content_root, private_output_root, decode_texture):
    """Produce actual native sheets and exact independent original row mappings.

    Caller supplies same exact stock xnb decoder (accepts actual path).
    This call never writes a .stg or claims native stage sprite appends.
    """
    from sheets import Atlas
    root=Path(content_root)
    def decode_key(key):
        parts=key.replace("\\","/").split("/")
        if not key or any(not part or part in (".","..") or ":" in part for part in parts):
            raise ValueError("invalid exact original texture key")
        p=root.joinpath(*parts)
        return decode_texture(str(p)+".zxnb")
    images_by_key={}
    def extent(key):
        data=images_by_key.setdefault(key,decode_key(key))
        return (int(data.shape[1]),int(data.shape[0]))
    source=capture_level01_static_textures(root,extent)
    generation,layers,ids=load_original_render_priorities(root)
    ordinal={row.guid:i for i,row in enumerate(source.rows)}
    atlas=Atlas(palettize=True)
    image_index={}
    provisional=[]
    placements=[]
    for item in source.textures:
        raw=item.occurrence.priority
        layer=layers.visual_layer(generation,ids.get(raw,0))
        if layer is None or layer.name != raw:
            raise ValueError("unresolved original static texture layer")
        # TextureGameObject.Reset uses authored TextureColor then clears its
        # OverrideTextureColor; actual source trigger color is also neutral.
        # This concrete type has no separate StartVisible ID; Scene.Active
        # gate applies its own original StartActive.
        projected=project_static_writer_row(item,layer.name,item.original["texture"],
                True,item.original["base_rgba"]==(255,255,255,255) and
                     item.triggered_rgba==(255,255,255,255))
        if projected is None:
            raise ValueError("unqualified original static texture projection")
        texture=projected.row["texture"];crop=tuple(projected.row["crop"])
        k=(texture,crop)
        x,y,w,h=crop
        if k not in image_index:
            image_index[k]=len(provisional)
            provisional.append((atlas.add(images_by_key[texture][y:y+h,x:x+w],0,0),w,h))
        placements.append(StaticCandidate(item.occurrence.guid,ordinal[item.occurrence.guid],
            projected.row,image_index[k],crop,(w,h)))
    paths=tuple(atlas.write(str(private_output_root),PREFIX))
    pieces=[]; images=[]
    for p,w,h in provisional:
        images.append((len(pieces),len(p),w,h))
        pieces.extend(atlas.piece(*row) for row in p)
    actual_groups=tuple(atlas.sheet_groups) if atlas.palettes else tuple(255 for _ in paths)
    actual_sheets=tuple(_sheet_info(private_output_root,key,actual_groups[i]!=255)
                        for i,key in enumerate(paths))
    for candidate,source_row in zip(placements,source.textures):
        first,count,w,h=images[candidate.image_index]
        native_pieces=pieces[first:first+count]
        if not level01_static_sprite_crop_and_sheets(source_row.original["crop"],
                source_row.effective_crop,source_row.image_extent,(w,h),len(paths),
                tuple((sheet,ox,oy,pw,ph) for sheet,x,y,pw,ph,ox,oy in native_pieces)):
            raise ValueError("native static piece slices cannot prove original crop")
        for sheet,x,y,pw,ph,_,_ in native_pieces:
            a=actual_sheets[sheet]
            if x+pw>a["width"] or y+ph>a["height"]:
                raise ValueError("native static piece outside real sheet")
    return StaticAtlas(paths,actual_sheets,tuple(images),tuple(pieces),
            tuple(atlas.palettes),actual_groups,tuple(placements))

def level01_native_texture_record(candidate, actual_sprite_append):
    """Encode stock LvlTexture for exact actual Stage sprite append receipt.

    actual_sprite_append is the real native writer (tag, ordinal, guid)
    after actual append on the same original candidate, independently read
    back from the closed native Stage owner. No provisional image index or
    guessed sprite ordinal substitutes.
    """
    if (type(candidate) is not StaticCandidate or type(actual_sprite_append) is not tuple or
            len(actual_sprite_append)!=3 or actual_sprite_append[0]!="sprite" or
            actual_sprite_append[2]!=candidate.guid or type(actual_sprite_append[1]) is not int or
            not 0<=actual_sprite_append[1]<=0x7fffffff):
        return None
    # Actual producer admitted these original neutral base/trigger colors.
    return struct.pack("<8Bi",*candidate.stage_input["color"],255,255,255,255,actual_sprite_append[1])

