"""Exact original linked Enemy entry animation dependencies (source only).
C census provides actual source state/sequence and first-trigger prefix.
Independently verify actual canonical native v4 tables against original
Animator2dData. First/Idle clip inventory does not claim source playback.
"""
import argparse,json,re
from pathlib import Path
from marvel_animator_original_inputs import complete_marvel_animator_inputs
from marvel_animator_v4_native_readback import verify_marvel_v4_native
from xnb import load_texture
def verify(content,native,census):
    docs={};keys=set();prefix=set();actor=None;count=0
    def extent(path):
        t=load_texture(str(path));return t.shape[1],t.shape[0]
    for line in census.read_text().splitlines():
        if line.startswith("ACTOR "):
            m=re.search(r"^ACTOR (\d+) .* AnimationSet=(.*?) IdleAnim=(.*?) IdleAnimFlying=(.*?) IsFlyingType=",line)
            if not m:raise ValueError("actual source census row")
            ordinal,key,idle,fly=m.groups();key=key.replace("\\","/")
            actor=(int(ordinal),key);count+=1
            if key not in docs:
                d=complete_marvel_animator_inputs(content,key,extent)
                verify_marvel_v4_native(native,"anim/"+key+".anm",d);docs[key]=d
            d=docs[key];keys.add((key,d["animations"][0]["name"],"FIRST_INVENTORY"))
            if idle:keys.add((key,idle,"IDLE_INVENTORY"))
            if fly:keys.add((key,fly,"FLY_IDLE_INVENTORY"))
        elif line.startswith("  PREFIX ParisSerializer.PlayAnimationSpawnActionReadWriter ANIM "):
            if not actor:raise ValueError("missing actual source actor")
            clip=line.split(" ANIM ",1)[1];prefix.add((actor[0],actor[1],clip))
            keys.add((actor[1],clip,"ACTUAL_PRETRIGGER_PLAY"))
    if count!=25 or len(prefix)!=5:raise ValueError("actual linked25 source closure")
    for key,name,role in sorted(keys):
        rows=[(i,c) for i,c in enumerate(docs[key]["animations"]) if c["name"].lower()==name.lower()]
        if len(rows)!=1:raise ValueError("missing exact original source clip")
        i,c=rows[0];messages=[(f,m) for f,frame in enumerate(c["frames"]) for m in frame["messages"]]
        print(role,key,i,c["name"],"FRAMES",len(c["frames"]),"FULL_MESSAGES",json.dumps(messages,ensure_ascii=True))
    print("ACTUAL linked source rows",count,"primary Animator documents",len(docs),"actual pre-trigger Play occurrences",len(prefix))
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("content","native","census"):p.add_argument(name,type=Path)
    x=p.parse_args();verify(x.content,x.native,x.census)
