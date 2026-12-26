"""Private exact four original Prologue Intro SFX dependencies only.

Run with existing project extractor modules available on PYTHONPATH. Reads
only original user-supplied ordinary clear SFX bank; uses already-approved
local vgmstream. No source event playback, no generated samples, no
approved package/manifest mutation. Refuse changed source event/sample.
"""
import argparse,hashlib,json
from pathlib import Path
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_pcm_export import export_pcm_members
KEYS={
    "VO/Players/Nova/Nar/00_SpaceshipNovaPowers":(3843,223440,1,446924,"e376e577e2c988bc37d44d034d9eb8ee8ed7fbaaaef00d0e35d909163970ad4d"),
    "IGC/Lvl00/PanelIntro_Alert":(2793,108800,2,435244,"4d903b5432dd699bf3b1a7c0047063fa8c953e5439f2f18e8d74aca6c2527c8d"),
    "VO/NPCs/Worldmind/00_AttentionRichardRider":(735,473260,2,1893084,"572155ca48e0dbf46e27a226826ca81966aa693f5f6968a778c10fa6c9b6e87b"),
    "VO/Players/Nova/Nar/00_LetsGoWorldmind":(5260,93821,1,187686,"83bdd7fb2cb3a38c4062ce7a949ee3a24cbb842f6fa64900c4b7816c9d30da19"),
}
def recover(source,output,decoder):
    source=Path(source).resolve();output=Path(output).resolve()
    output.mkdir(parents=True,exist_ok=False)
    pcm=output/"PCM"
    _,events,_=read_original_event_catalog(source)
    expected={"event:/"+k for k in KEYS}
    chosen=[e for e in events if e.path in expected]
    if len(chosen)!=4 or {e.path for e in chosen}!=expected or any(e.bank!="SFX" for e in chosen):
        raise ValueError("wrong exact original Prologue cue identities")
    receipt=export_pcm_members((source/"SFX.bank").read_bytes(),chosen,Path(decoder).resolve(),pcm)
    (pcm/"SFX.fsb").unlink()
    by_index={r["subsound_index"]:r for r in receipt["pcm"]}
    if len(by_index)!=4 or len(receipt["source_associations"])!=4:
        raise ValueError("wrong original PCM closure")
    for g in receipt["source_associations"]:
        idx,frames,ch,size,sha=KEYS[g["event_path"].removeprefix("event:/")]
        if g["unresolved"] or len(g["samples"])!=1 or g["samples"][0]["subsound_index"]!=idx:
            raise ValueError("wrong original source waveform association")
        r=by_index[idx]; a=r["geometry"]
        p=pcm/r["key"]
        if (a["numberOfSamples"],a["channels"],a["sampleRate"],r["bytes"],r["sha256"])!=(frames,ch,48000,size,sha):
            raise ValueError("wrong original PCM identity")
        if hashlib.sha256(p.read_bytes()).hexdigest()!=sha:
            raise ValueError("changed exact decoded source PCM")
    if {p.relative_to(pcm).as_posix() for p in pcm.rglob("*.wav")}!={r["key"] for r in receipt["pcm"]}:
        raise ValueError("wrong physical source file closure")
    (output/"exact-four-source-pcm-private.json").write_text(json.dumps(receipt,indent=2))
    print("exact four original Prologue Intro SFX PCM16 source dependencies PASS; no source playback")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("original_audio_desktop",type=Path);p.add_argument("private_output",type=Path);p.add_argument("decoder",type=Path)
    a=p.parse_args();recover(a.original_audio_desktop,a.private_output,a.decoder)
