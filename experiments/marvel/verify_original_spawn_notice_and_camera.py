#!/usr/bin/env python3
"""Static exact original SpawnPlayer gates/notice and Camera direction source.

No native source player, input, camera motion or gameplay is executed by this
check. Requires genuine private user source assemblies and dnfile/dncil.
"""
import hashlib,sys
from pathlib import Path
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes
GAME_SHA="4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58"
ENGINE_SHA="ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805"
def source(path,sha):
 data=Path(path).read_bytes()
 assert hashlib.sha256(data).hexdigest()==sha
 return dnfile.dnPE(data=data)
def body(pe,i,name):
 x=pe.net.mdtables.MethodDef.rows[i-1]
 assert str(x.Name)==name
 return {a.offset:a for a in CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(x.Rva,65536))).instructions}
def tok(a,i,table=6):
 assert a.operand.value==(table<<24)|i
def member(g,a,name):
 t=a.operand.value
 assert t>>24 in (4,6,10)
 assert str(g.net.mdtables.tables[t>>24].rows[(t&0xffffff)-1].Name)==name
def main(game,engine):
 g,e=source(game,GAME_SHA),source(engine,ENGINE_SHA)
 s=body(e,13181,'SpawnPlayer')
 tok(s[0x22],13047);tok(s[0x6a],10256)
 assert s[0xa5].opcode.name=='ldnull' and s[0xa6].operand==17
 tok(s[0xa8],13763);tok(s[0xaf],13762);tok(s[0xb6],13792)
 assert s[0xb4].opcode.name==s[0xb5].opcode.name=='ldc.i4.0'
 base=body(e,10256,'get_CanCurrentlySpawn')
 assert list(x.opcode.name for x in base.values())==['ldc.i4.1','ret']
 assert not any(str(m.Name)=='get_CanCurrentlySpawn' for m in g.net.mdtables.MethodDef.rows)
 sp=body(e,13047,'get_SpawnerEnabled')
 member(e,sp[2],'_spawnerEnabled');member(e,sp[0xa],'_objectsDisablingSpawns');member(e,sp[0x17],'_delayEnableSpawn')
 for t in e.net.mdtables.TypeDef.rows:
  if str(t.TypeName)=='PlayerMessageExtraInfo':
   assert len(t.FieldList)==1 and t.FieldList[0].row_index==8332
   assert str(t.FieldList[0].row.Name)=='<PlayerInfo>k__BackingField'
   break
 else:assert False
 hud=body(g,1563,'AddMessageLinks')
 assert hud[0x32].operand==17;member(g,hud[0x34],'LinkMessage')
 receiver=body(g,1584,'ProcessMessage')
 for a in (0x10,0x26,0x34):member(g,receiver[a],'ProcessMessage')
 inherited=body(e,13283,'ProcessMessage');tok(inherited[5],9715)
 assert [x.opcode.name for x in body(e,9715,'ProcessMessage').values()]==['ret']
 panels=body(g,2101,'ProcessMessage');member(g,panels[0x1b],'ProcessMessage')
 panel=body(g,1729,'ProcessMessage')
 assert panel[0xd].operand==16 and panel[0x1e].operand==30 and panel[0x26].operand==39 and panel[0x46].opcode.name=='ret'
 bubble=body(e,19847,'ProcessMessage')
 assert bubble[0xd].operand==25 and bubble[0x29].opcode.name=='ret'
 activate=body(g,9614,'Activate');member(g,activate[0xd0],'get_HorizontalDirection')
 camera=body(e,12926,'get_HorizontalDirection')
 member(e,camera[2],'<HorizontalDirection>k__BackingField')
 camera_reset=body(e,12936,'Reset')
 assert camera_reset[0xfb].opcode.name=='ldc.i4.0';tok(camera_reset[0xfc],12927)
 movement=body(e,12958,'ApplyCameraMovement')
 member(e,movement[0x8f],'Sign');tok(movement[0x94],12927)
 cgr=body(g,9182,'SetPlayerInfo')
 tok(cgr[0xe],9599);member(g,cgr[0x14],'_regularMaxAmmo');member(g,cgr[0x35],'_passiveBoostedMaxAmmo')
 print("PASS original SpawnPlayer gates/PlayerMessageExtraInfo Message17/MainHUD and panel receiver chain, Camera horizontal direction backing, and distinct CGR SetPlayerInfo tail. Static source only.")
if __name__=='__main__':
 if len(sys.argv)!=3:raise SystemExit("verify_original_spawn_notice_and_camera.py ORIGINAL_GAME.EXE ORIGINAL_PARISENGINE.DLL")
 main(*sys.argv[1:])
