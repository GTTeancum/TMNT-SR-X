# R62 original EXE audio / normal startup recovery audit

Current private source pin e7bcb6a115949f23cc9d215592717901aa5f43a1,
initial AGENTS Git blob adcdfe0072249fb1317f2d71bc2b532e187951b1; new branch AGENTS e4f157a1f110a15b563d0c1a71e8e5d357e20849 reviewed, explicitly prioritizes original EXE methods/IL. The exact
source-only R62 finite Logo retention patch is Git blob
 df9c60a1ff92f2ed9ec431366e2ae1e227a1501d. The committed C files are
base sources; apply preceding exact opt-ins in build order, not patch fuzz.
R61 telemetry patch Git blob 30edccaaad715b8ca1bf0b8c7c8283e99ba0d991.
No original media, private IL dump, output binary or native artifact included.

Fresh authorized original Game.exe and ParisEngine.dll metadata/IL read
using dnfile 0.18.0 and dncil 1.0.2, from the actual SHA-verified user archive.
Independent source method/operand recheck:

- Game.exe LogoScreen.Init #1830: base Init, DisplayShaderEnabled=false,
  LoadNextLogo, RequestFadeIn. Static constructor #1835 explicitly names
  the two original Logo source SoundIDs and the final FMOD empty string.
- LogoScreen.Tick #1832 (RVA144712): base Tick, current ContextManager
  Fadestate test; at fully faded-in first visit calls PlaySound(actual
  CurrentLogo.SFX, -1) at 0x3d, marks started then real Animator.Tick;
  source countdown and genuine permitted skip/SaveSystem Loading gates;
  calls StopSound(actual CurrentLogo.SFX, true) at 0xcc, then actual
  next-logo FadeOut or final typed VideoContext SwitchToContext 0x14c.
  No source occurrence from screenshot or class proof, no skip simulated.
- ParisEngine AudioManagerBase.PlaySound(SoundID,int) #20295 and StopSound
  #20302 both resolve SoundID.GetIndex at 0x0d, return for negative;
  virtual dispatch for nonnegative. SoundID.GetIndex #20433 returns -1
  directly if source empty, otherwise looks up only if its cache is -1.
  Original AudioManager.StopSound(index,bool) #20362 explicitly dispatches
  only index >0 (not generic nonnegative). SoundEventInstance.Stop #20403
  true selects literal FMOD enum0 ALLOWFADEOUT; false enum1 immediate.
  Natural completed native finite cue before Stop is not fabricated
  release completion; actual source call still reaches the facade.
- Original AudioManager.Tick #20354 first compares current Game.IsActive,
  invokes base Tick, enumerates actual source instances and calls instance
  Tick(dt,FrameChanged), reads root bus, applies root gain only on changed
  source active, StudioSystem.update only when source initialized. No
  synthetic extra per-fixed-step Audio.Tick. Debug trace getter #20263
  literal false; logs getter #20264 literal null, unrelated to actual Debug
  Settings display-activation field.
- ParisEngine VideoContext.Init #19856 actual Context.Init, display shader
  disabled, native-equivalent original video source-owned MediaPlayer,
  four source FSM states. Reset #19858 sets forced sampler, Stop only when
  actual player state nonzero, enters Idle. Tick #19862 source base Tick
  then actual FadeFX Tick and FSM Tick. Idle #19864 resets fade then enters
  Playing. Playing #19865 source NoSound branch initial volume0/muted
  true; otherwise FinalMusicVolume*VideoVolumeFactor*AppVolume, Play actual
  media at 0x83. Subsequent Tick re-applies gain only if !NoSound, tests
  actual player State and enters Done if stopped, then original CheckSkip
  (actual user A/Start) on same visit. Skipping #19866 actual fade duration
  and faded-out Stop; Done #19867 Stop at0x2d then typed Main SwitchToContext
  at0x48. Original natural EOF and PCM physically consumed remain required,
  not elapsed-time completion or fabricated user input.
  **Additional exact source lifecycle:** VideoContext.RegainFocus #19859
  calls base RegainFocus then Renderer.set_ForcedSamplerState(AnisotropicClamp)
  at 0x11 (actual duplicate value after Reset); LoseFocus #19860 calls base
  LostFocus then same setter(null) at 0x0d. Mission owns narrow production
  registry/focus/tail source correction, with authentic native same-owner
  sampler write, not a generic duplicate bypass. Existing base source
  registry comment assuming inherited-empty RegainFocus for Video is not
  correct. No guest reached this source method yet.
- The restored native `marvel_stage01_source_boot_frontend.c` follows the core Tick/state
  method orders; the separate focus route above needs exact source owner
  correction. R62 changes only finite exact native queue storage,
  not names, source source event occurrence, source timing, gain, or owner
  lifecycle. Native Video/long audio still uses actual streamed source
  PCM and must retain actual EOF and native-frame proof. Do not preemptively
  change Video buffering before actual source failure or budget proof.

