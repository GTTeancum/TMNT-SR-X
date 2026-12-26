"""Read-only exact source graph support check for three actual Popup settings.
Only existing original user banks/typed source readers; never extract PCM,
modify a bank, create MLY/MAUD, or run a playback endpoint."""
from pathlib import Path
import argparse, struct, uuid
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_sample_graph import graph_receipt,_tables,Read,_g
from marvel_original_audio_pause_layout import pause_layout_receipt,_global_parameter
from marvel_original_audio_package import route_receipt,_route_nodes,settings

EXPECTED = {
    "event:/SFX/UI/CursorMove_Vertical":("2ae77aaa-edcd-4a5b-99a8-ffd9862ce7a5",[(1280,0.),(181,11.)],(-25.,-8.,0.9957627058029175,-10.,-14.)),
    "event:/SFX/UI/Confirm":("bcd3809c-6b7f-4ea5-9efd-cb3832d9e2a7",[(1962,0.),(181,-1.)],(-27.,-10.,1.,-6.5,-8.5)),
    "event:/SFX/UI/Exit":("2e70579a-f67b-4119-ace7-134c5a1dcea0",[(174,0.)],(-29.5,-12.5,0.9872881174087524,-8.,-11.5)),
}
def ident(x): return uuid.UUID(x).bytes_le
def check_exit(banks,paths,e,g,routes):
    # Existing source layout reader uses the exact already-supported PMLB,
    # CTRO, CTRL, CURV and MAP formats. Exit is a distinct exact singleton
    # source playlist, deliberately not coerced into a simultaneous pair.
    b=banks["SFX"]; assert len(g["unresolved"])==1
    layout=ident(g["unresolved"][0]["guid"]);kind,head,fields=_tables(b)[layout]
    assert kind==b"PMLS" and [x.tag for x in fields]==[b"PMLB",b"CTRO"]
    p=Read(b[head.start:head.end]);assert p.take(16)==layout
    parameter=p.take(16);assert not p.elems(16) and p.u32()==0;p.end()
    q=Read(b[fields[1].start:fields[1].end]);ct=q.elems(16);q.end();assert len(ct)==1
    ctrl=_g(ct[0]);master=routes["layers"][0]["route"][0]
    assert master["guid"]==g["master_track"] and len(master["properties"])==1
    prop=master["properties"][0];assert (prop["index"],prop["method_raw"],prop["type_raw"])==(0,2,1) and prop["controllers"]==[ctrl] and not prop["modulators"]
    nodes={(v["kind"],v["guid"]):v for v in routes["dependencies"]}
    def raw(kind,guid,tag):
        c=nodes[kind,guid]["typed_chunks"];assert len(c)==1 and c[0]["tag"]==tag
        return bytes.fromhex(c[0]["raw"])
    p=Read(raw("CTRS",ctrl,"CTRL"));assert p.take(16)==ct[0] and p.take(16)==ident(master["guid"])
    curve=p.take(16);assert p.u32()==0;p.end()
    q=Read(raw("CRVS",_g(curve),"CURV"));assert q.take(16)==curve and q.take(16)==ct[0]
    points=[struct.unpack("<fffI",x) for x in q.elems(16)];q.end()
    mapping=prop["mapping_guid"];q=Read(raw("MPGS",mapping,"MAP "));assert q.take(16)==ident(mapping)
    pairs=[struct.unpack("<ff",x) for x in q.elems(8)];q.end()
    assert len(g["playlists"])==1 and len(g["event_triggered_instruments"])==1
    pl=g["playlists"][0];assert pl["instrument_guid"]==g["event_triggered_instruments"][0]
    assert (pl["play_mode_raw"],pl["selection_mode_raw"])==(0,1) and len(pl["entries"])==1
    assert pl["entries"][0]["weight"]==100 and pl["entries"][0]["guid"]==g["samples"][0]["instrument_guid"]
    return dict(global_parameter=_global_parameter(banks,parameter),source_points=points,
                source_mapping=pairs,base_master_db=master["volume_db"])
def main(content,decoded_settings):
    r=Path(content)/"Audio/Desktop";paths,events,_=read_original_event_catalog(r)
    banks={k:(r/(k+".bank")).read_bytes() for k in ("Master","MUS","SFX")}
    _,infos=settings(Path(decoded_settings).read_bytes());table=_route_nodes(banks)
    found=set()
    for e in events:
        if e.path not in EXPECTED: continue
        assert e.path not in found;found.add(e.path)
        guid,samples,scalar=EXPECTED[e.path];g=graph_receipt(banks[e.bank],e)
        assert str(e.guid)==guid and e.bank=="SFX" and g["raw_event_flags"]==0x1c41
        assert infos[e.path.removeprefix("event:/")]==(1.,0.,[])
        assert [(s["subsound_index"],s["pitch"]) for s in g["samples"]]==samples
        assert len(g["timelines"])==1 and not g["event_properties"]
        assert all(not g["timelines"][0][k] for k in ("triggered","locked","sustain_raw","named_markers","tempo_markers","transitions"))
        for s in g["samples"]:
            assert not s["instrument_loop_count_raw"] and not s["instrument_flags_raw"] and not s["properties"] and s["trigger_chance_percent"]==100
        routes=route_receipt(banks,table,paths,g,True)
        if e.path.endswith("/Exit"):
            p=check_exit(banks,paths,e,g,routes)
        else:
            assert len(g["event_triggered_instruments"])==2 and not g["playlists"]
            p=pause_layout_receipt(banks,paths,e)
        assert p["global_parameter"]["guid"]=="ba4457fc-997e-42a9-875c-d71458e29d60"
        assert p["global_parameter"]["default"]==0 and p["global_parameter"]["seek_speed"]==3
        assert p["source_mapping"]==[(-42.,-80.),(-39.,-60.),(-36.,-50.),(-32.,-40.),(-27.,-30.),(-20.,-20.),(-10.,-10.),(0.,0.),(10.,10.)]
        static,base,x1,v0,v1=scalar
        assert all(l["source_static_db"]==static and l["source_static_pitch"]==0 for l in routes["layers"])
        assert p["base_master_db"]==base and p["source_points"]==[(0.,v0,0.,0),(x1,v1,0.,0)]
        print(e.path,"actual exact source graph/Pause metadata only;",samples,
              "base master",base,"curve",p["source_points"],"unautomated route sum",static)
    assert found==EXPECTED.keys()
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");p.add_argument("decoded_settings")
    a=p.parse_args();main(a.content,a.decoded_settings)
