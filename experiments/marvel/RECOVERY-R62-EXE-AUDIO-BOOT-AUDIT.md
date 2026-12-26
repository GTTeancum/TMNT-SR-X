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
