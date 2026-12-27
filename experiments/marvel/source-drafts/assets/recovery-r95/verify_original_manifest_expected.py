"""Independent read-only exact original source list; private host test output."""
import argparse,hashlib,json
from pathlib import Path
def expected(source,output):
    source,output=map(Path,(source,output))
    raw=source.read_bytes()
    assert len(raw)==164660 and hashlib.sha256(raw).hexdigest()=='9673a7b827a1ea8ef41be62af268ad97c3183e6ee93b684ccc88da4719c31c00'
    obj=json.loads(raw)
    assert obj['$type']=='System.Collections.Generic.List\x601[[System.String, mscorlib]], mscorlib'
    values=obj['$values'];assert len(values)==2979 and len(set(values))==2979
    # Test fixture source logical cwd D:/, original Content. Physical source
    # disc path D:/Marvel is deliberately not the logical FileExists key.
    rows=[s.replace('\\','/') if len(s)>2 and s[1]==':' else 'D:/Content/'+s.replace('\\','/') for s in values]
    assert len(set(rows))==2979 and sum(len(s)>2 and s[1]==':' for s in values)==48
    assert not output.exists();output.write_text('\n'.join(rows)+'\n')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('original_manifest',type=Path);p.add_argument('private_expected',type=Path)
    a=p.parse_args();expected(a.original_manifest,a.private_expected)
