"""Rebuild original room16 and remaining source-native enemy/spawner/pickup sets.
Private actual source conversion only. Native envelope versions come from
exact existing resource descriptor table; never relax suite to v4-only.
"""
import argparse, json, re, sys, subprocess, zlib
from pathlib import Path

def run(content, out, receipt, tools, reader, descriptor):
    content,out,receipt,tools,reader,descriptor=map(lambda p:Path(p).resolve(),(content,out,receipt,tools,reader,descriptor))
    sys.path.insert(0,str(tools))
    from xnb import load_texture
    from pack_anims import pack_set
    from marvel_level01_basic_decor_source_receipts import capture_level01_basic_decor
    from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
    from marvel_animator_original_inputs import complete_marvel_animator_inputs
    from marvel_level01_native_decor_receipts import verify_native_decor_tables
    from marvel_animator_v4_native_readback import verify_marvel_v4_native
    from marvel_stage01_enemy_animator_convert import KEYS as enemy
    from marvel_stage01_spawner_animator_convert import KEYS as spawner
    from marvel_stage01_pickup_animator_convert import KEYS as pickup
    capture=capture_level01_basic_decor(content)
    room=sorted({x.basic.animation_set.replace("\\","/") for x in capture.basics})
    if len(capture.basics)!=60 or len(room)!=16:raise ValueError("actual original room census")
    keys=room+list(enemy)+list(spawner)+list(pickup)+["Animations/Shadow/Shadow"]
    if len(keys)!=33 or len(set(keys))!=len(keys):raise ValueError("exact room material closure")
    versions={n:int(v) for n,v in re.findall(r'\{"anim/(Animations/[^"]+)\.anm",([34]),',descriptor.read_text())}
    if not set(room+list(enemy))<=set(versions):raise ValueError("missing source descriptor")
    versions.update({k:4 for k in spawner+pickup})
    def extent(path):
        z=zlib.decompressobj(-15); raw=z.decompress(Path(path).read_bytes(),128*1024*1024)
        if not raw or not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError("inexact source atlas envelope")
        a=load_texture(str(path));return int(a.shape[1]),int(a.shape[0])
    out.mkdir(parents=True,exist_ok=False)
    if receipt.exists():raise ValueError("receipt exists")
    rows={}
    for key in keys:
        path="anim/"+key+".anm";(out/path).parent.mkdir(parents=True,exist_ok=True)
        version=versions[key]
        if version==3:
            d=complete_stage01_decor_animator_inputs(content,key,extent)
            pack_set(d,str(content),str(out),path,{})
            pe=extent(content/"Animations"/(d["originalPaletteKey"].replace("\\","/")+".zxnb")) if d["palette"] else None
            r=verify_native_decor_tables(out,path,d,pe,canonical_marvel=True, shared_shadow=(key=="Animations/Shadow/Shadow"))
        else:
            d=complete_marvel_animator_inputs(content,key,extent)
            pack_set(d,str(content),str(out),path,{},marvel_format=True)
            r=verify_marvel_v4_native(out,path,d)
        r.update(native_animdata_parse_verified=True,native_texture_decode_verified=True,
                 native_host_readback=subprocess.check_output([str(reader),str(out),path],text=True))
        rows[key]=r;print("Original native verified",key,"v",version,flush=True)
    receipt.write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","out","receipt","tools","reader","descriptor"):p.add_argument(k,type=Path)
    a=p.parse_args();run(a.content,a.out,a.receipt,a.tools,a.reader,a.descriptor)
