#!/usr/bin/env python3
"""Regenerate ordered original Player state delegate source names from user-owned Game.exe.
Requires dnfile and dncil; no asset data written. Verifies exact known classes/shape.
Output C initializer. Native state behavior is separate, never implied by delegate inventory.
"""
import sys
import dnfile
from dncil.cil.body.reader import read_method_body_from_bytes
P=dnfile.dnPE(sys.argv[1]); T=P.net.mdtables
types={str(t.TypeName):t for t in T.TypeDef.rows}
methods={id(m.row):(str(t.TypeName),str(m.row.Name),m.row) for t in T.TypeDef.rows for m in t.MethodList}
names=[('Nova','Nova',41,8,'BASE'),('Spiderman','Spiderman',46,10,'WEB'),('BetaRayBill','BetaRayBill',41,8,'HAMMER'),('BlackPanther','BlackPanther',42,8,'BASE'),('CaptainAmerica','CaptainAmerica',42,8,'BASE'),('CosmicGhostRider','CosmicGhostRider',46,8,'CHAIN'),('Ironman','Ironman',41,8,'BASE'),('Phoenix','Phoenix',42,8,'BASE'),('PhylaVell','PhylaVell',43,8,'BASE'),('RocketRacoon','Rocket',41,8,'ROCKET'),('SheHulk','SheHulk',41,8,'BASE'),('SilverSurfer','SilverSurfer',43,8,'SURF'),('Storm','Storm',41,8,'BASE'),('Venom','Venom',46,10,'WEB'),('Wolverine','Wolverine',44,8,'BASE')]
def chain(n):
 out=[]
 while n in types:
  out.append(n); n=str(getattr(types[n].Extends.row,'TypeName',''))
 return out
def meth(cls,name):
 rows=[i.row for i in types[cls].MethodList if str(i.row.Name)==name]
 if len(rows)>1: raise ValueError((cls,name,len(rows)))
 return rows[0] if rows else None
def body(m):return read_method_body_from_bytes(P.get_data(m.Rva,65536)).instructions
def resolve_token(i):
 v=i.operand.value; k=v>>24;n=(v&0xffffff)-1
 if k==6:return methods[id(T.MethodDef.rows[n])]
 if k==10:
  r=T.MemberRef.rows[n];return str(r.Class.row.TypeName),str(r.Name),r
 raise ValueError(hex(v))
def registrations(cls):
 m=meth(cls,'AddStates'); out=[]
 if not m: return out
 pending=None
 for i in body(m):
  op=i.opcode.name
  if op in ('ldftn','ldvirtftn'):
   assert pending is None
   a,b,method=resolve_token(i);pending=(a,b,op=='ldvirtftn',method)
  elif pending and op=='callvirt':
   # FSM.AddState exact MethodDef, State.ctor between delegate and append
   called=resolve_token(i)
   assert called[:2]==('FSM','AddState'),called
   out.append(pending);pending=None
 assert pending is None
 return out
def virtual_resolve(cls,decl,method):
 for n in chain(cls):
  c=meth(n,method)
  if c:
   if n==decl: return n+'.'+method
   if c.Flags.mdVirtual and not c.Flags.mdNewSlot:return n+'.'+method
 return decl+'.'+method
def lit(s):return '"'+s+'"'
for cls,filename,count,buffers,kind in names:
 c=chain(cls); assert c[1] in ('Player','WebUsingPlayer')
 rs=[]
 for p in reversed(c[:c.index('Player')+1]):rs+=registrations(p)
 assert len(rs)==count,(cls,len(rs),count)
 assert (c[1]=='WebUsingPlayer')==(buffers==10)
 # Direct virtual get_ActionBackBufferCount exact literal source
 base='WebUsingPlayer' if buffers==10 else 'Player'
 getter=meth(base,'get_ActionBackBufferCount');v=[i for i in body(getter) if i.opcode.name.startswith('ldc.i4')]
 assert len(v)==1
 op=v[0].opcode.name
 val=int(v[0].operand) if op=='ldc.i4.s' else int(op.split('.')[-1])
 assert val==buffers,(cls,val,buffers)
 print('static const MarvelNativeHeroStateSpec states_'+cls+'[]={')
 for d,n,virtual,m in rs:
  actual=virtual_resolve(cls,d,n) if virtual else d+'.'+n
  print('    {'+lit(d+'.'+n)+','+lit(actual)+','+('true' if virtual else 'false')+'},')
 print('};')
print('static const MarvelNativeHeroClassSpec specs[]={')
for cls,filename,count,buffers,kind in names:
 print(f'    {{MARVEL_NATIVE_HERO_{filename.upper()},"{cls}","Player\\\\{filename}",states_{cls},{count},{buffers},MARVEL_NATIVE_HERO_INIT_{kind}}},')
print('};')
