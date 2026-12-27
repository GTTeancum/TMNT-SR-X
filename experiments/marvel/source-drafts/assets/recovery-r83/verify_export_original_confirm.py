"""Exact prior named Confirm sample restore, authorized original bank only.
Run the original round78 source property test separately. No event plan,
playback, new audio or runtime activation. Outputs and receipt private.
"""
from pathlib import Path
import argparse, hashlib, json
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_sample_graph import graph_receipt, fsb_metadata
from marvel_fmod_source_pcm_export import export_pcm_members


def main(content, decoder, out):
    r=Path(content)/'Audio/Desktop'; out=Path(out); decoder=Path(decoder).resolve()
    paths,events,_=read_original_event_catalog(r)
    banks={k:(r/(k+'.bank')).read_bytes() for k in ('Master','MUS','SFX')}
    matches=[e for e in events if e.path=='event:/SFX/UI/Confirm']
    assert len(matches)==1 and matches[0].bank=='SFX'
    assert str(matches[0].guid)=='bcd3809c-6b7f-4ea5-9efd-cb3832d9e2a7'
    assert hashlib.sha256(banks['SFX']).hexdigest()=='57e81668ce66a305c8f2b6f8c5a848672516bfad3f060950d2d70f7e0c15314d'
    g=graph_receipt(banks['SFX'],matches[0]);assert [x['subsound_index'] for x in g['samples']]==[1962,181]
    m=fsb_metadata(banks['SFX']); assert hashlib.sha256(banks['SFX'][m['offset']:m['offset']+m['extent']]).hexdigest()=='ce9235bacec7321be8f163aef974612ebb2b260ced97e5a0ccdd2f8d97adf9fc'
    out.mkdir(exist_ok=False)
    q=export_pcm_members(banks['SFX'],matches,decoder,out,pause_layout_source=(banks,paths))
    expected={181:('cf6f4b2bfa8006bc90897ca94d57369f1020b7bce2689584f8199a95daaa87b5',4844,1,2400),1962:('ab8db64e8dd23fcbe4879d33666d5dda09df1efd632c03c977f95153cc03b63d',153644,2,38400)}
    assert len(q['pcm'])==2
    for row in q['pcm']:
        e=expected[row['subsound_index']]
        assert (row['sha256'],row['bytes'],row['geometry']['channels'],row['geometry']['numberOfSamples'])==e
        assert row['geometry']['sampleRate']==48000
        assert hashlib.sha256((out/row['key']).read_bytes()).hexdigest()==e[0]
        print(row['key'],row['bytes'],row['sha256'])
    assert (out/'SFX.fsb').is_file();(out/'SFX.fsb').unlink()
    assert len(list(out.rglob('*.wav')))==2
    out.with_suffix('.json').write_text(json.dumps(q,sort_keys=True,indent=2)+'\n')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('content');p.add_argument('decoder');p.add_argument('out');a=p.parse_args();main(a.content,a.decoder,a.out)
