#!/usr/bin/env python3
"""Verify original GameInfoBase.AddPlayer / SpawnObject / Registry Guid path.
User-provided ParisEngine.dll only. No binary or source Guid values emitted.
"""
import hashlib
from pathlib import Path
import sys
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes
SHA = "ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805"
def main(path: Path) -> None:
    data = path.read_bytes()
    assert hashlib.sha256(data).hexdigest() == SHA
    pe = dnfile.dnPE(data=data)
    m = pe.net.mdtables
    def body(idx, name):
        row = m.MethodDef.rows[idx-1]
        assert str(row.Name) == name
        code = CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(row.Rva, 16384)))
        return {inst.offset: inst for inst in code.instructions}
    def token_at(code, addr, token):
        assert code[addr].operand.value == token
    a = body(18668,"AddPlayer")
    token_at(a,0x4A,0x060032C8)  # overload #13000
    o = body(13000,"SpawnObject")
    token_at(o,0x04,0x0A00012D) # System.Guid.Empty
    token_at(o,0x10,0x060032C9) # original full SpawnObject
    s = body(13001,"SpawnObject")
    token_at(s,0x122,0x06002490) # first set_Scene before requested Guid
    token_at(s,0x129,0x06002480) # read actual Id
    token_at(s,0x137,0x0A00012D) # Guid.Empty request check
    token_at(s,0x146,0x06002481) # only reached nonempty requested Id setter
    token_at(s,0x152,0x06003386) # source append
    r = body(17882,"Register")
    token_at(r,0x5D,0x0A000B98) # TryGetValue
    token_at(r,0x74,0x0600248D) # prior actual Disposed
    assert r[0x79].opcode.name.startswith("brfalse") and r[0x79].operand == 0xA1
    token_at(r,0xCE,0x06002FCA) # actual Guid.NewGuid on non-disposed duplicate
    assert r[0xD3].opcode.name == "stobj" and r[0xD8].opcode.name == "ret"
    # Distinct original non-conflicting TryAdd path is after that ret.
    token_at(r,0xF9,0x0A000B99)
    print("PASS original player AddPlayer uses Guid.Empty; non-disposed duplicate Registry branch returns actual new Guid without insertion")
if __name__=="__main__":
    if len(sys.argv)!=2: raise SystemExit("verify_original_player_spawn_guid.py ORIGINAL_PARISENGINE.DLL")
    main(Path(sys.argv[1]))
