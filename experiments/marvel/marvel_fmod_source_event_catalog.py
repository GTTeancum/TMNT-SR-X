"""Read-only ordinary FMOD source event path/GUID + bank membership.

FMOD official Studio Bank API documents strings-bank path/GUID lookup and
per-bank event enumeration. The ordinary source assets here are unencrypted
RIFF FEV 0x8e. Open format notes: portmaster-unity docs/fmod-player.md
(STDT version1 tree and EVTB GUID prefix), FModBankParser (Apache-2.0;
explicit 0x8e compatibility). No DRM, key recovery, or executable patching.
This parser is deliberately metadata-only: raw EVTB serialization order
does NOT prove FMOD Bank.getEventList runtime order or an audio sample.
Never invent a SoundID or infer a sample from a similar filename.
"""
from collections import namedtuple
from pathlib import Path
import struct,uuid
Chunk=namedtuple("Chunk","tag start end")
Event=namedtuple("Event","bank event_record_offset guid path")

def _chunks(data,start,end):
    at=start
    while at<end:
        if at+8>end:raise ValueError("truncated RIFF chunk")
        tag,n=struct.unpack_from("<4sI",data,at);a=at+8;b=a+n
        if b+(n&1)>end:raise ValueError("RIFF chunk exceeds actual parent")
        yield Chunk(tag,a,b)
        at=b+(n&1)
    if at!=end:raise ValueError("RIFF alignment")

def _one(rows,predicate):
    found=[r for r in rows if predicate(r)]
    if len(found)!=1:raise ValueError("unexpected missing/ambiguous ordinary source chunk")
    return found[0]

def _project(data):
    if len(data)<12 or data[:4]!=b"RIFF" or data[8:12]!=b"FEV " or struct.unpack_from("<I",data,4)[0]!=len(data)-8:
        raise ValueError("unsupported ordinary RIFF FEV bank extent")
    top=tuple(_chunks(data,12,len(data)))
    fmt=_one(top,lambda c:c.tag==b"FMT ")
    if fmt.end-fmt.start!=8 or struct.unpack_from("<II",data,fmt.start)!=(0x8e,0x8c):
        raise ValueError("unsupported source bank format version")
    proj=_one(top,lambda c:c.tag==b"LIST" and data[c.start:c.start+4]==b"PROJ")
    return tuple(_chunks(data,proj.start+4,proj.end))

def _u24(data,at):
    if at+3>len(data):raise ValueError("truncated STDT index")
    return int.from_bytes(data[at:at+3],"little")
def _u16(data,at):return struct.unpack_from("<H",data,at)[0]
def _list_count(data,at,size):
    n=_u16(data,at)
    # Actual observed 0x8e source counts fit one X16 word. Reject unknown
    # encodings rather than scan for a plausible label/sound.
    if not n&1 or n&0x8000 or _u16(data,at+2)!=size:
        raise ValueError("unqualified STDT list count/element width")
    return n//2

