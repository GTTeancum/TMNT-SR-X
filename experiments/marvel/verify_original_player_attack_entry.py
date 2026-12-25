#!/usr/bin/env python3
"""Verify original ready roster, actual player binding, and first melee state source gates.
This is static source IL verification only. It does not select characters, synthesize
controller action, execute source combat, or prove any native guest movement.
"""
import hashlib
import sys
from pathlib import Path
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes

GAME_SHA = "4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58"
ENGINE_SHA = "ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805"

def open_source(path, sha):
    data = Path(path).read_bytes()
    assert hashlib.sha256(data).hexdigest() == sha
    return dnfile.dnPE(data=data)

def body(pe, i, name):
    row = pe.net.mdtables.MethodDef.rows[i-1]
    assert str(row.Name) == name
    return {a.offset:a for a in CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(row.Rva,65536))).instructions}

def method(code, at, i):
    assert code[at].operand.value == 0x06000000 | i

def member(pe, code, at, name):
    tok = code[at].operand.value
    assert tok >> 24 == 0x0A
    assert str(pe.net.mdtables.MemberRef.rows[(tok & 0xffffff)-1].Name)==name

def field(pe, code, at, name):
    tok = code[at].operand.value
    assert tok >> 24 == 4
    assert str(pe.net.mdtables.Field.rows[(tok & 0xffffff)-1].Name)==name

def main(game, engine):
    g,e = open_source(game,GAME_SHA),open_source(engine,ENGINE_SHA)
    ready=body(g,606,"get_IsReadyForSpawning")
    method(ready,2,613);method(ready,8,564)
    assert ready[0xd].opcode.name=="bge.s"
    template=body(g,610,"GetActorTemplate")
    method(template,0xd,606);method(template,0x34,115);method(template,0x52,2478)
    # Genuine GameInfo override creates second fixed source object before
    # enabling only actual CurrentHeroIndex. No invented single-player slot.
    spawn=body(g,175,"SpawnPlayer")
    member(g,spawn,0x12,"SpawnPlayer");member(g,spawn,0x1d,"AddPlayer")
    method(spawn,0x29,560);member(g,spawn,0x52,"set_Active")
    scene=body(e,13181,"SpawnPlayer")
    method(scene,0x4b,10271);method(scene,0x6a,10256)
    method(scene,0x88,13180);method(scene,0x9b,18667)
    add=body(e,18668,"AddPlayer")
    method(add,0x4a,13000);method(add,0x57,17657);method(add,0xa1,17664)
    method(add,0xb4,13676)
    bind=body(g,9599,"SetPlayerInfo")
    for off,name in [(0x32,"_heroInfo"),(0x5c,"_altHeroInfo"),(0x6d,"_characterInfo"),(0x7e,"_altCharacterInfo")]:
        field(g,bind,off,name)
    member(g,bind,0x94,"set_CurrentShaderPaletteIndex")
    method(bind,0x10f,11221);member(g,bind,0x114,"set_HealthStat")
    method(bind,0x11a,9666);method(bind,0x123,9614)
    select=body(g,9596,"SelectStartState")
    assert select[0x41].opcode.name=="ldc.i4.0"
    assert select[0x56].opcode.name=="ldc.i4.1"
    assert select[0x63].opcode.name=="ldc.i4.5"
    for a in (0x42,0x57,0x64):member(g,select,a,"ChangeState")
    idle=body(g,9678,"CheckIdleInputs")
    method(idle,0xa7,9642);method(idle,0xb5,9660);method(idle,0xbe,9725)
    field(g,idle,0xc7,"_currentAttackStep")
    assert idle[0xd2].opcode.name=="ldc.i4.s" and idle[0xd2].operand==11
    member(g,idle,0xd4,"ChangeState")
    attack=body(g,9794,"StateAttack")
    method(attack,0x36,9660);method(attack,0x3b,5234);method(attack,0x92,9793)
    base=body(g,9793,"BaseStateAttack")
    method(base,0x5a,5454);method(base,0x60,9728)
    start=body(g,5454,"StartAttack")
    method(start,0xed,985) # actual AttackStats.GenerateDamageInfo
    method(start,0xf2,5236);method(start,0x130,5297);method(start,0x15d,5451)
    player_start=body(g,9748,"StartAttack")
    method(player_start,9,5454)
    assert player_start[0x14].operand==38
    method(player_start,0x17,208);member(g,player_start,0x1e,"SendMessage")
    print("PASS original ready roster -> actual source Scene/AddPlayer -> PlayerInfo/health/setup/activate -> source Idle/Attack state -> typed damage/phase/animation/message38. Static source only.")

if __name__=="__main__":
    if len(sys.argv)!=3:raise SystemExit("verify_original_player_attack_entry.py ORIGINAL_GAME.EXE ORIGINAL_PARISENGINE.DLL")
    main(*sys.argv[1:])
