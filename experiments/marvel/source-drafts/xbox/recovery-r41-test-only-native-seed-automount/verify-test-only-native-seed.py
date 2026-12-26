"""Independent strict actual guest MPS1 gate; no source/game/user data mutation."""
import json,struct,sys,pathlib,hashlib
EXPECTED="4befb79188b4b67084065057f74abdd69210d79c207bd1cd01401ebca221d5d5"
BLANK="eb35d069715dfc0d37cfac086a0b73a89a02e8f12519cd8eda82ad479d1a4eed"
def valid(r):
    return len(r)==32 and r[:11]==[0x4d415256,0x4c4f4144,0x4d505331,100,1991,1,1,1,1,1991,1] and r[11:16]==[1,1,1,0,0] and struct.pack('<8I',*r[16:24]).hex()==EXPECTED and struct.pack('<8I',*r[24:32]).hex()==EXPECTED
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
if __name__=='__main__':
    run=pathlib.Path(sys.argv[1]);blank=pathlib.Path(sys.argv[2])
    assert valid(json.loads((run/'record.json').read_text())['words'])
    assert sha(blank)==BLANK
    disk=run/'disk.qcow2';assert not disk.samefile(blank)
    h=sha(disk);assert h!=BLANK
    print(json.dumps(dict(actual_test_only_fixture_sha256=EXPECTED,actual_fixture_size=1991,actual_native_create_new_readback=True,accepted_eula=False,private_seeded_disk_sha256=h,original_blank_unchanged=True),indent=2))
