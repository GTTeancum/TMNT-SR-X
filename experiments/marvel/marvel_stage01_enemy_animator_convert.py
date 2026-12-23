"""Convert the five missing original canonical enemy animator sets for eager
Stage01 native scene bodies. Existing Beetle and BugFlyingRank01 output belongs
to the room art converter; never substitute it for a distinct source key.
Native binary output and receipts must be in a new private tree outside Git.
Host parse/decode is not a live actor or message-handler readiness assertion.
"""
import argparse,json,subprocess,sys,zlib
from pathlib import Path

KEYS=("Animations/Enemies/Bug/BugRank01",
      "Animations/Enemies/BugRanged/BugRangedRank01",
      "Animations/Enemies/BugShield/BugShieldRank01",
      "Animations/Enemies/SwarmerBiter/SwarmerBiter",
      "Animations/Enemies/BugCarrier/BugCarrier")

def convert(root,dest,receipt,host_reader,writer_tools,stock_tools,typed_helpers,*,keys=KEYS):
    for d in (stock_tools,writer_tools,typed_helpers):
        sys.path.insert(0,str(Path(d).resolve()))
    from pack_anims import pack_set
    from xnb import load_texture
    from marvel_animator_original_inputs import complete_marvel_animator_inputs
    from marvel_animator_v4_native_readback import verify_marvel_v4_native
    root,dest,receipt=map(lambda p:Path(p).resolve(),(root,dest,receipt))
    dest.mkdir(parents=True,exist_ok=False)
    if receipt.exists(): raise ValueError("receipt destination exists")
    def extent(path):
        s=zlib.decompressobj(-15); raw=s.decompress(Path(path).read_bytes(),128*1024*1024)
        if not raw or not s.eof or s.unused_data or s.unconsumed_tail:
            raise ValueError("incomplete exact original texture stream")
        a=load_texture(str(path));return a.shape[1],a.shape[0]
    rows={}
    for key in keys:
        doc=complete_marvel_animator_inputs(root,key,extent)
        native="anim/"+key+".anm"
        (dest/native).parent.mkdir(parents=True,exist_ok=True)
        pack_set(doc,str(root),str(dest),native,{},marvel_format=True)
        r=verify_marvel_v4_native(dest,native,doc)
        r.update(native_animdata_parse_verified=True,native_texture_decode_verified=True,
                 native_host_readback=subprocess.check_output([str(host_reader),str(dest),native],text=True))
        rows[key]=r
        print("Verified",key,flush=True)
    receipt.write_text(json.dumps(rows,indent=2)+"\n")
    return rows

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content_root","private_romfs","private_receipt","host_reader","writer_tools","stock_tools","typed_helpers"):
        p.add_argument(k,type=Path)
    a=p.parse_args()
    convert(a.content_root,a.private_romfs,a.private_receipt,a.host_reader,a.writer_tools,a.stock_tools,a.typed_helpers)
