"""Regenerate original New York Stage, MVIS/MART, and paired Level inputs.

Requires the real already-converted canonical native animation root and
independent native host readers. Output directory is private and must not
exist. Never commit generated assets, typed decoded files or receipts.
The Level writer separately consumes 30 actual source cinematic programs;
this Stage-only producer does not claim live cast or actor membership.
"""
import argparse,hashlib,json,re,struct,subprocess,sys,uuid,zlib
from pathlib import Path

def digest(blob):return hashlib.sha256(blob).hexdigest()

def regenerate(content,canonical,output,tools,anim_reader,static_reader,terrain_reader):
    for p in (tools,):sys.path.insert(0,str(Path(p).resolve()))
    from xnb import load_texture
    from marvel_level01_static_texture_source_receipts import PREFIX,_ordinary_raw_deflate
    from marvel_level01_basic_decor_source_receipts import capture_level01_basic_decor
    from marvel_level01_basic_live_writer import basic_candidate,qualify_original_basic_flat_source,original_cutscene_key
    from marvel_level01_native_static_atlas import produce_level01_static_atlas
    from marvel_level01_render_priority_source import load_original_render_priorities,resolve_basic_after_original_reset
    from marvel_level01_product_stage_writer import TerrainReceipt,write_actual_level01_stage,original_world_camera_route,KEY
    from marvel_level01_product_stage_readback import verify_original_stage_append_rows
    from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
    from marvel_animator_original_inputs import complete_marvel_animator_inputs
    from marvel_level01_native_decor_receipts import verify_native_decor_tables
    from marvel_animator_v4_native_readback import verify_marvel_v4_native
    from marvel_native_artifact_manifest import produce_native_artifact_manifest
    from marvel_level01_visual_package import write_visual_receipt
    root,native,out=map(lambda p:Path(p).resolve(),(content,canonical,output))
    out.mkdir(parents=True,exist_ok=False)
    inputs=out/'paired-inputs';inputs.mkdir();art=out/'native-art';art.mkdir()
    capture=capture_level01_basic_decor(root)
    if len(capture.basics)!=60:raise ValueError('exact original Basic census')
    for key,name in [('Level/Scene2d/Level01/Level01','Scene.decoded'),('Global/EngineSettings','Engine.decoded'),
                     ('Level/Playfield/Level01/Level01','Playfield.decoded'),('Global/RenderPriorities','RenderPriorities.decoded')]:
        (inputs/name).write_bytes(_ordinary_raw_deflate(root/(key+'.zpbn')))
    count=0
    for i,row in enumerate(capture.source.rows):
        if row.kind==PREFIX+'CutscenePlayerReadWriter':
            key=original_cutscene_key(row)
            (inputs/f'cinematic_{i}').write_bytes(_ordinary_raw_deflate(root/(key.replace('\\','/')+'.zpbn')));count+=1
    if count!=30:raise ValueError('exact original cinematic census')
    terrainfile=inputs/'terrain.bin'
    terrain_print=subprocess.check_output([str(terrain_reader),str(inputs/'Playfield.decoded'),str(terrainfile)],text=True)
    (inputs/'terrain-readback.txt').write_text(terrain_print)
    matched=re.search(r'Original typed playfield (\d+)x(\d+) scale (\d+), (\d+) cells; native terrain (\d+) bytes; (\d+) source/native floor comparisons',terrain_print)
    if not matched:raise ValueError('missing actual native terrain readback')
    width,height,tile,cells,extent,comparisons=map(int,matched.groups())
    section=terrainfile.read_bytes()
    if (width,height,tile)!=(702,102,8) or cells!=width*height or comparisons!=cells*3 or extent!=len(section):
        raise ValueError('wrong native source terrain closure')
    terrain=TerrainReceipt((inputs/'Playfield.decoded').read_bytes(),section,width,height,tile)
    static=produce_level01_static_atlas(root,art,load_texture)
    if len(static.sheet_paths)!=8:raise ValueError('wrong original static atlas sheet count')
    static_verified=[]
    for i,s in enumerate(static.sheet_info):
        actual=subprocess.check_output([str(static_reader),str(art),s['path'],str(int(static.sheet_groups[i]!=255))],text=True).strip()
        if not actual.startswith('SHEET '+s['path']+' '):raise ValueError('detached static native decode')
        static_verified.append((art,dict(s,native_texture_decode_verified=True,native_host_readback=actual)))
    def texture_extent(path):
        z=zlib.decompressobj(-15);raw=z.decompress(Path(path).read_bytes(),128*1024*1024)
        if not raw or not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError('exact original texture stream')
        a=load_texture(str(path));return int(a.shape[1]),int(a.shape[0])
    materials={};originals={}
    for key in sorted({x.basic.animation_set.replace('\\','/') for x in capture.basics}|{'Animations/Shadow/Shadow'}):
        path='anim/'+key+'.anm';version=struct.unpack_from('<H',(native/path).read_bytes(),4)[0]
        if version==3:
            doc=complete_stage01_decor_animator_inputs(root,key,texture_extent)
            pe=texture_extent(root/'Animations'/(doc['originalPaletteKey'].replace('\\','/')+'.zxnb')) if doc['palette'] else None
            receipt=verify_native_decor_tables(native,path,doc,pe,canonical_marvel=True,shared_shadow=key=='Animations/Shadow/Shadow')
        elif version==4:
            doc=complete_marvel_animator_inputs(root,key,texture_extent);receipt=verify_marvel_v4_native(native,path,doc)
        else:raise ValueError('unsupported native envelope')
        actual=subprocess.check_output([str(anim_reader),str(native),path],text=True)
        receipt.update(native_animdata_parse_verified=True,native_texture_decode_verified=True,native_host_readback=actual)
        originals[key]=doc;materials[key]=receipt
    g,l,ids=load_original_render_priorities(root);basic=[]
    for item in capture.basics:
        key=item.basic.animation_set.replace('\\','/');layer=resolve_basic_after_original_reset(item,g,l,ids)
        flat=qualify_original_basic_flat_source(item,layer,True) if item.basic.orientation==1 else None
        # Source fresh Animator's empty clip is proved by original construction.
        # Cast links are independently retained by the actual Level writer.
        c=basic_candidate(item,originals[key],materials[key],(),layer,fresh_original_animator=not bool(item.basic.animation),canonical_marvel=True,flat_source=flat)
        if c is None:raise ValueError(('source Basic refused',item.ordinal,item.occurrence.name))
        basic.append(c)
    def terrain_ok(t):return t==terrain and t.section==terrainfile.read_bytes() and t.decoded_playfield==(inputs/'Playfield.decoded').read_bytes()
    def set_ok(c):
        r=materials[c.stage_input['set'].replace('\\','/')]
        return c.native_material.native_set_path==r['set_path'] and digest((native/r['set_path']).read_bytes())==r['sha256'] and r['native_animdata_parse_verified'] and r['native_texture_decode_verified']
    def sheet_ok(key):return any(s['path']==key and s['native_texture_decode_verified'] and digest((art/key).read_bytes())==s['sha256'] for _,s in static_verified)
    stage=write_actual_level01_stage(root,static,tuple(basic),terrain,terrain_ok,set_ok,sheet_ok)
    if not verify_original_stage_append_rows(stage.data,capture.source,stage.append_receipt,section,original_world_camera_route(capture.source)):
        raise ValueError('independent actual TSTG append readback')
    stagefile=art/KEY;stagefile.parent.mkdir(parents=True,exist_ok=True);stagefile.write_bytes(stage.data)
    roles={'sprite':0,'anim':1,'object':2}
    with open(inputs/'stage-append-receipt.txt','w') as f:
        for a in stage.append_receipt:f.write(f'{roles[a.role]} {a.index} {a.source_ordinal} {a.byte_offset} {uuid.UUID(bytes=a.guid)}\n')
    sets=list(materials.values());closed={p for r in sets for p in [r['set_path']]+[s['path'] for s in r['sheets']]}
    mart=produce_native_artifact_manifest([dict(actual_native_root=native,sets=sets,verified_closed_files=sorted(closed))],static_verified)
    mvis=write_visual_receipt(stage.data,(inputs/'Scene.decoded').read_bytes(),terrain.decoded_playfield,(inputs/'RenderPriorities.decoded').read_bytes(),mart,stage.append_receipt)
    mf=art/'manifest';mf.mkdir()
    (mf/'Level01.art.mart').write_bytes(mart);(mf/'Level01.visual.mvis').write_bytes(mvis)
    (out/'native-source-receipt.json').write_text(json.dumps(dict(sets=sets,static=[s for _,s in static_verified]),indent=2))
    print('Source TSTG',len(stage.data),digest(stage.data),'MVIS',len(mvis),digest(mvis),'MART',len(mart),digest(mart),'files',len(closed)+len(static_verified))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('content','canonical','output','tools','anim_reader','static_reader','terrain_reader'):p.add_argument(n,type=Path)
    a=p.parse_args();regenerate(a.content,a.canonical,a.output,a.tools,a.anim_reader,a.static_reader,a.terrain_reader)
