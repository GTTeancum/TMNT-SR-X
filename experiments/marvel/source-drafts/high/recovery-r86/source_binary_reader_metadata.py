#!/usr/bin/env python3
"""Emit source-derived type/IL identity rows, never original DLL bytes."""
import hashlib
import pathlib
import sys
import dnfile
from dncil.cil.body.reader import read_method_body_from_bytes
root=pathlib.Path(sys.argv[1]); output=pathlib.Path(sys.argv[2])
def digest(p): return hashlib.sha256(p.read_bytes()).hexdigest()
assert digest(root/'ParisSerializers.dll')=='76bab2692f5ca125e24f7dc20a2edffc1edea9b479cf2aae9825e5cc98a644a4'
p=dnfile.dnPE(str(root/'ParisSerializers.dll'))
types=p.net.mdtables.TypeDef.rows
assert digest(root/'Game.exe')=='4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58'
assert digest(root/'ParisEngine.dll')=='ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805'
maps={}
for a in ('Game','ParisEngine'):
 q=dnfile.dnPE(str(root/(a+('.exe' if a=='Game' else '.dll'))))
 maps[a]={(str(t.TypeNamespace),str(t.TypeName)):i for i,t in enumerate(q.net.mdtables.TypeDef.rows,1)}
def body(m): return read_method_body_from_bytes(p.get_data(m.row.Rva,4096)).instructions
assert len(types)==403
skipped={1:'<Module>',2:'EmbeddedAttribute',3:'RefSafetyRulesAttribute',186:'DerivedAttackIDReadWriter`1'}
rows=[]; linked=set(); ctor_by_token={}
for i,t in enumerate(types,1):
 n=str(t.TypeName)
 if i in skipped:
  assert skipped[i]==n
  continue
 assert str(t.TypeNamespace)=='ParisSerializer' and '`' not in n
 ct=[m for m in t.MethodList if str(m.row.Name)=='.ctor']; lc=[m for m in t.MethodList if str(m.row.Name)=='LinkedClass']
 assert len(ct)==len(lc)==1
 cb=body(ct[0]); lb=body(lc[0])
 assert [x.mnemonic for x in cb]==['ldarg.0','call','nop','ret']
 assert [x.mnemonic for x in lb]==['nop','ldtoken','call','callvirt','stloc.0','br.s','ldloc.0','ret']
 assert lb[2].operand.value==0x0a000007 and lb[3].operand.value==0x0a000008
 tok=cb[1].operand.value
 e=t.Extends.row
 if tok>>24==6:
  assert tok&0xffffff in [m.row_index for m in e.MethodList if str(m.row.Name)=='.ctor']
 else:
  assert tok==0x0a00078a and str(e.TypeName)=='BinaryReadWriter' and str(e.TypeNamespace)=='Paris.Engine.BinaryContent'
 ctor_by_token[ct[0].row_index]=tok
 l=lb[1].operand.value;assert l>>24==1
 ref=p.net.mdtables.TypeRef.rows[(l&0xffffff)-1]
 asm=str(ref.ResolutionScope.row.Name); k=str(ref.TypeNamespace), str(ref.TypeName)
 resolved=maps[asm][k];assert (asm,resolved) not in linked
 linked.add((asm,resolved))
 rows.append((i,ct[0].row_index,lc[0].row_index,tok,l,1 if asm=='Game' else 2,resolved,n))
assert len(rows)==399 and len(linked)==399
assert sum(r[5]==1 for r in rows)==204
for _,ctor,*_ in rows:
 seen=set(); nxt=ctor_by_token[ctor]
 while nxt>>24==6:
  assert nxt not in seen;seen.add(nxt);nxt=ctor_by_token[nxt&0xffffff]
 assert nxt==0x0a00078a
lines=['/* Source-derived TypeDef/MethodDef/TypeRef identities, not serialized asset bytes. */']
for i,c,l,b,t,a,r,n in rows:
 lines.append(f'{{{i},{c},{l},0x{b:08x}u,0x{t:08x}u,{a},{r},"ParisSerializer.{n}"}},')
output.write_text('\n'.join(lines)+'\n')
print(f'PASS TypeDefs403, eligible{len(rows)}, Game204, ParisEngine195, skip open generic1, all399 exact ctor/LinkedClass IL and linked TypeDef identity')
