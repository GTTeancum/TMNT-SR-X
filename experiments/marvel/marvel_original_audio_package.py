"""Source-qualified native event registry and bounded stream plans.

Original audio IDs are resolved from complete actual event Name/GUID data.
Native opaque handles are allocated by this owner; NOT original FMOD
Bank.getEventList index numbers. Converted asset/package bytes stay private.
Source graph refuses unsupported layered/conditional events instead of
assigning an arbitrary waveform. Mixer effects and property controllers
remain explicit source route requirements, never implicit unity.
"""
from pathlib import Path
import struct,hashlib,uuid,json,zlib,math
from marvel_fmod_source_event_catalog import (_project,_chunks,read_original_event_catalog,original_event_name)
from marvel_fmod_source_sample_graph import graph_receipt,Read,_g,property_fields

def settings(data):
    p=Read(data)
    def text():
        n=0
        for i in range(5):
            x=p.take(1)[0];n|=(x&127)<<(7*i)
            if not x&128:break
        else:raise ValueError("invalid original string length")
        return p.take(n).decode("utf8","strict")
    if text()!="ParisSerializer.SoundSettingsReadWriter":raise ValueError("wrong original SoundsSettings")
    channels=[]
    for _ in range(p.u32()):
        maximum=p.u32();name=text();play=p.u32();volume=struct.unpack("<f",p.take(4))[0];channels.append((maximum,name,play,volume))
    out={}
    for _ in range(p.u32()):
        chance,cooldown=struct.unpack("<ff",p.take(8));playback=[text() for _ in range(p.u32())];key=text()
        if not key or key in out or not math.isfinite(chance) or chance<0 or not math.isfinite(cooldown) or cooldown<0:
            raise ValueError("invalid authored sound setting")
        out[key]=(chance,cooldown,playback)
    p.end();return channels,out

def _route_nodes(banks):
    table={}
    for bank,b in banks.items():
        for c in _project(b):
            if c.tag!=b'LIST':continue
            tag=b[c.start:c.start+4]
            if tag not in (b'IBSS',b'GBSS',b'MBSS',b'BEFX',b'PEFX',b'SEFX',b'SCFX',b'VCAS',b'CTRS',b'CRVS',b'MPGS',b'MODS'):continue
            for d in _chunks(b,c.start+4,c.end):
                if d.tag==b'LCNT':continue
                if d.tag==b'LIST':
                    f=tuple(_chunks(b,d.start+4,d.end));h=f[0]
                    g=b[h.start+2:h.start+18] if h.tag==b'MODB' else b[h.start:h.start+16]
                else:g=b[d.start:d.start+16];f=(d,)
                item=(bank,tag,d,f)
                # Identical source GUID can appear in multiple banks. Actual
                # node payload must agree before selecting one source owner.
                local=(bank,tag,g)
                if local in table:raise ValueError("ambiguous same-bank routing GUID")
                table[local]=item
    return table
