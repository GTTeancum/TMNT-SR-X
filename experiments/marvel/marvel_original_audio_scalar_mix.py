"""Original FMOD scalar VCA source projection: not a DSP implementation.
The actual game sets Vol_Master/MUS/SFX/VO from source EngineSettings/save.
Read the exact parameter-layout->controller->curve->mapping->VCA graph
from the ordinary original Master bank and actual selected event route.
Keep the original authored bus/effect chain requirement separate.
"""
from pathlib import Path
import hashlib,struct,json,uuid,math
from marvel_fmod_source_event_catalog import _project,_chunks,_one,read_string_bank
from marvel_fmod_source_sample_graph import Read,_g,property_fields

NAMES=(("Vol_Master","vca:/Master"),("Vol_MUS","vca:/MUS"),("Vol_SFX","vca:/SFX"),("Vol_VO","vca:/VO"))
def source_nodes(data,tag,child=None):
    c=_one(_project(data),lambda x:x.tag==b'LIST' and data[x.start:x.start+4]==tag)
    rows=tuple(_chunks(data,c.start+4,c.end))
    if not rows or rows[0].tag!=b'LCNT' or rows[0].end-rows[0].start!=4 or int.from_bytes(data[rows[0].start:rows[0].end],'little')!=len(rows)-1:
        raise ValueError("invalid actual Master source node count")
    result={}
    for row in rows[1:]:
        if child:
            if row.tag!=b'LIST' or data[row.start:row.start+4]!=child:raise ValueError("unknown typed row")
            fields=tuple(_chunks(data,row.start+4,row.end));head=fields[0]
        else:fields=(row,);head=row
        g=data[head.start:head.start+16]
        if len(g)!=16 or g in result:raise ValueError("ambiguous source node")
        result[g]=(head,fields)
    return result
