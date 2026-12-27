#!/usr/bin/env python3
"""Re-assemble/verify R94 opt-in Saving source-prefix input closure.

Accept only previously verified original source and private native provider
artifacts. No conversion, guest execution, full master, or later preload inputs.
"""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import shutil

INVENTORY_SHA = "72fe6035253e904dd5a17e7035cc213bcf47bc9909e93a0b33b6e5f7e2dcf495"

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("game", type=Path, help="authorized extracted original root")
    ap.add_argument("provider", type=Path, help="private asset-host provider root")
    ap.add_argument("disc", type=Path, help="private R94 source-prefix root")
    ap.add_argument("inventory", type=Path, help="adjacent private inventory JSON, not disc contents")
    ap.add_argument("--assemble", action="store_true", help="assemble to a new nonexistent root only")
    a=ap.parse_args()
    A=a.provider
    src=a.game/"Content"
    entries={}
    folded=set()
    def add(p,k,expected=None):
        assert p.is_file() and not p.is_symlink(),str(p)
        assert not k.startswith("/") and ".." not in PurePosixPath(k).parts and k.lower() not in folded,k
        h=sha(p)
        assert expected is None or h==expected,(p,h,expected)
        folded.add(k.lower())
        entries[k]=(p,{"bytes":p.stat().st_size,"sha256":h})
    def raw(k,expected=None):
        add(src/k,"Marvel/"+k,expected)
    def native_tree(root,n):
        fs=sorted(p for p in root.rglob("*") if p.is_file())
        assert len(fs)==n,(root,len(fs),n)
        for p in fs:
            add(p,"MarvelNative/"+p.relative_to(root).as_posix())
    raw("manifest.json","9673a7b827a1ea8ef41be62af268ad97c3183e6ee93b684ccc88da4719c31c00")
    add(A/"original-parisserializers-r99-private/ParisSerializers.dll","Marvel/ParisSerializers.dll","76bab2692f5ca125e24f7dc20a2edffc1edea9b479cf2aae9825e5cc98a644a4")
    assert sha(a.game/"ParisSerializers.dll")==entries["Marvel/ParisSerializers.dll"][1]["sha256"]
    for k in ["Global/EngineSettings.zpbn","Global/GameSettings.zpbn","Global/MenuSettings.zpbn","Global/InputActionSets.zpbn","InputActions/Menu.zpbn","InputActions/Player.zpbn","Global/RenderPriorities.zpbn","Menu/Project/SavingHUD.zpbn","Animations/Menu/Saving/Saving.zpbn","Animations/Menu/Saving/SavingTexture.zxnb"]:
        raw(k)
    B=A/"renderer-mbtx-r120-private"
    add(B/"ScopeBootTextures.mbtx","MarvelNative/manifest/OriginalBootTextures.mbtx","b152d947070b0480d107150996c7b0d1f30db658ef5c1c7192b04b84abae48fc")
    native_tree(B/"native",5)
    for k in ["Global/pixel","Global/Circle","Global/transparentpixel","HUD/ArrowLeft","HUD/ArrowRight"]:
        raw(k+".zxnb")
    B=A/"controller-r101-private"
    add(B/"ScopeController.mcbt","MarvelNative/manifest/ScopeController.mcbt","98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873")
    count=0
    for family in ["Windows","XboxOne","PS4","PS5","Switch"]:
        r=json.loads((B/(family+".json")).read_text())
        for e in r["entries"]:
            raw(e["source_key"]+".zxnb",e["source_sha256"])
            p=B/"native"/e["native_key"]
            assert p.stat().st_size==e["file_bytes"]
            add(p,"MarvelNative/"+e["native_key"],e["native_sha256"])
            count+=1
    assert count==285
    B=A/"renderer-effects-r102-private"
    add(B/"MarvelNative/manifest/OriginalEffects.msfx","MarvelNative/manifest/OriginalEffects.msfx","d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e")
    effects=sorted((B/"Marvel/Shaders").glob("*.fxb"))
    assert len(effects)==9
    for p in effects:
        assert sha(p)==sha(src/"Shaders"/p.name)
        add(p,"Marvel/Shaders/"+p.name)
    B=A/"menu-textures-r106-private"
    add(B/"ScopeMenu.mmtx","MarvelNative/manifest/ScopeMenu.mmtx","d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b")
    native_tree(B/"native",4)
    for k in ["Menu/Window/DarkNinePatch","Menu/Cursor/CursorNineSlice","Menu/Icons/Locked","Menu/Window/CountdownNinePatch"]:
        raw(k+".zxnb")
    add(A/"saving-r115-native-private.manb","MarvelNative/manifest/ScopeSaving.manb","61fffc636a991324598764ba3712e2813fe16543ffe1b2fd52ab3471a0d9428c")
    native_tree(A/"saving-r115-native-private",2)
    native_tree(A/"saving-r115-plain-native-private",1)
    for kind,folder,h in [("SpriteEffect","fna-sprite-effect-r108-private","ebed64c8f19e79ebc31148ee3ac8c32dca309e8e0145f698f7348e3741dd8c56"),("AlphaTestEffect","fna-alpha-test-r106-private","6db696511b0a5ae52be02cff9c902d28046adbcb7e6c156a09b7e3f630153a48")]:
        k="resources/FNA/"+kind+".fxb"
        add(A/folder/k,"MarvelNative/"+k,h)
    rows=[{"path":k,**entries[k][1]} for k in sorted(entries)]
    inventory=(json.dumps(rows,sort_keys=True,indent=2)+"\n").encode()
    assert hashlib.sha256(inventory).hexdigest()==INVENTORY_SHA,"Full exact source/derived closure changed"
    assert len(rows)==619 and sum(r["bytes"] for r in rows)==2016942
    for prefix,count,extent in [("Marvel/",315,800634),("MarvelNative/",304,1216308)]:
        selected=[r for r in rows if r["path"].startswith(prefix)]
        assert len(selected)==count and sum(r["bytes"] for r in selected)==extent
    assert a.disc.resolve() not in a.inventory.resolve().parents,"Private inventory must remain outside physical disc"
    if a.assemble:
        assert not a.disc.exists() and not a.inventory.exists(),"Never overwrite existing private package"
        for k,(p,r) in entries.items():
            q=a.disc/k
            q.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(p,q)
        a.inventory.write_bytes(inventory)
    assert a.inventory.read_bytes()==inventory
    assert {p.relative_to(a.disc).as_posix() for p in a.disc.rglob("*") if p.is_file()}==set(entries)
    for r in rows:
        p=a.disc/r["path"]
        assert not p.is_symlink() and p.stat().st_size==r["bytes"] and sha(p)==r["sha256"],r["path"]
    print("PASS exact R94 scoped source/native input 619 files 2016942B inventory SHA256",INVENTORY_SHA)
if __name__=="__main__":
    main()
