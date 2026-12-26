# R75 exact full-root initial Main source identity and Prologue lookup
Source-only mandatory future provider; no user action/consent, stage
switch, active runtime change, guest or Prologue selection.

## Actual retained root identity and corrected R72 proof
Fresh actual AppOwner source code proves both native context attach paths
store `contexts.ops = &app.context_ops`, `context_ops.ctx = app`;
actual full and Main-only PostbootRootBinding deliberately stores distinct
`app.source.context.ctx = binding`, with the same loader actual_async.
R72 had incorrectly required native contexts.ops.ctx==binding; that
is impossible after genuine source handoff. No physical input guest has
selected R72, so this was a latent compile-only source guard, not a
reported runtime failure. Exact correction verifies both actual ownership
edges and same actual loader, not pointer relax.

New opt-in patch after R72 source C/H preserves separate Main-only
proofs and adds explicit full-root initial current Main APIs:
`...read_full_current`, `...owns_full_context_tick`,
`...owns_full_popup_tick`, `...owns_full_player_tick`.
Full proof requires genuine complete full PostbootBinding/actual Stage
and frontend/Story owners, original Story READY with no native Stage or
selected StageData, same original Main physical source registry,
state5, no worker/pending/new registered context, exact distinct
Main/Popup/Player source fixed occurrences. Does not qualify arbitrary
later contexts, accepted Save, user action, selection or an already
queued continuation. Existing R72 actual source no-input root unaffected
unless that optional source is selected. Later actual source input
providers must explicitly dispatch full vs Main-only; no automatic
mode promotion.

Verification: exact no-fuzz R72 source patch in private actual future
V33 projection, pinned native i386 COFF3/3 scope, R73 title route,
R74 future NativeApp root. No guest.

## Actual original Prologue StageList source getter
ParisEngine #10753 get_Singleton reads static singleton and calls
Load only if null; #10754 actual Items backing getter; #10762
List.Find using original exact name comparison. Existing actual early
StageList.Load retained same source runtime and ordered catalog rows.
New `marvel_product_main_prologue_stage_lookup.[ch]` direct R67
callback under actual genuine full-root original YES_STAGE occurrence
after real Prologue popup result32 (not EULA), verifies exact source
Global StageList receipt, same actual StageDataRuntime/StageSelectionStore
and runtime/canonical catalog identities, ordered first original name
match. One actual singleton/read/find source receipt, no new identity,
no inferred Stage ordinal, no source state change. It is not a source
callback for SwitchToStage; that requires original full Prologue path.

Fresh source #10763 StageList.SwitchToStage:
- if stage nonnull and resetArcade=true, actual PlayerManager.Players
  enumeration ResetArcade; genuine #1856 Yes passes false, so skip.
- 0x4c–0x91 actual GetSaves<T> enum: for each reached actual Save
  SetLastStagePlayed(stage), SaveDisabled=false, RequestSave=true.
- distinct actual GameInfo.Singleton 0x92 and CurrentStageData setter 0x98.
- if playIntro and actual StageData.Intro nonempty (Yes passes true),
  set CutsceneContext.CutscenesToLoad to an actual one-element array
  of exact Intro, NextContext from TypeDef0x927
  Paris.Engine.Stages.Stage.AssemblyQualifiedName, request
  TypeDef0xbe7 Paris.Engine.Cutscenes.CutsceneContext, duration1,
  Black,false,true. If no intro, separate direct Stage branch.
- actual IsPrologue true -> PlayerManager.RemoveLocalGuests and
  NetworkManager.Disconnect(false), then return (no ordinary host Packet17).
Do not call or mutate any of these in the read-only lookup.

Host typed actual user-authorized StageData parse under UBSan: exact
16 rows, sole Prologue original source ordinal15, nonempty Intro
`Cutscenes\PrologueIllustration\Intro`, actual room
`Level\Scene2d\LevelPrologue\LevelPrologue`. Thus genuine Yes requires
distinct actual CutsceneContext, not Stage01 Illustration, not direct
Stage01, not source No path. Current native route enum does not include
CutsceneContext and current registry fixed original supported sequence
Main/Mission/Character/Illustration/Stage only. No full R67 source binder
may substitute a fake visit_actual_prologue callback; source distinct
CutsceneContext and original Save/StageData/guest-disconnect providers
must be implemented independently.

Verification: direct C source + R67 owner native i386 COFF2/2 with exact
future source headers, existing actual R58 StageStore header; host typed
fixture PASS, no original or converted asset committed. This supplies
only genuine read/lookup and exact full initial retained current scope;
no mutation/selection/render/actual source Prologue or full Story
claimed.
