"""Restore only the existing user-provided historic exact Prologue source PCM."""
import argparse,hashlib,json
from pathlib import Path
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_pcm_export import export_pcm_members
def recover(source,output,decoder):
    source=Path(source).resolve();output=Path(output).resolve();decoder=Path(decoder).resolve()
    output.mkdir(exist_ok=False)
    _,events,_=read_original_event_catalog(source)
    key='event:/MUS/Menus/Cutscenes';chosen=[e for e in events if e.path==key]
    assert len(chosen)==1 and chosen[0].bank=='MUS'
    bank=(source/'MUS.bank').read_bytes()
    assert hashlib.sha256(bank).hexdigest()=='7784e0644a5b691dff0080310335b9c519418a39a3737a62a909b2472364a3aa'
    receipt=export_pcm_members(bank,chosen,decoder,output)
    assert len(receipt['source_associations'])==1 and len(receipt['pcm'])==1
    g=receipt['source_associations'][0]
    assert g['event_path']==key and not g['unresolved'] and len(g['samples'])==1 and g['samples'][0]['subsound_index']==42
    r=receipt['pcm'][0];a=r['geometry'];p=output/r['key']
    assert (r['subsound_index'],a['numberOfSamples'],a['channels'],a['sampleRate'],r['bytes'],r['sha256'])==(42,3963871,2,48000,15855528,'316237b0e840d68b8643e213f5ba28a5b2f77d9c62d5dfd194d390a269dc4673')
    assert hashlib.sha256(p.read_bytes()).hexdigest()==r['sha256'] and {q.relative_to(output).as_posix() for q in output.rglob('*.wav')}=={r['key']}
    (output/'MUS.fsb').unlink()
    (output/'exact-existing-source-pcm-private.json').write_text(json.dumps(receipt,indent=2)+'\n')
    print('Exact historically verified source PCM file restored; no playback or native plan changes.')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('source','output','decoder'):p.add_argument(k,type=Path)
    a=p.parse_args();recover(a.source,a.output,a.decoder)
