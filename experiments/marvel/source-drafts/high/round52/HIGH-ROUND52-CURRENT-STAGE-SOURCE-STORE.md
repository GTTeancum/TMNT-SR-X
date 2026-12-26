# R58 — real source GameInfo.CurrentStageData setter/previous Uninit owner

Actual V25 normal startup terminal LOAD independently observed: phase29, original title frame3159 checksum327396631/129600, record SHA256 904c4a50470aa86c4fe158880ebddc08646c818cd8b64d806d2275a426927bb3; original StageList receipt [1,16,16,16,16,45,45,1,16,16,1,1,1], actual final four-save receipt [1396921393,4,4,76,4,4,76,4,1,1,1], late Save worker joined state4, actual Hero60/2560/Rocket16; one actual logical participant, EULA=false. Still no user-selected Story/Stage or actual physical gameplay. This round source-only, no new guest and no current V25 mutation.

## Exact original EXE/managed setter evidence

Fresh direct IL of user original source:
- ParisEngine GameInfoBase getter #18649 literal _currentStageData backing. Setter #18650 IL0001..000f checks actual previous nonnull and invokes virtual StageData.Uninit; IL0014..0016 unconditionally stores supplied pointer. Even if prior equals new, prior virtual Uninit is required, no pointer-equality shortcut.
- ParisEngine StageData.Uninit #10740 literal ret; Game.exe GameStageData.Uninit #626 calls actual base then iterates actual existing Challenges list forward calling ChallengeInfo.Uninit #540, literal ret. Exact method census of authored ten concrete Challenge subclasses (BreakableSpawnerSpawn, DroneDetect, PathSelection, AvoidAttack, BreakableDeath, MultiHit, DefeatEnemies, SpecialAttack, TossedInPit, PerformHit) all inherit this exact method, none overrides Uninit. Thus source owner can directly retain actual base/child Uninit receipts with no invented reset, mutation, resource or earning effect. Source existing list identities and typed child ordinals remain same. Initial native StageList remains unchanged.
- MissionSelect.Launch #1891 IL000c actual GameInfo.Singleton then get_GameMode, condition mode0 and actual currentSelection; IL0020 distinct actual GameInfo.Singleton, actual current item.get_Stage, IL0030 actual set_CurrentStageData. Then actual StartStage #1894. Mission R63 owns actual accepted source and all separate mode/read/packet/request occurrences. This owner supplies setter only.
- MainMenu.ConfirmPrologueSelection #1856 actual No-prologue branch IL0054 GameInfo.Singleton, ldnull, IL005a actual CurrentStageData setter, then actual MissionSelect context request. Other prompt branches not inferred.
- CharacterSelect.Reset #1638 actual source chooses current StageData via two real GameInfo reads (if actual nonnull; fallback original FirstStage path not in this supported selected route), actual host/save/update modifiers, IL00b5 actual GameInfo.Singleton, IL00bb setter same chosen actual pointer. Therefore previous same-stage nonnull must still Uninit. Other Arcade/network/MissionReset/vote/Prologue paths remain unadmitted by this owner. No forced Hero or Stage.

## Source patches and actual root provider API

After R53/R54/R55 source chain (actual selected source dependencies; not in V25 startup-only guest), apply:
1. original-current-stage-data-prior-uninit.opt-in.patch exact no-fuzz, 3 existing source files. Adds actual owner uninit counts to StageDataRuntime/ChallengeOwner, exact current prior owner/source store proof, forward existing source children retained. Independent owns_loaded now verifies actual prior Uninit counts same row/children; no source state invented or reset.
2. New actual source marvel_product_stage_selection_store.[ch]. One stable root object, no source frontend construction/selection. Prepare with actual retained same source owners and actual independent subtype source proof. Write authenticates same currently registered original ContextInfo, actual source phase, original Story READY owner, real exact canonical StageData pointer, independent source accepted callback, distinct actual GameInfo getter and previous virtual Uninit before same actual GlobalData store. Local selected CharacterReset additionally requires actual source native loader TLS/ticket/context and previously selected same pointer. Main clear accepts only null with genuine No-prologue choice. Mission setter accepts only actual nonnull source chosen row at actual accepted source occurrence. No actual setter invoked by prepare.
3. original-v24-current-stage-source-root-store.opt-in.patch (exact no-fuzz against R55 root predecessor; if current V25/R63 root changed, preserve exact independent current root hooks and rebase narrow changes). Adds durable a->stage_store, root source_gameinfo_getter OR of exact store getter, GlobalDataOps.later_stage direct actual store owns_write. Does not fake future root preparation or user input.

Mission R63 new actual accepted source launch owner independently supplies:
    owns_actual_source_store(ctx, kind, stage, visit):
      for MARVEL_STAGE_STORE_MISSION_LAUNCH, actual marvel_product_mission_launch_owns_stage_store(&a->mission_launch,stage,visit)
      for Main No-prologue or Character Reset, actual independent corresponding subtype source occurrence, unavailable until concrete root owner (return false, never infer).

Actual one-time stable prepare after actual StageList loaded, before source Main/Story input (actual root Mission lane supplies stable ops and context/flow owner):
    marvel_product_stage_selection_store_prepare(&a->stage_store,&a->stage_store_ops,&a->globals,
        &a->singletons,&a->stage_data,&a->ny_contexts,&a->main_flow)

R63 store_actual_current_stage callback (exact source occurrence7):
    marvel_product_stage_selection_store_write(&a->stage_store,MARVEL_STAGE_STORE_MISSION_LAUNCH,stage,visit)

Actual separate R63 GameInfo mode getter occurrences1/6/8/12 and read-current occurrence9 use same early singleton getter at the independently verified R63 source occurrence; root getter must include actual R63 getter scope, read actual backing value not fabricated mode/stage. The setter owner authorizes only its own exact second getter/store and prior virtual Uninit. Actual Main No branch and Character Reset store callback can use same write API with corresponding exact enum and real external occurrence; no success until source proof. Existing actual Story global commit later must retain same selected StageData pointer. Real selected StageContext source preamble continues through R55 direct actual same GameInfo/PlayerManager/SaveProgress owner, no arbitrary selected stage, no award path. Root actual postboot/new menu/subtype and real user input are still separately required; this is not a selected runtime proof.

## Verification

Exact prior Uninit and root route patch no-fuzz on corresponding R55/actual V24/V25 source predecessors. Fresh native i386 COFF 3/3 PASS: actual StageDataRuntime, new StageSelectionStore, native root using exact current V25 native/R55 source headers and actual Xbox SaveGame ABI; original root nonfatal warnings only. Full ABI rebuild required when integrating source headers. R63 Launch caller independent source owner requires actual owner callback binding; no guest link/run performed by this lane.

Separate Xbox actual SaveProgress root proof expected actual GameSettings.CosmicCubePickups: 61 canonical source entries, exact original raw11481 SHA256 6c647be806e462f9395acfbfca920f5b96e7a3163c3368dc7f82d60715bd1ae9 -> decoded64595 SHA e6f902e082b4c1524954fedcd81468ae4103e1d8d3d9e3c961e00dc2ac5890ef strict raw DEFLATE EOF plus existing typed source parser host UBSan PASS61/61. Four actual owners imply expected244 canonical occurrences, independent actual dictionary empty counts; host source verification, not a new guest/source format. Xbox has exact expectation.

Freeze only top-level two source patches, new C/H, report and SHA manifest. Nested private native objects, raw logs, decoded source and temporary host executable excluded from Git.
