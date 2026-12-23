"""Exact original action-sheet simultaneous source layers + one source
SmartRandom time-locked group. Do not collapse to a single sample. Retain
all source track/bus and nonlinear curve metadata; playback must qualify
actual source curve and random owner, or fail closed. Outputs private."""
from pathlib import Path
import hashlib,json,math,struct,uuid
from marvel_original_audio_package import route_receipt,_route_nodes,settings
from marvel_fmod_source_event_catalog import read_original_event_catalog,original_event_name
from marvel_fmod_source_sample_graph import graph_receipt,Read,_g

def identity(s):return uuid.UUID(s).bytes_le

def digest(x):return hashlib.sha256(json.dumps(x,sort_keys=True,separators=(',',':')).encode()).digest()

def produce_layers(original_audio,pcm_root,decoded_settings,maud,scalar_details,closures):
    root=Path(original_audio);paths,events,_=read_original_event_catalog(root)
    banks={k:(root/(k+'.bank')).read_bytes() for k in ('Master','MUS','SFX')};table=_route_nodes(banks)
    chans,infos=settings(decoded_settings)
    if chans:raise ValueError('unsupported source channels')
    out=bytearray(struct.pack('<4sHHI32s',b'MLY1',1,0,0,hashlib.sha256(maud).digest()));details=[]
    for closure in closures:
        pcm={r['subsound_index']:r for r in closure['pcm']}
        for assoc in closure['source_associations']:
            event=next(e for e in events if str(e.guid)==assoc['event_guid'] and e.bank==closure['source_bank'])
            name,music,vo=original_event_name(event)
            if '/UI/' not in name:continue
            if music or vo or event.bank!='SFX' or infos.get(name)!=(1.,0.,[]):raise ValueError('unsupported source layered event identity/settings')
            graph=graph_receipt(banks[event.bank],event);routes=route_receipt(banks,table,paths,graph,True)
            if graph['unresolved'] or graph['event_properties'] or len(graph['timelines'])!=1:raise ValueError('unqualified exact source layered graph')
            tl=graph['timelines'][0];samples={s['instrument_guid']:s for s in graph['samples']};direct=graph['event_triggered_instruments'];pl=graph['playlists']
            if not 2<=len(direct)<=3 or len(set(direct))!=len(direct) or any(x not in samples or samples[x]['edge']!='event-triggered instrument' for x in direct) or any(tl[x] for x in ('triggered','sustain_raw','named_markers','tempo_markers','transitions')):raise ValueError('unsupported actual source layer trigger graph')
            alternatives=[];timeline=0;playlist=curve=mapping=bytes(16);points=[(0,0.,0.,0)]*2
            if pl:
                if len(pl)!=1 or len(tl['locked'])!=1:raise ValueError('unsupported source layer timeline group')
                a=pl[0];t=tl['locked'][0]
                if t['guid']!=a['instrument_guid'] or t['start_raw']!=0 or not t['length_raw'] or a['play_mode_raw']!=2 or a['selection_mode_raw']!=1 or a['volume'] or a['pitch'] or a['left_trim_raw'] or a['instrument_loop_count_raw'] or len(a['entries'])!=4 or any(x['weight']!=25. for x in a['entries']):raise ValueError('unsupported authored SmartRandom layer')
                timeline=t['length_raw'];playlist=identity(a['instrument_guid']);alternatives=[x['guid'] for x in a['entries']]
                if len(set(alternatives))!=len(alternatives) or set(alternatives)&set(direct) or any(x not in samples or samples[x]['edge']!='playlist entry' for x in alternatives):raise ValueError('source layer group ownership')
                if len(a['properties'])!=1:raise ValueError('unsupported source group automation')
                prop=a['properties'][0]
                if (prop['index'],prop['method_raw'],prop['type_raw'])!=(4,4,0) or len(prop['controllers'])!=1 or prop['modulators']:raise ValueError('unknown exact source fade property')
                cg=prop['controllers'][0];mg=prop['mapping_guid'];deps={(d['kind'],d['guid']):d for d in routes['dependencies']}
                def raw(kind,g,tag):return bytes.fromhex(next(x['raw'] for x in deps[kind,g]['typed_chunks'] if x['tag']==tag))
                p=Read(raw('CTRS',cg,'CTRL'))
                if p.take(16)!=identity(cg) or p.take(16)!=playlist:raise ValueError('source fade controller owner')
                curve=p.take(16)
                if p.u32()!=4:raise ValueError('source fade controller property')
                p.end();q=Read(raw('CRVS',_g(curve),'CURV'))
                if q.take(16)!=curve or q.take(16)!=identity(cg):raise ValueError('source fade curve owner')
                points=[struct.unpack('<IffI',x) for x in q.elems(16)];q.end();mapping=identity(mg);q=Read(raw('MPGS',mg,'MAP '))
                if q.take(16)!=mapping or [struct.unpack('<ff',x) for x in q.elems(8)]!=[(0.,0.),(1.,1.)]:raise ValueError('source fade mapping')
                q.end()
                if len(points)!=2 or not 0<points[0][0]<points[1][0]==timeline or points[0][1]!=1. or points[1][1]!=0. or any(not math.isfinite(x[2]) or x[3] for x in points):raise ValueError('unsupported exact source fade shape')
            elif tl['locked']:raise ValueError('unresolved layer timeline')
            if set(samples)!=set(direct+alternatives):raise ValueError('unowned source sample layer')
            out+=struct.pack('<16sI4BI16s16s16sI',event.guid.bytes_le,graph['raw_event_flags'],len(direct),len(alternatives),2,0,timeline,playlist,curve,mapping,2 if alternatives else 0)
            for point in points:out+=struct.pack('<IffI',*point)
            by={r['instrument_guid']:r for r in routes['layers']};records=[]
            for ix,guid in enumerate(direct+alternatives):
                s=samples[guid];r=pcm[s['subsound_index']];geo=r['geometry'];route=by[guid]
                if s['instrument_flags_raw'] or s['instrument_loop_count_raw'] or s['trigger_chance_percent']!=100 or s['trigger_delay_min'] or s['trigger_delay_max'] or tuple(s['quantization_raw'])!=(0,0) or s['evaluator_bytes'] or s['initial_seek'] or s['initial_seek_percent'] or s['auto_pitch_reference']!=1 or s['auto_pitch_at_minimum'] or s['left_trim_raw'] or s['properties'] or route['source_static_pitch']!=0:raise ValueError('unqualified source layer behavior')
                if geo['sampleRate']!=48000 or geo['channels'] not in (1,2) or geo['loopingInfo'] is not None or geo['numberOfSamples']<=0:raise ValueError('source layered PCM geometry')
                raw=(Path(pcm_root)/r['key']).read_bytes()
                if len(raw)!=r['bytes'] or hashlib.sha256(raw).hexdigest()!=r['sha256']:raise ValueError('source layered PCM file changed')
                frames=geo['numberOfSamples'];end=min(frames,timeline) if ix>=len(direct) else frames
                bindings=scalar_details['bindings'];counts=[0]*len(bindings)
                for bus in route['route']:
                    for vg in bus['vca']:
                        matches=[x for x in bindings if x['vca_guid']==vg and bus['guid'] in x['strips']]
                        if len(matches)!=1:raise ValueError('unqualified layer VCA route')
                        counts[matches[0]['index']]+=1
                mask=sum(1<<i for i,n in enumerate(counts) if n)
                if any(n>1 for n in counts) or mask!=5:raise ValueError('unqualified layer VCA assignment')
                weight=25. if ix>=len(direct) else 100.;sha=digest({'route':route,'dependencies':routes['dependencies']})
                out+=struct.pack('<16s16s7I3f32s32sfI',identity(s['waveform_guid']),identity(guid),s['subsound_index'],r['bytes'],frames,geo['sampleRate'],geo['channels'],0,end,weight,s['pitch'],s['volume'],bytes.fromhex(r['sha256']),sha,route['source_static_db'],mask)
                records.append({'instrument_guid':guid,'key':r['key'],'frames':frames,'end':end,'pitch':s['pitch'],'db':s['volume'],'route_db':route['source_static_db'],'route_digest':sha.hex(),'vca_mask':mask})
            details.append({'event':name,'event_guid':str(event.guid),'direct':len(direct),'alternative':len(alternatives),'timeline':timeline,'points':points,'records':records,'graph':graph,'routes':routes})
    if not details or len(details)>16:raise ValueError('source event layer count')
    struct.pack_into('<I',out,8,len(details));return bytes(out),details
