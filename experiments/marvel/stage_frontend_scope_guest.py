#!/usr/bin/env python3
"""Stage exact user-owned original source and independently verified native scoped art.
Private output only. Never a release package, no firmware, protected access, save or consent.
The sole Xbox builder adds the XBE and generates the private XISO afterwards.
"""
import argparse
import hashlib
import json
import pathlib
import shutil
import struct
import zlib

SHA_ART = {
    "map": ("frontend-panel-exact-private.manb", "native-frontend-panel-exact-private-v1",
            "d91773d5e1e8102473f1c0f390610839726099a7974ffd7ce1bb3e48d2283999", 18),
    "hero": ("frontend-all-exact-master-private.manb", "native-frontend-all-exact-master-private-v1",
             "beb54e6b5d6c0d072e4b6bf4af597eeee01f284a9d0189e1f944b4d3ca9544c8", 46),
}
FONTS = (
    ("NutshellNews", "364d02242c23cb990a27ec3bf4e075af7894a5db4e009f3e0cc674996c09bc9a"),
    ("HUDNumbers", "1a9e5de16d14f879d49e5de3beb422baefc968e106b97d1685402137e21cb7ff"),
    ("AverageJoe", "b09a27ce412dd7f018bd2530f644914a4c02253cd363483cf822e07b4a2b81a2"),
    ("Groundhog", "d3728e72fb6ee8537cf59d0736b4874ac7a1d18bf314764c421abf57a6a16941"),
    ("PommeTilt", "b09bb4aa3a801928a2f085bdd78ed897ac9509f48ef7a0121c3e6356196a84b7"),
    ("PommeTiltThin", "6cfefe076e58c72d3d41498d9ebd2d3d02de0839ede7fa63709580479e981281"),
    ("Rivet", "f20bc679528e2e4eb28c3d035e603477247cd65a3aee16040ccdacce5b188acb"),
    ("Virtue", "bc3e5a4b41f3e0cc087d9a2a15b5e6484b127370108fca2960885bdec621dbdf"),
)
LANG = ("English","French","Japanese","German","Chinese","Spanish","SpanishLATAM","Italian","PortugueseBR","Korean","ChineseTrad","Russian","Ukranian")
TEXTURES = (
    ("controller-all-private.mcbt","native-controller-all-private-v1","ScopeController.mcbt",
     "98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873",b"MCBT",285),
    ("menu-textures-private.mmtx","native-menu-textures-private-v1","ScopeMenu.mmtx",
     "d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b",b"MMTX",4),
)

def digest(b):
    return hashlib.sha256(b).hexdigest()

def require(x, why):
    if not x:
        raise ValueError(why)

def exact_path(root, name):
    pieces = name.replace("\\", "/").split("/")
    require(pieces and all(p not in ("", ".", "..") and ":" not in p for p in pieces), f"unsafe exact key {name!r}")
    p = root.joinpath(*pieces)
    require(p.is_relative_to(root) and p.resolve().is_relative_to(root.resolve()), f"escaped root {name!r}")
    return p

class Reader:
    def __init__(self, data):
        self.b, self.at = data, 0
    def take(self,n):
        require(0 <= n <= len(self.b)-self.at,"bounded manifest")
        b=self.b[self.at:self.at+n]; self.at+=n; return b
    def u32(self):
        return struct.unpack("<I", self.take(4))[0]
    def text(self, empty=False):
        n=self.u32(); require((empty or n>0) and n<4096,"bounded text")
        text=self.take(n); require(b"\0" not in text,"nul text"); return text.decode("utf-8")
    def sha(self):
        return self.take(32).hex()
    def end(self):
        require(self.at==len(self.b),"manifest trailing bytes")
    def header(self,m):
        require(self.take(4)==m and self.u32()==1,"manifest magic/version")
        return self.u32()

