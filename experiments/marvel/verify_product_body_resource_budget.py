"""Actual native compiled i386 layout + exact source master geometry budget.
Logical lower bounds only: no physical free guest pages or body Init claim.
"""
import argparse,hashlib,json,struct,subprocess,zlib
from pathlib import Path

def sha(b):return hashlib.sha256(b).hexdigest()

def read_layout(path,objdump):
    lines=subprocess.check_output([objdump,'-s','-j','.rdata',str(path)],text=True).splitlines()
    raw=b''
    for line in lines:
        p=line.split()
        if not p or len(p[0])!=4:continue
        try:int(p[0],16)
        except ValueError:continue
        for word in p[1:5]:
            if len(word)!=8:break
            try:raw+=bytes.fromhex(word)
            except ValueError:break
    v=struct.unpack('<24I',raw)
    return v

def budget(a):
    layout=read_layout(a.layout,a.objdump)
    (owner,slot,field,draw,asset,sheet,expected,ptr,tex,rocket,pfx,hit,proj,*_)=layout
    animator_record,particle_runtime,newspaper_owner=layout[-3:]
    assert ptr==4 and field and slot and pfx
    rows=json.loads(a.receipt.read_text());assert len(rows) in (95,96,99)
    primary=[k for k in rows if k.startswith('Animations/Players/') and len(k.split('/'))==4];assert len(primary)==15
    aux=['Animations/HUD/Special/Special','Animations/HUD/Players/Players','Animations/FX/Swap/Swap','Animations/Shadow/Shadow',
         'Animations/Players/CosmicGhostRider/ChainPull/ChainPull','Animations/Players/Spiderman/WebPull/WebPull','Animations/Players/Venom/WebPull/WebPull']
    strict=['Animations/Players/Rocket/Rocket/Rocket','Animations/FX/Fumes/Fumes','Animations/Dummy/Dummy','Animations/FX/Hit/Hit','Animations/Particles/Explosions/Explosions','Animations/Particles/Electric/Electric','Animations/Particles/Flames/Flames','Animations/Particles/Hitspark/Hitspark']
    assert not set(primary)&set(aux) and not set(primary)&set(strict) and not set(aux)&set(strict)
    master=len(rows)*asset
    for k,r in rows.items():
        src=a.original/(k+'.zpbn');z=zlib.decompressobj(-15);b=z.decompress(src.read_bytes())+z.flush()
        assert z.eof and not z.unused_data and not z.unconsumed_tail and sha(b)==r['source_sha256']
        n=r['native'];v=(a.native/n['set_path']).read_bytes();assert len(v)==n['bytes'] and sha(v)==n['sha256']
        master+=len(k.encode())+1+len(n['set_path'].encode())+1+sum(ptr+len(x.encode())+1 for x in r['palette_names'])
        for t in n['sheets']:
            q=(a.native/t['path']).read_bytes();assert len(q)==t['bytes'] and sha(q)==t['sha256']
            master+=sheet+expected+len(t['path'].encode())+1
    def geometry(keys):
        anm=texture=metadata=source=0
        for k in keys:
            r=rows[k];n=r['native'];anm+=n['bytes'];texture+=sum(t['decoded_bytes'] for t in n['sheets']);
            metadata+=len(n['sheets'])*(tex+1+4+(1 if r['palette_rows'] else 0))+8*(len(n['clip_names'])+max(1,len(r['palette_names'])))
            source+=len(zlib.decompress((a.original/(k+'.zpbn')).read_bytes(),-15))
        return anm,texture,metadata,source
    print('Native i386 actual layout: owner',owner,'slot',slot,'typed field',field,'selected view',draw,'master row',asset,'particle FX body',pfx)
    owner_bytes=owner+15*slot+a.source_fields*field
    print('15 source template owner slots+actual',a.source_fields,'typed fields',owner_bytes,'B; actual selected view allocation per used template',8*draw,'B')
    print(len(rows),'source native master receipt allocations (rows/keys/palette labels/sheet metadata)',master,'B')
    print('Source frontend animator records',len(rows)*animator_record,'B, actual compiled per-record',animator_record,'B; native ParticleRuntimeOwner',particle_runtime,'B (includes SpawnBin5), NewspaperOwner',newspaper_owner,'B (includes 5 source members)')
    for name,keys in [('15 primaries',primary),('7 shared aux',aux),('8 small strict global',strict)]:
        x=geometry(keys);print(name,'ANM,all texture,loaded metadata,borrowed source',*x)
    p=geometry(primary);q=geometry(aux);r=geometry(strict)
    minimum=owner_bytes+master+p[0]+p[2]+p[3]+q[0]+q[2]+q[3]+r[0]+r[1]+r[2]+r[3]+rocket+hit+96*(pfx+ptr)+len(rows)*animator_record
    print('Logical source owner/native metadata+small strict global art/96 expected physical Rocket+Hit ParticleFX storage',minimum,'B (excludes 60 Player class bodies, global font/Loc/other allocations)')
    names=[k.split('/')[2] for k in primary]
    body_source=sum(len(zlib.decompress((a.original/'Actor2d/Player'/(name+'.zpbn')).read_bytes(),-15)) for name in names)
    ci_source=sum(len(zlib.decompress((a.original/'Characters'/(name+'.zpbn')).read_bytes(),-15)) for name in names)
    print('Five SpawnBin physical bodies fixed struct storage',5*(pfx+ptr),'B (included in actual ParticleRuntimeOwner; not in above sum)')
    print('Actual retained original body payload',body_source,'B; independent CharacterInfo source',ci_source,'B')
    print('Never eager all primary hero textures',p[1],'B; authentic source pool min4×15 physical bodies independently required.')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('original','native','receipt','layout'):p.add_argument(n,type=Path)
    p.add_argument('--objdump',default='llvm-objdump');p.add_argument('--source-fields',type=int,required=True)
    budget(p.parse_args())
