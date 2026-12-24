"""Actual original public FMOD Bank.getEventList identity and source
AudioManager.LoadBank ordering. User-provided ordinary banks only.
Metadata receipt with exact original cached description properties; not proprietary full event instance Init or DSP.
Original Master/MUS/SFX loaded in this order; public EVTB flags bit0;
native Bank.getEventList uses GUID-ordered event records (same original
core path verified for all banks by prior exact Master order analysis).
"""
import argparse,hashlib,struct
from pathlib import Path
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_sample_graph import event_fields

DLL_SHA="e712751909b557cba378baeb605f20bea5e50dc2a540cca549a41338a63cd6a5"
BANKS=("Master","MUS","SFX")
def produce(content,dll,maud):
    root=Path(content)/"Audio/Desktop";native=Path(dll).read_bytes()
    if hashlib.sha256(native).hexdigest()!=DLL_SHA:raise ValueError("unqualified source Studio DLL")
    if len(maud)<48 or maud[:4]!=b"MAU1":raise ValueError("actual named source catalog")
    count,plans=struct.unpack_from("<II",maud,8);at=48;named={}
    for i in range(count):
        if at+32>len(maud):raise ValueError("named event extent")
        guid=maud[at:at+16];kind,bank,n=struct.unpack_from("<BBH",maud,at+16)
        if at+32+n>len(maud):raise ValueError("named event key")
        key=maud[at+32:at+32+n].decode("utf8")
        if key in named:raise ValueError("duplicate native named event")
        named[key]=(guid,kind,bank,i+1);at+=32+n
    paths,events,_=read_original_event_catalog(root);by_guid={g:p for p,g in paths.items()}
    banks=[(root/(n+".bank")).read_bytes() for n in BANKS]
    strings=(root/"Master.strings.bank").read_bytes()
    # Original source loads a corresponding strings bank only if exists.
    if any((root/(n+".strings.bank")).exists() for n in ("MUS","SFX")):raise ValueError("different original strings bank set")
    records=[];seen=set();sfx=0;music=0;counts=[0]*3
    for bi,(bank,b) in enumerate(zip(BANKS,banks)):
        prev=None
        for e in sorted((x for x in events if x.bank==bank),key=lambda x:x.guid.bytes_le):
            guid=e.guid.bytes_le
            n=struct.unpack_from("<I",b,e.event_record_offset-4)[0]
            flags=event_fields(b[e.event_record_offset:e.event_record_offset+n])["flags_raw"]
            if not flags&1:continue
            if flags&0x1440!=0x1440:raise ValueError("uncached original description property; graph query required")
            if prev is not None and guid<=prev:raise ValueError("source bank GUID ordering")
            prev=guid
            path=by_guid[e.guid];name=path.removeprefix("event:/")
            kind=int(name.startswith(("MUS","Music")))|2*int(name.startswith("VO"))
            index=music if kind&1 else sfx
            if kind&1:music+=1
            else:sfx+=1
            handle=0
            if path.startswith("event:/"):
                row=named.get(name)
                if row is None or row[:3]!=(guid,kind,bi):raise ValueError("source named event mismatch")
                handle=row[3]
                if handle in seen:raise ValueError("duplicate native named handle")
                seen.add(handle)
            elif not path.startswith("snapshot:/") or kind:raise ValueError("unexpected public path")
            records.append((guid,len(records),index,handle,flags,bi,kind,name.encode("utf8")));counts[bi]+=1
    if count!=2780 or seen!=set(range(1,count+1)) or counts!=[8,46,2736] or sfx!=2746 or music!=44:
        raise ValueError("unexpected original public source registry")
    hashes=[hashlib.sha256(x).digest() for x in (maud,native,banks[0],strings,banks[1],banks[2])]
    out=bytearray(struct.pack("<4sHHIII",b"MAIO",1,0,len(records),sfx,music)+b"".join(hashes))
    for guid,ordinal,index,handle,flags,bank,kind,name in records:
        out+=struct.pack("<16sIIIIBBH",guid,ordinal,index,handle,flags,bank,kind,len(name))+name
    return bytes(out)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");p.add_argument("studio_dll");p.add_argument("maud");p.add_argument("private_output");a=p.parse_args()
    data=produce(a.content,a.studio_dll,Path(a.maud).read_bytes());Path(a.private_output).write_bytes(data)
    print("original public source event identity/order",len(data),hashlib.sha256(data).hexdigest())
