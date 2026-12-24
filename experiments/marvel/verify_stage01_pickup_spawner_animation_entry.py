"""Actual source typed Pickup/Spawner animation entry-frame dependencies.

The typed Scene receipt is produced by verify_stage01_npc_handle_resource_closure.c.
Independently parse complete original Animator2dData and requalify exact native
table/material readback. Empty AnimationID remains empty; no guessed playback
or message execution. BlobAnimation resolves through original Shadow owner.
"""
import argparse,json,re,struct
from pathlib import Path
from marvel_animator_original_inputs import complete_marvel_animator_inputs
from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
from marvel_animator_v4_native_readback import verify_marvel_v4_native
from marvel_level01_native_decor_receipts import verify_native_decor_tables
from xnb import load_texture

def verify(content,native,census):
    docs={}
    def extent(path):
        a=load_texture(str(path));return a.shape[1],a.shape[0]
    def actual(key):
        if key not in docs:
            src=complete_marvel_animator_inputs(content,key,extent)
            path="anim/"+key+".anm"
            data=(native/path).read_bytes()
            v=struct.unpack_from("<H",data,4)[0]
            if v==4:verify_marvel_v4_native(native,path,src)
            elif v==3:
                old=complete_stage01_decor_animator_inputs(content,key,extent)
                palette=extent(content/"Animations"/(old["originalPaletteKey"].replace("\\","/")+".zxnb")) if old["palette"] else None
                verify_native_decor_tables(native,path,old,palette,canonical_marvel=True)
            else:raise ValueError("unsupported exact native format")
            docs[key]=src
        return docs[key]
    n=0;breakables=0
    for line in census.read_text().splitlines():
        if line.startswith("BREAKANIM "):
            m=re.match(r"BREAKANIM (\d+) TYPE (\d+) NAME (.*?) KEY (.*?) IdleAnim=(.*)$",line)
            if not m:raise ValueError("unexpected breakable source census row")
            ordinal,kind,name,key,idle=m.groups();key=key.replace("\\","/")
            doc=actual(key);rows=[(j,c) for j,c in enumerate(doc["animations"]) if c["name"].lower()==idle.lower()]
            if len(rows)!=1:raise ValueError("breakable exact original IdleAnim missing")
            j,c=rows[0];messages=[(i,m) for i,f in enumerate(c["frames"]) for m in f["messages"]]
            print("BREAKABLE_IDLE_FULL",ordinal,kind,name,key,j,c["name"],"FRAMES",len(c["frames"]),json.dumps(messages,ensure_ascii=True))
            breakables+=1;continue
        if not line.startswith("ANIM "):continue
        m=re.match(r"ANIM (\d+) TYPE (\d+) NAME (.*?) KEY (.*?) IdleAnim=(.*?) (?=CollectAnim=|SpawnAnim=)",line)
        if not m:raise ValueError("unexpected typed source census row")
        ordinal,kind,name,key,idle=m.groups();key=key.replace("\\","/")
        doc=actual(key);fields={"IdleAnim":idle}
        if " CollectAnim=" in line:
            m2=re.search(r" CollectAnim=(.*?) BlobAnimation=(.*)$",line);assert m2
            fields.update(CollectAnim=m2[1],BlobAnimation=m2[2]);start=0
        else:
            m2=re.search(r" SpawnAnim=(.*?) PostSpawnAnim=(.*?) PostSpawnOverlayAnim=(.*?) IdleStartingFrame=(-?\d+)$",line);assert m2
            fields.update(SpawnAnim=m2[1],PostSpawnAnim=m2[2],PostSpawnOverlayAnim=m2[3]);start=int(m2[4])
        print("ACTOR",ordinal,kind,name,key)
        for role,clip in fields.items():
            if not clip:
                print(" ",role,"ACTUAL_EMPTY_ID (no source clip assignment)");continue
            d=actual("Animations/Shadow/Shadow") if role=="BlobAnimation" else doc
            rows=[(j,c) for j,c in enumerate(d["animations"]) if c["name"].lower()==clip.lower()]
            if len(rows)!=1:
                print(" ",role,"ACTUAL_NOT_FOUND",repr(clip));continue
            j,c=rows[0];print(" ",role,"SOURCE_CLIP",j,c["name"],"FRAMES",len(c["frames"]))
            if role=="IdleAnim" or role=="BlobAnimation":
                messages=[(i,m) for i,f in enumerate(c["frames"]) for m in f["messages"]]
                print("   IDLE_FULL_MESSAGES",json.dumps(messages,ensure_ascii=True))
            frame_ids=[0]
            if role=="IdleAnim" and "SpawnAnim" in fields:
                frame_ids=list(dict.fromkeys([0,min(max(start,0),len(c["frames"])-1)]))
            for f in frame_ids:
                print("   FRAME",f,"AUTHORED_MESSAGES",json.dumps(c["frames"][f]["messages"],ensure_ascii=True))
        # Inventory the actual source first clip when IdleAnim is empty.
        # Base Animator.Reset retains existing current clip; fresh ctor's
        # source current=0 is a separate original lifecycle observation.
        if not idle:
            c=doc["animations"][0];print("  SOURCE_FIRST_CLIP_INVENTORY",c["name"],json.dumps(c["frames"][0]["messages"],ensure_ascii=True))
        n+=1
    if n!=20 or breakables!=13:raise ValueError("actual pickup/spawner/breakable source census incomplete")
    print("EXACT SOURCE ANIMATOR DOCS",len(docs),"ACTORS",n,"BREAKABLES",breakables)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("content","native","census"):p.add_argument(name,type=Path)
    a=p.parse_args();verify(a.content,a.native,a.census)
