# High R91: original ContextManager.Init early GameMenu source

Source-only opt-in successor to High R90 manifest
c0b276b18927c2bbd0f8bef7910d77fcab236be30f773ce5db96d3d03faac77f.
Nine-path patch after exact R90 recursive C plus existing R83/R87
early overlay/GameMenu/menu-tree source (same bytes in current later
native source projections). Existing TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
scope, disabled until the actual native overlay root explicitly binds.
No changed stock/legacy path, no guest, no root activation.

## Original source

ParisEngine #20061 builds actual post/display RenderTarget2D, viewport,
projection and source _loadingState=0. Then default LoadContent MethodSpec
0x3b8 instantiated type2671 GameMenu (not type2603 GameHUD) on exact
Menu/Project/SavingHUD. Actual source field _savingIconHUD receives the
returned GameMenu, #14013 Init loops actual ObjectList roots in source
order and then reads ContextManager.Singleton/EditorMode;
#14014 Reset similarly visits actual roots. No GameHUD ctor,
Message0 registration or InputActionSet.Reset(Menu) in this source.
Only afterward actual loading Animator position=game resolution/2,
Visible=false, shouldRenderLoading=false, loadingAnimType=0.
Then actual new Popup #9808 before its source Init/Reset.

#9808 Popup queue, default FontID and zero offsets, then MenuContext
#13895 ctor creates FSM #9747 (current/next/previous255, distinct empty
states dictionary), Confirm/Cancel SoundIDs, base Context #19955 ctor
new ChannelID then actual runtime class Name Popup. Actual
ContextManager.Singleton getter after base, before source nested
LoadContent<GameMenu>(Menu/Project/Popup) at #13895 0x49. Actual
_menu field store at 0x4e only after returned GameMenu. Following
source constructor tail reads distinct MenuContext transparentpixel
static: when null, actual explicit Texture2D global true,false;
ButtonDisplay ctor and original shared SecondaryTarget handling
afterward. R91 retains actual prefix source objects on same existing
native Popup context identity, calls mandatory actual root proof of
the precise getter before Load, and requires separate actual tail
proof after real return. No fake tail, static texture or native
target.

Original ParisContentManager #9777 GameMenu type exclusion leaves
CacheItem Obj null, no loaded dictionary insertion, no Time store,
but retains actual CacheItem in source loadingStack and original
parent/Children hierarchy. Source #10502 BinaryContentManager
Scope3->2 around actual read; original #2268 constructs actual
GameMenu and separate ObjectList before source Read; #14040
BeginRead Scope2->1, then actual #1961 nested source recursive
control Read/EndRead before Children.Add and outer root Add.
#14041 EndRead restores2, #10502 outer restores3, original DONE
and real process Monitor finally. R91 borrows the actual already-held
process Monitor/source CacheItem and never opens a second lock,
appends a second source item or performs the process restore/unlock.

Actual SavingHUD raw285 decoded470 source key, exact decoded SHA
b23aab7103263e2ec8a292d9471337c49b11ee174e66b5f36e40c6e6e33d305e.
One source root/one AnimatedObjectControl SaveIcon, nine derived
fields, exact position448,239,0. AnimationPath actual
Animations/Menu/Saving/Saving, actual original sole Saving clip28
frames, zero messages and one plain SavingTexture nested source
Texture2D load, no ReloadableTexture wrapper around AnimatorData.
Actual authored StartAnim and AnimationTexture IDs blank, palette0,
horizontal false, color white, Scale1. No invented StartAnim "Saving".
Original #15130 path setter and Animator.Init #16898 first actual
typed AnimatorData.Init #16988. Original #15145 later source virtual
Init repeats Animator.Init (same typed Data.Init actual initialized
early-ret), then binds original serialized StartAnim and AnimationTexture
value objects to the same native Animator even when IDs blank.
Original #15146 Reset native Animator.Reset #16900, no explicit
authored clip-switch for blank ID, texture/palette0, final FlashTimer=0.

## Concrete integration / strict gates

