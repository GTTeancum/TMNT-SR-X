"""Original source Master SFX order for the LogoScreen.StopSound index>0
branch. Read user-authorized original ordinary bank + exact original runtime
DLL identity. No DLL execution, protection work or generated audio.
"""
import argparse,hashlib,struct,uuid
from pathlib import Path
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_sample_graph import event_fields
DLL_SHA="e712751909b557cba378baeb605f20bea5e50dc2a540cca549a41338a63cd6a5"
NAMES=("snapshot:/IntCold","snapshot:/ExtStreets","event:/LogoScreen/DotemuLogoSFX",
       "snapshot:/ExtAlley","snapshot:/ExtWide","event:/LogoScreen/TributeLogoSFX",
       "snapshot:/IntHive","event:/SFX/Hazards/ThanosTurret_DiagAttack")
def produce(content,dll,maud):
    root=Path(content)/"Audio/Desktop";dll=Path(dll).read_bytes()
    if hashlib.sha256(dll).hexdigest()!=DLL_SHA:raise ValueError("unqualified original FMOD build for source order proof")
    paths,events,_=read_original_event_catalog(root);by_guid={g:p for p,g in paths.items()}
    master=(root/"Master.bank").read_bytes();strings=(root/"Master.strings.bank").read_bytes()
    rows=[]
    for e in sorted((x for x in events if x.bank=="Master"),key=lambda x:x.guid.bytes_le):
        n=struct.unpack_from("<I",master,e.event_record_offset-4)[0]
        meta=event_fields(master[e.event_record_offset:e.event_record_offset+n])
        name=by_guid[e.guid];flags=meta["flags_raw"]
        # Original DLL EVTB reader +0xf8 field, native public getEventList
        # bit0. All eight original Master records satisfy it. Manager does
        # not filter snapshot:/; names strip event:/ only then IsMusic
        # starts Music or MUS. This proves only Master prefix ordering.
        if not flags&1 or name.removeprefix("event:/").startswith(("Music","MUS")):raise ValueError("source Master prefix changed")
        rows.append((e.guid,name,flags))
    if tuple(x[1] for x in rows)!=NAMES:raise ValueError("source exact Master order changed")
    out=bytearray(struct.pack("<4sHHI32s32s32s32s",b"MLGO",1,0,len(rows),hashlib.sha256(maud).digest(),
        hashlib.sha256(master).digest(),hashlib.sha256(strings).digest(),hashlib.sha256(dll).digest()))
    for i,(g,n,f) in enumerate(rows):
        b=n.encode("utf8");out+=struct.pack("<16sIIH",g.bytes_le,i,f,len(b))+b
    return bytes(out)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");p.add_argument("original_fmodstudio_dll");p.add_argument("maud");p.add_argument("private_output");a=p.parse_args()
    b=produce(a.content,a.original_fmodstudio_dll,Path(a.maud).read_bytes())
    Path(a.private_output).write_bytes(b);print("actual original Master order",len(b),hashlib.sha256(b).hexdigest())
