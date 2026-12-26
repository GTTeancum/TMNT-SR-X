# R79 – actual retained Main-only renderer capability

Optional exact R73/R74 successor after Mission R64 explicit retained original
Main-only postboot binding. No changes to V26 active source, guest, audio,
selected Story, legal consent or additional original format work. Original
ContextManager.Render #20067 and RenderUI #20069 still execute on same
actual native renderer, current source context, targets, global Fader and
overlay states. Main uses its retained actual MenuContext.Render and
inherited Context.RenderOverDrapes #19980 literal ret. Source
Continue branch is loadingState2 only; explicit Main-only retained state5
does not reach it. Different source context, state2, loader, scene, etc.
are NOT fabricated/supported by this capability.

## Source registration

After actual Mission R64 marvel_product_postboot_root_bind_retained_main,
before source handoff, before first outer tick, call existing
marvel_original_boot_composition_root_bind_postboot with the same actual
binding.registry. Main-only must use:

- owns_actual_application: independently actual root/AppOwner/source epoch
- restore_actual_scene_camera_offset: real Wave
  marvel_original_boot_composition_root_postboot_offset_no_scene forwarding
  same root/renderer/snapshot and the same persistent H60 worker service
- draw_actual_multidash: actual source hidden MultiDash branch provider
- draw_actual_ui: actual source R74 native UI provider
- main_only_characters: actual persistent normal root
  &preload.assembly.characters (same actual source H60 common/runtime/session)
- draw_actual_current, draw_actual_over_drapes, draw_actual_continue: NULL,
  not placeholders. Future full Story binding retains mandatory callbacks,
  and the Main-only character pointer is NULL there.

The actual Mission R64 binding must be the exact AppOwner.source.postboot_ctx
owner, same loader and registry, and explicit Main-only flags; no dynamic
registered rows, current replacement, worker, ticket, transition, retiring
Main, Story or Stage owner. Require actual same loaded retained Main object
and source context id/ticket/BootRegistry row, source manager/gen, source
state5/no loading/exiting/worker and source postboot handoff consistency.
The source Scene2d.Active branch uses the actual process-persistent H60
CharacterManager CommonOwner: same precontext/global/native renderer/runtime
session/preload leaves/setup, actual source completion and generation,
actual pre_context with null stage/catalog/contexts, no room/Active/prior
Scene2d.Active stores. No cast or inference from context name or absence
of StageData alone. Full Story offset proof remains separate, requiring
actual Stage.session.common same owner. Existing actual source renderer
offset write and live Fader read untouched.

A real outer update may execute zero fixed Context.Tick visits immediately
after binding but before handoff. That frame remains actual Boot Main,
using the existing Boot renderer path and the exact same new binding/H60
no-Scene proof; do not force a fixed update or change source manager state.
After handoff actual composition read requires same real registry snapshot,
actual loaded Main, no worker and source current native Main-only context.
Main then calls actual retained original Main draw; inherited no-op drapes
and state2-not-reached remain explicit. No other draw callback fabricated.

R74 actual UI after handoff still requires independently prepared real
NativeOverlayBoot and EulaPopupNative owner registered by
marvel_product_boot_overlay_bind_popup_native before handoff frame, with
actual queue0 and real original request owner prepared (not shown/accepted).
Actual UI uses same Popup.Render/Cursor/ShouldRenderLoading/SaveHUD/network
order. EULA activation and player input not provided by this patch.
Original title audio R70 and native endpoint unchanged.

## Exact verification

Frozen private Xbox R29 postboot coherence source predecessor only; no
active native stage mutation. Both paths exact no-fuzz dry run against
that source and independent apply/byte-compare:

- original root C SHA256 7b19c2e67b1680ddf05f43e6c842bf1f055eede437c9ed3d568ce08ee5a8a7dc
- original root H SHA256 7bebfcb6d52078b88d2cdb57ef920ec37346deb3531e19760c0d588b567873f3
- selected C SHA256 2e72152eda1cb0b2c32bd99fb646dc40907f0a26188260f7897096679db14e36
- selected H SHA256 22acbff4fdb1da643cbbc9bca97a4d869ee0bf849c1c974b90e594275ed1dd1c
- patch SHA256 cbd9437dd900ffcadf71bca7b5f5abdb270eee62e07c3b88bf7e1a0e8a6a12a3

Native i386 COFF compile selected actual root C against real private R29
coherent native headers and pinned actual V26 NXDK build flags PASS.
Header adds one conditional source capability pointer; recompile callers
using new struct layout. No link/native run/actual render proof claimed.
