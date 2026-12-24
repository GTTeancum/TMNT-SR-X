"""Independently requalify exact version-mixed v3/v4 original/native root.
Does not infer resource class ownership or live gameplay from files.
Generated receipt stays private. No duplicate canonical asset aliases.
"""
import argparse,json,struct,subprocess,sys
from pathlib import Path
def verify(content,root,output,reader,tools):
    sys.path.insert(0,str(tools))
    from xnb import load_texture
    from marvel_animator_original_inputs import complete_marvel_animator_inputs
    from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
    from marvel_animator_v4_native_readback import verify_marvel_v4_native
    from marvel_level01_native_decor_receipts import verify_native_decor_tables
    if output.exists():raise ValueError("private receipt destination exists")
    def extent(p):
        a=load_texture(str(p));return a.shape[1],a.shape[0]
    rows={};expected=set()
    for p in sorted(root.rglob("*.anm")):
        rel=p.relative_to(root).as_posix()
        if not rel.startswith("anim/Animations/") or p.is_symlink():raise ValueError("noncanonical native Animator asset")
        key=rel[5:-4];raw=p.read_bytes();version=struct.unpack_from("<H",raw,4)[0]
        if version==4:
            source=complete_marvel_animator_inputs(content,key,extent)
            q=verify_marvel_v4_native(root,rel,source)
        elif version==3:
            source=complete_stage01_decor_animator_inputs(content,key,extent)
            palette=extent(content/"Animations"/(source["originalPaletteKey"].replace("\\","/")+".zxnb")) if source["palette"] else None
            q=verify_native_decor_tables(root,rel,source,palette,canonical_marvel=True)
        else:raise ValueError("unsupported native version")
        if key in rows:raise ValueError("duplicate original key")
        q.update(native_animdata_parse_verified=True,native_texture_decode_verified=True,
                 native_host_readback=subprocess.check_output([str(reader),str(root),rel],text=True))
        rows[key]=q;expected.add(rel);expected.update(s["path"] for s in q["sheets"])
    actual={p.relative_to(root).as_posix() for p in root.rglob("*") if p.is_file()}
    if actual!=expected:raise ValueError("native root has unapproved/missing physical files")
    output.write_text(json.dumps(rows,indent=2)+"\n")
    print("Exact mixed original/native root",len(rows),"sets",len(expected),"files")
if __name__=="__main__":
 p=argparse.ArgumentParser(description=__doc__)
 for n in ("content","root","output","reader","tools"):p.add_argument(n,type=Path)
 a=p.parse_args();verify(a.content,a.root,a.output,a.reader,a.tools)