def produce_master_scalar_mix(original_audio,maud,source_plan_details):
    root=Path(original_audio);data=(root/'Master.bank').read_bytes()
    names=read_string_bank((root/'Master.strings.bank').read_bytes())
    vcas=source_nodes(data,b'VCAS',b'VCA ');params=source_nodes(data,b'PRMS',b'PARM')
    layouts=source_nodes(data,b'PMLS',b'PMLO');ctrl=source_nodes(data,b'CTRS')
    curves=source_nodes(data,b'CRVS');maps=source_nodes(data,b'MPGS')
    bindings=[]
    for index,(parameter_name,vca_path) in enumerate(NAMES):
        pg=names["parameter:/"+parameter_name].bytes_le;vg=names[vca_path].bytes_le
        ph,_=params[pg];p=Read(data[ph.start:ph.end]);assert p.take(16)==pg
        flags,typ=struct.unpack("<II",p.take(8));name=p.take(p.x16()).decode("utf8","strict")
        minimum,maximum,default,velocity,seek,seek_down=struct.unpack("<6f",p.take(24));labels=p.versioned();p.end()
        if flags!=1 or typ!=0 or name!=parameter_name or (minimum,maximum,default,velocity,seek,seek_down)!=(0.,1.,1.,0.,0.,0.) or labels:
            raise ValueError("unqualified actual global source volume parameter")
        vh,vfields=vcas[vg];p=Read(data[vh.start:vh.end])
        if p.take(16)!=vg:raise ValueError("VCA GUID")
        strips=p.elems(16);size=p.u16();base_db,pitch=struct.unpack("<ff",p.take(8));nested=p.elems(16);p.end()
        if size!=8 or (base_db,pitch)!=(0.,0.) or nested:raise ValueError("unexpected source VCA mix")
        props=property_fields(data,vfields)
        if len(props)!=1 or (props[0]["index"],props[0]["method_raw"],props[0]["type_raw"])!=(0,2,1) or len(props[0]["controllers"])!=1 or props[0]["modulators"]:
            raise ValueError("unexpected original VCA property")
        prop=props[0];cg=uuid.UUID(prop["controllers"][0]).bytes_le;mg=uuid.UUID(prop["mapping_guid"]).bytes_le
        matches=[]
        for lg,(h,fields) in layouts.items():
            q=Read(data[h.start:h.end])
            if q.take(16)!=lg:raise ValueError("layout GUID")
            if q.take(16)!=pg:continue
            if q.elems(16) or q.u32()!=1:raise ValueError("source parameter layout")
            q.end();co=_one(fields,lambda x:x.tag==b'CTRO');q=Read(data[co.start:co.end]);owners=q.elems(16);q.end()
            if cg in owners:matches.append(lg)
        if len(matches)!=1:raise ValueError("unbound actual global parameter controller")
        h,_=ctrl[cg];q=Read(data[h.start:h.end])
        if q.take(16)!=cg or q.take(16)!=vg:raise ValueError("controller owner")
        curve_guid=q.take(16)
        if q.u32()!=0:raise ValueError("controller property index")
        q.end();h,_=curves[curve_guid];q=Read(data[h.start:h.end])
        if q.take(16)!=curve_guid or q.take(16)!=cg:raise ValueError("curve owner GUID")
        points=[struct.unpack("<fffI",x) for x in q.elems(16)];q.end()
        if len(points)!=2 or points[0][0]!=0 or points[1][0]!=1 or any(x[2]!=0 or x[3]!=0 for x in points):
            raise ValueError("nonlinear source VCA curve not implemented")
        h,_=maps[mg];q=Read(data[h.start:h.end])
        if q.take(16)!=mg:raise ValueError("source mapping GUID")
        map_points=[struct.unpack("<ff",x) for x in q.elems(8)];q.end()
        if len(map_points)<2 or any(not all(map(math.isfinite,x)) for x in map_points) or any(a[0]>=b[0] for a,b in zip(map_points,map_points[1:])):
            raise ValueError("source VCA map")
        if points[0][1]<map_points[0][0] or points[1][1]>map_points[-1][0]:raise ValueError("source curve outside VCA map")
        bindings.append({"index":index,"parameter":parameter_name,"parameter_guid":_g(pg),"layout_guid":_g(matches[0]),"vca_path":vca_path,
            "vca_guid":_g(vg),"strips":list(map(_g,strips)),"controller_guid":_g(cg),"curve_guid":_g(curve_guid),"mapping_guid":_g(mg),
            "default":default,"curve":[points[0][1],points[1][1]],"map":map_points})
    routes=[]
    for guid,d in source_plan_details.items():
        route=d["route"];route_sha=hashlib.sha256(json.dumps(route,sort_keys=True,separators=(",",":")).encode()).digest()
        counts=[0]*len(bindings)
        for bus in route["route"]:
            for vg in bus["vca"]:
                match=[x for x in bindings if x["vca_guid"]==vg and bus["guid"] in x["strips"]]
                if len(match)!=1:raise ValueError("source route VCA assignment not qualified")
                counts[match[0]["index"]]+=1
        if counts[0]!=1 or sum(counts)!=2 or any(n>1 for n in counts):raise ValueError("unsupported cumulative source VCA route")
        routes.append({"event_guid":guid,"route_digest":route_sha.hex(),"vca_mask":sum(1<<i for i,n in enumerate(counts) if n),
            "static_db":route["source_static_db"],"path":d["graph"]["event_path"]})
    out=bytearray(struct.pack("<4sHHII32s",b"MVCA",1,0,len(bindings),len(routes),hashlib.sha256(maud).digest()))
    for x in bindings:
        out+=struct.pack("<B3x16s16s16s16s16s16sfffI",x["index"],*(uuid.UUID(x[k]).bytes_le for k in
            ("parameter_guid","layout_guid","vca_guid","controller_guid","curve_guid","mapping_guid")),
            x["default"],*x["curve"],len(x["map"]))
        for point in x["map"]:out+=struct.pack("<ff",*point)
    for x in routes:out+=struct.pack("<16s32sIf",uuid.UUID(x["event_guid"]).bytes_le,bytes.fromhex(x["route_digest"]),x["vca_mask"],x["static_db"])
    return bytes(out),{"bindings":bindings,"routes":routes,"scope":"source scalar VCA projection only; no bus DSP/automation omission claim"}
