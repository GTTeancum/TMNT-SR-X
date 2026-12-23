# Stage01 native Level, room and initial camera Reset ingress

Source draft, no product caller/provider, no compile/link/boot/level or movement proof. Pinned source and Xbox patch inputs checked at `b5b4583c53f2c0979122be60582633deceba1a81` (the updated AGENTS commit on `dot-b/marvel-re`). The handoff's applied target was copied Xbox diagnostic, not this dormant Level path.

## Prerequisite repair

The older optional patch chain is written against Xbox staging after `engine-platform.patch` then `local-coop.patch`, not the ordinary pristine 3DS source or copied default (without local-coop). Several hand-written patch hunks reject under GNU patch's zero-fuzz policy. Every old hunk's exact preimage was found uniquely in sequence on the matching local-coop source. `level-admission-prerequisites.rebased.opt-in.patch` carries those exact six existing patches, unified against that real post-local-coop baseline. It is a replacement for (do not apply both):

1. `level-decoded-admission.opt-in.patch`
2. `level-owner-publication.opt-in.patch`
3. `stage-room-decoded-admission.opt-in.patch`
4. `level-room-stage-admission.opt-in.patch`
5. `stage-room-owned-decoded-extent.opt-in.patch`
6. `level-room-pre-reset-adoption.opt-in.patch`

It changes staged `source/game.c`, `source/viewers.h`, `source/stage.c`, `source/stage.h`, not the stock engine source manifest or original branches. The six relevant original source files and the two Xbox patch blobs were verified identical to their GitHub content at the pinned commit. The Xbox platform patch has no changes to these six files. The exact local-coop sections for them applied with `patch --batch --fuzz=0 --forward -p1` to an isolated copy. On that copy, the consolidated rebase and the original-room lifecycle patch then applied sequentially using the same options; resulting file bytes matched the authored targets. This is source patch applicability, not a game build or execution.

## Original-room lifecycle edge

`level-stage01-original-room-lifecycle.opt-in.patch` adds a separate explicit profile-selected product-only path to staged `source/game.c`, `source/viewers.h`, `source/camblock.c`, `source/camblock.h`. The old stock wrapper sends null; both product-independent How to Play and normal stock camera/resolve/reset/collect remain unchanged.

- Product Level and native Stage preparse admissions and retained Stage byte extent are still qualified before native parsing. The actual Scene and its map copy are staged before the native Level constructor. Their pointers do not prove any actual camera actor exists yet.
- The native `LVL_OBJ_CAMERA` branch initializes the real `L->camObjs[room]`. Check its actual append ordinal/index and initialized state, then call `admit_camera_actor` with the actual Level pointer, room ordinal, emitted object index, exact carrier row, Scene, and camera actor pointer. A duplicate camera row would alias that one per-room allocation and is rejected before its second constructor. The product provider must independently prove exact original typed camera-to-emitted-row-to-native-object correspondence and attach its typed original Reset op via `cameraObjectBindProductReset`. Do not substitute physical Stage camera coordinates, stock names, guessed GUIDs or reused address.
- After the complete native factory and pools, before legacy sequencer setup or `cutscenePlayerResolve` (Resolve itself resets casts), call `prepare_level_actors`. This is the first whole-room join of exact same-generation actor, Intro, pool, cast, and camera evidence. It must refuse missing genuine dependencies before they can be consumed. No active room is reported here.
- `run_original_room_lifecycle` owns the actual single-room typed Scene.Init/Reset and Stage Reset/focus order. The ordinary native TMNT loader's generic double Scene.Reset/Resolve and its late queue collector are deliberately not used on this branch. The callback is an ingress for the real implementation, not its implementation. The product camera Reset must be invoked by that actual original actor lifecycle once for this fresh path.
- Within the original camera Reset, `cameraObjectResetStage01Queue` checks the independently admitted 16 actual CamBlock pointers bijectively in real native forward list order, then uses the existing .NET-compatible block sort. It requires the real Intro block at sorted head plus its IgnoreWaypoints trigger, and no current owner/controller/takeover. It does not clear owner, set physical pose, trigger the head or invent start permission; the real Reset provider owns the other original operations (averaged genuine spawn positions, original path preparation and permission for the actual Intro). The only live queue is the camera's native queue; the initial array witness is read-only evidence checked at lifecycle finish, never a second scheduler. No queue rebuild after Reset or focus. A sticky rejected reset prevents the opted-in actor's ordinary tick and the generic collector refuses rather than clearing its owner. The initial queue fence requires exactly one complete original Reset and still-live membership of every ordered native block.
- Even a completed original room lifecycle is not proof of a genuine participant. Until the actual Marvel participant/hero launch and Intro action path are installed at the enclosing native launch, the draft explicitly refuses before stock `playerInit`, instead of making a fake hero or falling through stock game-start behavior. Existing failure handling revokes before releasing the room. Never remove the barrier for a screenshot or synthetic diagnostic.

## Integration order and independent ownership

1. Stage the exact source with the pinned Xbox engine-platform and local-coop prerequisites, in a private isolated tree.
2. Apply the consolidated six-patch Level/Stage admission rebase; keep the original six draft files as historical source only.
3. Install High's native Scene membership and monotonic per-admission lifetime sidecar (`scene.c/h`), actual adopted Scene floor/extent and real participant binding. The native member observation must preserve generation and live list membership, not just a constructor/index receipt; retire before room free.
4. Apply this explicit camera/lifecycle seam to the private staged tree. Join the High registry evidence in the camera constructor, pre-reset actor callback and original Reset queue callback. Build owner should rebase exact source hunks after changes from other lanes instead of allowing fuzz. Verify actual selected Level, adopted room, and compatible native engine version.
5. Bind Max's actual same-room Intro driver/typed casts and player action dispatch to the factory/pre-reset callback and original Scene lifecycle provider. It must use genuine Intro owner, selected source identity and original exact action iterator; no stock duplicate scheduler, reset, fake actor or fabricated clock.
6. Bind Wave's original static art closure and source writer native Level/Stage receipts in the earlier pre-reset adopted-room preparation. Attach the genuine participant launch owner before lifting the explicit barrier. The Xbox owner can then choose an appropriately scoped compile/link and real Level01 boot proof.

No provider is currently wired into the isolated copied Xbox executable. Source-only backup eligibility includes the three draft files of this note and the two patches, not temporary staging trees, any asset or converted output, or an XBE. Native compile, genuine typed asset decode, room mount, render and movement remain different checkpoints.
