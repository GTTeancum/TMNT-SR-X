"""Project only existing verified R87 palette table, not pixels or a new format."""
import argparse,hashlib,json
from pathlib import Path
def project(receipt,destination):
    receipt,destination=map(Path,(receipt,destination))
    assert not destination.exists()
    raw=receipt.read_bytes()
    assert hashlib.sha256(raw).hexdigest()=='d8cb73dd485b7b8278f749866ff1c9c182ad196f8c6130097d21e29cc983169f'
    r=json.loads(raw)
    assert r['sheet_groups']==[0] and len(r['palettes'])==1 and len(r['palettes'][0])==193
    assert all(len(c)==4 and all(type(v)==int and 0<=v<=255 for v in c) for c in r['palettes'][0])
    # Existing Atlas writer zeroes index0 and unused remainder, no conversion.
    data=bytes(4)+bytes(v for c in r['palettes'][0] for v in c)+bytes(62*4)
    assert len(data)==1024 and hashlib.sha256(data).hexdigest()=='64597f071e49c32286f6a92999bb4a50f1f6b3fe2c2dc77b089f61fa5b6e8af3'
    destination.write_bytes(data)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('private_r87_receipt',type=Path);p.add_argument('private_output',type=Path)
    a=p.parse_args();project(a.private_r87_receipt,a.private_output)
