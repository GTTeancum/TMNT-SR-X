#!/usr/bin/env python3
"""Exact original volatile PreloadState / LoadContext / FinishInit gates.
Static source IL validation only; no game initialization or input.
"""
import sys,hashlib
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
def member(pe,a,n):
    t=a.operand.value
    assert t>>24 in (4,6,10)
    assert str(pe.net.mdtables.tables[t>>24].rows[(t&0xffffff)-1].Name)==n
def main(game,engine):
    g,e=source(game,GAME_SHA),source(engine,ENGINE_SHA)
    a=body(e,19991,"get_PreloadState")
    assert [x.opcode.name for x in a.values()]==["ldarg.0","volatile.","ldfld","ret"]
    member(e,a[4],"_preloadingState")
    b=body(e,20079,"LoadContext")
    assert b[0x44].operand==20;member(e,b[0x46],"Sleep")
    assert b[0x5d].opcode.name=="volatile."
    member(e,b[0x5f],"_preloadingState")
    assert b[0x64].opcode.name=="ldc.i4.4" and b[0x65].opcode.name=="and"
    c=body(g,42,"FinishInit")
    member(g,c[7],"get_PreloadState")
    assert c[0xc].operand==63 and c[0xe].opcode.name=="bne.un.s"
    member(g,c[0x11],"LoadAllSaves")
    member(g,c[0x18],"_initializing");member(g,c[0x1f],"_initialized")
    print("PASS original volatile PreloadState, LoadContext bit4 + 20ms wait, FinishInit ==63 before LoadAllSaves.")
if __name__=="__main__":
    if len(sys.argv)!=3:raise SystemExit("verify_original_preload_state_getter.py ORIGINAL_GAME.EXE ORIGINAL_PARISENGINE.DLL")
    main(*sys.argv[1:])
