# Original pooled particle lifecycle and boot source closure, R27 23:30 ET

Source-only work. Native emulator guest H60 original 60 physical hero preloader
and original full Scene repeat Reset remain separate pending actual native
tests. This work does not claim normal boot, source-selected gameplay,
physical body count60, source Scene repeat reset, native effect execution,
EULA acceptance or online activity.

## Original pooled ParticleFX source disposal and reset

Original ParisEngine.dll ordinary source IL (no original execution):
GameObject2d.Unspawn calls virtual set_Active(false), virtual set_Disposed(true),
then base set_Scene(null). GameObject2d.set_Disposed(true) first stores actual
disposed state, calls UnlinkAllMessages, unregisters via base set_Scene(null),
clears Creator and records actual DateTime.Now DisposedTime. ParticleFX override
first reads prior Disposed then calls base setter. On false-to-true it calls
ParticleSystemInstance.Uninit(PoolObject) for each actual instance (which calls
ParticleSystem.Uninit and clears its ParticleSystem reference), then clears
its physical instance list. ParticleSystem.Uninit(true) calls ReleaseSystem;
only the nonpool false branch uninitializes source pattern Animator2dData.
Thus pooled body source identity and shared source Project/animation resource
remain genuine, but the per-body physical instance list is empty after
Disposal, including original AddPool immediately after physical Init.
Previous diagnostic retained initialized instances by setting disposed field
directly; that was evidence of initial Init and source body storage, not
exact original false-to-true disposal.

Original ParticleFX.Reset first GameObject2d.Reset, actual StartWithAutoScroll,
then only if source actual instance list empty loops original nonempty
definitions, constructs fresh ParticleSystemInstance and ParticleSystem,
loads actual original Project through ContextManager, calls ParticleSystem.Init
once, adds instance. Then sets angle zero and actual source InitialPosition /
Position / ShouldFinishWhenStopped and ParticleSystemInstance.Reset. Original
System.Reset calls ReleaseSystem, Started=false, Finished=false, Paused=false,
Position=InitialPosition; no emitter start before first actual Tick.
Prior original ParticleFX.Init has two original Init visits (initial system
Init and instance.Init); re-created Reset branch only one actual Project.Init.

New original-pooled-particle-instance-lifecycle.opt-in.patch:
- Native source-only opt-in original pooled system disposal clears actual
  emitter and particle physical arrays, all instance storage, Timer, count.
  Requires real original pooled body/initialized source native instance and
  source base disposed flag + Scene already null.
- Source original pooled Reset base separate from actual instance recreation,
  preserving actual original order; stock pfxReset path unchanged.
- New source native instance rebind preserves original physical body/vtable
  allocation, actual retained Project and source resource. Requires native
  actual admitted Scene membership, source Disposed=false, exact stable
  original definition rows; no arbitrary native fallback.
- Source instance Reset does not start emitters/particles.

marvel_particle_fx_native.[ch] actual source wrapper retains exact source
Project resource, lease and generation through disposal. Stable source
instance incarnation/uninit/recreate/reset counters; original detached initial
pool member initialized and disposed list0, incarnation1/uninit1. First
actual admitted Reset gets same source Project lease, actual Project.Init
once, fresh physical native instance, incarnation2/recreate1/reset1 and
only then actual pending native start. No fake physical alive Instance in
registered disposed pool, no source lease discarded. Actual owner checks
even every disposed physical system field/allocator/count empty. In pending
admitted transition before source Reset, body identity remains proved but
actual drawing/ticking requires real live instances.

marvel_loose_particle_pool_owner.c and marvel_newspaper_particle_owner.c:
actual initial AddPool records base disposed source transition before real
physical instance disposal. Generic SpawnDumpster/CubeSpark/Rocket/Hit and
Newspaper physical pools preserve exact source count and stable allocation.
Actual admitted reset routes through source wrapper, and actual active frame
read still requires systemCount1. marvel_particle_runtime_owner.c initial
SpawnBin body list now truly disposed, separate High product dictionary
source registration patch/worker owns exact native global lock and requires
original constructor source boundary. Initial prior scoped diagnostic remains
separate from actual source product owner. Mission handles real registry/
Creator/message unlink, source timestamp, source member-list remove,
and actual repeated source spawn in the same retained persistent pool;
no stock arbitrary sceneSpawnPooled.

owned-load-local/marvel_stage01_particle_pool_preflight.[ch] proof field
formerly pending_start now renamed disposed_instances (same layout slot),
counts actual 5 detached initialized source bodies with empty instances,
incarnation1/uninit1, stable persistent pool identity. Direct actual Scene
ParticleFX pending start diagnostics unchanged. Native builder must update
consumer field label/version; no undermining earlier guest proof distinctions.

