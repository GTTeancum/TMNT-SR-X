"""Ordinary unencrypted FEV 0x8e / FSB5 source association receipt.

Bounded subset, metadata only. Structural references follow FModBankParser
(open-source Apache-2.0) EventNode, TimelineNode, InstrumentNode,
WaveformResourceNode, FTriggerBox and PlaylistNode definitions:
https://github.com/Masusder/FModBankParser/tree/main/FModBankParser .
No encryption/protection handling, no inferred runtime SoundID, no fake
audio. A resolved sample association is not an FMOD event player: parameter
layouts, transition regions, loop flags, routing, automation, timing and
playlist selection must still be executed by a real source-equivalent owner.
"""
from pathlib import Path
import struct, uuid
from marvel_fmod_source_event_catalog import (_project,_chunks,_one,
    read_string_bank,read_event_membership)

class Read:
    def __init__(self,b): self.b=b;self.i=0
    def take(self,n):
        if n<0 or self.i+n>len(self.b):raise ValueError("truncated source metadata")
        p=self.b[self.i:self.i+n];self.i+=n;return p
    def u16(self):return struct.unpack("<H",self.take(2))[0]
    def u32(self):return struct.unpack("<I",self.take(4))[0]
    def x16(self):
        x=self.u16()
        return (x&32767)|(self.u16()<<15) if x&32768 else x
    def elems(self,width):
        raw=self.x16();n=raw>>1
        if not n:return ()
        if not raw&1 or self.u16()!=width:raise ValueError("unsupported exact source element width")
        return tuple(self.take(width) for _ in range(n))
    def versioned(self):
        raw=self.x16()
        if raw>>1 and raw&1:raise ValueError("unsupported source versioned count")
        return tuple(self.take(self.u16()) for _ in range(raw>>1))
    def end(self):
        if self.i!=len(self.b):raise ValueError("unparsed source fields")

def _g(b):return str(uuid.UUID(bytes_le=b))
def _tables(b):
    root=_project(b);out={}
    configs={b'TLNS':(b'TMLN',b'TLNB'),b'WAIS':(b'WAIT',b'WAIB'),b'MUIS':(b'MUIT',b'MUIB'),
        b'SPIS':(b'SPIT',b'SPIB'),b'EVIS':(b'EVIT',b'EVIB'),b'PRIS':(b'PRIT',b'PRIB'),
        b'CMDS':(b'CMDI',b'CMDB'),b'PMLS':(b'PMLO',b'PMLB')}
    for table,(row_tag,head_tag) in configs.items():
        c=_one(root,lambda x:x.tag==b'LIST' and b[x.start:x.start+4]==table)
        rows=tuple(_chunks(b,c.start+4,c.end))
        if not rows:continue
        if rows[0].tag!=b'LCNT' or rows[0].end-rows[0].start!=4 or int.from_bytes(b[rows[0].start:rows[0].end],'little')!=len(rows)-1:
            raise ValueError("invalid source metadata list count")
        for row in rows[1:]:
            if row.tag!=b'LIST' or b[row.start:row.start+4]!=row_tag:raise ValueError("unrecognized source row")
            fields=tuple(_chunks(b,row.start+4,row.end));head=_one(fields,lambda x:x.tag==head_tag)
            g=b[head.start:head.start+16]
            if len(g)!=16 or g in out:raise ValueError("ambiguous source graph GUID")
            out[g]=(table,head,fields)
    c=_one(root,lambda x:x.tag==b'LIST' and b[x.start:x.start+4]==b'WAVS')
    rows=tuple(_chunks(b,c.start+4,c.end))
    if rows and (rows[0].tag!=b'LCNT' or int.from_bytes(b[rows[0].start:rows[0].end],'little')!=len(rows)-1):raise ValueError("WAVS count")
    for row in rows[1:]:
        if row.tag!=b'WAV ' or row.end-row.start!=30:raise ValueError("unsupported waveform resource")
        g=b[row.start:row.start+16]
        if g in out:raise ValueError("duplicate waveform GUID")
        out[g]=(b'WAVS',row,(row,))
    return out

