"""Actual original cached Studio event description and timeline properties.
Source-only producer; sources are the authorized original banks and exact
Studio DLL, no asset generation. Original native:
0x1800d6580 cache init, 0x180089680 getLength (timeline extent / 48),
0x1800dcd90 extent, 0x18008b520 parameter count, 0x1800801e0
parameter row resolution, 0x18008f3b0 native public description projection,
0x1800dee90 GUID parameter ID (exact 4/2/2/8 byte lookup3).
"""
from pathlib import Path
import argparse,hashlib,math,struct,uuid
from marvel_original_audio_identity_order import DLL_SHA,BANKS
from marvel_fmod_source_event_catalog import read_original_event_catalog,_project,_chunks,_one
from marvel_fmod_source_sample_graph import Read,_tables,event_fields,timeline_fields,transition_fields

U32=0xffffffff
def rot(x,k):return ((x<<k)|(x>>(32-k)))&U32
def hash_pair(d,pc,pb):
    if len(d) not in (2,4,8):raise ValueError("source GUID field hash width")
    a=b=c=(0xdeadbeef+len(d)+pc)&U32;c=(c+pb)&U32
    a=(a+int.from_bytes(d[:4],"little"))&U32;b=(b+int.from_bytes(d[4:8],"little"))&U32
    c=((c^b)-rot(b,14))&U32;a=((a^c)-rot(c,11))&U32;b=((b^a)-rot(a,25))&U32
    c=((c^b)-rot(b,16))&U32;a=((a^c)-rot(c,4))&U32;b=((b^a)-rot(a,14))&U32;c=((c^b)-rot(b,24))&U32
    return c,b
def parameter_id(g):
    if len(g)!=16:raise ValueError("source parameter GUID width")
    a=b=0
    for part in (g[:4],g[4:6],g[6:8],g[8:]):a,b=hash_pair(part,a,b)
    return struct.pack("<II",a,b)
def descriptor(raw):
    p=Read(raw);g=p.take(16);flags,typ=p.u32(),p.u32();name=p.take(p.x16()).decode("utf8","strict")
    floats=struct.unpack("<6f",p.take(24))
    if p.x16():raise ValueError("source labeled parameter representation not supported")
    p.end()
    if not name or not all(map(math.isfinite,floats)) or not floats[0]<=floats[2]<=floats[1] or flags&~0x39 or typ:
        raise ValueError("unsupported source parameter definition")
    # EventDescription::getParameterDescriptionByIndex passes true to
    # converter (event-relative read-only includes original global bit).
    event_flags=int(bool(flags&0x11))|int(bool(typ))*2|int(bool(flags&1))*4|int(bool(flags&8))*8|int(bool(flags&32))*16
    return g,parameter_id(g),flags,typ,name,floats,event_flags
def descriptors(b):
    c=_one(_project(b),lambda x:x.tag==b"LIST" and b[x.start:x.start+4]==b"PRMS")
    rows=tuple(_chunks(b,c.start+4,c.end));out={}
    if not rows:return out
    if rows[0].tag!=b"LCNT" or rows[0].end-rows[0].start!=4 or int.from_bytes(b[rows[0].start:rows[0].end],"little")!=len(rows)-1:
        raise ValueError("parameter definitions count")
    for x in rows[1:]:
        if x.tag!=b"LIST" or b[x.start:x.start+4]!=b"PARM":raise ValueError("parameter row")
        head=_one(_chunks(b,x.start+4,x.end),lambda x:x.tag==b"PRMB")
        d=descriptor(b[head.start:head.end])
        if d[0] in out:raise ValueError("duplicate parameter source GUID")
        out[d[0]]=d
    return out
def transition_duration(raw):
    if not raw:return 0
    # Native 0x1800a8920 TRTL deserializer: three lists, source +44/+48
    # fields, two more lists, GUID, final list. +48 is retained at
    # Transition +a8 and used by timeline extent function.
    p=Read(bytes.fromhex(raw));p.u32();p.elems(32);p.elems(24);p.elems(24);p.u32();length=p.u32()
    p.elems(32);p.elems(32);p.take(16);p.elems(32);p.end()
    return length
