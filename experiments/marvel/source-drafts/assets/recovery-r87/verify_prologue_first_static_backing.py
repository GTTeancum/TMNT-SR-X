"""Two exact source TextureGameObject backing only; no Stage append or lease."""
from pathlib import Path
import hashlib,json,zlib,subprocess,argparse
import numpy as np
from xnb import load_texture
from sheets import Atlas
from marvel_level01_static_sprite_crop_sheets import level01_static_sprite_crop_and_sheets
from marvel_level01_native_decor_receipts import _sheet_info

def main(content, out, reader):
    root=Path(content);out=Path(out);out.mkdir(exist_ok=False)
    scene=root/'Level/Scene2d/LevelPrologue/LevelPrologue.zpbn';raw=scene.read_bytes();assert hashlib.sha256(raw).hexdigest()=='051d28fa4c0a8940c754d0915be5b7cd83896464634cb7b5fc69818fef184401'
    d=zlib.decompressobj(-15);dec=d.decompress(raw)+d.flush();assert d.eof and not d.unused_data and not d.unconsumed_tail and hashlib.sha256(dec).hexdigest()=='b3982ecce2792ea1edc48349e832d25a7f2896f4fd5b83208874cd9400e222a4'
    # Exact independently proven Mission R89 source rows, not a new typed parser.
    rows=[(0,'a3fd896effde4431958fc35ad4961684','BG/Prologue/Main01','BG/Pit Ground',(407,0,0),(2565,288),'9c63d77b84f1c52b68d23159c571c865c88c86515e24bd2fffe393045edcc715'),(1,'55ec5a194dda49ee8ec6d55e00d5ba1b','BG/Prologue/Main00','BG/Main Ground',(0,0,0),(407,288),'50e5f0785596aba9c71108e38681ad44b068f924b466bbee198006ea3408c386')]
    atlas=Atlas(palettize=True);items=[];rawcrop=(0,0,0,0)
    for ordinal,guid,key,priority,pos,dims,sha in rows:
        p=root/(key+'.zxnb');b=p.read_bytes();assert hashlib.sha256(b).hexdigest()==sha
        z=zlib.decompressobj(-15);pix=z.decompress(b)+z.flush();assert z.eof and not z.unused_data and not z.unconsumed_tail
        img=load_texture(str(p));w,h=dims;assert img.shape==(h,w,4);parts=atlas.add(img,0,0);assert parts
        cover=np.zeros((h,w),dtype=np.uint8)
        for k,x,y in parts:
            tile=atlas.unique[k][0];ph,pw=tile.shape[:2];assert x>=0 and y>=0 and x+pw<=w and y+ph<=h
            orig=img[y:y+ph,x:x+pw];alpha=tile[:,:,3]>0;assert np.array_equal(alpha,orig[:,:,3]>0) and np.array_equal(tile[alpha],orig[alpha]);cover[y:y+ph,x:x+pw]+=alpha.astype(np.uint8)
        assert np.array_equal(cover,img[:,:,3]>0)
        items.append((dict(ordinal=ordinal,guid=guid,source_key=key,source_raw_sha256=sha,source_rgba_sha256=hashlib.sha256(img.tobytes()).hexdigest(),source_extent=dims,source_crop=rawcrop,effective_crop=(0,0,w,h),priority=priority,position=pos,origin=(0,0),parallax=(0,0),rotation=0,hflip=False,vflip=False,translucent=False,active=True,rgba=(255,255,255,255),triggered_rgba=(255,255,255,255),visible_source_pixels=int((img[:,:,3]>0).sum())),parts))
    paths=atlas.write(str(out),'stage/Level/Scene2d/LevelPrologue/FirstTextureObjects');groups=tuple(atlas.sheet_groups) if atlas.palettes else tuple(255 for _ in paths)
    sheets=[];reader=Path(reader).resolve()
    for i,k in enumerate(paths):
        s=_sheet_info(out,k,groups[i]!=255);proof=subprocess.check_output([str(reader),str(out),k,str(int(groups[i]!=255))],text=True).strip();assert proof.startswith('SHEET '+k+' ')
        s.update(native_texture_decode_verified=True,native_host_readback=proof,group=groups[i]);sheets.append(s);print(proof)
    for item,parts in items:
        pieces=tuple(tuple(map(int,atlas.piece(*t))) for t in parts);w,h=item['source_extent'];assert level01_static_sprite_crop_and_sheets(rawcrop,(0,0,w,h),(w,h),(w,h),len(paths),tuple((s,ox,oy,pw,ph) for s,x,y,pw,ph,ox,oy in pieces))
        for s,x,y,pw,ph,ox,oy in pieces:assert x+pw<=sheets[s]['width'] and y+ph<=sheets[s]['height']
        item['pieces']=pieces;print('source row',item['ordinal'],item['source_key'],item['source_extent'],'pieces',len(pieces),'visible',item['visible_source_pixels'])
    q={'scope':'two exact source TextureGameObject images only, provisional native sheet+source geometry receipt, NOT runtime lease or Stage append','scene_sha256':hashlib.sha256(dec).hexdigest(),'source_rows':[item for item,_ in items],'native_sheets':sheets,'sheet_groups':list(groups),'palettes':[[list(map(int,color)) for color in row] for row in atlas.palettes]}
    receipt=out.with_suffix('.private.json');receipt.write_text(json.dumps(q,sort_keys=True,indent=2)+'\n');assert {str(p.relative_to(out)) for p in out.rglob('*') if p.is_file()}==set(paths)
    print('exact standalone native static backing',len(paths),'sheets',sum(x['bytes'] for x in sheets),'bytes','receipt SHA',hashlib.sha256(receipt.read_bytes()).hexdigest())
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('content','out','reader'):p.add_argument(k,type=Path)
    a=p.parse_args();main(a.content,a.out,a.reader)
