"""Verify actual user-supplied original FNA 22.05 video color shader.
Original embedded binary matches official public tag 22.05's compiled blob
(Git SHA below), whose source selects BT.709, not BT.601. Optional actual
source-image RGB output comparisons distinguish an unspecified scaler's
matrix from the explicit original family. No generated media/output.
"""
import argparse,hashlib,struct
from pathlib import Path
import dnfile
SHADER="Microsoft.Xna.Framework.Graphics.Effect.Resources.YUVToRGBAEffect.fxb"
OFFICIAL_BLOB="32ab6229a5ed464891c7843e7fe3ed98b8d77b48"
OFFICIAL_SHA256="6c07493b0fa610924b7269b401f95bbb23e116da5942c02578ec69db2d0ba51a"
def verify(path):
    p=dnfile.dnPE(str(path))
    a=p.net.mdtables.Assembly.rows[0]
    if (a.MajorVersion,a.MinorVersion)!=(22,5):raise ValueError("wrong actual FNA version")
    rows=[r for r in p.net.resources if str(r.name)==SHADER]
    if len(rows)!=1 or not isinstance(rows[0].data,bytes):raise ValueError("actual original shader resource")
    b=rows[0].data
    if len(b)!=1088 or hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest()!=OFFICIAL_BLOB or hashlib.sha256(b).hexdigest()!=OFFICIAL_SHA256:
        raise ValueError("actual embedded shader differs from verified official public FNA tag")
    if any(struct.pack("<f",c) not in b for c in (1.164,1.793,-.213,-.533,2.112,-.0625,-.5)):
        raise ValueError("actual source color coefficients")
    if any(struct.pack("<f",c) in b for c in (1.596,-.391,-.813,2.018)):
        raise ValueError("unexpected BT601 coefficients")
    print("ACTUAL original FNA22.05 embedded official shader blob matches: BT709, limited YUV to RGB")
def compare(default,bt601,bt709):
    a,b,c=(Path(p).read_bytes() for p in (default,bt601,bt709))
    if any(len(x)!=480*272*3 for x in (a,b,c)) or a!=b or a==c:
        raise ValueError("actual sample matrix distinction not proven")
    print("ACTUAL sample default=BT601",hashlib.sha256(a).hexdigest(),"distinct explicit BT709",hashlib.sha256(c).hexdigest())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("fna",type=Path);p.add_argument("--actual-sample-rgb",nargs=3,type=Path)
    a=p.parse_args();verify(a.fna)
    if a.actual_sample_rgb:compare(*a.actual_sample_rgb)
