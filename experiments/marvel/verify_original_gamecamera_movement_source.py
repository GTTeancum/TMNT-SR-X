#!/usr/bin/env python3
"""Exact managed source IL anchors, no native camera/gameplay execution."""
import hashlib,sys
from pathlib import Path
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes
def source(p,h):
    b=Path(p).read_bytes();assert hashlib.sha256(b).hexdigest()==h
    return dnfile.dnPE(data=b)
def method(pe,i,name):
    m=pe.net.mdtables.MethodDef.rows[i-1];assert str(m.Name)==name
    return {x.offset:x for x in CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(m.Rva,65536))).instructions}
def tok(a,t,i):assert a.operand.value==(t<<24)|i
def name(pe,a,n):
    x=a.operand.value;assert str(pe.net.mdtables.tables[x>>24].rows[(x&0xffffff)-1].Name)==n
def main(g,e,f):
    g=source(g,'4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58')
    e=source(e,'ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805')
    f=source(f,'f5651d461c429f7632297f93889069ec6bf2c2ac426416b495492a7829ef1b55')
    m=method(e,12958,'ApplyCameraMovement')
    tok(m[0xd],6,12907);tok(m[0x13],6,12860)
    name(e,m[0x25],'_currentFollowOffset')
    tok(m[0x3f],6,12879);name(e,m[0x46],'get_Singleton');assert m[0x51].operand==97
    name(e,m[0x65],'_destPosition');assert m[0x75].operand==482
    name(e,m[0x8f],'Sign');tok(m[0x94],6,12927)
    assert m[0x1e7].opcode.name=='ldc.i4.2' and m[0x1e8].operand==62
    name(e,m[0xef],'_speed');name(e,m[0x124],'get_MaxSpeed')
    assert m[0x1c7].operand==1.0
    name(e,m[0x20c],'_followAdjustTimer');name(e,m[0x218],'get_FollowAdjustDelay')
    assert m[0x296].operand==-1.0
    assert m[0x2ac].operand==726;name(e,m[0x2df],'get_FollowMaxSpeed')
    assert m[0x3ce].opcode.name=='mul' and m[0x3cf].opcode.name=='sub'
    name(e,m[0x3e2],'_previousPosition')
    name(e,m[0x3ff],'get_IsEmpty');assert m[0x404].operand==1384
    tok(m[0x56a],6,9385)
    r=method(f,2017,'get_IsEmpty')
    assert [r[x].operand for x in (0x7,0xf,0x17)]==[35,35,35]
    assert r[0x1f].opcode.name=='ldc.i4.0' and r[0x20].opcode.name=='ceq'
    assert [x.opcode.name for x in method(e,13966,'GetValue').values()]==['ldc.i4.0','ret']
    p=method(e,12911,'set_Position')
    tok(p[0xd],6,9384);tok(p[0x1a],6,9384);tok(p[0x48],6,9384)
    assert p[0x86].operand==139
    tok(p[0x8c],6,12943);tok(p[0x94],6,9385)
    q=method(g,4126,'ClampPositionToBoundaries')
    name(g,q[0xf],'_cameraBlock');tok(q[0x21],6,4125)
    name(g,q[0x2a],'ClampPositionToBoundaries')
    b=method(g,4125,'ClampToCameraBlock')
    name(g,b[0x2e],'get_Offset');name(g,b[0x4e],'get_Offset')
    tok(b[0x66],6,702)
    c=method(e,12943,'ClampPositionToBoundaries')
    tok(c[0x2b],6,13059)
    name(e,c[0x9a],'get_Playfield');name(e,c[0x9f],'get_CollisionLayer')
    name(e,c[0xa6],'get_Size');name(e,c[0xac],'get_TileScale')
    assert c[0x130].operand==0.0
    o=method(e,9385,'set_Position')
    name(e,o[0x11],'_position');tok(o[0x18],6,9427)
    print('PASS exact original release GameCamera2d ApplyCameraMovement axes/follow/ForceReset/locked zone, source virtual Position/BeatEmUp block/base scene boundaries and Dirty setter, FNA source Rectangle.IsEmpty.')
if __name__=='__main__':
    if len(sys.argv)!=4:raise SystemExit('verify ORIGINAL_GAME ORIGINAL_PARISENGINE ORIGINAL_FNA')
    main(*sys.argv[1:])
