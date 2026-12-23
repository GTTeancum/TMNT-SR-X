"""Source-qualified exact VO time-locked mode0 fade graph.
Bind each original source route/opaque event/instrument to the same MAU1
and actual source CURV metadata; source PCM remains private."""
import hashlib,json,struct,math,uuid
from marvel_fmod_source_sample_graph import Read,_g

def ident(s):return uuid.UUID(s).bytes_le

def produce_voice_curves(maud,details):
    out=bytearray(struct.pack('<4sHHI32s',b'MCV1',1,0,0,hashlib.sha256(maud).digest()));rows=[]
    for g,d in details.items():
        graph,route,p=d['graph'],d['route'],d['plan']
        if not graph['event_path'].startswith('event:/VO/'):continue
        if p['automation']!=1 or p['selection'] or p['loop_kind'] or len(graph['samples'])!=1 or not p['timeline_end']:raise ValueError('unsupported original VO timeline')
        s=graph['samples'][0];props=s['properties']
        if len(props)!=1:raise ValueError('source VO property count')
        pr=props[0]
        if (pr['index'],pr['method_raw'],pr['type_raw'])!=(4,4,0) or len(pr['controllers'])!=1 or pr['modulators']:raise ValueError('unsupported original VO property')
        inst=ident(s['instrument_guid']);ctrl=pr['controllers'][0];map_guid=pr['mapping_guid'];nodes={(x['kind'],x['guid']):x for x in route['dependencies']}
        def raw(kind,uid,tag):return bytes.fromhex(next(x['raw'] for x in nodes[kind,uid]['typed_chunks'] if x['tag']==tag))
        q=Read(raw('CTRS',ctrl,'CTRL'))
        if q.take(16)!=ident(ctrl) or q.take(16)!=inst:raise ValueError('source VO curve owner')
        cg=q.take(16)
        if q.u32()!=4:raise ValueError('source VO property index')
        q.end();q=Read(raw('CRVS',_g(cg),'CURV'))
        if q.take(16)!=cg or q.take(16)!=ident(ctrl):raise ValueError('source VO CURV ownership')
        points=[struct.unpack('<IffI',x) for x in q.elems(16)];q.end();q=Read(raw('MPGS',map_guid,'MAP '))
        if q.take(16)!=ident(map_guid) or [struct.unpack('<ff',x) for x in q.elems(8)]!=[(0.,0.),(1.,1.)]:raise ValueError('source VO identity mapping')
        q.end()
        if len(points)!=2 or not 0<points[0][0]<points[1][0]==p['timeline_end'] or points[0][1]!=1 or points[1][1]!=0 or any(not math.isfinite(x[2]) or abs(x[2])>1 or x[3] for x in points):raise ValueError('unsupported exact VO mode0 shape')
        rh=hashlib.sha256(json.dumps(route,sort_keys=True,separators=(',',':')).encode()).digest();first=s['left_trim_raw'];end=first+p['timeline_end']
        out+=struct.pack('<16s32s16s16s16sII',ident(g),rh,inst,cg,ident(map_guid),first,end)
        for x in points:out+=struct.pack('<IffI',*x)
        rows.append({'event':graph['event_path'],'event_guid':g,'route_digest':rh.hex(),'instrument':s['instrument_guid'],'controller':ctrl,'curve':_g(cg),'mapping':map_guid,'physical_first':first,'physical_end':end,'points':points})
    if not rows or len(rows)>32:raise ValueError('source VO curve count')
    struct.pack_into('<I',out,8,len(rows));return bytes(out),rows
