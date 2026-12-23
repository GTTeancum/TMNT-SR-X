"""Combine actual original controller candidate family files and exact private
source/native texture identities. Native rendering selection is independent."""
import argparse,json,struct,hashlib,shutil
from pathlib import Path

def sha(b):return hashlib.sha256(b).digest()
def text(v):
    b=v.encode()
    if not 0<len(b)<256 or b"\0" in b:raise ValueError("invalid key")
    return struct.pack("<I",len(b))+b

def emit(content,output,manifest,receipts):
    if manifest.exists():raise ValueError("private destination already exists")
    output.mkdir(parents=True,exist_ok=False);allrows=[];seen=set()
    for receipt,native in receipts:
        for row in json.loads(receipt.read_text())["entries"]:
            source=row["source_key"];key=row["native_key"]
            if source in seen or key!="ui/"+source+".t3x":raise ValueError("noncanonical controller key")
            seen.add(source);src=(content/(source+".zxnb")).read_bytes();art=(native/key).read_bytes()
            if sha(src).hex()!=row["source_sha256"] or sha(art).hex()!=row["native_sha256"] or len(art)!=row["file_bytes"]:raise ValueError("private source/native asset changed")
            target=output/key;target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(native/key,target)
            # canonical authored source path retains Windows separators,
            # actual native artifact key retains native resolver slashes.
            allrows.append(text(source.replace("/","\\"))+sha(src)+text(key)+sha(art)+struct.pack("<IIIIIII",
                 row["source_width"],row["source_height"],row["width"],row["height"],row["format"],row["decoded_bytes"],row["file_bytes"]))
    out=b"MCBT"+struct.pack("<II",1,len(allrows))+b"".join(allrows)
    manifest.write_bytes(out)
    print("Private original controller source/native manifest",len(allrows),len(out),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","output","manifest"):p.add_argument(k,type=Path)
    p.add_argument("--family",nargs=2,type=Path,action="append",required=True);a=p.parse_args();emit(a.content,a.output,a.manifest,a.family)
