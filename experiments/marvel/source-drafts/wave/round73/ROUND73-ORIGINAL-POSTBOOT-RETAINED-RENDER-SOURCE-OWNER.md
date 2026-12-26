# R73 – same original renderer after actual Main/Story handoff (opt-in)

Parent source R60 owns the actual retained normal Main, original threaded
postboot ContextState/Registry/Loader and same AppOwner. R73 routes the
existing actual renderer and Paris native outer/completed-frame owner through
that same registry after genuine handoff. No new context/target/renderer,
no synthetic frame, no private output, no guest or input run. V24 actual
strict Main title result remains unchanged. R70 title music untouched.

## Original EXE / managed source evidence

Original ParisEngine ContextManager.Render #20067:
- 0x12–0x19 reads actual _loadingThread == null (not merely IsAlive).
  0x24 virtual HasCustomRenderPass, noneditor. 0x47–0x98 original
  Push logical context target unless true custom pass; PostShader null
  in the ordinary source path. Existing device/game scale/physical target
  and native display/fade owner are retained unchanged.
- 0x9d–0xb7 current Context virtual Render only if actual thread pointer null,
  current nonnull and Fadestate != original FadedOut enum1. 0xbc–0xdd
  decrements actual splash delay only after genuine current Render.
- 0xe2 Scene2d.Active, 0xef actual CurrentCamera, 0xfe virtual/camera
  ShakeOffset, 0x103 Renderer.Offset assignment; 0x108–0x10e unconditional
  Offset=Zero even if no active camera. 0x113–0x12d CurrentContext
  RenderOverDrapes guarded by same thread/current/fade predicates.
- 0x132–0x275 actual loadingState2 Continue text/button; ordinary null
  PostShader branch 0x389 RenderBehindFade, 0x38f actual FadeFX.Render
  then 0x3aa RenderUI, ordinary Pop and physical display copy.
  Debug overlays after display; same renderer effect/font ownership.
- HasCustomRenderPass implementations census: original Game.exe LogoScreen
  #1829 only; ParisEngine VideoContext #19855 and Context base #19961
  literal false (ContextManager #20004 delegates to actual current).
  MainMenu and MissionSelect inherit MenuContext→Context; CharacterSelect
  inherits MultiplayerMenuContext; first Story Illustration/Cutscene/Stage
  source classes likewise inherit Context false. These accepted later
  native registered subtype paths are ordinary logical render, not Logo HD
  or Video custom output.
- Context.RenderOverDrapes #19980 literal ret for inherited Main/Menu
  contexts. Actual Stage #10683, Scene2d #13235, GameHUD #13305 and
  CutsceneContext #19704 override; real later virtual leaves required.
- ContextManager.RenderUI #20069 directly reads _shouldRenderLoading field
  at 0x2a, not a computed property. ContextManager.Init #20061 initializes
  false 0x114; threaded SwitchToContext #20091 writes true 0x9f before
  thread ctor; DoneLoading #20063 writes false 0x85 only ordinary
  no-delayed/no-controller/no-DelayLoadingEnd branch. State2/3 retain.
  Mission R61 adds exact synchronized postboot field/source writes.
  Do not read stale retained boot manager shouldRenderLoading or infer
  from loadingState/workerAlive; actual postboot UI callback reads R61
  registered snapshot field. Source Popup/Save/cursor/loading/lag provider
  remains Max/direct real source owner.

## Exact opt-in source integration

Apply after actual R60 postboot root/registry/loader + genuine providers
are selected (including R61 actual render-loading source flag for UI).
Root ABI changes require compiling all consumers. Do not add this to
V24 strict title-only root or create a guest for it.

1. After actual R60 root bound, before actual fixed source handoff and
   outside active outer/frame/worker, call
   marvel_original_boot_composition_root_bind_postboot(compositionRoot,
   &actualPostbootRoot.registry, &actualPostbootCompositionOps).
   Checks actual same App/global/boot generation and prepared original
   renderer, actual source registry/ticket/Main object and same source
   ContextState; no new target allocation. Same native Renderer mutex,
   existing two logical targets, native font frame, effect registration
   and direct physical HAL presenter. The callback table is mandatory
   source leaves, not default success.
2. Postboot source loader's genuine Renderer.Start/Stop callbacks call
   existing marvel_product_boot_renderer_begin_worker/end_worker on that
   same renderer, separate from the earlier boot worker-suspend wrapper.
   Exact R60 actual loader TLS identity/worker/ticket and shared registry.
   Outer TryLock failure may only defer draw during actual source worker
   ownership; no extra completed frame. A stopped but unjoined source
   thread still suppresses current render while source worker field !=0.
3. Native actual Paris draw_actual_postboot wrapper calls
   marvel_original_boot_composition_root_draw_postboot(compositionRoot,
   app,actualContextId) within actual existing native outer target.
   Direct actual retained MainBootOwner Draw, same MainFlow/tree/registry
   and original typed current context, no old manager.ticking fraud.
   Future MissionSelect/CharacterSelect/Illustration/Stage must supply
   actual same-source subtype Render leaf and actual base ClearColor;
   no noop stand-in or guessed scene. Max owns actual Main title/WaitSave
   and later menu/Popup draw leaves. Source original render target and
   actual native in-frame/current id/source registry are mandatory.
4. Postboot composition source callbacks: restore_actual_scene_camera_offset
   must read actual Scene2d.Active and current camera, execute reached
   ShakeOffset then unconditional Zero (even actual null scene); no
   inference from context kind or selected StageData. Actual inherited
   drapes empty for Main/Mission/Character only; Illustration/Stage real
   draw required. Continue only actual source loadingState2, actual
   MultiDash then same existing FadeFX then actual Root UI. callback
   receives synchronized actual postboot registry snapshot, including
   Mission R61 postboot_should_render_loading; must route actual Max
   Popup/Save/cursor/loading and actual MultiDash closed/visible branch.
   Do not silently return success when a source leaf is still missing.
5. Read-only Paris completed frame retains actual native completed target,
   checksum and actual physical/logical dimensions. After handoff also
   proves latest actual registered loaded context, worker pointer null
   and actual current Render was reached (not overlay-only frame).
   Existing ordinary/video custom proof otherwise untouched.

## Verification boundary

Exact V24 predecessor source patch applies --fuzz=0, 8/8 files byte compare;
also dry-run --fuzz=0 against separate Mission R60-title projection.
Native NXDK i386 COFF compile PASS 5/5 changed C files against actual V24
native engine + private coherent Mission R60 postboot ABI. No full product
link or postboot native guest claim. No actual new renderer root provider
activation until Mission/Max/Xbox bind real remaining source leaves.
