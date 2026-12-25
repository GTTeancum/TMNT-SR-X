#!/usr/bin/env python3
"""Verify exact original reader Id setter and all15 original hero loose IDs.
Run privately with supplied original ParisSerializers.dll and decoded
Actor2d/Player directory. No authored Guid strings are printed or saved.
"""
from pathlib import Path
import struct
import sys
import uuid
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes

HEROES = (
    "BetaRayBill", "BlackPanther", "CaptainAmerica", "CosmicGhostRider",
    "Ironman", "Nova", "Phoenix", "PhylaVell", "Rocket", "SheHulk",
    "SilverSurfer", "Spiderman", "Storm", "Venom", "Wolverine",
)

def string(data: bytes, at: int) -> tuple[bytes, int]:
    n = 0
    for bits in range(0, 35, 7):
        a = data[at]
        at += 1
        n |= (a & 127) << bits
        if not a & 128:
            assert at + n <= len(data)
            return data[at:at+n], at+n
    raise ValueError("invalid original string length")

def prefab_id(path: Path) -> uuid.UUID:
    d = path.read_bytes()
    reader, at = string(d, 0)
    assert reader.startswith(b"ParisSerializer.") and reader.endswith(b"ReadWriter")
    extent, = struct.unpack_from("<i", d, at)
    assert at + extent == len(d) and extent >= 4
    _, at = string(d, at+4)
    children, = struct.unpack_from("<i", d, at)
    assert children == 0
    guid, _ = string(d, at+4)
    assert len(guid) == 36
    result = uuid.UUID(guid.decode("ascii"))
    assert result.int
    return result

def main(assembly: Path, data: Path) -> None:
    pe = dnfile.dnPE(str(assembly))
    m = pe.net.mdtables
    rows = [(t, x) for t in m.TypeDef.rows for x in t.MethodList
            if str(t.TypeName) == "GameObject2dReadWriter" and str(x.row.Name) == "Read"]
    assert len(rows) == 1 and rows[0][1].row_index == 1961
    method = rows[0][1].row
    body = CilMethodBody(CilMethodBodyReaderBytes(pe.get_data(method.Rva, 8192)))
    by_offset = {i.offset: i for i in body.instructions}
    expected = {0x73: "ReadString", 0x78: ".ctor", 0x7D: "set_Id"}
    for offset, name in expected.items():
        token = by_offset[offset].operand.value
        assert token >> 24 == 10
        assert str(m.MemberRef.rows[(token & 0xffffff)-1].Name) == name
    assert len({prefab_id(data / (h + ".decoded")) for h in HEROES}) == 15
    print("PASS original reader serialized set_Id and 15 nonempty distinct prefab identities; one original prefab Guid per physical pool, not per-member generated replacement")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("verify_hero_prefab_id_source.py PARISSERIALIZERS.DLL DECODED_ACTOR2D_PLAYER_DIR")
    main(Path(sys.argv[1]), Path(sys.argv[2]))
