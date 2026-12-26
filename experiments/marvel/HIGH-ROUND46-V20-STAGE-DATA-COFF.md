# R52 — exact V20 source StageList / postboot ABI recovery, ten native COFF objects

This is **private source-only applicability/COFF verification** of the already frozen R51 normal original StageList startup root binding. V20 normal boot source/guest unchanged. No full XBE link, guest StageList child proof, Main handoff, selected Stage, actual save reward or gameplay claim. Do not start an isolated run or divert the actual normal title path.

Actual V20 selected source `egr-stage/experiments/marvel/marvel_product_native_context_main.c` SHA256 5145ee69e11de5460a99f0c4ce4ceee5fa6b24f4e9eab4e68e06fd81836dc1a2 is byte-identical to the frozen R51 V18 root predecessor. Therefore `round45/original-native-stage-data-startinit-root.opt-in.patch` SHA bff4d6d68b5751828355c7f949e8fd2149985b87fa77f0e678ad83517cdc8f43 remains exact no-fuzz against V20. Root binds genuine retained StageDataRuntime and ChallengeOwner after actual global preloader reservation and before actual StageList/StartInit; no source ctor/read/Init/Setup is performed on bind. Original direct child source constructor #535, original StageList.Setup #10757, actual StageData ctor #10732, Init #10738, Setup #10737, GetListStages #10739, StageID ctor #10746/GetStage #10748, original GameStageData.Setup #624 and actual ChallengeInfo.Init #539/Reset #541. Existing selected Stage switch #20091 calls actual StageData.Init before ResetReady/worker creation. Existing original GameInfo.OnBeforeResetStage #184 source callback and actual save progress provider remain fail closed until true root selection/Stage/save provider binding.

## Exact applied private verification order

All named patches originate in recovered private source tree `experiments/marvel`, except explicitly named high/Mission rounds. Use actual coherent native predecessor, not canonical constructor-only root. The single source rebase below replaces (not supplements) historical `original-product-postboot-shared-context-state.opt-in.patch`.

1. original-stage-list-full-init-setup-dependency.opt-in.patch
2. original-stage-data-child-init-setup-dependency.opt-in.patch
3. original-stage-init-actual-singleton-occurrences.opt-in.patch
4. original-gameinfo-stage-reset-preamble.opt-in.patch
5. original-product-postboot-threaded-context-entry.opt-in.patch
6. **R52 original-product-postboot-shared-context-state-v20-exact.opt-in.patch** (mutually exclusive with the older shared-context-state patch; exact V20 source h/c). Original source changes preserved. Sole old hunk mismatch was snapshot predicate: V20 already has `bool ok=s->handed_off||gContextLoading==loading;`; rebase only adds the original retained postboot_kind/type/bound snapshot fields, preserving that exact current predicate and same mutex. All other historical changes preserved. Mission independently confirmed this exact rebase. No-fuzz dry-run against actual V20 source PASS.
7. High R51 original-native-stage-data-startinit-root.opt-in.patch (round45, exact native root binding).
8. original-postboot-stage-init-before-reset-ready.opt-in.patch (same actual StageDataRuntime selected re-Init before actual worker).
9. Mission round52-postboot/original-postboot-context-tick-loading-state-source.opt-in.patch (true original source nonzero Context Tick state gate, not invented ready).
10. original-postboot-contextinfo-source-staging.opt-in.patch
11. original-postboot-contextinfo-path-store.opt-in.patch
12. original-postboot-renderer-stop-before-network-tail.opt-in.patch
13. original-product-app-require-threaded-postboot-entry.opt-in.patch

All exact no-fuzz applied in private copy, including actual context staging/path and registry source dependencies; no native identity/selector fallback. Source-only R52 rebase is 167 lines, two existing ContextState source files. The actual live V20 source remains unchanged.

## Native compilation evidence

Actual pinned NXDK/LLVM19.1.7 native i386 COFF **10/10** objects freshly compiled from coherent private V20 source headers with normal original Xbox source flags (`-D__XBOX__ -D__3DS__ -DTMNX_XBOX -DTMNX_LOCAL_COOP -DZ_SOLO -DTMNX_MARVEL_NORMAL_BOOT_CONTINUE_VIDEO -DTMNX_MARVEL_SOURCE_LOADING_ATOMIC -DTMNX_MARVEL_ORIGINAL_FORCED_SAMPLER -std=gnu11 -ffunction-sections -fdata-sections -fno-fast-math -O1 -Werror=implicit-function-declaration -Wno-pragma-pack`, actual candidate include roots; explicit coherent-header includes for private copies):
- marvel_product_native_context_main.c (existing root five nonfatal warnings unchanged)
- marvel_stage01_product_stage_challenges.c
- marvel_product_stage_data_runtime.c
- marvel_stage01_product_global_services.c
- marvel_product_source_singletons.c
- marvel_ny_native_context_owner.c
- marvel_product_context_state.c
- marvel_product_postboot_loader.c
- marvel_product_postboot_registry.c
- marvel_stage01_product_application_owner.c

The other nine C units emit zero warnings. LLVM native symbol table verified actual defined StageDataRuntime prepare/load_setup/owns_loaded/switch_init, ChallengeOwner prepare/capture/data_init/data_setup, GlobalServices.bind_stage_data_runtime, ContextState.postboot_read_async. Source unit selection and comprehensive rebuild of ABI-dependent current native source still required for real full XBE. Actual root must register genuine postboot controller/content/registry and selected Story provider after actual title entry; current root's `future_postboot` remains fail closed. No synthetic Stage route. Actual StageData source saved-progress callback must acquire the real per-save progress owner at the exact original occurrence; no challenge/achievement earning feature.

Freeze only this top-level source prerequisite, report and SHA manifest. Private nested coherent sources, logs and COFF outputs are not source backup or deliverables.
