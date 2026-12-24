"""Recover actual original source audio artifacts for the native diagnostic.

Only reads user-supplied original ordinary clear banks. Uses official
vgmstream to decode exact existing FSB Vorbis samples, no fabricated or
generated music/audio. Output and full receipts remain private.
"""
import argparse,hashlib,json,zlib
from pathlib import Path
from marvel_fmod_source_event_catalog import read_original_event_catalog
from marvel_fmod_source_pcm_export import export_pcm_members
from marvel_original_audio_package import produce
from marvel_original_audio_scalar_mix import produce_master_scalar_mix
from marvel_original_audio_layers import produce_layers
from marvel_original_audio_voice_curve import produce_voice_curves
from marvel_original_audio_global_parameters import produce as produce_global_parameters
SCALAR=frozenset({
'MUS/Menus/MainMenu','MUS/Menus/HeroMapSelection','MUS/Menus/Cutscenes','MUS/Levels/01_NYC',
'SFX/Enemies/BugsFlying/BugF_Attack01','SFX/Enemies/BugsFlying/BugF_Idle_Lp',
'SFX/Enemies/Bugs/BugM_EatingGarbage','SFX/Enemies/Bugs/BugM_EatingMeat_Lp',
'VO/Bosses/Beetle/01_PerfectCover','VO/NPCs/Watcher/01_MightyEvil','VO/NPCs/Watcher/01_AnnihilusHasEmerged',
'VO/Bosses/Annihilus/01_Laughs','VO/NPCs/Watcher/01_ChaosAndDestruction','VO/NPCs/Watcher/01_NowHisSightsFall',
'IGC/Lvl01/Intro','IGC/Lvl01/PanelIntro_AnnihilusRising','IGC/Lvl01/PanelIntro_Chaos'})
CHARACTER_PREVIEW=frozenset({"SFX/Players/Spiderman/SelectIdle"})
BOOT_LOGOS=frozenset({'LogoScreen/TributeLogoSFX','LogoScreen/DotemuLogoSFX'})
LAYER=frozenset({'SFX/UI/PressAnyButton','SFX/UI/CursorMove_CharSelect','SFX/UI/PaletteChange','SFX/UI/Confirm_CharSelect'})
def rebuild(content,output,decoder,include_boot_logos=False,include_character_preview=False):
    r=Path(content).resolve();src=r/'Audio/Desktop';v=Path(output).resolve();v.mkdir(parents=True,exist_ok=False);out=v/'PCM';out.mkdir()
    _,events,_=read_original_event_catalog(src)
    scalar=SCALAR|(BOOT_LOGOS if include_boot_logos else frozenset())|(CHARACTER_PREVIEW if include_character_preview else frozenset())
    selected=scalar|LAYER;es=[e for e in events if e.path and e.path.removeprefix('event:/') in selected]
    if {e.path.removeprefix('event:/') for e in es}!=selected:raise ValueError('missing exact original event names')
    closures=[]
    for bank in (('Master','MUS','SFX') if include_boot_logos else ('MUS','SFX')):
        subs=[e for e in es if e.bank==bank]
        closure=export_pcm_members((src/(bank+'.bank')).read_bytes(),subs,decoder,out);closures.append(closure)
        (out/(bank+'.fsb')).unlink() # temporary redundant private source bank copy
    (v/'pcm-closure-private.json').write_text(json.dumps(closures,indent=2))
    z=zlib.decompressobj(-15);settings=z.decompress((r/'Audio/SoundsSettings.zpbn').read_bytes())
    if not settings or not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError('invalid original SoundSettings')
    (v/'SoundsSettings.decoded').write_bytes(settings)
    def only(c,keys):
        return [dict(x,source_associations=[g for g in x['source_associations'] if g['event_path'].removeprefix('event:/') in keys])
                for x in c if any(g['event_path'].removeprefix('event:/') in keys for g in x['source_associations'])]
    maud,details=produce(out,src,settings,only(closures,scalar))
    mix,mixd=produce_master_scalar_mix(src,maud,details)
    mly,layerd=produce_layers(src,out,settings,maud,mixd,only(closures,LAYER))
    mcv,voiced=produce_voice_curves(maud,details)
    mpar,paramd=produce_global_parameters(src,maud)
    manifest=out/'manifest';manifest.mkdir()
    for n,b in [('OriginalAudio.maud',maud),('OriginalAudioMix.mvca',mix),('OriginalAudioLayers.mly',mly),('OriginalAudioVoiceCurves.mcv',mcv),('OriginalAudioParameters.mpar',mpar)]:
        (manifest/n).write_bytes(b);print(n,len(b),hashlib.sha256(b).hexdigest(),flush=True)
    for n,d in [('source-plans-private.json',details),('scalar-mix-private.json',mixd),('layered-private.json',layerd),('voice-curve-private.json',voiced),('global-parameters-private.json',paramd)]:
        (v/n).write_text(json.dumps(d,indent=2))
    expected={r['key'] for c in closures for r in c['pcm']}
    actual={str(f.relative_to(out)) for f in out.rglob('*.wav')}
    if expected!=actual:raise ValueError('unexpected decoder outputs or missing canonical source PCM')
    print('Actual original PCM files',len(actual),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('content',type=Path);p.add_argument('output',type=Path);p.add_argument('decoder',type=Path)
    p.add_argument('--include-boot-logos',action='store_true',help='also export exact two original LogoScreen one-shot plans; separate private output')
    p.add_argument("--include-character-preview",action="store_true",help="also qualify exact reached Spiderman SelectIdle source graph")
    a=p.parse_args();rebuild(a.content,a.output,a.decoder,a.include_boot_logos,a.include_character_preview)