def event_fields(raw):
    p=Read(raw);event,snapshot,timeline,input_bus,master=(p.take(16) for _ in range(5))
    poly,priority,limit,schedule=struct.unpack("<iiBi",p.take(13))
    param=p.elems(16);fp=p.versioned();sp=p.versioned()
    doppler,limit2,cooldown,flags=struct.unpack("<fifI",p.take(16))
    tracks=p.elems(16);param_ids=p.elems(8);instruments=p.elems(16)
    minimum,maximum=struct.unpack("<ff",p.take(8));p.end()
    return {"event":event,"snapshot":snapshot,"timeline":timeline,"input_bus":input_bus,"master":master,
        "parameter_layouts":param,"user_float_properties":fp,"user_string_properties":sp,
        "non_master_tracks":tracks,"parameter_ids":param_ids,"event_triggered_instruments":instruments,
        "polyphony":poly,"priority":priority,"limit_raw":limit,"scheduling_mode":schedule,
        "doppler":doppler,"limit2_raw":limit2,"cooldown":cooldown,"flags_raw":flags,"minmax_distance":(minimum,maximum)}

def timeline_fields(raw):
    p=Read(raw);g=p.take(16)
    triggered=p.elems(24);locked=p.elems(24)
    def trigger(x):
        return {"guid":x[:16],"start_raw":int.from_bytes(x[16:20],"little"),"length_raw":int.from_bytes(x[20:24],"little")}
    sustain=p.versioned()
    # Named/tempo marker lists can contain version-specific structures. Retain
    # exact bytes as a blocker/evidence, don't infer transition/loop behavior.
    named=p.x16();markers=[]
    if named>>1:
        # Source new timeline serializer uses versioned named-marker
        # rows, variable width when even count encoding. The previous
        # fixed one-row path failed actual multi-marker music.
        if named&1:raise ValueError("unsupported fixed-width named-marker format")
        for _ in range(named>>1):
            m=Read(p.take(p.u16()));mg=m.take(16);pos=m.u32();name=m.take(m.x16()).decode("utf8","strict");length=m.u32();m.end()
            markers.append({"guid":_g(mg),"position_raw":pos,"name":name,"length_raw":length})
    tempo=[]
    for m in p.elems(32):
        mg=m[:16];signature,pos,bpm=struct.unpack_from("<qIf",m,16)
        tempo.append({"guid":_g(mg),"time_signature_raw":signature,"position_raw":pos,"tempo":bpm})
    p.end()
    return {"guid":g,"triggered":[trigger(x) for x in triggered],"locked":[trigger(x) for x in locked],
        "sustain_raw":[x.hex() for x in sustain],"named_markers":markers,"tempo_markers":tempo}

def _quantization(p):
    unit=p.u32()
    return unit,p.u32() if unit<=2 else 0

def transition_fields(data,fields):
    lists=[x for x in fields if x.tag==b"LIST" and data[x.start:x.start+4]==b"TRNS"]
    if not lists:return []
    if len(lists)!=1:raise ValueError("ambiguous source transition list")
    x=lists[0];rows=tuple(_chunks(data,x.start+4,x.end))
    if not rows:return []
    if rows[0].tag!=b"LCNT" or rows[0].end-rows[0].start!=4 or int.from_bytes(data[rows[0].start:rows[0].end],"little")!=len(rows)-1:raise ValueError("source transition list count")
    out=[]
    for row in rows[1:]:
        if row.tag!=b"LIST" or data[row.start:row.start+4]!=b"TRAN":raise ValueError("unsupported transition row")
        children=tuple(_chunks(data,row.start+4,row.end));head=_one(children,lambda c:c.tag==b"TRNB")
        p=Read(data[head.start:head.end]);g,dest=p.take(16),p.take(16);start,end=struct.unpack("<II",p.take(8))
        evaluators=p.take(p.u32());quant=_quantization(p);chance,flags=struct.unpack("<fI",p.take(8));p.end()
        trtl=_one(children,lambda c:c.tag==b"TRTL")
        out.append({"guid":_g(g),"destination_guid":_g(dest),"start_raw":start,"end_raw":end,
            "evaluator_bytes":evaluators.hex(),"quantization_raw":quant,"chance_percent":chance,"flags_raw":flags,
            "transition_timeline_raw":data[trtl.start:trtl.end].hex()})
    return out

