# R43 original StageList/StageData lifecycle dependency (source only)

Read current AGENTS exact blob adcdfe0072249fb1317f2d71bc2b532e187951b1. No screenshot detours, achievement/challenge-specific work dead last. The work here is solely a missing original normal StageList/Stage entry dependency, not challenge gameplay or completion earning.

## Original exact source order

ParisEngine StageList.Load #10756 publishes actual source singleton then calls Setup #10757:
- reverse actual StageData.IsDebugOnly check, source getter #10721 exact Name.StartsWith("Test"). Strict shipped 16 typed source rows are Stage01..Stage15/Prologue, none removed; future unexpected debug row fails this fixed catalog path.
- forward virtual Init of ALL actual original StageData, then forward virtual Setup of ALL.
- Base StageData.Init #10738 sets original LocID "lvl"+Name and resets source cached string index; clears prior NextStages List, creates new StageID list via exact source string comma Split #10739, then same for Prerequisites. StageID ctor #10746/base #9167 stores original exact string and cached Index=-1. Actual lazy GetStage #10748 resolves first matching Name -> authored StageData.Index, then first actual row by authored Index; no ordinal shortcut or invented target.
- Base StageData.Setup #10737 exact IsPrologue = Name=="Prologue", then IndexOf("Stage"), suffix Convert.ToInt32; original caught failure leaves default. Current stage names verified ASCII numbered.
- GameStageData.Init #625 calls base then each actual source ChallengeInfo.Init(source ordinal). Only this original boot dependency implemented: #539 writes source ordinal, actual LocalHostPlayer?.Save and actual CurrentStageData; GetStageProgressInfo is NON-CREATING lookup (not later Reset's GetOrCreate), actual prior GUID completion may set Completed and unlock existing reward, then Failed=false. No newly earned progress, protected save write, or invented completion. Exact source singleton occurrence adapters distinguish actual per-child PlayerManager and GameInfo getter.
- GameStageData.Setup #624 calls base then actual ResetChallenges, using R38 exact source child reset fields. Only required initial Setup/source reset dependency; no new gameplay challenge/achievement behavior.
- Later original ParisEngine ContextManager.SwitchToContext #20091 when target is the actual Stage invokes current StageData.Init BEFORE ResetReady/actual worker creation. R43 postboot source owner explicitly requires same actual selected StageData/Story pending ticket/actual black-edge loader source occurrence, invokes the second Init on this SAME StageData, and retains old source list objects after actual Clear (not stale UI references). No selection or consent fabricated.

## Source application order

1. Base R38 source challenge owner pair (marvel_stage01_product_stage_challenges.[ch]).
2. original-stage-data-child-init-setup-dependency.opt-in.patch, then original-stage-init-actual-singleton-occurrences.opt-in.patch.
3. Add marvel_product_stage_data_runtime.[ch].
4. original-stage-list-full-init-setup-dependency.opt-in.patch, based on current native GlobalServices source; supersedes, do NOT stack with, prior R38 original-stage-list-challenge-owner patch. Actual root prepares child/runtime owners and binds same source GlobalServices before StageList Load. Current running normal guest NOT changed.
5. original-stage-init-existing-progress-read.opt-in.patch after Max R37 save progress owner (actual non-allocating source lookup, no disk persistence).
6. original-postboot-stage-init-before-reset-ready.opt-in.patch after R40/R41/R42 threaded source ContextManager/loader stages.

Root external source callbacks: actual constructor GUID source for ChallengeInfo, actual existing save progress source owner (noncreating lookup), actual already-completed unlock only if reached, authentic later GameInfo reset. For original StageData.Init use direct stage_data_runtime_owns_player_getter / _owns_gameinfo_getter in actual source singleton routers, direct _read_local_host_save / _owns_init_host_save / _read_current_stage_data at exact child getter. Direct _owns_init / _owns_setup authenticate actual source stage occurrence. Existing later reset/authenticated save source adapter remains separate.

Native i386 COFF compile PASS five C units (stage_data_runtime, stage_challenges, global_services, postboot_loader, source_save_progress_owner) with actual native headers. Host original typed StageData strict UBSan source audit PASS 16 all GameStageData, 15 names Stage01..15 + Prologue, 45 child rows, 20 exact NextStages tokens and 19 prerequisites, each resolves uniquely to actual typed source name. Host source input proof only; no guest StageList full lifecycle/Stage selection.

Actual ongoing V12 stopped without terminal after 163 identical nonterminal records (SDK fallback hash spin lock, actual root approved stop); V13 same source getter fix plus pinned SDK supported lock-free native branch running. No V12/V13 source phase15 result asserted here. No active guest source changes.
