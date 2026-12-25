#!/usr/bin/env python3
"""Exact source _globalLoadingThread static release-store audit.
Only the authorized original ParisEngine.dll is read. No binary emitted.
"""
import hashlib
from pathlib import Path
import sys
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes

SHA = "ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805"
TOKEN = 0x04002AF9

def main(path: Path) -> None:
    data = path.read_bytes()
    assert hashlib.sha256(data).hexdigest() == SHA
    pe = dnfile.dnPE(data=data)
    tables = pe.net.mdtables
    assert str(tables.Field.rows[(TOKEN & 0xffffff)-1].Name) == "_globalLoadingThread"
    found = []
    needle = TOKEN.to_bytes(4, "little")
    for t in tables.TypeDef.rows:
        for index in t.MethodList:
            row = index.row
            if not row.Rva:
                continue
            head = pe.get_data(row.Rva, 12)
            if head[0] & 3 == 2:
                offset, n = 1, head[0] >> 2
            elif head[0] & 3 == 3:
                offset, n = (head[1] >> 4) * 4, int.from_bytes(head[4:8], "little")
            else:
                continue
            raw = pe.get_data(row.Rva + offset, n)
            if needle not in raw:
                continue
            instructions = CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(row.Rva, n + offset + 4096))).instructions
            for i, inst in enumerate(instructions):
                if getattr(inst.operand, "value", 0) != TOKEN:
                    continue
                name = inst.opcode.name
                if name in ("stfld", "stsfld", "ldflda", "ldsflda"):
                    found.append((str(t.TypeName), index.row_index, str(row.Name), inst.offset, name,
                                  instructions[i-1].opcode.name if i else None))
    assert found == [("ContextManager", 20054, "LoadGlobalContent", 0x177, "stfld", "ldnull")], found
    print("PASS exact release source _globalLoadingThread: only null store, no assignment/byref write")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("verify_original_global_loading_thread.py ORIGINAL_PARISENGINE.DLL")
    main(Path(sys.argv[1]))
