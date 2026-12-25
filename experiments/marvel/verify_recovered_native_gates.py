#!/usr/bin/env python3
"""Fail-closed cold recovery receipt checks; reads source and private assets only."""
import argparse, hashlib,re,struct,zlib
from pathlib import Path

def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()

def require(value, what):
    if not value:
        raise SystemExit('REJECT: '+what)

def main():
    a=argparse.ArgumentParser()
    a.add_argument('--disc',type=Path,required=True)
    a.add_argument('--readback',type=Path,required=True)
    a.add_argument('--original-content',type=Path,required=True)
    a.add_argument('--stage',type=Path,required=True)
    a.add_argument('--class-main',type=Path,required=True)
    a.add_argument('--mpar-sha',required=True)
    a.add_argument('--maud-sha',required=True)
    p=a.parse_args()
    mpar=Path('MarvelNative/manifest/OriginalAudioParameters.mpar')
    maud=Path('MarvelNative/manifest/OriginalAudio.maud')
    for rel,want in ((mpar,p.mpar_sha),(maud,p.maud_sha)):
        d,r=p.disc/rel,p.readback/rel
        require(d.is_file() and r.is_file(),str(rel)+' exact existence')
        require(digest(d)==want==digest(r),str(rel)+' approved digest and packed readback')
    raw=(p.disc/mpar).read_bytes()
    require(len(raw)==228 and raw[:4]==b'MPAR' and struct.unpack_from('<II',raw,4)==(1,2), 'actual two-row MPAR extent/header')
    require(raw[12:44]==bytes.fromhex(p.maud_sha),'MPAR independent MAUD digest linkage')
    source=p.class_main.read_text()
    func=source.split('static bool boss_parameter_package(',1)
    require(len(func)==2,'actual selected guest boss_parameter_package source')
    match=re.search(r'static const uint8_t approved\[32\]=\{([^}]+)\}',func[1].split('static bool boss_parameter_registry',1)[0],re.S)
    require(match is not None,'independent compiled expected MPAR digest literal')
    wanted=bytes(int(x,16) for x in re.findall(r'0x[0-9a-fA-F]{2}',match.group(1)))
    require(wanted==bytes.fromhex(p.mpar_sha),'selected guest MPAR gate equals approved actual staged manifest')
    for filename in ('Event_CameraShakeLonger_LowerIntensity.zpbn','Event_CameraShake_Short.zpbn'):
        rel=Path('Cutscenes')/filename
        orig=p.original_content/rel; disc=p.disc/'Marvel'/rel; pack=p.readback/'Marvel'/rel
        require(all(x.is_file() for x in (orig,disc,pack)),str(rel)+' canonical original root paths')
        sha=digest(orig);require(digest(disc)==sha==digest(pack),str(rel)+' exact original packed readback')
        z=zlib.decompressobj(-15); decoded=z.decompress(orig.read_bytes()); decoded+=z.flush()
        require(z.eof and not z.unused_data and not z.unconsumed_tail and decoded,str(rel)+' strict raw DEFLATE EOF')
        print('PASS',str(rel),sha,len(decoded))
    dispatch=(p.stage/'experiments/marvel/marvel_stage01_live_actor_dispatch.c').read_text()
    place=dispatch.split('bool marvel_stage01_live_factory_construct(',1)
    require(len(place)==2,'actual live factory Construct source')
    guard=place[1].split('Scene *scene=',1)[0]
    require('!room->scene||' in guard and '(room->phase!=MARVEL_STAGE01_ROOM_STAGED&&room->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF))return fail(f);' in guard,'exact authenticated CLASS_PROOF or STAGED Construct guard')
    print('PASS MPAR/MAUD actual source identity+guest gate, both original root source paths, authenticated Construct guard')
if __name__=='__main__':main()
