# Original BreakableSpawner source Read recovery (prior exact IL, no new test yet)
 
Pinned private repo 579d15ade48e9582a3382adebd5b9ff51cfc3453. Source
cooked_stage01_roles.c blob082ca97625a287271cedb88fbcdc6efcd668bcd2,
header31b76bfe904f5ed4d1bea662a2b3c29f4244c847 verified restored.
Prior exact read-only source trace on actual supplied LevelPrologue
decoded220321: strict source rows0–41/3960 typed fields passed;
first unsupported reader ordinal42, BreakableSpawnerReadWriter
CrateVR, bounded2729 at offset95866. This was NOT a complete typed
Scene parse or native mount.
 
Original ParisSerializers #11 new BreakableSpawner only if target null,
base BreakableReadWriter #149, typed derived order:
0031/0038 Single, Single -> DelayBetweenSpawns range;
004e Single -> InitialSpawnDelay; 005b Int32 -> MaxActiveSpawns;
0067 Boolean -> NeedsToBeFullyVisibleOnScreen;
0074 Boolean -> SpawnAllOnce; 0087 actual Serializer.Read AnimationID
#2003 -> SpawnedAnim; 009d actual Serializer.Read GroupID #1895
-> SpawnGroup. Existing base reader exact original fields; no guessed
GUID or source group membership. Role enum appended only under
TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT; old role numbers unchanged,
unsupported tag still refused, complete bounded cursor still required.
 
Game.exe #4189 ctor creates actual _activeSpawns list and _spawnedGuids
set; source DelayBetweenSpawns(1,2), MaxActiveSpawns5, new GroupID and
AnimationID, NeedsToBeFullyVisibleOnScreen true BEFORE base Breakable
ctor. Actual #4173 base Init then SpawnedAnim.Source=Animator;
#4174 base Reset, list/set Clear then SetupSpawns. High owns exact
source derived runtime, real authored group/Scene registry membership,
no fake pool allocation or stock fallback.
 
Prior unpushed R82 did not exist before preview outage. This source
patch is newly reconstructed from already observed exact IL and pinned
source. Original archive/SDK being recovered by other helpers. No
fresh test, live source, or guest claim. Verify actual original #11 IL
and actual decoded authored row before selecting.
