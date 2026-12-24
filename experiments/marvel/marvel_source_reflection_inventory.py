#!/usr/bin/env python3
"""Ordinary static metadata-only original reflection preloader inventory.
Requires authorized original ParisEngine.dll and Game.exe; no executable
launch, protected mechanism, managed loader emulation or copied game code.
Binary manifest is private source-derived metadata, never committed."""
import argparse, hashlib, json, struct
from pathlib import Path
import dnfile
from dncil.cil.body.reader import read_method_body_from_bytes

def read_assembly(path):
    data=path.read_bytes()
    pe=dnfile.dnPE(str(path))
    types=pe.net.mdtables.TypeDef.rows
    ids={id(t):i+1 for i,t in enumerate(types)}
    mapping={}
    for t in types:
        name=(str(t.TypeNamespace),str(t.TypeName))
        # Top-level class references only. Nested class short names can
        # duplicate; no such ambiguities may appear in resolved ancestry.
        mapping.setdefault(name,[]).append(t)
    parents={id(r.NestedClass.row):r.EnclosingClass.row for r in pe.net.mdtables.NestedClass.rows}
    def full(t):
        q=str(t.TypeName)
        if id(t) in parents:return full(parents[id(t)])+'+'+q
        ns=str(t.TypeNamespace)
        return ns+'.'+q if ns else q
    return data,pe,types,ids,mapping,full

def method(pe,types,typ,name):
    tt=[t for t in types if str(t.TypeName)==typ]
    assert len(tt)==1
    mm=[m.row for m in tt[0].MethodList if str(m.row.Name)==name]
    assert len(mm)==1 and mm[0].Rva
    return read_method_body_from_bytes(pe.get_data(mm[0].Rva,65536)).instructions,mm[0]

def main():
    a=argparse.ArgumentParser(); a.add_argument('engine',type=Path);a.add_argument('game',type=Path);a.add_argument('out',type=Path);a.add_argument('receipt',type=Path);p=a.parse_args()
    asm=[read_assembly(p.engine),read_assembly(p.game)]
    engine=asm[0]
    code,raw=method(engine[1],engine[2],'ParisContentManager','get_RawDataMode')
    assert [i.opcode.name for i in code]==['ldc.i4.0','ret']
    code,_=method(engine[1],engine[2],'ParisObject','InitReflectionCache')
    assert code[0].opcode.name=='call' and code[1].opcode.name=='brfalse' and code[-1].opcode.name=='ret'
    assert engine[1].net.mdtables.MethodDef.rows[(code[0].operand.value&0xffffff)-1] is raw
    assert code[1].operand==code[-1].offset
    base=engine[4][('Paris.Engine','GameObject2d')];assert len(base)==1;base=base[0]
    memo={}
    def parent(ai,t):
        r=t.Extends.row if t.Extends else None
        if r is None:return None
        if id(r) in asm[ai][3]:return ai,r
        if r.__class__.__name__!='TypeRefRow':
            # Generic TypeSpec cannot be a subclass of nongeneric
            # GameObject2d unless its generic definition is a subclass;
            # inspect all such base specifications independently below.
            return None
        scope=r.ResolutionScope.row
        ref=str(getattr(scope,'Name',''))
        name=str(r.TypeNamespace),str(r.TypeName)
        if ref=='ParisEngine':
            xs=engine[4].get(name,[]);assert len(xs)==1,(ref,name)
            return 0,xs[0]
        if ref=='Game':
            xs=asm[1][4].get(name,[]);assert len(xs)==1,(ref,name)
            return 1,xs[0]
        if scope is not None and scope.__class__.__name__=='ModuleRow':
            xs=asm[ai][4].get(name,[]);assert len(xs)==1,(ref,name)
            return ai,xs[0]
        return None
    # Resolve generic TypeSpec inheritance definitions where present, rather
    # than treating every TypeSpec as unrelated to our source hierarchy.
    def compressed(b,i):
        v=b[i];i+=1
        if v<128:return v,i
        if v<192:return ((v&63)<<8)|b[i],i+1
        if v<224:return ((v&31)<<24)|(b[i]<<16)|(b[i+1]<<8)|b[i+2],i+3
        raise ValueError("invalid compressed metadata token")
    def resolved_parent(ai,t):
        r=t.Extends.row if t.Extends else None
        if r is not None and r.__class__.__name__=='TypeSpecRow':
            b=r.Signature.value
            if not b or b[0]!=0x15 or b[1] not in (0x11,0x12):return None
            coded,_=compressed(b,2);tag,idx=coded&3,coded>>2
            if tag==0:return ai,asm[ai][2][idx-1]
            if tag==1:
                rr=asm[ai][1].net.mdtables.TypeRef.rows[idx-1]
                name=(str(rr.TypeNamespace),str(rr.TypeName))
                scope=rr.ResolutionScope.row
                ref=str(getattr(scope,'Name',''))
                if ref in ('ParisEngine','Game'):
                    j=0 if ref=='ParisEngine' else 1;xs=asm[j][4].get(name,[])
                    assert len(xs)==1;(x,)=xs;return j,x
                if scope is not None and scope.__class__.__name__=='ModuleRow':
                    xs=asm[ai][4].get(name,[]);assert len(xs)==1
                    return ai,xs[0]
            return None
        return parent(ai,t)
    def derived(ai,t,active):
        k=(ai,id(t))
        if k in memo:return memo[k]
        if k in active:raise ValueError("metadata inheritance cycle")
        if ai==0 and t is base:return True
        q=resolved_parent(ai,t)
        v=bool(q and derived(*q,active|{k}));memo[k]=v;return v
    rows=[];counts=[]
    for ai,(data,pe,types,ids,mapping,full) in enumerate(asm):
        start=len(rows)
        for t in types:
            if not (ai==0 and t is base) and derived(ai,t,set()):
                row=(ai,ids[id(t)],full(t));rows.append(row)
        counts.append(len(rows)-start)
    assert counts[0]>0 and counts[1]>0 and len(rows)==sum(counts)
    assert len({(a,t) for a,t,_ in rows})==len(rows)
    shas=[hashlib.sha256(x[0]).digest() for x in asm]
    h=struct.pack('<4sHHIII32s32s',b'MPRF',1,84,len(rows),*counts,*shas)
    assert len(h)==84
    out=bytearray(h)
    for a,t,n in rows:
        b=n.encode('utf-8');assert b and len(b)<1024 and 0<t<1<<24 and b'\0' not in b
        out+=struct.pack('<BBHI',a,0,len(b),t)+b
    p.out.write_bytes(out)
    receipt=dict(source_assemblies=[dict(path=x.name,sha256=s.hex(),type_defs=len(y[2])) for x,s,y in zip((p.engine,p.game),shas,asm)],counts=counts,rows=len(rows),
         raw_data_mode=False,source_release_return_before_reflection=True,manifest_sha256=hashlib.sha256(out).hexdigest(),manifest_bytes=len(out))
    p.receipt.write_text(json.dumps(receipt,indent=2)+'\n')
    print(json.dumps(receipt))
if __name__=='__main__':main()
