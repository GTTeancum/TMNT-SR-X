# Actual original BreakableSpawner source Read verification
 
Recovered authorized original ParisSerializers.dll SHA256
76bab2692f5ca125e24f7dc20a2edffc1edea9b479cf2aae9825e5cc98a644a4;
actual decoded LevelPrologue 220321B SHA256
b3982ecce2792ea1edc48349e832d25a7f2896f4fd5b83208874cd9400e222a4.
Fresh original IL independently reconfirmed #11 source constructor,
base #149, seven typed property setters in exact R82 order; #149
calls #587 and exact existing Breakable field setters ending UseGravity.
R82 patch applied no fuzz to exact pinned restored roles C/H.
 
Host UBSan actual typed strict parser, original bounded cursor/full
field consumption: row42 BreakableSpawnerReadWriter CrateVR PASS
2729 bytes at decoded source offset95866. Actual source fields:
DelayBetweenSpawns(1,5), InitialSpawnDelay0.5, MaxActiveSpawns3,
NeedsToBeFullyVisibleOnScreen=true, SpawnAllOnce=false, SpawnedAnim
"Spawn", SpawnGroup empty (no invented group); inherited AnimationSet
Animations\Breakable\CrateShield\CrateShield, PickupPath empty,
PostDeathFXPath empty. High and Asset informed. No native actor
construction, actual source runtime, asset conversion, guest, or Stage
mount/render claim.
 
Next genuine strict rejection row50 EnemyGrabberReadWriter authored
PrologueBugGrabber bounded5760 at decoded source offset130087; previous
50 rows /5589 typed fields complete. Fresh original ParisSerializers
EnemyGrabberReadWriter #311 constructs only if null, then calls exact
base EnemyReadWriter #269; no additional derived read calls. This is
a distinct actual runtime class, not base Enemy role fallback. No
further role extension in this round. Full strict Scene remains FAIL.
 
Host source test wrapper forwards actual original typed catalog
callbacks, asserts row42 bounded completion, prints subsequent failure
without skipping any row. Run with -DTMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
and gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined
-fno-sanitize-recover=all against cooked_stage01_catalog.c,
cooked_scene_read.c, cooked_scene_role_bind.c, cooked_stage01_roles.c
plus R82 optional patch in isolated private pinned source. Actual source
decoded path supplied separately, no source asset committed.
