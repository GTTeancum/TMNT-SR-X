"""Verify only the actual Confirm source property inputs using prior exact
source parsers. No waveform decode, native plan production or playback."""
from pathlib import Path
import argparse
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_original_audio_pause_layout import pause_layout_receipt

def main(root):
    r=Path(root)/"Audio/Desktop"
    paths,events,_=read_original_event_catalog(r)
    banks={k:(r/(k+".bank")).read_bytes() for k in ("Master","MUS","SFX")}
    matches=[x for x in events if x.path=="event:/SFX/UI/Confirm"]
    assert len(matches)==1 and str(matches[0].guid)=="bcd3809c-6b7f-4ea5-9efd-cb3832d9e2a7"
    q=pause_layout_receipt(banks,paths,matches[0])
    assert q["controller"]==q["curve"]=="80ef110e-4846-4f09-83eb-1b134100c1d2"
    assert q["master"]=="595b9489-608e-4a5c-886d-fa1d7452c6c8"
    assert q["layout_guid"]=="0697d760-f201-0c0c-19a1-1c2c6a3b7fc7"
    p=q["global_parameter"]
    assert p["guid"]=="ba4457fc-997e-42a9-875c-d71458e29d60" and p["default"]==0 and p["seek_speed"]==3
    assert q["base_master_db"]==-10 and q["source_points"]==[(0.,-6.5,0.,0),(1.,-8.5,0.,0)]
    # Exact endpoint and exact identity segment: evaluates the stored
    # scalar mapping only. It is not EventInstance effective gain.
    x=q["source_points"][0][1]
    assert q["source_mapping"][6:8]==[(-10.,-10.),(0.,0.)]
    assert -10 <= x <= 0
    a,b=q["source_mapping"][6:8]; y=a[1]+(b[1]-a[1])*(x-a[0])/(b[0]-a[0])
    assert y==x==-6.5
    graph=q["graph"]
    assert [(s["subsound_index"],s["pitch"],s["waveform_guid"],s["instrument_guid"]) for s in graph["samples"]]==[
       (1962,0.,"ddaa965c-c71b-4397-87b3-de5d9c4681dd","0ee41b78-30e2-4e82-8115-49e81cd32e4e"),
       (181,-1.,"f34df308-d640-4df5-8ceb-b763ff61e602","6c8b06eb-8322-48f0-9638-f83db17df731")]
    for layer in q["route"]["layers"]:
        route=layer["route"]
        assert [x["guid"] for x in route]==[
          "595b9489-608e-4a5c-886d-fa1d7452c6c8","b3deed7e-fde8-4638-a692-b1a02d0c8b52",
          "981bbf29-e299-4bce-a29a-513964721354","6bafbd97-8a14-41e8-b3af-7c2a21fccbe2","66b03b6e-0e1a-4395-967b-ac4ec9ede4fe"]
        assert [x["volume_db"] for x in route]==[-10.,0.,-10.,0.,-7.]
        pr=route[0]["properties"][0]
        assert (pr["index"],pr["method_raw"],pr["type_raw"])==(0,2,1)
        assert pr["mapping_guid"]=="d65ba128-a6f5-41d9-b6a1-a7c402f329ac"
        assert [x["pitch"] for x in route]==[0.]*5 and layer["source_static_db"]==-27.
        assert sum(x["volume_db"] for x in route[1:])==-17.
        assert route[3]["vca"]==["10601df9-9308-4f92-9782-8e46b66c6e33"] and route[4]["vca"]==["0ee68cb3-4366-426f-a899-2933c83e568d"]
    print("Exact Confirm source default Pause=0: stored controller=-6.5, mapped scalar=-6.5, master base=-10, downstream static=-17; property application unresolved, no effective gain or playback.")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("content");main(p.parse_args().content)