marvel_original_early_gamemenu_prepare/enter take actual early kind,
same retained native overlay tree + typed source, existing real process
GameMenu item and exact decoded byte identity. Early current proof
requires actual process thread / ContextManager.Init / no registered
local context, actual Global native manager and typed_global pointer,
same source BinaryContentManager reader registry/Monitor, actual
distinct early menu source identity already registered by disc provider,
and independent process owns_actual_read callback at Scope2 or1.
Actual GameMenu reader tag TypeDef381 linked assembly2/TypeDef2671;
source object and ObjectList identities separate from raw content ID.
Existing shared recursive read plan now admits exact SavingHUD profile
(9 events) and Popup profile (55 events, 7 rows/114 fields, 6 roots).
Old Main loader requires existing real Main context/ticket unchanged.

marvel_original_early_gamemenu_owns_return is specifically the true
reader return after source EndRead restored2, before the actual process
caller performs outer Scope3/DONE/Monitor.Exit. Process owner must
own exact source cache item independently and retain it unpublished.
On genuine failure reader abort stops the source read without fake
scope restore or unlocking the caller-owned Monitor. Host fixture
verified failure cannot return a successful GameMenu.

Concrete optional NativeOverlay binding:
marvel_product_native_overlay_boot_bind_early_game_menus(b, source,
binary, sourceOps, recursiveOps). It binds the same existing actual
SavingHUD/Popup overlay native trees, actual native presenter and
control-runtime owners, and R88/89/90 recursive class source bridge.
SourceOps begin opens the actual process original scope before usual
disc physical read; binary validates same decoded file/identity and
outer Scope2; owns_read verifies actual current source process item;
end calls actual process original restore/DONE/unlock only after
true reader return; owns_completed historical actual process proof
retains cache item same unpublished. The process owner can call
marvel_product_native_overlay_boot_early_source_return while actual
source borrowed scope2 is still current. Exact public
marvel_product_native_overlay_boot_owns_early_source_visit checks
actual READ before item or same active actual retained item during
raw/binary/recursive/end, original global source step and process
thread. Resource provider can bracket only exact current original
setter via begin_early_resource/end_early_resource and
owns_early_recursive; existing native disc provider raw routing
retains precise native control/current key.

Strict variant bypasses earlier legacy diagnostic GameHUD extra
Message0/action-set effects ONLY when the actual ordered early
GameMenu root is selected. Same actual source root native Init
and Reset; original source #14013 noneditor tail callback placed after
all actual root Init but before native initialized latch. Corrected
actual recursive source EndRead to set the same presenter constructed
row receipt required by actual Init (not a fabricated later adopt).
Mandatory Saving init/reset callbacks verify actual same typed
AnimatorData/native owner, actual second Init and precise initial
reset; source binds actual blank serialized IDs and FlashTimer=0.
Popup original before/after GameMenu proof independent, no fake
completion or typed asset fallback. Legacy diagnostic unchanged.

Xbox process source owner is separate, actual first Saving-only
source scope; process Popup later requires genuine Saving typed
nested assets + actual Init/Reset/loading Animator source chronology.
Available exact raw Saving three named resources and actual typed
source profile independently verified by Asset R111/R113.
Actual native Saving/default/common Cursor lease and complete source
typed Animator/Texture2D ownership unavailable. Exact first physical
source gate remains SaveIcon AnimationPath. Full native startup
prior process typed history remains required; no activated root.
No actual Popup process load, Main/Story EULA, gameplay or guest.

## Verification

* Exact nine source patches applied fuzz0 and byte-cmp against R90
  recursive C + actual immutable source projection.
* Native i386 COFF6/6: original GameMenu reader, boot overlays, native
  overlay, recursive reader, native menu tree, and existing presenter
  owner. No full link/guest claim.
* Host UBSan verify_early_saving_gamemenu_source.c actual strict raw
  SavingHUD285->470 and Popup1194->3452 typed source. Real source
  cache/list implementation, actual host SDL Monitor and actual
  original source reader/recursive C class. Explicit unit fixture
  process/root and prior item (not actual complete prior source
  cache). Negative process scope denied: no GameMenu constructor
  or event. Positive borrowed Scope2->1, actual C GameMenu/List
  and concrete SaveIcon constructor, exact first three read plan
  events (control begin/priority begin+end), then mandatory actual
  Saving Animator callback refuses unavailable native lease. No
  EndRead/root Add/Init/cache Obj or Time/source scope fake restore.
  Process fixture alone releases actual host Monitor on failure.
  Independently actual Popup typed7/114/55 plan; no Popup process
  admission or completion. No source text or original asset in repo.

Only the source/doc/test files in this manifest are eligible for
the coordinator's private source backup.
