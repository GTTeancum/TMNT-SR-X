"""Exact actual original source vertical Move samples only. No playback/plan."""
from pathlib import Path
import hashlib,json,argparse
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_sample_graph import graph_receipt,fsb_metadata
from marvel_fmod_source_pcm_export import export_pcm_members
from marvel_original_audio_pause_layout import pause_layout_receipt

def main(content,decoder,prior_root,out):
    r=Path(content)/'Audio/Desktop';paths,events,_=read_original_event_catalog(r)
    banks={k:(r/(k+'.bank')).read_bytes() for k in ('Master','MUS','SFX')}
    matches=[e for e in events if e.path=='event:/SFX/UI/CursorMove_Vertical']
    assert len(matches)==1 and matches[0].bank=='SFX'
    assert str(matches[0].guid)=='2ae77aaa-edcd-4a5b-99a8-ffd9862ce7a5'
    g=graph_receipt(banks['SFX'],matches[0]);assert sorted(x['subsound_index'] for x in g['samples'])==[181,1280]
    by={x['subsound_index']:x for x in g['samples']}
    assert by[1280]['waveform_guid']=='44fa923d-865b-41e8-9623-04a92ae838fc' and by[1280]['pitch']==0 and by[181]['pitch']==11
    assert hashlib.sha256(banks['SFX']).hexdigest()=='57e81668ce66a305c8f2b6f8c5a848672516bfad3f060950d2d70f7e0c15314d'
    m=fsb_metadata(banks['SFX'])
    assert hashlib.sha256(banks['SFX'][m['offset']:m['offset']+m['extent']]).hexdigest()=='ce9235bacec7321be8f163aef974612ebb2b260ced97e5a0ccdd2f8d97adf9fc'
    assert pause_layout_receipt(banks,paths,matches[0])['graph']==g
    out=Path(out);out.mkdir(exist_ok=False)
    q=export_pcm_members(banks['SFX'],matches,Path(decoder).resolve(),out,pause_layout_source=(banks,paths));assert len(q['pcm'])==2
    expected={181:'cf6f4b2bfa8006bc90897ca94d57369f1020b7bce2689584f8199a95daaa87b5',1280:'1ef7eed55ff58521a9126b8ea1273891735ab51b7001179a9a116a2cb522e439'}
    for row in q['pcm']:
        p=out/row['key'];i=row['subsound_index'];assert row['sha256']==expected[i]
        assert p.stat().st_size==row['bytes']==4844 and hashlib.sha256(p.read_bytes()).hexdigest()==row['sha256']
        assert (row['geometry']['channels'],row['geometry']['sampleRate'],row['geometry']['numberOfSamples'])==(1,48000,2400)
        print(row['key'],row['bytes'],row['sha256'])
        if i==181:
            prior=Path(prior_root)/row['key'];assert prior.read_bytes()==p.read_bytes()
            p.unlink();q['shared_existing_181']={'existing_scope':Path(prior_root).name,'key':row['key'],'sha256':row['sha256']}
    assert (out/'SFX.fsb').is_file();(out/'SFX.fsb').unlink();assert len(list(out.rglob('*.wav')))==1
    out.with_suffix('.json').write_text(json.dumps(q,sort_keys=True,indent=2)+'\n')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('content');p.add_argument('decoder');p.add_argument('prior_root');p.add_argument('out');a=p.parse_args();main(a.content,a.decoder,a.prior_root,a.out)
