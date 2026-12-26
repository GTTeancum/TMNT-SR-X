# R74 – actual old Main renderer fence and same-source modal UI

Opt-in source-only successor to Wave R73; requires Mission R60 postboot
registry/loader, R61 exact render-loading source flag and Main lifecycle;
Max R53/R54/R55 actual retained Popup source owner. No current V24 changes,
new guest, audio changes, source consent, or synthetic scene/target.

## Actual old Main Renderer.Start → KillCurrent fence

ParisEngine ContextManager.LoadContext #20079 calls actual Renderer.Start
before KillCurrent #20096. The actual old Main subtype Uninit/Dispose and
old local ContentManager Unload/Dispose occur while this same exclusive
renderer lock is held; source registry phase3→6 retains the actual old
ContextInfo until retirement. No new render occurs during resource teardown.

R74 exports these direct matching Mission lifecycle callback leaves:
- marvel_original_boot_composition_root_read_old_main_frame(compositionRoot,
  actualMain,&frame): exact shared registry and actual loader TLS/worker
  phase3, before actual Main base Uninit. Same old Main id/ticket/native
  object, actual renderer worker lock/thread, no open frame/font lease, last
  actual completed ordinary output target. Recomputes exact physical/logical
  target checksum once and retains actual latest completed frame identity.
- marvel_original_boot_composition_root_owns_old_main_frame(compositionRoot,
  actualMain,frame): phases3–6, same worker/ticket/renderer/closed completed
  target/checksum/pixel count/real prior source Main Render. At phases5/6
  the shared source Context object is genuinely null, while actual old
  ContextInfo row survives for local ContentManager retirement. No fabricated
  current source object, no recheck of disposed tree; no frame redraw.

Original current render can be suppressed by real fade/output before old
retirement. Track last genuine completed current Render separately from last
native frame (which may be fade-black/overlay-only). Require actual prior
Main source draw and same actual latest completed-frame fence. Rechecking
receipt does not rehash or lock the already-held renderer mutex; the real
unchanged native completed target is protected by that exclusive source worker.

## Concrete actual original overlay source routing

Exact original #20069 RenderUI: Popup.Render first, Renderer.RenderCursor,
actual _shouldRenderLoading field (Mission R61), saving HUD timer, network lag
source. #20070 loading type!=0 ret. Popup.Render #9836 visible branch calls
same source MenuContext.Render. Actual Max R55 EULA PopupNative owner retains
its original Popup MenuContext/tree, text/layout, active ButtonDisplay
provider and actual source request; no duplicate source popup.

After actual Max native popup owner prepared, before first real Show:
marvel_product_boot_overlay_bind_popup_native(runtime,nativeOverlayRoot,eulaNative).
Existing ordinary boot RenderUI still follows genuine empty queue path when
not bound/active. Bound active queue requires exact one retained EULA owner,
same actual Main context and Popup MenuContext; invokes actual
marvel_product_eula_popup_native_draw in the reached original UI pass.
No other unsupported popup treated as empty. Exact
marvel_product_boot_overlay_owns_popup_draw(runtime,popup,context) verifies
one actual in-flight UI invocation and original renderer logical target; use
as R55/R56 source owns_actual_popup_draw callback wrapper. Active ButtonDisplay
draw/layout/tick remains Max concrete exact source owner, not fabricated here.

Postboot callback direct
marvel_original_boot_composition_root_postboot_ui(compositionRoot,snapshot,renderer)
invokes same retained runtime with actual R61 shared registry snapshot.
Re-reads exact actual flag and context/ticket/worker pointer; source thread
IsAlive may change independently after Renderer.Stop and is not used to
invent a phase. Requires actual bound popup owner, exact native root and
source UI authority. Same Popup/Save/cursor/lag methods, no stale BootManager
loading flag. Exact closed MultiDash callback
marvel_original_boot_composition_root_postboot_multidash_closed only accepts
real original hidden branch; visible MultiDash needs actual source renderer.

Original #9814 Popup.TickBaseContext returns true for empty/no current or
actual CurrentPopup.TickBaseContext, otherwise actual Network.IsConnected.
EULA authored TickBaseContext=false, genuine disconnected network -> false,
current Main Tick suppressed while real Popup Tick runs first. Max/Mission own
fixed Tick/callback gating; R74 does not modify Tick or legal result.

## Concrete null Scene2d.Active before first actual room

marvel_original_boot_composition_root_postboot_offset_no_scene(root,snapshot,
renderer,actualCharacterWorkerService) direct source null Active proof:
same exact precontext H60 common owner (actual preload.assembly.characters.common)
and independent runtime/precontext/session/leaves source pointers, same
global generation/renderer/registered Stage RoomSession common. Require actual
completed character worker and no room, Active Scene, or Active store.
No source Scene inferred from menu kind or selected StageData; do not call
precontext worker-only read_context on main. Root original offset write
consumes true null branch and sets Zero, with no camera ShakeOffset reached.
Actual Stage active camera/source ShakeOffset→Zero remains required separate
source owner; no invented camera.

## Verification

Six-file exact predecessor patch after R73 (four source files + two existing
overlay runtime files) applies with --fuzz=0, byte readback all six. Native
NXDK i386 COFF PASS three changed C units against actual V24 engine headers
and private Mission R60/R61 + Max R53/R54/R55 source projection. New ABI
requires coherent full native rebuild for future actual selected integration.
No full link or native guest proof, no consent/input or screenshot-only run.
