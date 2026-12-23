"""Private complete source-to-native Animator owner bundle.

Re-read actual original Animator2dData and its exact source texture extents;
repeat strict table/source verification and actual native host parser+
texture readback for each canonical native set. Receipt joins the decoded
source hash to actual native blob/sheet hashes, exact physical texture
metadata, original palette names and native row/variant association.
Generated output contains private resource artifacts, never commit it.
"""
import argparse,json,struct,subprocess,shutil,sys
from pathlib import Path
from marvel_attack_fx_bundle import sha,raw,text

def entries(doc):
    if "sets" in doc:return doc["sets"]
    if "set" in doc:return [doc["set"]]
    return [v for v in doc.values() if isinstance(v,dict) and "set_path" in v]
def emit(content,output,bundle,inputs,host_reader,stock_tools,typed_helpers,only=()):
    sys.path[:0]=[str(Path(typed_helpers).resolve()),str(Path(stock_tools).resolve())]
    from marvel_animator_original_inputs import complete_marvel_animator_inputs
    from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
    from marvel_animator_v4_native_readback import verify_marvel_v4_native
    from marvel_level01_native_decor_receipts import verify_native_decor_tables
    from xnb import load_texture
    content,output,bundle=map(lambda p:Path(p).resolve(),(content,output,bundle))
    output.mkdir(parents=True,exist_ok=False)
    if bundle.exists():raise ValueError("private bundle already exists")
    def extent(p):
        raw(p);a=load_texture(str(p));return a.shape[1],a.shape[0]
    rows={}
    for native_root,receipt in inputs:
        native_root=Path(native_root).resolve()
        for previous in entries(json.loads(Path(receipt).read_text())):
            path=previous["set_path"]
            if not path.startswith("anim/Animations/") or not path.endswith(".anm"):
                raise ValueError("noncanonical native resource")
            key=path[5:-4]
            if only and key not in only:continue
            native=(native_root/path).read_bytes()
            if sha(native).hex()!=previous["sha256"] or len(native)!=previous["bytes"]:raise ValueError("native prior artifact changed")
            version=struct.unpack_from("<H",native,4)[0]
            # TANM version is uint16 at offset 4 (verified by native parser).
            if version==4:
                source=complete_marvel_animator_inputs(content,key,extent)
                current=verify_marvel_v4_native(native_root,path,source)
            elif version==3:
                source=complete_stage01_decor_animator_inputs(content,key,extent)
                palette=extent(content/"Animations"/(source["originalPaletteKey"].replace("\\","/")+".zxnb")) if source["palette"] else None
                current=verify_native_decor_tables(native_root,path,source,palette,canonical_marvel=True)
            else:raise ValueError("unsupported native version")
            host=subprocess.check_output([str(host_reader),str(native_root),path],text=True)
            source_bytes=raw(content/(key+".zpbn"))
            palette_names=source.get("originalPaletteNames",source.get("paletteNames",[]))
            if palette_names is None:palette_names=[]
            palette_rows=current["palette_rows"]
            canonical_source=source["source"]
            if canonical_source!=key+".zpbn":raise ValueError("wrong exact source animator")
            row=dict(key=key,source_sha256=sha(source_bytes).hex(),palette_names=palette_names,
                     palette_rows=palette_rows,variants=current["variants"],native=current,host_readback=host)
            if key in rows:
                if row["source_sha256"]!=rows[key]["source_sha256"] or current["sha256"]!=rows[key]["native"]["sha256"]:
                    raise ValueError("duplicate incompatible source/native owner")
                continue
            rows[key]=row
            for file in [path]+[s["path"] for s in current["sheets"]]:
                dest=output/file;dest.parent.mkdir(parents=True,exist_ok=True)
                if dest.exists():raise ValueError("native key collision")
                shutil.copy2(native_root/file,dest)
            print("Verified canonical source/native resource",key,flush=True)
    if only and set(rows)!=set(only):raise ValueError("some requested source keys absent")
    out=b"MANB"+struct.pack("<II",1,len(rows))
    for key,r in rows.items():
        q=r["native"]
        out+=text(key)+bytes.fromhex(r["source_sha256"])+text(q["set_path"])+bytes.fromhex(q["sha256"])
        out+=struct.pack("<IIII",q["bytes"],r["palette_rows"],r["variants"],len(r["palette_names"]))
        for n in r["palette_names"]:
            b=n.encode("utf-8");out+=struct.pack("<I",len(b))+b
        out+=struct.pack("<I",len(q["sheets"]))
        for sheet in q["sheets"]:
            out+=text(sheet["path"])+bytes.fromhex(sheet["sha256"])
            out+=struct.pack("<IIIII",sheet["bytes"],sheet["width"],sheet["height"],sheet["format"],sheet["decoded_bytes"])
    bundle.write_bytes(out)
    bundle.with_suffix(".private.json").write_text(json.dumps(rows,indent=2)+"\n")
    print("Private exact Animator resource manifest",len(rows),len(out),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","private_output","private_bundle","host_reader","stock_tools","typed_helpers"):
        p.add_argument(k,type=Path)
    p.add_argument("--input",nargs=2,action="append",required=True,metavar=("NATIVE_ROOT","VERIFIED_RECEIPT"))
    p.add_argument("--only",action="append",default=[])
    a=p.parse_args();emit(a.content,a.private_output,a.private_bundle,a.input,a.host_reader,a.stock_tools,a.typed_helpers,a.only)