def route_receipt(banks,table,paths,event,allow_distinct_layers=False):
    reverse={v.bytes_le:k for k,v in paths.items()}
    g=uuid.UUID(event["event_input_bus"]).bytes_le;route=[];seen=set()
    def lookup(g,kinds):
        ls=[table[(event["bank"],k,g)] for k in kinds if (event["bank"],k,g) in table]
        ms=[table[("Master",k,g)] for k in kinds if ("Master",k,g) in table]
        if len(ls)>1 or len(ms)>1:raise ValueError("ambiguous reached typed routing node")
        local=ls[0] if ls else None;master=ms[0] if ms else None
        if local and master and local!=master:
            a=banks[local[0]][local[2].start:local[2].end];b=banks[master[0]][master[2].start:master[2].end]
            if a!=b:raise ValueError("ambiguous reached local/master routing node "+_g(g))
        node=local or master
        if not node:raise ValueError("unresolved actual routing node "+_g(g))
        return node
    def details(g,kinds):
        bank,tag,row,fields=lookup(g,kinds);b=banks[bank]
        return {"guid":_g(g),"bank":bank,"kind":tag.decode(),"path":reverse.get(g),
            "raw_sha256":hashlib.sha256(b[row.start:row.end]).hexdigest(),
            "typed_chunks":[{"tag":x.tag.decode(),"bytes":x.end-x.start,"raw":b[x.start:x.end].hex()} for x in fields]}
    dep={}
    bus_kinds=(b'IBSS',b'GBSS',b'MBSS')
    effect_kinds=(b'BEFX',b'PEFX',b'SEFX',b'SCFX')
    def add(g,kinds):
        if g!=bytes(16):
            node=details(g,kinds);dep[(g,node["kind"])]=node
    def prop_deps(prop):
        add(uuid.UUID(prop["mapping_guid"]).bytes_le,(b'MPGS',))
        for x in prop["controllers"]:
            add(uuid.UUID(x).bytes_le,(b'CTRS',))
            # Controller and curve can share same GUID, both retained.
            node=dep[(uuid.UUID(x).bytes_le,"CTRS")]
            raw=bytes.fromhex(next(t["raw"] for t in node["typed_chunks"] if t["tag"]=="CTRL"))
            if len(raw)!=52:raise ValueError("unsupported controller extent")
            add(raw[32:48],(b'CRVS',))
        for x in prop["modulators"]:add(uuid.UUID(x).bytes_le,(b'MODS',))
    def bus_walk(g,local):
        result=[];seen=set()
        while g!=bytes(16):
            if g in seen:raise ValueError("cyclic original audio route")
            seen.add(g);bank,tag,row,fields=lookup(g,bus_kinds);b=banks[bank]
            if tag not in (b'IBSS',b'GBSS',b'MBSS') or (local and bank!=event["bank"]):raise ValueError("nonbus route")
            head=fields[0];raw=b[head.start:head.end]
            if len(raw)!=42 or raw[:16]!=g or int.from_bytes(raw[16:18],"little")!=24:raise ValueError("unknown bus route")
            bus=next(x for x in fields if x.tag==b'BUS ')
            p=Read(b[bus.start:bus.end]);flags,layout=struct.unpack("<II",p.take(8))
            pre=p.elems(16);post=p.elems(16);p.u16();db,pitch=struct.unpack("<ff",p.take(8));vca=p.elems(16)
            maxpoly,limit=struct.unpack("<ii",p.take(8));pre_layout=p.elems(4);post_layout=p.elems(4)
            objectpan,port=struct.unpack("<iI",p.take(8));p.end()
            if not math.isfinite(db) or not math.isfinite(pitch):raise ValueError("invalid source bus scalar")
            props=property_fields(b,fields)
            for x in pre+post:add(x,effect_kinds)
            for x in vca:add(x,(b'VCAS',))
            for prop in props:prop_deps(prop)
            result.append({**details(g,bus_kinds),"volume_db":db,"pitch":pitch,"flags":flags,"layout":layout,
                "pre_effects":list(map(_g,pre)),"post_effects":list(map(_g,post)),"vca":list(map(_g,vca)),"properties":props})
            g=raw[18:34]
        return result
    global_route=bus_walk(g,False)
    master=event["master_track"];items={x["instrument_guid"]:x for x in event["samples"]+event["playlists"]}
    parents={}
    for x in event["playlists"]:
        for child in x["entries"]:
            if child["guid"] in parents:raise ValueError("ambiguous inherited source track")
            parents[child["guid"]]=x["instrument_guid"]
    def effective_track(x):
        seen=set()
        while True:
            if x["instrument_guid"] in seen:raise ValueError("cyclic playlist track")
            seen.add(x["instrument_guid"])
            track=x["route_guid"]
            if track!=str(uuid.UUID(int=0)):return track
            parent=parents.get(x["instrument_guid"])
            if not parent:raise ValueError("unqualified source track inheritance")
            x=items[parent]
    local_routes=[]
    for sample in event["samples"]:
        track=effective_track(sample);local=bus_walk(uuid.UUID(track).bytes_le,True)
        if not local or local[-1]["guid"]!=master:raise ValueError("event local track did not reach exact source master track")
        local_routes.append(local)
    if not local_routes or (not allow_distinct_layers and any(x!=local_routes[0] for x in local_routes[1:])):
        raise ValueError("distinct layered local tracks need actual layered source mixer")
    route=local_routes[0]+global_route
    # Instrument control/modulation graph dependencies, exact source.
    for item in event["samples"]+event["playlists"]:
        for prop in item.get("properties",[]):prop_deps(prop)
    if allow_distinct_layers:
        return {"layers":[{"instrument_guid":sample["instrument_guid"],"route":local+global_route,
            "source_static_db":sum(x["volume_db"] for x in local+global_route),
            "source_static_pitch":sum(x["pitch"] for x in local+global_route)}
            for sample,local in zip(event["samples"],local_routes)],"dependencies":list(dep.values())}
    return {"route":route,"dependencies":list(dep.values()),"source_static_db":sum(x["volume_db"] for x in route),
        "source_static_pitch":sum(x["pitch"] for x in route)}

