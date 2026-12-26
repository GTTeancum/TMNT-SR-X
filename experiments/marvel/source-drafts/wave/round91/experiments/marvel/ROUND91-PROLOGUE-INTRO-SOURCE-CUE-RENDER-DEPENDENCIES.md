# R91 exact named original Prologue Intro source dependencies

Read-only original EXE/ParisEngine source and actual supplied asset
qualification for Mission R76/R79. No source code behavior change, new
audio/texture conversion, original media committed, guest, physical input,
user acceptance or selected Stage. Actual existing normal boot and V33
sustained title proof unchanged.

Actual original StageData Prologue row16/ordinal15 names
Cutscenes\PrologueIllustration\Intro, distinct ContextType
Paris.Engine.Cutscenes.CutsceneContext. Exact user-provided Intro.zpbn
602 bytes SHA256 023f63e825520e410ba74a59dcdf639e521cf8fd095ad32b23815f3150f81e23.
Existing strict raw-DEFLATE complete source decoded2736 bytes SHA256
637d40451209cde11992f333edf3b9158e4a8623a6a910031d6766aac0ddffd1.
Existing strict native typed cutscene reader host UBSan/no-recover PASS,
4 actual AnimationCast entries, one chapter14 actions, exact EOF. Source
metadata trace only; actual converted art/runtime not qualified yet.

Cast/art source owner:
- BG, Nova, HoloScreen: exact authored
  Animations\CutsceneIllustrated\Prologue\Prologue, StartAnim Bg,
  Nova, Holoscreen respectively.
- Frame: exact Animations\CutsceneIllustrated\Stage02Intro\Stage02Intro,
  StartAnim Frame (shared authored source, NOT Stage02 gameplay).
Both exact authorized source .zpbn/.zxnb present. Actual authored all four
start visible, flip false, flash false, alpha1 and serialized initial
start pos0; subsequent source typed actions genuinely move casts.
Do not ignore physical source animator/texture ownership or substitute
Stage01 art/poses. Approved disc currently missing exact Prologue Intro;
Asset owns real later source staging if actual dependency activated.

Audio source action sequence:
 0 PlayMusic MUS/Menus/Cutscenes, original Loop=false
 5 PlaySFX VO/Players/Nova/Nar/00_SpaceshipNovaPowers
 8 PlaySFX IGC/Lvl00/PanelIntro_Alert
 9 PlaySFX VO/NPCs/Worldmind/00_AttentionRichardRider
11 PlaySFX VO/Players/Nova/Nar/00_LetsGoWorldmind
All five actual audio actions nonblocking; source blocking Translate/Wait
and final ScreenFade determine source action scheduling.

Original ParisEngine #19002 Start calls base 0x04, AudioManager singleton
0x09, typed Music.ID 0x14, Loop property 0x1a, bool false and float1.0,
actual PlayMusic at0x25. #18981 Start base0x0f, source skip guard0x15;
only real non-skip source IsSoundLooped 0x22, actual Cutscene.LoopingSounds
add source SoundID.GetIndex if looped (0x27..0x3f), else real
PlaySound(SoundID,-1) at0x51. Do not invent source clock or fire all cues
at context construction.

Exact current approved MAUD and SoundsSettings admission via existing
native catalog host UBSan PASS: Music handle322/bank1/kind1/plan3,
source flags0x1641, timeline3963872, authored loop kind2/first0, one
variant/no selection/automation, source 3963871 frames/15,855,528B
PCM16 stereo48k, first0/end3963871, actual exact already authorized
audio/Original/FSB/MUS/00042.wav SHA256
316237b0e840d68b8643e213f5ba28a5b2f77d9c62d5dfd194d390a269dc4673
(verified actual file hash, no playback or output). Authored event graph
loop and source request Loop=false are distinct; do not infer physical
event behavior from source bool alone. Current scoped physical music
native plan supports authored graph timeline, but actual V33 future
cinematic request/old music release/replacement callbacks remain unbound
and title pin existing actual lock/teardown must be preserved. Existing
authorized asset support does not certify actual Prologue music playback.
Original SFX handles2144/bank2/kind2,100/bank2/kind0,1815/bank2/kind2,
2142/bank2/kind2 respectively all exact named known but plan0. No
qualified native playback source exists for these four in approved
package. Fail-closed actual source route; no silence or missing sample
reconstruction. Asset authorized original source bytes kept private.

Original render path:
- #19774 CutscenePlayer.Init base, FSM actual Idle/Playing/Finished,
  genuine Cutscene.Init, Time0. #19791 StateIdle Tick awaits actual
  AudioManager.IsInitialized before actual authority/CanStartWithoutAuthority
  branch starts local player; no extra source invented start.
- #19792 StatePlaying Enter actual noneditor Cutscene.Start then black
  BackgroundColor and Time0. Tick reads actual IsDone before Cutscene.Tick,
  then Time+=dt. Render actual current Context CutsceneContext check,
  source Renderer.DrawBox rectangle0,0, actual logical GameResolution,
  current BackgroundColor at priority0; if not RenderedAsOverlay, actual
  Cutscene.Render with player Position and actual GetRenderPriority.
- #18814 Cutscene.Render combines actual requested position and source
  RenderOffset, renders optional actual preview/environment only when
  source no scene and nonnull, then forward authored Casts, then actual
  started actions, then original optional preview tail. No fake preview.
- #19482 AnimationCast.Init base then actual Animator.Init and
  StartAnimation.Source binding. #19483 Reset base, actual Animator.Reset,
  GetAnimID and CurrentAnimationID, StartHorizontalFlipped and source
  alpha. #19485 Tick base then only visible and actual Animator nonnull.
  #19486 Render only actual visible/non-null Animator: get cast Position,
  set actual Animator position=position+requested position+cast Offset,
  Render with actual priority, optional actual RenderFlashTexture branch
  (authored false for all four initial casts), restore actual original
  Position. No stock screen compositing or camera force.
- #19781 CutscenePlayer.Render base, actual FSM Render, source FadeFX
  over original GameResolution and actual source camera position only
  when actual Scene.Active and CurrentCamera and not IgnoreSceneCamera.
  #19703 CutsceneContext.Render player.Render then base MenuContext.Render.
  #19704 inherited drapes then real HoldToSkip if !Loading (Mission R76).
  Actual original outer renderer/source target must retain same registered
  context and native owner throughout. No actual Prologue render proof yet.