def property_fields(data,fields):
    out=[]
    props=[x for x in fields if x.tag==b"LIST" and data[x.start:x.start+4]==b"PRPS"]
    if len(props)>1:raise ValueError("ambiguous source property list")
    if not props:return out
    rows=tuple(_chunks(data,props[0].start+4,props[0].end))
    if not rows:return out
    if rows[0].tag!=b"LCNT" or rows[0].end-rows[0].start!=4 or int.from_bytes(data[rows[0].start:rows[0].end],"little")!=len(rows)-1:raise ValueError("source property list count")
    for row in rows[1:]:
        if row.tag!=b"PROP":raise ValueError("unsupported property row")
        p=Read(data[row.start:row.end]);index,method,typ=struct.unpack("<IHH",p.take(8));mapping=p.take(16)
        controllers=p.elems(16);modulators=p.elems(16);p.end()
        out.append({"index":index,"method_raw":method,"type_raw":typ,"mapping_guid":_g(mapping),
            "controllers":[_g(x) for x in controllers],"modulators":[_g(x) for x in modulators]})
    return out

def instrument_fields(raw):
    p=Read(raw);timeline=p.take(16);volume,pitch,loop,flags=struct.unpack("<ffii",p.take(16))
    offset3d,chance,delay_min,delay_max=struct.unpack("<4f",p.take(16))
    quant=_quantization(p);control=p.take(16);auto_pitch,initial_seek,max_poly=struct.unpack("<ffi",p.take(12))
    if p.u16()!=24:raise ValueError("unknown source routable width")
    route=p.take(16);layout,mask=struct.unpack("<II",p.take(8));poly_limit,trim,seek_pct,pitch_min=struct.unpack("<iIff",p.take(16))
    evaluators=p.take(p.u32());p.end()
    return {"volume":volume,"pitch":pitch,"instrument_loop_count_raw":loop,"instrument_flags_raw":flags,
        "instrument_timeline":_g(timeline),"offset_3d":offset3d,"trigger_chance_percent":chance,
        "trigger_delay_min":delay_min,"trigger_delay_max":delay_max,"quantization_raw":quant,
        "control_parameter":_g(control),"auto_pitch_reference":auto_pitch,"initial_seek":initial_seek,
        "maximum_polyphony":max_poly,"route_guid":_g(route),"output_layout":layout,"channel_mask":mask,
        "polyphony_limit_raw":poly_limit,"left_trim_raw":trim,"initial_seek_percent":seek_pct,
        "auto_pitch_at_minimum":pitch_min,"evaluator_bytes":evaluators.hex()}

def fsb_metadata(data):
    top=tuple(_chunks(data,12,len(data)));snd=_one(top,lambda x:x.tag==b'SND ')
    root=_project(data);h=_one(root,lambda x:x.tag==b'SNDH')
    p=Read(data[h.start:h.end]);entries=p.elems(8);p.end()
    if len(entries)!=1:raise ValueError("multiple source sample banks not supported")
    off,size=struct.unpack("<II",entries[0])
    if off<snd.start or off+size>snd.end or data[off:off+4]!=b'FSB5':
        raise ValueError("only ordinary clear FSB5 supported")
    if size<60:raise ValueError("short FSB5")
    version,count,sh,nt,sd,codec=struct.unpack_from("<6I",data,off+4)
    if version!=1 or not count or off+60+sh+nt+sd>off+size or nt<count*4:
        raise ValueError("unsupported FSB5 extent")
    names=data[off+60+sh:off+60+sh+nt]
    result=[]
    for i in range(count):
        z=struct.unpack_from("<I",names,4*i)[0]
        if z<count*4 or z>=nt:raise ValueError("FSB5 name offset")
        result.append(names[z:names.index(0,z)].decode("utf8","strict"))
    return {"offset":off,"extent":size,"count":count,"codec":codec,"names":result}