Actual native i386 compile PASS for patched original particles.c, typed FX
native wrapper, Loose, Newspaper, SpawnBin, Hit, Rocket, revised pool
preflight. Host low-level native physical mechanics ASan+UBSan PASS with
actual original Newspapers source actor/project fully decoded and typed,
one initial instance release and two isolated admitted host fixture
recreate/reset/release cycles. Actual native low-level C frees both
allocator arrays, rejects double disposed/rebind and disposal before
Scene null, retains body/vtable and source Project identity. Explicit host
Scene fixture and low-level source resource-unbound typed library only,
not original source Project.Init lease, original Scene registration or
native guest. LeakSanitizer unavailable under VM ptrace; ASan/UBSan run
with leak checking excluded. All other runtime fixture hooks abort if
called; no Tick/RNG/audio/asset lease claims. Source regression verifier
verify_original_pooled_particle_instance_lifecycle.c.

## Exact private original boot resources

Actual original Renderer.Init five source .fxb files plus derived
GameContextManager.Init four exact named sources after base Init, unchanged
original bytes. Private MSFX exact source envelope, magic MSFX version1
count9, actual source key lengths/bytes, source file sizes and raw SHA256,
strict ordered source original call keys:
IndexedEffect1476; SimpleShaderEffect1208; GradientFontEffect2980;
InnerOutlineFontEffect2704; InnerGlowFontEffect2624; TintedFlashEffect1952;
IndexedTintedFlashEffect2228; OutlineEffect3956; CRTFilterEffect5952.
All actual original D3D effect envelope first DWORD0xfeff0901, PS/VS3.0 source
stage markers; source-only packer marvel_original_effect_source_manifest.py.
Wave actual bounded native interpreter owns source execution semantics.
No native D3D binary execution or shader conversion claim here. Private
MSFX603 bytes SHA256 d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e.

Original derived MultiDash constructor exact Menu/Project/MultiplayerDash.
3183 compressed ->26000 decoded source SHA
6fe366360abc72b282650ffb7036c0dfbee501dd1e1c3a4fbbb619d6680bfb81.
Max strict typed source verification: 41 controls/652 fields, actual
TextEdit new subtype 15 fields, all26000 truncated lengths reject.
Actual nested original authored art and cursor paths Arrows/Cursor/
GrayOut/Header/Notification/Loading/Panel; four existing exact source
sets, three new actual source GrayOut, Notification and Loading independently
typed/native V4 parser/texture decode PASS. Original GameLobbySelectionItem.PreloadAssets
ordinary source immediate RET, no fabricated extra art. No network actions.

Latest separately staged private v7 source content 568 original source files
371,360,007 bytes; 1,255 native files 1,109,939,763 bytes. Every prior v6
raw original byte reverified against actual archive, every previous native
file independently SHA unchanged except new actual 99-row MANB. Added exact
four new original effect resources, MSFX, actual MultiDash root and three
new source/native sets only, no conflicting canonical destinations. Master99
42391 bytes SHA379d14a79c5d870c49912da15fc3f0ca65e73d5daf307e1020a5ed1eb788999b.
Private inventory317990 bytes SHA697ffcc0c59989deab448aa12ec44187b65880bcdea17e79763cdab6b49cdb50.
No original/converted assets or native artifacts/manifests/inventories committed.

## Native compiled memory lower bound

Actual native i386 compiled field/layout readback (not measured guest
physical resident pages). ParticleFXNative904 bytes (prior872), source
frontend animator metadata record104 bytes each, master99 source/native
receipt allocations76228 bytes, source frontend animator records10296 bytes,
native ParticleRuntimeOwner22720 including SpawnBin5, NewspaperOwner4944
including five members. Actual15 source BodyOwner typed slots263144 bytes.
All15 primary existing native textures logical33,161,216 bytes never eager.
Actual 96 Rocket+Hit physical body fixed storage + known earlier body
source/native metadata and strict small art logical lower bound2,889,036
bytes, excludes60 physical Player, other real source pools, fonts,
Scene/audio/allocator/renderer. SpawnBin5 fixed 4540 bytes already included
in actual ParticleRuntimeOwner, separate from lower bound. All99 original
Animator decoded source payload total882543B, largest actual SheHulk54526B;
the all15 primary source payload remains520122B. H60 source Animator scoped
loader may use65536 strict cap rather than transient4MiB allocation (all
actual source max proven); no omitted source bodies/texture dependencies.
Actual guest memory only when sole native test owner measures.
