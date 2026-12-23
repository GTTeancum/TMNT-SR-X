"""Strict scoped source Pause global parameter + exact three UI event graphs.

Original audio metadata only. This establishes waveform associations and
native control curve inputs, not original Studio DSP/runtime parity.
Unresolved actual current Pause value/slew and property-control application
must still be supplied by the real source audio owner.
"""
import hashlib,math,struct,uuid
from marvel_fmod_source_sample_graph import Read,_g,_tables,_project,_chunks,graph_receipt
from marvel_original_audio_package import route_receipt,_route_nodes

def ident(g):return uuid.UUID(g).bytes_le

def _global_parameter(banks,g):
    results=[]
    for bank in ('Master','SFX'):
        b=banks[bank]
        found=[]
        for c in _project(b):
            if c.tag!=b'LIST' or b[c.start:c.start+4]!=b'PRMS':continue
            for row in _chunks(b,c.start+4,c.end):
                if row.tag!=b'LIST':continue
                fields=tuple(_chunks(b,row.start+4,row.end))
                for f in fields:
                    if f.tag==b'PRMB' and b[f.start:f.start+16]==g:
                        if len(fields)!=2 or fields[1].tag!=b'LIST' or b[fields[1].start:fields[1].end]!=b'PRPS':
                            raise ValueError('unsupported original global parameter properties')
                        found.append(b[f.start:f.end])
        if len(found)!=1:raise ValueError('missing exact original stored global parameter')
        results+=found
    if results[0]!=results[1]:raise ValueError('Master/SFX global parameter identity differs')
    p=Read(results[0]);actual=p.take(16);flags0,flags1=p.u32(),p.u32()
    name=p.take(p.x16()).decode('utf8','strict')
    fields=struct.unpack('<5f',p.take(20));raw=p.take(6);p.end()
    if actual!=g or (flags0,flags1)!=(1,0) or name!='Pause' or fields!=(0.,1.,0.,0.,3.) or raw!=bytes(6):
        raise ValueError('unsupported original Pause source parameter')
    return dict(guid=_g(g),name=name,minimum=fields[0],maximum=fields[1],default=fields[2],seek_speed=fields[4],raw_sha256=hashlib.sha256(results[0]).hexdigest())

def pause_layout_receipt(banks,paths,event):
    if event.path not in ('event:/SFX/UI/Confirm','event:/SFX/UI/CursorMove_Horizontal','event:/SFX/UI/CursorMove_Vertical') or event.bank!='SFX':
        raise ValueError('unsupported source Pause event scope')
    b=banks[event.bank];g=graph_receipt(b,event);unresolved=g['unresolved']
    if len(unresolved)!=1 or unresolved[0]['reason']!='parameter layout graph not yet implemented':
        raise ValueError('different or unresolved original layout')
    layout=ident(unresolved[0]['guid']);kind,head,fields=_tables(b)[layout]
    if kind!=b'PMLS' or [(x.tag) for x in fields]!=[b'PMLB',b'CTRO']:
        raise ValueError('unsupported original parameter layout')
    p=Read(b[head.start:head.end]);actual=p.take(16);parameter=p.take(16);entries=p.elems(16);tail=p.u32();p.end()
    if actual!=layout or entries or tail:raise ValueError('original Pause layout has unsupported contents')
    q=Read(b[fields[1].start:fields[1].end]);controllers=q.elems(16);q.end()
    if len(controllers)!=1:raise ValueError('unsupported original Pause controller count')
    ctrl=controllers[0];global_parameter=_global_parameter(banks,parameter)
    route=route_receipt(banks,_route_nodes(banks),paths,g,allow_distinct_layers=True)
    # Original controller is on the actual event master and applies to all
    # simultaneously triggered source layers; preserve that shared identity.
    root=g['master_track']
    if not route['layers'] or any(l['route'][0]['guid']!=root for l in route['layers']):
        raise ValueError('unqualified exact shared event master')
    master=route['layers'][0]['route'][0]
    if any(l['route'][0]!=master for l in route['layers']):raise ValueError('ambiguous original event master')
    props=master['properties']
    if len(props)!=1:raise ValueError('unsupported source Pause master property')
    pr=props[0]
    if (pr['index'],pr['method_raw'],pr['type_raw'])!=(0,2,1) or pr['controllers']!=[_g(ctrl)] or pr['modulators']:
        raise ValueError('unsupported source Pause controller ownership')
    nodes={(x['kind'],x['guid']):x for x in route['dependencies']}
    def raw(kind,uid,tag):
        chunks=nodes[kind,uid]['typed_chunks']
        if len(chunks)!=1 or chunks[0]['tag']!=tag:raise ValueError('unsupported source controller body')
        return bytes.fromhex(chunks[0]['raw'])
    q=Read(raw('CTRS',_g(ctrl),'CTRL'))
    if q.take(16)!=ctrl or q.take(16)!=ident(root):raise ValueError('controller target not exact master')
    curve=q.take(16)
    if q.u32()!=0:raise ValueError('controller not source volume')
    q.end();q=Read(raw('CRVS',_g(curve),'CURV'))
    if q.take(16)!=curve or q.take(16)!=ctrl:raise ValueError('source curve owner')
    points=[struct.unpack('<fffI',x) for x in q.elems(16)];q.end()
    if (len(points)!=2 or points[0][0]!=0 or not 0<points[1][0]<=1 or
        any(not math.isfinite(x[1]) or x[2] or x[3] for x in points)):
        raise ValueError('unsupported source Pause curve shape')
    mapping=pr['mapping_guid'];q=Read(raw('MPGS',mapping,'MAP '))
    if q.take(16)!=ident(mapping):raise ValueError('source property mapping owner')
    pairs=[struct.unpack('<ff',x) for x in q.elems(8)];q.end()
    if pairs!=[(-42.,-80.),(-39.,-60.),(-36.,-50.),(-32.,-40.),(-27.,-30.),(-20.,-20.),(-10.,-10.),(0.,0.),(10.,10.)]:
        raise ValueError('unqualified source volume mapping')
    if not g['samples'] or len(g['samples'])!=len(route['layers']) or g['playlists']:
        raise ValueError('unsupported source Pause layer graph')
    return {'event':event.path,'event_guid':g['event_guid'],'layout_guid':_g(layout),'global_parameter':global_parameter,
            'controller':_g(ctrl),'curve':_g(curve),'master':root,'base_master_db':master['volume_db'],
            'source_points':points,'source_mapping':pairs,'graph':g,'route':route,
            'scope':'Exact authored source layout and waveform associations. Not native event DSP/parameter runtime parity.'}