def graph_receipt(data,event):
    tables=_tables(data);fsb=fsb_metadata(data)
    project=_project(data);evts=_one(project,lambda c:c.tag==b'LIST' and data[c.start:c.start+4]==b'EVTS')
    row=_one(_chunks(data,evts.start+4,evts.end),lambda x:x.start<event.event_record_offset<x.end)
    e=_one(_chunks(data,row.start+4,row.end),lambda x:x.tag==b'EVTB')
    meta=event_fields(data[e.start:e.end])
    if meta["event"]!=event.guid.bytes_le:raise ValueError("detached event receipt")
    refs=[];unresolved=[];visited=set();timelines=[];playlists=[]
    stack=[(meta["timeline"],"event timeline")]+[(x,"event-triggered instrument") for x in meta["event_triggered_instruments"]]
    for x in meta["parameter_layouts"]:unresolved.append({"guid":_g(x),"reason":"parameter layout graph not yet implemented"})
    while stack:
        guid,edge=stack.pop(0)
        if guid==bytes(16) or guid in visited:continue
        visited.add(guid)
        if guid not in tables:
            unresolved.append({"guid":_g(guid),"reason":"unresolved typed source node"});continue
        table,head,fields=tables[guid];raw=data[head.start:head.end]
        if table==b'TLNS':
            t=timeline_fields(raw)
            timelines.append({"guid":_g(guid),"triggered":[{**x,"guid":_g(x["guid"])} for x in t["triggered"]],
                "locked":[{**x,"guid":_g(x["guid"])} for x in t["locked"]],
                "sustain_raw":t["sustain_raw"],"named_markers":t["named_markers"],"tempo_markers":t["tempo_markers"],
                "transitions":transition_fields(data,fields)})
            stack+= [(x["guid"],"timeline trigger") for x in t["triggered"]+t["locked"]]
            continue
        if table not in (b'WAIS',b'MUIS',b'SPIS'):
            unresolved.append({"guid":_g(guid),"reason":"unsupported "+table.decode()});continue
        inst=_one(fields,lambda x:x.tag==b'INST')
        if inst.end-inst.start<32:raise ValueError("short instrument metadata")
        timeline=data[inst.start:inst.start+16]
        stack.append((timeline,"instrument timeline"))
        details={"instrument_guid":_g(guid),"edge":edge,**instrument_fields(data[inst.start:inst.end]),
            "instrument_metadata_hex":data[inst.start:inst.end].hex(),"properties":property_fields(data,fields)}
        if table==b'WAIS':
            if len(raw)!=32:raise ValueError("unsupported waveform instrument body")
            resource=raw[16:32];item=tables.get(resource)
            if not item or item[0]!=b'WAVS':raise ValueError("missing waveform resource")
            wav=item[1];body=data[wav.start:wav.end]
            payload,bank,sub,loading=struct.unpack_from("<HiiI",body,16)
            if payload!=12 or bank!=0 or not 0<=sub<fsb["count"]:raise ValueError("invalid source waveform association")
            refs.append({**details,"waveform_guid":_g(resource),"sound_bank_index":bank,"subsound_index":sub,
                "sample_name":fsb["names"][sub],"source_loading_mode_raw":loading,"resource_offset":wav.start})
        else:
            pl=_one(fields,lambda x:x.tag==b'PLST')
            p=Read(data[pl.start:pl.end]);play,selection=struct.unpack("<ii",p.take(8));entries=p.elems(20);p.end()
            rows=[{"guid":_g(x[:16]),"weight":struct.unpack_from("<f",x,16)[0]} for x in entries]
            playlists.append({**details,"play_mode_raw":play,"selection_mode_raw":selection,"entries":rows})
            stack += [(x[:16],"playlist entry") for x in entries]
    return {"event_guid":_g(meta["event"]),"event_path":event.path,"bank":event.bank,"raw_event_flags":meta["flags_raw"],
        "event_triggered_instruments":[_g(x) for x in meta["event_triggered_instruments"]],
        "timeline_guid":_g(meta["timeline"]),"event_input_bus":_g(meta["input_bus"]),"master_track":_g(meta["master"]),
        "event_properties":property_fields(data,tuple(_chunks(data,row.start+4,row.end))),"timelines":timelines,"playlists":playlists,"samples":refs,
        "unresolved":unresolved,"fsb":{k:v for k,v in fsb.items() if k!="names"},
        "scope":"Source sample associations; not executable audio/loop parity or runtime index."}