def read_string_bank(data):
    project=_project(data);c=_one(project,lambda c:c.tag==b"STDT")
    s=data[c.start:c.end]
    if len(s)<8 or struct.unpack_from("<I",s)[0]!=1:raise ValueError("unsupported STDT version")
    nodes=_list_count(s,4,8);at=8+nodes*8
    count=_list_count(s,at,16);guids_at=at+4
    at=guids_at+count*16
    size=_u16(s,at);pool_at=at+2;end=pool_at+size
    if end>len(s):raise ValueError("STDT text pool extent")
    pool=s[pool_at:end]
    if _u16(s,end)!=count:raise ValueError("STDT reverse leaf count")
    reverse=end+2;parent_header=reverse+count*3
    if _u16(s,parent_header)!=nodes or parent_header+2+nodes*3!=len(s):
        raise ValueError("STDT reverse parent extent")
    parent_at=parent_header+2
    paths={};leafs=set();visited=set();stack=[(0,"",0xffffff)]
    while stack:
        i,prefix,parent=stack.pop()
        if not 0<=i<nodes or i in visited or _u24(s,parent_at+3*i)!=parent:
            raise ValueError("STDT cyclic tree or inconsistent parent")
        visited.add(i);record=8+i*8
        label_off=_u24(s,record);first=s[record+3];child=_u24(s,record+4);children=s[record+7]
        if label_off==0xffffff:
            if first:raise ValueError("STDT absent label has first byte")
            label=""
        else:
            if label_off>=len(pool):raise ValueError("STDT label outside pool")
            stop=pool.index(0,label_off);label=pool[label_off:stop].decode("utf8","strict")
            if not label or label[0].lower().encode("utf8")[0]!=first:
                raise ValueError("STDT first character mismatch")
        path=prefix+label
        if children:
            if child+children>nodes:raise ValueError("STDT child range")
            stack.extend((j,path,i) for j in reversed(range(child,child+children)))
        else:
            if not path or not 0<=child<count or child in leafs or _u24(s,reverse+3*child)!=i or path in paths:
                raise ValueError("STDT inconsistent GUID leaf")
            leafs.add(child)
            paths[path]=uuid.UUID(bytes_le=s[guids_at+16*child:guids_at+16*(child+1)])
    if len(visited)!=nodes or len(leafs)!=count or len(set(paths.values()))!=count:
        raise ValueError("STDT incomplete unique source tree")
    return paths

def read_event_membership(data,bank_name,paths):
    project=_project(data)
    c=_one(project,lambda c:c.tag==b"LIST" and data[c.start:c.start+4]==b"EVTS")
    rows=tuple(_chunks(data,c.start+4,c.end))
    if not rows:return ()
    if rows[0].tag!=b"LCNT" or rows[0].end-rows[0].start!=4 or        struct.unpack_from("<I",data,rows[0].start)[0]!=len(rows)-1:
        raise ValueError("source EVTS count")
    by_guid={guid:path for path,guid in paths.items() if path.startswith("event:/")}
    seen=set();out=[]
    for row in rows[1:]:
        if row.tag!=b"LIST" or data[row.start:row.start+4]!=b"EVNT":raise ValueError("unknown source event list row")
        fields=tuple(_chunks(data,row.start+4,row.end))
        ev=_one(fields,lambda c:c.tag==b"EVTB")
        if ev.end-ev.start<16 or fields[0]!=ev:raise ValueError("source event GUID unavailable")
        guid=uuid.UUID(bytes_le=data[ev.start:ev.start+16])
        if guid in seen:raise ValueError("duplicate source event in same bank")
        seen.add(guid);out.append(Event(bank_name,ev.start,guid,by_guid.get(guid)))
    return tuple(out)

def read_original_event_catalog(original_audio_root):
    root=Path(original_audio_root)
    paths=read_string_bank((root/"Master.strings.bank").read_bytes())
    # Original AudioManager.InternalInitialize calls Master, MUS, SFX.
    # Its Bank.getEventList ordering is a separate runtime API authority.
    events=tuple(e for b in ("Master","MUS","SFX")
        for e in read_event_membership((root/(b+".bank")).read_bytes(),b,paths))
    by_path={}
    for e in events:
        if e.path is not None:by_path.setdefault(e.path,[]).append(e)
    return paths,events,{p:tuple(v) for p,v in by_path.items()}

def original_event_name(event):
    """Original SoundEventInstance.Init uses path.Replace("event:/","").
    Its music classification uses starts Music or MUS, VO starts VO.
    Actual IsLoop needs FMOD EventDescription.isOneshot result, not name.
    """
    if type(event) is not Event or event.path is None or not event.path.startswith("event:/"):
        return None
    name=event.path.replace("event:/","")
    return name,name.startswith(("Music","MUS")),name.startswith("VO")

def resolve_exact_source_event_name(events,name,*,music):
    """Original exact Name equality; return real authored event identity,
    never a numerical FMOD runtime index or native sample ID."""
    if type(name) is not str or not name:return None
    matches=[]
    for event in events:
        decoded=original_event_name(event)
        if decoded is not None and decoded[0]==name and decoded[1] is music:matches.append(event)
    if len(matches)>1:raise ValueError("ambiguous exact original source event name")
    return matches[0] if matches else None
