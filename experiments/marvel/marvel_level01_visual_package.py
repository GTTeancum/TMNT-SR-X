"""Private writer receipt envelope for paired Stage visual ownership.
Never commit result; use original source conversion output and MART receipts.
"""
import hashlib,struct

def write_visual_receipt(stage,scene,playfield,priorities,artifact_manifest,append_receipt):
    """The original Stage converter's actual append receipt, not runtime
    guesses from object names. Every input is the exact retained conversion."""
    blobs=(stage,scene,playfield,priorities,artifact_manifest)
    if any(not b or len(b)>0xffffffff for b in blobs):raise ValueError("empty source")
    if not append_receipt or len(append_receipt)>65535:raise ValueError("invalid append count")
    out=bytearray(struct.pack("<4sHHI",b"MVIS",1,0,len(append_receipt)))
    for b in blobs:out+=struct.pack("<I32s",len(b),hashlib.sha256(b).digest())
    seen=set();counts=[0,0,0];roles={"sprite":0,"anim":1,"object":2}
    for a in append_receipt:
        if hasattr(a,"_asdict"):a=a._asdict()
        role=roles[a["role"]];i=a["index"];ord=a["source_ordinal"];off=a["byte_offset"]
        guid=a["guid"];guid=bytes.fromhex(guid) if isinstance(guid,str) else guid
        if i!=counts[role] or ord in seen or ord<0 or ord>=len(append_receipt) or off<0 or off>=len(stage) or len(guid)!=16:
            raise ValueError("detached source appender")
        counts[role]+=1;seen.add(ord)
        out+=struct.pack("<IIII16s",role,i,ord,off,guid)
    return bytes(out)
