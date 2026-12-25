#!/usr/bin/env python3
"""Original release managed source anchors for GetSpawnPosition, no actor creation."""
import hashlib,sys
from pathlib import Path
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes
def load(path,digest):
    data=Path(path).read_bytes();assert hashlib.sha256(data).hexdigest()==digest
    return dnfile.dnPE(data=data)
def body(p,i,name):
    m=p.net.mdtables.MethodDef.rows[i-1];assert str(m.Name)==name
    return {a.offset:a for a in CilMethodBody(CilMethodBodyReaderBytes(p.get_data(m.Rva,65536))).instructions}
def tok(a,t,i):assert a.operand.value==(t<<24)|i
def name(p,a,n):
    x=a.operand.value;assert str(p.net.mdtables.tables[x>>24].rows[(x&0xffffff)-1].Name)==n
def main(game,engine,fna):
    g=load(game,'4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58')
    e=load(engine,'ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805')
    f=load(fna,'f5651d461c429f7632297f93889069ec6bf2c2ac426416b495492a7829ef1b55')
    s=body(e,13180,'GetSpawnPosition')
    name(e,s[0xc],'get_ForcedSpawnPos');name(e,s[0x1e],'get_SceneID');assert s[0x23].operand==43 and s[0x2a].opcode.name=='ret'
    tok(s[0x2c],43,968);name(e,s[0x43],'GetScreenZone');name(e,s[0x67],'get_PlayerIndex')
    assert s[0x6d].operand==115 and s[0x71].operand==154
    name(e,s[0x89],'Contains')
    name(e,s[0xbd],'get_Players');name(e,s[0xc2],'get_Values')
    name(e,s[0xf8],'get_Active');name(e,s[0x101],'get_IsActivePlayerObject')
    name(e,s[0x155],'get_CollisionLayer');name(e,s[0x15a],'get_TileScale')
    name(e,s[0x168],'get_CenterPos');name(e,s[0x17a],'get_CenterPos')
    name(e,s[0x194],'Height');name(e,s[0x1b8],'GetPlayfieldFlagAtPos')
    name(e,s[0x1be],'get_AllowSpawningOverPits')
    assert s[0x1c5].operand==256 and s[0x1cc].operand==768
    assert s[0x1e8].operand==16. and s[0x209].operand==-16.
    name(e,s[0x233],'GetHeightAtPos');assert s[0x24c].operand==32767.
    name(e,s[0x26b],'get_ShouldSpawnDropFromCeiling')
    assert s[0x292].opcode.name=='sub' and s[0x2ad].opcode.name=='sub'
    tok(s[0x2e1],6,9922);assert s[0x2f1].opcode.name=='ldloc.s' and s[0x2fa].operand==432
    name(e,s[0x318],'GetHeightAtPos');name(e,s[0x337],'get_ShouldSpawnDropFromCeiling')
    name(e,s[0x34c],'get_GameResolution')
    assert [x.opcode.name for x in body(e,9923,'Throw').values()]==['ret']
    t=body(e,12961,'GetScreenZone')
    assert all(t[i].opcode.name=='conv.i4' for i in (0x17,0x23,0x36,0x49))
    center=body(e,12909,'get_CenterPos')
    name(e,center[0x13],'op_Division');name(e,center[0x1d],'op_Division')
    div=body(f,2122,'op_Division')
    assert div[0xc].operand==1. and div[0x12].opcode.name=='div'
    assert div[0x1e].opcode.name=='mul' and div[0x2a].opcode.name=='mul'
    contain=body(e,12456,'Contains')
    name(e,contain[4],'ToPoint')
    point=body(e,12397,'ToPoint')
    assert point[7].opcode.name=='conv.i4' and point[0xe].opcode.name=='conv.i4'
    raw=body(e,16553,'GetPlayfieldFlagAtPos')
    assert raw[0x38].opcode.name=='div' and raw[0x5a].opcode.name=='div'
    name(e,raw[0x83],'get_Flag')
    h=body(e,16554,'GetHeightAtPos');assert h[0x92].operand==4096 and h[0x118].operand==8192
    p=body(g,9526,'get_IsActivePlayerObject')
    tok(p[2],6,9525);tok(p[0xa],6,5320);assert p[0xf].opcode.name=='ldc.i4.0' and p[0x10].opcode.name=='cgt'
    a=body(g,9525,'get_IsActiveHero');name(g,a[2],'get_Active');name(g,a[0x10],'IsInState')
    name(g,a[0x25],'get_CurrentHeroIndex');name(g,a[0x2b],'get_PlayerIndex')
    print('PASS original release Scene2d.GetSpawnPosition forced/ordered marker/active player/terrain/height/Throw fallback, FNA scalar and vector conversions, actual virtual IsActivePlayerObject.')
if __name__=='__main__':
    if len(sys.argv)!=4:raise SystemExit('verify ORIGINAL_GAME ORIGINAL_PARISENGINE ORIGINAL_FNA')
    main(*sys.argv[1:])
