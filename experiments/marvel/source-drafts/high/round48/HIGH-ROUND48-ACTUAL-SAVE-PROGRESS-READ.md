# R54 — mandatory original ChallengeInfo.Init noncreating SaveGame progress read

Source-only continuation dependency after actual V24 normal title (real Main context2768, source loading5, actual four saves registered, late Save worker joined state4, actual EULA=false and only the existing logical participant; no selected heroes). No active V24 mutation or additional guest. No award/challenge earning, achievement work, Save writes, synthetic progress, invented participant, or source class expansion.

## Exact original source

Direct re-read of user-supplied Game.exe MethodDef539 ChallengeInfo.Init:
- IL000c..000e stores source ChallengeID ordinal.
- IL0013..002e actual PlayerManager.Singleton, LocalHostPlayer?.Save as actual SaveGame; branch absent at0030.
- IL0032..003c **first** GameInfo.Singleton and CurrentStageData, tests actual nonnull.
- IL003f..004e **second** GameInfo.Singleton and CurrentStageData, reads actual Name then calls actual SaveGame.GetStageProgressInfo #416.
- IL0053..0068 if actual result not null, actual ChallengesCompleted.Contains(authored GUID). IL006a..0073 only actual prior completed sets source Completed and invokes actual UnlockCosmicCube. IL0078..007f sets Failed=false. No GetOrCreate at this source Init.
- MethodDef416 GetStageProgressInfo IL0001..001d: actual StoryStageProgress.ContainsKey(Name); if present, actual same dictionary get_Item; otherwise null. No mutation. Actual later original OnBeforeResetStage/CheckAlreadyCompleted uses separately reached GetOrCreate; NOT implemented in this read scope.

Existing R51/R52 source owner had the genuine initial root StageList dependency and exact singleton occurrence callbacks, but only one GameInfo current getter in the nonnull branch and correctly failed later saved progress until actual source dictionary owner. This round preserves the first actual getter and adds the second actual source occurrence; does not pretend a source default or cache the first read as a replacement. Same actual selected pointer/name required.

## Root/source architecture and exact actual call site

Use R53 current V24 root rebase `round47/original-native-stage-data-startinit-root-v24-exact.opt-in.patch` and R52 exact prerequisite chain. No duplicate older root/shared-state stacking.

1. `original-stage-challenge-init-current-stage-double-getter.opt-in.patch` applies against existing R51/R52 ChallengeOwner child source (**after** original-stage-init-actual-singleton-occurrences); exact no-fuzz. The second getter uses the actual same scope `data_init_getter==2`, then returns to no getter in flight before save query. Same real StageData pointer, not a cached result.
2. `original-source-save-progress-existing-read.opt-in.patch` applies against current source `marvel_source_save_progress_owner.[ch]` no-fuzz. Adds real `marvel_source_save_progress_read_existing`, requiring actual live save owner/source visit/actual SaveSystem lock and validating existing dictionary row identity/membership/duplicates. A missing actual key yields false only after all actual owner proof. It never allocates, inserts, unlocks or mutates any source save.
3. New local native `marvel_product_stage_save_read_owner.[ch]` uses same actual Root GlobalServices / original StageDataRuntime / PlayerManager / 4 SaveGame / SaveSystem lock; no new source SaveGame. Stable four progress sidecars bind actual original fresh ResetStory dictionary state after real missing-file load completion and joined late worker, before actual Story selection. Requires genuine same actual Main ContextInfo/native Main owner, synchronized ContextState actual ticket/category/current object/no worker/loading5, actual full fade, no current Stage or Story yet. Verifies same actual player-save registry/GlobalContent GameSettings and four exact source save rows; no input or legal status altered. Each actual later StageData.Init query requires exact source main native thread, actual original GameInfo and PlayerManager identity, current selected StageData / data_init_child / source visit / authored GUID and exact actual host Save. Uses same source SaveSystem lock and existing noncreating query; no fabricated saved state. Source allocation/GetOrCreate/reward callbacks remain fail-closed and unused here.
4. `original-v24-stage-save-existing-read-root.opt-in.patch` applies exact no-fuzz after R53 root (before Mission's later source root patch/rebase). Adds stable `a->stage_save_read` storage and routes only ChallengeOps.check_existing_save_completion to this actual owner, unavailable until actual prepare. Existing later reset/save mutation/unlock still fail closed.

Actual continuation root (Mission lane) must call exactly once on genuine ready/faded Main, after actual SaveSystem worker joined and **before** `marvel_stage01_product_global_prepare_story` or any actual Story selection:
```c
marvel_product_stage_save_read_prepare(&a->stage_save_read, &a->globals,
    &a->initial, &a->player_saves, &a->late_saves, &a->stage_data,
    &a->boot, &a->main_boot)
```
If unavailable, do not synthesize progress or enter Stage. Actual existing root currently has no concrete selected Story/Stage providers; this does not create one. When later selected Stage becomes genuinely reached, actual original GameInfo.OnBeforeResetStage source and actual per-save GetOrCreate/UnlockChecked source mutation scope must independently be implemented; retaining these same four progress owners, not constructing another dictionary. Current challenge read only fulfills the original Init occurrence. No achievement or challenge earning scope.

## Verification / source freeze

All three source patches exact no-fuzz against current V24/R53 and R52 private predecessor. Fresh pinned NXDK native i386 COFF **4/4 PASS** (SaveProgressOwner, new StageSaveReadOwner, NativeRoot, StageChallengeOwner; original root unchanged pre-existing warnings, other units no warnings). Actual source MethodDef539/416 IL independently re-read as above. Actual selected native link/ABI rebuild and future genuine Title/Story/Stage runtime proof still pending; no full guest claim. Keep only top-level three patches, two new source files, this report and manifest in source backup. Nested new/base/object copies and compiled artifacts remain private and excluded.
