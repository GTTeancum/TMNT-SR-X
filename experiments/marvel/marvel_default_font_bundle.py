"""Private exact native default-font bundle from fully verified original
glyph/page/slice converter. Keep generated receipt and assets private."""
import argparse,json,struct
from pathlib import Path
from marvel_attack_fx_bundle import text,sha,raw

def emit(content,native,receipt,output):
    root,native=Path(content),Path(native);r=json.loads(Path(receipt).read_text())
    fl=raw(root/"Global/Fonts.zpbn")
    fontkey=r["source_font_key"];font=raw(root/(fontkey.replace("\\","/")+".zpbn"))
    if sha(fl).hex()!=r["source_font_list_sha256"] or sha(font).hex()!=r["source_font_decoded_sha256"]:
        raise ValueError("original typed font input changed")
    out=b"MFNB"+struct.pack("<II",1,len(r["pages"]))+sha(fl)+text(fontkey)+sha(font)
    out+=struct.pack("<IIII",r["glyph_count"],r["slice_size"],r["size"],r["space"])
    for page in r["pages"]:
        key=page["source_key"];source=(root/(key+".zxnb")).read_bytes()
        if sha(source).hex()!=page["source_sha256"]:raise ValueError("original physical font page changed")
        out+=text(key)+sha(source)+struct.pack("<IIII",page["page"],page["width"],page["height"],len(page["slices"]))
        for s in page["slices"]:
            tex=(native/s["key"]).read_bytes()
            if len(tex)!=s["bytes"] or sha(tex).hex()!=s["sha256"]:raise ValueError("verified native tile changed")
            out+=text(s["key"])+sha(tex)+struct.pack("<IIIIIIIII",s["x"],s["y"],s["source_width"],s["source_height"],s["width"],s["height"],s["format"],s["decoded_bytes"],s["bytes"])
    if Path(output).exists():raise ValueError("private destination exists")
    Path(output).write_bytes(out);print("Private exact default font receipt",len(out),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","native","verified_receipt","private_output"):p.add_argument(k,type=Path)
    a=p.parse_args();emit(a.content,a.native,a.verified_receipt,a.private_output)