def _qualify_random_mapping(prop,route):
    # Source mapping carried by exact reached property; no assumed percent
    # range. InitialSeek 0..1 -> 0..100, Pitch -1..1 -> -24..24.
    index=prop["index"]
    method,points=({11:(1,(0.,0.,1.,100.)),1:(2,(-1.,-24.,1.,24.))})[index]
    if (prop["method_raw"],prop["type_raw"])!=(method,0):raise ValueError("unqualified source random property method")
    g=prop["mapping_guid"]
    nodes=[n for n in route["dependencies"] if n["kind"]=="MPGS" and n["guid"]==g]
    if len(nodes)!=1:raise ValueError("unqualified source random mapping")
    chunks=nodes[0]["typed_chunks"]
    if len(chunks)!=1 or chunks[0]["tag"]!="MAP ":raise ValueError("unqualified source random mapping body")
    raw=bytes.fromhex(chunks[0]["raw"])
    if len(raw)!=36 or _g(raw[:16])!=g or struct.unpack_from("<HH4f",raw,16)!=(5,8,*points):
        raise ValueError("unqualified source random mapping geometry")

def _plan(graph,pcm,route):
    if graph["unresolved"] or graph["event_properties"] or len(graph["timelines"])!=1:raise ValueError("unsupported event graph")
    tl=graph["timelines"][0];ss=graph["samples"];pl=graph["playlists"]
    if tl["triggered"] or tl["sustain_raw"]:raise ValueError("unsupported triggered/sustained timeline")
    direct_single=(len(ss)==1 and not pl and not tl["locked"] and not tl["triggered"] and
        graph["event_triggered_instruments"]==[ss[0]["instrument_guid"]] and ss[0]["edge"]=="event-triggered instrument")
    if not ss or any(s["instrument_flags_raw"] or s["trigger_chance_percent"]!=100 or s["trigger_delay_min"] or
        s["trigger_delay_max"] or tuple(s["quantization_raw"])!=(0,0) or s["evaluator_bytes"] or s["initial_seek"] or
        (s["initial_seek_percent"] and not direct_single) or s["auto_pitch_reference"]!=1 or s["auto_pitch_at_minimum"] for s in ss):
        raise ValueError("unsupported instrument behavior")
    loop_kind=0;selection=0;loop_first=0;timeline_end=0;automation=0;seek_base=seek_amount=pitch_amount=0
    ordered=ss;weights=[100.]
    if tl["locked"]:
        if len(ss)!=1 or len(tl["locked"])!=1 or pl:raise ValueError("layered timeline unsupported")
        t=tl["locked"][0]
        if t["guid"]!=ss[0]["instrument_guid"] or t["start_raw"] or ss[0]["instrument_loop_count_raw"]:raise ValueError("timeline trigger")
        timeline_end=t["length_raw"]
        if tl["transitions"]:
            if len(tl["transitions"])!=1:raise ValueError("multiple transition regions")
            tr=tl["transitions"][0];m=[m for m in tl["named_markers"] if m["guid"]==tr["destination_guid"]]
            if len(m)!=1 or not 0<tr["start_raw"]<=timeline_end or tr["end_raw"]!=tr["start_raw"] or tr["evaluator_bytes"] or tuple(tr["quantization_raw"])!=(0,0) or tr["chance_percent"]!=100 or tr["flags_raw"]!=2 or tr["transition_timeline_raw"] or m[0]["position_raw"]+m[0]["length_raw"]!=tr["start_raw"]:
                raise ValueError("unqualified original timeline loop")
            loop_kind=2;loop_first=m[0]["position_raw"];timeline_end=tr["start_raw"]
        elif tl["named_markers"]:raise ValueError("unresolved timeline markers")
        automation=1 if ss[0].get("properties") else 0
    else:
        if tl["transitions"] or tl["named_markers"]:raise ValueError("unresolved action-sheet timeline")
        if direct_single:
            # Actual standalone original event-triggered source sample,
            # e.g. waiting BugM EatingMeat loop. Separate source authored
            # loop count and original random seek property from waveform.
            a=ss[0];loop=a["instrument_loop_count_raw"]
            if loop==-1:loop_kind=1
            elif loop!=0:raise ValueError("unsupported direct source loop")
            if a.get("properties"):
                if not loop_kind or len(a["properties"])!=1:raise ValueError("unqualified direct source automation")
                prop=a["properties"][0]
                if (prop["index"],prop["method_raw"],prop["type_raw"])!=(11,1,0) or len(prop["modulators"])!=1 or prop["controllers"]:
                    raise ValueError("unqualified direct source random seek")
                _qualify_random_mapping(prop,route)
                mod=prop["modulators"][0];deps={x["guid"]:x for x in route["dependencies"] if x["kind"]=="MODS"};body=bytes.fromhex(next(x["raw"] for x in deps[mod]["typed_chunks"] if x["tag"]=="MODB"))
                if len(body)!=50 or int.from_bytes(body[:2],"little")!=44 or _g(body[2:18])!=mod or _g(body[18:34])!=a["instrument_guid"] or struct.unpack_from("<iii",body,34)!=(11,1,0):raise ValueError("unqualified source direct random modulator")
                seek_base=a["initial_seek_percent"];seek_amount=struct.unpack_from("<f",body,46)[0]
                if seek_base!=50 or not 0<seek_amount<=100:raise ValueError("unsupported authored direct seek")
                automation|=2
            elif a["initial_seek_percent"]:raise ValueError("unqualified source direct seek")
        elif len(pl)==1 and len(ss)==1:
            if pl[0]["play_mode_raw"]!=0 or pl[0]["selection_mode_raw"]!=1 or pl[0]["entries"]!=[{"guid":ss[0]["instrument_guid"],"weight":100.0}]:
                raise ValueError("unqualified single source playlist")
        elif len(pl)==2 and len(ss)>1:
            a,b=pl
            if a["play_mode_raw"]!=0 or a["selection_mode_raw"]!=1 or a["entries"]!=[{"guid":b["instrument_guid"],"weight":100.0}] or b["play_mode_raw"]!=2 or b["selection_mode_raw"]!=1:
                raise ValueError("unqualified nested SmartRandom playlist")
            by={s["instrument_guid"]:s for s in ss}
            ordered=[by[x["guid"]] for x in b["entries"]];weights=[x["weight"] for x in b["entries"]]
            if len(ordered)!=len(ss) or len(set(weights))!=1 or abs(sum(weights)-100)>1e-3:raise ValueError("unsupported weighted shuffle")
            selection=2
            loops={s["instrument_loop_count_raw"] for s in ss}
            if loops=={-1}:loop_kind=1
            elif loops!={0}:raise ValueError("mixed loop behavior")
            if b.get("properties"):
                # Original initial-seek percent property: actual 0..100
                # mapping, random amount and 50% base. Preserve raw owner
                # proof; runtime source mixer qualifies it independently.
                if len(b["properties"])!=1 or b["properties"][0]["index"] not in (1,11) or len(b["properties"][0]["modulators"])!=1 or b["properties"][0]["controllers"]:
                    raise ValueError("unsupported playlist property")
                prop=b["properties"][0];index=prop["index"];mod=prop["modulators"][0]
                _qualify_random_mapping(prop,route)
                deps={x["guid"]:x for x in route["dependencies"] if x["kind"]=="MODS"}
                node=deps[mod];chunks=node["typed_chunks"];body=bytes.fromhex(next(x["raw"] for x in chunks if x["tag"]=="MODB"))
                if len(body)!=50 or int.from_bytes(body[:2],"little")!=44 or _g(body[2:18])!=mod or _g(body[18:34])!=b["instrument_guid"] or struct.unpack_from("<iii",body,34)!=(index,1,0):
                    raise ValueError("unqualified source random modulator")
                amount=struct.unpack_from("<f",body,46)[0]
                if index==11:
                    seek_amount=amount;seek_base=b["initial_seek_percent"];automation|=2
                    if seek_base!=50 or not 0<seek_amount<=100:raise ValueError("source seek range")
                else:
                    pitch_amount=amount;automation|=4
                    if not 0<pitch_amount<=100:raise ValueError("source pitch modulation")
        else:raise ValueError("unsupported layered action event")
        if not direct_single and any(s.get("properties") for s in ss):raise ValueError("unsupported action instrument property")
    if route["source_static_pitch"]!=0:raise ValueError("source bus pitch not yet supported")
    # Preserve the actual authored enclosing playlist pitch in the
    # variant's scalar base. Instrument pitch is a semitone property;
    # nested playback composes pitch ratios (semitone sum). Source
    # runtime must still own SmartRandom + mapped modulation separately.
    # Nonzero parent volume is not silently projected by this path.
    if any(x["volume"] for x in pl):raise ValueError("unsupported enclosing playlist volume")
    parent_pitch=sum(x["pitch"] for x in pl)
    entries=[]
    for s,w in zip(ordered,weights):
        r=pcm[s["subsound_index"]];g=r["geometry"]
        if g["numberOfSamples"]<=0 or g["sampleRate"]!=48000 or g["channels"] not in (1,2) or g["loopingInfo"] is not None:
            raise ValueError("unsupported source decoded waveform geometry")
        first=s["left_trim_raw"];end=first+timeline_end if timeline_end else g["numberOfSamples"]
        # Authored time-locked loop can end one 48k timeline frame after the
        # original waveform has exhausted (e.g. source illustrated music).
        # Keep exact physical end and timeline end distinct; never extend
        # PCM bytes or relocate the source transition marker.
        if (loop_kind==2 and first==0 and end==g["numberOfSamples"]+1):
            end=g["numberOfSamples"]
        if not 0<=first<end<=g["numberOfSamples"]:raise ValueError("source trim extent")
        if loop_kind==2 and not first<=loop_first<end:raise ValueError("source loop range")
        entries.append((dict(s,pitch=s["pitch"]+parent_pitch),r,first,end,w))
    return {"selection":selection,"loop_kind":loop_kind,"loop_first":loop_first,"timeline_end":timeline_end,
        "automation":automation,"seek_base":seek_base,"seek_amount":seek_amount,"pitch_amount":pitch_amount,"entries":entries}

