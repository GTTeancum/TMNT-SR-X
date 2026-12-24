"""Private actual PCM16 source sample conversion, not an audio event player.

Uses the official open-source vgmstream CLI to decode ordinary *clear* FSB5
Vorbis, with exact source graph associations already qualified. Rejects
unknown/encrypted assets and any mismatch of sample identity/extent/rate/
channels. Output bytes and full receipts are private user-provided assets.
"""
from pathlib import Path
import hashlib, json, subprocess, wave,struct
from marvel_fmod_source_sample_graph import fsb_metadata,graph_receipt

def export_pcm_members(bank_bytes,events,vgmstream,private_root,*,pause_layout_source=None):
    root=Path(private_root);root.mkdir(parents=True,exist_ok=True)
    decoder=Path(vgmstream)
    if not decoder.is_file():raise ValueError("missing approved open-source decoder")
    metadata=fsb_metadata(bank_bytes)
    fsb=bank_bytes[metadata["offset"]:metadata["offset"]+metadata["extent"]]
    if fsb[:4]!=b"FSB5":raise ValueError("ordinary clear FSB5 only")
    if not events:raise ValueError("no actual selected source event")
    bank=events[0].bank
    if any(e.bank!=bank for e in events):raise ValueError("mixed source bank")
    fsb_file=root/(bank+".fsb");fsb_file.write_bytes(fsb)
    graphs=[graph_receipt(bank_bytes,e) for e in events]
    qualified_layouts=[]
    for e,g in zip(events,graphs):
        if not g["samples"]:raise ValueError("missing selected source waveform")
        if g["unresolved"]:
            if pause_layout_source is None:raise ValueError("unresolved selected source audio graph")
            banks,paths=pause_layout_source
            if banks.get(e.bank)!=bank_bytes:raise ValueError("detached selected source parameter layout")
            from marvel_original_audio_pause_layout import pause_layout_receipt
            qualified=pause_layout_receipt(banks,paths,e)
            if qualified["graph"]!=g:raise ValueError("detached selected source layout receipt")
            qualified_layouts.append(qualified)
    # For qualified UI Pause layout, only sample export is authorized.
    # Keep unresolved executable event state explicit in the original graph.

    pcm=[]
    requested={s["subsound_index"]:s for g in graphs for s in g["samples"]}
    for sub,s in sorted(requested.items()):
        # vgmstream's subsong API is 1-based; original FSB source index is 0-based.
        args=[str(decoder),"-m","-I","-s",str(sub+1),str(fsb_file)]
        info=json.loads(subprocess.check_output(args))
        stream=info["streamInfo"]
        if stream["index"]!=sub+1 or stream["total"]!=metadata["count"] or stream["name"]!=s["sample_name"] or info["encoding"]!="Custom Vorbis":
            raise ValueError("decoder did not accept exact original sample identity")
        key=f"audio/Original/FSB/{bank}/{sub:05d}.wav"
        out=root.joinpath(*key.split("/"));out.parent.mkdir(parents=True,exist_ok=True)
        subprocess.run([str(decoder),"-i","-W","1","-s",str(sub+1),"-o",str(out),str(fsb_file)],check=True,
            stdout=subprocess.DEVNULL)
        with wave.open(str(out),"rb") as w:
            if (w.getsampwidth()!=2 or w.getcomptype()!="NONE" or w.getnchannels()!=info["channels"] or
                w.getframerate()!=info["sampleRate"] or w.getnframes()!=info["numberOfSamples"]):
                raise ValueError("decoded PCM16 geometry differs from actual source")
            payload=w.readframes(w.getnframes())
        # Verify genuinely decoded sample (not silent placeholder).
        if len(payload)!=2*info["channels"]*info["numberOfSamples"] or not any(payload):
            raise ValueError("missing real decoded source PCM")
        pcm.append({"key":key,"bank":bank,"subsound_index":sub,"sample_name":stream["name"],
            "bytes":out.stat().st_size,"sha256":hashlib.sha256(out.read_bytes()).hexdigest(),
            "pcm_sha256":hashlib.sha256(payload).hexdigest(),"geometry":info})
    return {"source_bank":bank,"clear_fsb_sha256":hashlib.sha256(fsb).hexdigest(),
        "source_associations":graphs,"qualified_parameter_layouts":qualified_layouts,"pcm":pcm,"scope":"Actual decoder PCM16; no event/mixer/loop scheduling claim."}
