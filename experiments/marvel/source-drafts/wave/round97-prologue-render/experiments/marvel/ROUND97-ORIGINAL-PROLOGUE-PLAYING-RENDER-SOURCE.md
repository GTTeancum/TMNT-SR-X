# R97 original Prologue Playing.Render source leaf

Fresh original ParisEngine SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805
managed IL reread. Exact authored Intro 4 AnimationCast/14 actions per
R91 typed original source. No audio, new art conversion, actual context
activation or guest. Mission confirms actual Prologue player/cast
provider not yet available; R76 player_render callback source hook
is independent. New optional exact source leaf, current root unchanged.

#19792 actual CutscenePlayer.StatePlaying.Render source:
- Read actual Cutscene, if nonnull, current ContextManager.CurrentContext
  is actual CutsceneContext -> Renderer.Singleton.DrawBox real source
  rectangle0,0,width,height (the two actual original GameResolution
  getter reads and int conversion), actual BackgroundColor and priority0.
- Only if !RenderedAsOverlay, actual Cutscene.Render(player.Position,
  player.GetRenderPriority). Original GameObject2d.GetRenderPriority
  #9512 resolves actual game priority info or actual PriorityManager
  default; source same zero-Scene branch, no inferred stock priority.
- #18814 Cutscene.Render forms original requested Vector3+RenderOffset
  (Vector2.ToVector3 z0). Source player.Scene then optional preview
  when true null scene; supported actual standalone Intro must independently
  prove both original reads actual null scene and null preview. Forward
  actual Casts in authored dictionary order, virtual Render each.
  Then actual Actions enumerator in chapter order, only if IsStarted
  calls virtual Action.Render. Fresh metadata: actual PlayMusic,
  PlaySFX, ScreenFade, Teleport, EasingTranslationAction, WaitCutsceneAction
  all inherit CutsceneAction.Render #18863 literal ret; still prove actual
  same ordered action/started state and source virtual visit, no generic
  omission or substitution. Then second original scene/preview check.
- #19486 only actual visible and actual Animator nonnull. Original
  cast Position getter, actual Animator.SetPosition=(position+requested)
  +actual cast Offset, actual Render(priority), actual flash getter;
  actual original source optional flash branch (initial four authored
  false) not implemented by this leaf and fails closed if actually
  true; original Animator.SetPosition(cast Position) restores source
  pose. On actual failure, native position restored if possible,
  but no completed source frame. No camera force or fake draw.

Caller supplies actual retained registry/info/context/player/cutscene and
same real current renderer/target/outer proof. Mandatory independent
source provider verifies actual #19792 FSM render occurrence, exact
same original Intro program/casts/actions, actual source asset/animator
lease, actual render target and original getter/callback operations.
No detached source owner; no guessed frame count or stock viewport.
Original #19781 player.Render base/actual FSM/fade remains outer-owned,
with actual source Active Scene/current camera only if actually exists
and not IgnoreSceneCamera. R76 #19703 calls actual player then base
MenuContext.Render. Fresh #13933 base calls Context.Render #19976,
which only actual ClearColor.A>0 draws box; original CutsceneContext
#19693 clear transparent, so no additional black "clear" after player.
Actual MenuContext tree, ButtonDisplay, dialog, source controller and
shader branches remain separate actual provider. R76 #19704 original
HoldToSkip conditional also separate. R97 source function only exact
StatePlaying virtual branch, not whole context/frame/renderer.

Validation: host GCC -Wall -Wextra -Werror -ffp-contract=off,
UBSan/no-recover source-order fixture PASS for original modeled
box then forward four casts (visible, invisible, actual null animator,
visible) and all14 action enumeration with only 3 fixture started,
exact float addition order and position restore; stale context/target,
duplicate cast, unsupported flash (restore+failure),
preview and overlay rejected. This is explicit host callback
fixture, not genuine native source rendering. Native official recovered
NXDK i386 COFF compile of exact leaf PASS (-Wall -Wextra -Werror
-ffp-contract=off), private object SHA
87c17357a4af1de30f20bbfd91c8f63ec1cbcd131c96f2125083dde7d85a9cb5.
No link or guest; no source runtime root activation.