Previously verified actual V15 native terminal showed Dotemu physical
queue starvation at second authored logo: outer5/frontend4/slot1/SFX3/PCM3,
producer and completed cursor57344/57344, 14 submitted/14 completed,
source not exhausted, native playing=false, channel3, handle282, no
release scheduled. The finite R62 opt-in addresses this exact source
backend producer gap with one immutable verified, actual source-native
buffer per exact original cue. V16 previously linked this correction and
began native startup, but its temporary runtime evidence was lost in VM
reset. Do not assert V16 finished or reached original Video/Main.

## Recovery verification and build-owner handoff

The actual original managed FadeState TypeDef2752
`Paris.Engine.Graphics.FX.FadeState` constants fields9502–9505 are
FadedIn0, FadedOut1, FadingIn2, FadingOut3. Both getter signatures
FadeFX#get#16077 and ContextManager#get#20038 refer to this same exact
source type (not the separate nested SFX FadeState enum). The source
native Fader enum has different ordinal values; Mission's independently
verified narrow source getter mapping must be included in next normal
candidate after compatible native compile. This exact source ABI change
was not part of previous V16. No changes to actual fade duration or clock.

The normal replacement route ContextManager.LoadContext #20079 takes
KillCurrentContext at0x9b vs additive CurrentContext.LoseFocus at0xb1.
Normal Logo→Video→Main source passes add=false; KillCurrentContext #20096
Uninit, Dispose and native content retire. VideoContext.Uninit #19857
calls base, DisplayShaderEnabled=true, ForcedSamplerState=null, clears
video reference and genuine player Dispose. Duplicate true sampler write
at RegainFocus must be real; additive LoseFocus and normal Uninit are
separate source branches. Mission owns original focus correction.

Recovered exact source opt-in manifests and SHA-256 verified using pinned
Git. Private source projection (unmodified exact base files) applied the
R45 frontend owner C/H hunks, then exact R47/R48/R56/R61/R62 patches no
fuzz. Native boot audio bridge R45 C/H require already applied earlier
original deferred bridge scope, not raw base; the later PCM/SFX source
chain is fully exact. No fuzzy patch permitted. Exact filenames:

1. `original-native-logo-audio-occurrence-receipt.opt-in.patch`
2. `original-native-finite-sfx-final-done-reconcile.opt-in.patch`
3. `original-audio-outer-worker-endpoint-publication.opt-in.patch`
4. `original-native-verified-source-file-buffer.opt-in.patch`
5. `original-audio-outer-physical-queue-diagnostic.opt-in.patch`
6. `original-finite-logo-native-pcm-retention.opt-in.patch`

Native SDK/platform and remaining coherent integration stack must finish
restoring before actual compile. R62 prior native COFF/pass proof is
recorded in previous checkpoint; not new native execution or fresh
normal outcome. No source fallback, media recreation or independent
format exercise performed during this recovery audit.

## Actual runtime dependency restoration (not new RE format work)

After the method audit, the existing exact prior private conversion recipe
was restored solely for the next normal runtime. Official vgmstream r2168
Linux CLI ZIP verified against official release digest
`2dfdfddda68e0e36e62f20dc050a4e45f4bc3318c7efeadf8a063df646d57c84`;
actual CLI reports r2168 (Oct25 2026). It is a generic open-source decoder,
not any source music download. Existing user-authorized archive inputs
only; no new source event selection, source reconstruction or audio output.
Run `marvel_stage01_rebuild_private_audio.py CONTENT PRIVATE_OUT DECODER
--include-boot-logos --include-character-preview`, then existing identity,
description and Logo-order source producers against actual original
fmodstudio.dll and prior output. Exact previous 43 PCM files/8 manifests
were independently restored. The two existing source Master Logo WAVs
both match R62 pinned original artifact SHA. Principal manifest identities
match historical native product: MAUD `df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997`,
MPar `85875553f28aa3aa6f90ff1de188e81efda71adf7b960d810481b824ad783593`.
This is a private source dependency readback, not native actual source
AudioManager/Logo playback, no assets or private receipts committed.

Asset requested the previous Video soundtrack dependency; restored with
the unchanged existing `marvel_original_video_audio_decode.py` using
actual original authorized OGV and installed FFmpeg 7.1.6, exact input
SHA `077382a6650bde9127c744575baf94aa2c0742a180629948a4c8a9a9fb721567`.
Native canonical WAV 19,148,844B, 4,787,200 source frames, stereo48k16,
SHA `530dd86c6463d3b4de0ce91df3a6ab727aebf1751b5f916efa12ff12131cab0e`
and actual decoded PCM SHA `34001a033ad1d470b1bc7e2bcb24a07d15b9a8e592f87a1bb34e43c87486d425`
match exact previous dependency, no extra format work or any generated
sound. Asset owns same original video frame package. No original media
output committed; no playback or natural EOF inferred from conversion.