class Stage:
    def __init__(self, source, receipts, out):
        self.source,self.receipts,self.out = source,receipts,out
        self.counts={"original":0,"native":0,"manifests":0}
        self.paths={}
    def copy(self, p, target, expected=None, decoded=False, extent=None):
        require(p.is_file() and not p.is_symlink(),f"missing exact file {p}")
        raw=p.read_bytes()
        require(extent is None or len(raw)==extent,f"extent mismatch {p}")
        if expected is not None:
            data=raw
            if decoded:
                d=zlib.decompressobj(-15); data=d.decompress(raw)+d.flush()
                require(d.eof and not d.unused_data and not d.unconsumed_tail,f"raw deflate EOF {p}")
            require(digest(data)==expected,f"source/native SHA mismatch {p}")
        key=target.relative_to(self.out).as_posix()
        require(target.resolve().is_relative_to(self.out.resolve()),"destination escaped")
        if target.exists():
            require(target.is_file() and not target.is_symlink() and digest(target.read_bytes())==digest(raw),f"conflicting staged file {key}")
        else:
            target.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(p,target)
        if key not in self.paths:
            self.paths[key]={"bytes":len(raw),"sha256":digest(raw)}
            k="original" if key.startswith("Marvel/") else ("manifests" if key.startswith("MarvelNative/manifest/") else "native")
            self.counts[k]+=1
        return raw
    def original(self,key,ext,sha=None):
        path=key.replace("\\","/")+ext
        return self.copy(exact_path(self.source,path),exact_path(self.out/"Marvel",path),sha,decoded=ext==".zpbn")
    def native(self,root,key,sha,size):
        return self.copy(exact_path(root,key),exact_path(self.out/"MarvelNative",key),sha,extent=size)
    def manifest(self,name,staged,sha):
        return Reader(self.copy(exact_path(self.receipts,name),exact_path(self.out/"MarvelNative","manifest/"+staged),sha))
    def anim(self,mode):
        fn,root,sha,count=SHA_ART[mode]; r=self.manifest(fn,"FrontendAssets.manb",sha)
        require(r.header(b"MANB")==count,"source art count")
        native=self.receipts/root
        seen=set()
        for _ in range(count):
            source=r.text(); require(source not in seen and source.startswith("Animations/"),"source Animator key"); seen.add(source)
            self.original(source,".zpbn",r.sha())
            key=r.text(); sha=r.sha(); extent=r.u32()
            require(key=="anim/"+source+".anm" and extent>0,"native Animator key")
            self.native(native,key,sha,extent)
            rows,variants,palette_names=r.u32(),r.u32(),r.u32()
            require(rows<=65535 and 0<variants<=65535 and palette_names<=4096,"palette count")
            for _ in range(palette_names):r.text(True)
            sheets=r.u32(); require(0<sheets<=256,"sheet count")
            for i in range(sheets):
                sheet=r.text(); sha=r.sha(); extent=r.u32(); w,h,fmt,pixels=(r.u32() for _ in range(4))
                require(sheet==key[:-4]+f"_{i}.t3x" and w>0 and h>0 and pixels>0,"sheet identity")
                self.native(native,sheet,sha,extent)
        r.end()
    def fonts(self):
        for label,sha in FONTS:
            lo=label.lower(); r=self.manifest(f"font-{lo}-private.mfnb",f"ScopeFont{label}.mfnb",sha)
            pages=r.header(b"MFNB"); require(0<pages<=64,"font pages")
            self.original("Global/Fonts",".zpbn",r.sha())
            key=r.text(); require(key.replace("\\","/")==f"Fonts/{label}Settings","font source key")
            self.original(key,".zpbn",r.sha())
            glyphs,tile_size,font_size,space=(r.u32() for _ in range(4))
            require(glyphs>0 and tile_size==512,"font geometry")
            root=self.receipts/f"native-font-{lo}-private-v1"
            for i in range(pages):
                page=r.text(); self.original(page,".zxnb",r.sha())
                ident,w,h,count=(r.u32() for _ in range(4))
                require(ident==i and w>0 and h>0 and count==(w+511)//512*((h+511)//512),"font source page")
                for _ in range(count):
                    key=r.text(); sha=r.sha(); x,y,sw,sh,tw,th,fmt,decoded,file_size=(r.u32() for _ in range(9))
                    require(tw==th==512 and sw>0 and sh>0 and decoded==512*512*4,"font native tile")
                    self.native(root,key,sha,file_size)
            r.end()
    def textures(self):
        for name,root,staged,sha,magic,count in TEXTURES:
            r=self.manifest(name,staged,sha); require(r.header(magic)==count,"texture count")
            for _ in range(count):
                source=r.text(); self.original(source,".zxnb",r.sha())
                native=r.text(); sha=r.sha(); w,h,nw,nh,fmt,decoded,extent=(r.u32() for _ in range(7))
                require(w>0 and h>0 and nw>=w and nh>=h and decoded==nw*nh*4,"texture geometry")
                self.native(self.receipts/root,native,sha,extent)
            r.end()
    def scope(self,mode):
        for key in ("Global/EngineSettings","Global/GameSettings","Global/RenderPriorities","Stages/StageData",
                    "Menu/Project/MissionSelect","Menu/Project/CharacterSelect","Menu/Project/CharacterSelectPanel",
                    "Global/InputActionSets","InputActions/Menu","InputActions/Player"):
            self.original(key,".zpbn")
        characters=list((self.source/"Characters").iterdir())
        require(len(characters)==15 and all(p.is_file() and not p.is_symlink() and p.suffix==".zpbn" for p in characters),"actual flat 15 CharacterInfo source directory")
        for p in characters:self.original("Characters/"+p.stem,".zpbn")
        for name in LANG:self.original("Global/Loc/"+name,".zpbn")
        self.original("Global/pixel",".zxnb")
        self.anim(mode);self.fonts()
        if mode=="hero":self.textures()

def main():
    p=argparse.ArgumentParser()
    p.add_argument("mode",choices=tuple(SHA_ART))
    p.add_argument("--original",type=pathlib.Path,required=True)
    p.add_argument("--receipts",type=pathlib.Path,required=True)
    p.add_argument("--private-output",type=pathlib.Path,required=True)
    a=p.parse_args()
    roots=[x.resolve() for x in (a.original,a.receipts,a.private_output)]
    require(not roots[2].is_relative_to(roots[0]) and not roots[2].is_relative_to(roots[1]),"private output must be separate from original/receipts")
    out=roots[2];out.mkdir(parents=True,exist_ok=True)
    s=Stage(*roots);s.scope(a.mode)
    receipt={"scope":a.mode,"counts":s.counts,"total_bytes":sum(v["bytes"] for v in s.paths.values()),"files":s.paths}
    # Receipt is private, placed outside XISO payload by caller unless
    # explicitly copied; only source script belongs to source repo.
    (out.parent/(out.name+"-private-receipt.json")).write_text(json.dumps(receipt,indent=2)+"\n")
    print(json.dumps({k:v for k,v in receipt.items() if k!="files"},indent=2))
if __name__=="__main__":main()