def extent(b,t):
    head=t[1];q=timeline_fields(b[head.start:head.end]);tr=transition_fields(b,t[2])
    if q["sustain_raw"]:raise ValueError("source sustain point format not needed by this original bank")
    length=0
    for row in q["triggered"]+q["locked"]:length=max(length,min(U32,row["start_raw"]+row["length_raw"]))
    markers={m["guid"]:m for m in q["named_markers"]}
    if len(markers)!=len(q["named_markers"]):raise ValueError("duplicate source timeline marker")
    for row in tr:
        length=max(length,row["start_raw"],row["end_raw"]);d=transition_duration(row["transition_timeline_raw"])
        if row["transition_timeline_raw"] and row["destination_guid"] in markers:
            length=max(length,min(U32,markers[row["destination_guid"]]["position_raw"]+d))
    for row in markers.values():length=max(length,min(U32,row["position_raw"]+row["length_raw"]))
    return length
def produce(content,dll,maio):
    root=Path(content)/"Audio/Desktop";native=Path(dll).read_bytes()
    if hashlib.sha256(native).hexdigest()!=DLL_SHA:raise ValueError("source Studio DLL")
    if len(maio)<212 or maio[:4]!=b"MAIO" or maio[52:84]!=hashlib.sha256(native).digest():raise ValueError("exact original identity receipt")
    files=[(root/(x+".bank")).read_bytes() for x in BANKS]
    strings=(root/"Master.strings.bank").read_bytes()
    if maio[84:116]!=hashlib.sha256(files[0]).digest() or maio[116:148]!=hashlib.sha256(strings).digest() or maio[148:180]!=hashlib.sha256(files[1]).digest() or maio[180:212]!=hashlib.sha256(files[2]).digest():
        raise ValueError("exact source bank identity")
    tables=[_tables(b) for b in files];definitions=[descriptors(b) for b in files]
    all_defs={};masks={}
    for bi,ds in enumerate(definitions):
        for g,d in ds.items():
            if g in all_defs and all_defs[g]!=d:raise ValueError("inconsistent original duplicated parameter definition")
            all_defs[g]=d;masks[g]=masks.get(g,0)|(1<<bi)
    ordered=sorted(all_defs);slots={g:i for i,g in enumerate(ordered)}
    _,events,_=read_original_event_catalog(root);ev={(BANKS.index(e.bank),e.guid.bytes_le):e for e in events}
    at=212;rows=[];used=set();parameter_occurrences=0
    for i in range(2790):
        g,ordinal,index,handle,flags,bi,kind,n=struct.unpack_from("<16sIIIIBBH",maio,at);at+=36+n
        e=ev[bi,g];b=files[bi];size=struct.unpack_from("<I",b,e.event_record_offset-4)[0];f=event_fields(b[e.event_record_offset:e.event_record_offset+size])
        if ordinal!=i or f["flags_raw"]!=flags or flags&0x1440!=0x1440:raise ValueError("source event ownership")
        t=tables[bi][f["timeline"]]
        if t[0]!=b"TLNS":raise ValueError("source timeline role")
        ticks=extent(b,t);param=U32
        if len(f["parameter_layouts"])!=len(f["parameter_ids"]) or len(f["parameter_layouts"])>1:raise ValueError("unexpected original parameter cardinality")
        if f["parameter_layouts"]:
            pm=tables[bi][f["parameter_layouts"][0]]
            if pm[0]!=b"PMLS":raise ValueError("source parameter layout reference")
            raw=b[pm[1].start:pm[1].end];pg=raw[16:32]
            if pg not in definitions[bi] or parameter_id(pg)!=f["parameter_ids"][0]:raise ValueError("source original parameter ID")
            param=slots[pg];used.add(pg);parameter_occurrences+=1
        rows.append((i,ticks,ticks//48,param))
    if at!=len(maio) or len(rows)!=2790 or len(ordered)!=10 or len(used)!=6 or parameter_occurrences!=180:raise ValueError("original event/parameter census")
    out=bytearray(struct.pack("<4sHHIII",b"MADP",1,0,len(rows),len(ordered),parameter_occurrences)+hashlib.sha256(maio).digest())
    for row in rows:out+=struct.pack("<IIII",*row)
    for g in ordered:
        _,id_,flags,typ,name,fs,ef=all_defs[g];n=name.encode("utf8")
        out+=struct.pack("<16s8sIIIBBH6f",g,id_,flags,typ,ef,masks[g],0,len(n),*fs)+n
    return bytes(out)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");p.add_argument("studio_dll");p.add_argument("maio");p.add_argument("private_output")
    a=p.parse_args();r=produce(a.content,a.studio_dll,Path(a.maio).read_bytes());Path(a.private_output).write_bytes(r)
    print("actual original native source description receipt",len(r),hashlib.sha256(r).hexdigest())