def produce(package_root,original_audio,decoded_settings,closures):
    paths,events,_=read_original_event_catalog(original_audio)
    channels,infos=settings(decoded_settings)
    if channels:raise ValueError("original SoundSettings playback channels not implemented")
    banks={n:(Path(original_audio)/(n+".bank")).read_bytes() for n in ("Master","MUS","SFX")}
    table=_route_nodes(banks);plans={};details={}
    for closure in closures:
        bank=closure["source_bank"];pcm={x["subsound_index"]:x for x in closure["pcm"]}
        for saved in closure["source_associations"]:
            e=next(x for x in events if str(x.guid)==saved["event_guid"] and x.bank==bank)
            graph=graph_receipt(banks[bank],e);route=route_receipt(banks,table,paths,graph);plan=_plan(graph,pcm,route)
            for _,r,_,_,_ in plan["entries"]:
                blob=(Path(package_root)/r["key"]).read_bytes()
                if len(blob)!=r["bytes"] or hashlib.sha256(blob).hexdigest()!=r["sha256"]:raise ValueError("actual PCM changed")
            route_hash=hashlib.sha256(json.dumps(route,sort_keys=True,separators=(",",":")).encode()).digest()
            plans[e.guid]=(graph,route,route_hash,plan);details[str(e.guid)]={"graph":graph,"route":route,"plan":{k:v for k,v in plan.items() if k!="entries"}}
    ordered=sorted((e for e in events if e.path is not None),key=lambda e:original_event_name(e)[0])
    if len(ordered)>65535 or len(plans)>32:raise ValueError("native source registry extent")
    out=bytearray(struct.pack("<4sHHII32s",b"MAU1",1,0,len(ordered),len(plans),hashlib.sha256(decoded_settings).digest()))
    p_index={g:i+1 for i,g in enumerate(plans)}
    for e in ordered:
        name,music,vo=original_event_name(e);n=name.encode("utf8")
        chance,cooldown,playbacks=infos.get(name,(1.,0.,[]))
        if playbacks:raise ValueError("unsupported original playback channels")
        out+=struct.pack("<16sBBHffHH",e.guid.bytes_le,int(music)|int(vo)*2,("Master","MUS","SFX").index(e.bank),len(n),chance,cooldown,p_index.get(e.guid,0),0)+n
    for g,(graph,route,route_hash,plan) in plans.items():
        out+=struct.pack("<16sI4BIIffff32s",g.bytes_le,graph["raw_event_flags"],len(plan["entries"]),plan["selection"],plan["loop_kind"],int(plan["automation"]),plan["timeline_end"],plan["loop_first"],route["source_static_db"],plan["seek_base"],plan["seek_amount"],plan["pitch_amount"],route_hash)
        for s,r,first,end,weight in plan["entries"]:
            out+=struct.pack("<16s16s7I3f32s",uuid.UUID(s["waveform_guid"]).bytes_le,uuid.UUID(s["instrument_guid"]).bytes_le,
                s["subsound_index"],r["bytes"],r["geometry"]["numberOfSamples"],r["geometry"]["sampleRate"],r["geometry"]["channels"],first,end,
                weight,s["pitch"],s["volume"],bytes.fromhex(r["sha256"]))
    return bytes(out),details
