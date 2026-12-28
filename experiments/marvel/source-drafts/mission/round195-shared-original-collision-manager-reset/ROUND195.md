# Shared original CollisionManager.Reset #13534

Source-only exact original ParisEngine #13534 (173 IL bytes), original ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual reusable CollisionManager method required by R194 Scene.RoomReset; no actual collision/physics, scene, native, root, guest or held work.

Exact source:
- IL0000–000b actual _activeRigidBodies field (0x1fbe), original ListOfUnique<RigidBody>.Clear. Metadata TypeSpec1202.
- IL000b–0043 actual _cacheCollisionType field (0x1fc9), Dictionary<CollisionFlag,ListOfUnique<RigidBody>> (TypeSpec1199), actual Values collection and enumerator (TypeSpec1203/1204). Each original Current retained value list, same actual ListOfUnique<RigidBody>.Clear. Finally actual Dispose. Does **not** clear dictionary, rebuild keys, deduplicate repeated value refs or replace lists. _cacheNeedTest and _invalidatedRigidBodies not cleared by this method.
- IL0043–006f actual _attackerCache (1fc2), _defenderCache (1fc3), _enemyCache (1fc4), _friendlyCache (1fc5) in source order, each real original ListOfUnique<GameObject2d>.Clear (TypeSpec1205). Distinct actual source collection type; never a guessed generic actor reset.
- IL006f–0094 original setter CollisionPeakTime(0.0 double), direct totalCollisionTime field (1fc0) double0, direct _totalCollisionCount (1fc1) int0.
- IL0094–00ac actual ContextManager.Singleton EditorMode. If false, actual nonvirtual #13559 UpdateBodiesCache followed by #13540 TestBodyCollisions. These are genuine required source callbacks, not actual cache/body simulation; if unavailable source Reset cannot be reported complete. Editor true bypasses those two source calls only, not any earlier clears. No actual physics performed.

All callbacks act on original retained manager/lists/iterator and are requalified with manager incarnation. Callback failure stops normal source flow, finally still disposes acquired enumerator. List Clear callbacks are actual qualified source implementations; no data reconstruction or unsupported live provider created. Can replace R194 collision callback with this one shared method once actual CollisionManager instance and required dependencies are qualified; no active binding made here.

Host GCC C11 Wall Wextra Werror UBSan PASS83. Abstract original active list and three actual retained dictionary values, source order, duplicate value ref still cleared on each occurrence, empty list, original four cache fields, typed timing writes, editor true no abstract body callbacks, noneditor ordered abstract original #13559/#13540 callbacks, every reached callback failure and acquired iterator disposal. Null retained value and dynamic manager owner revoke fail closed, stale manager ref rejected pre-call. No actual collision/physics/cache body/gameplay executed.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round160-shared-original-scene-get-player" verify-original-collision-manager-reset.c -o /tmp/verify-r195 && /tmp/verify-r195

Uses R160 common retained source reference and source result; no duplicate collision solver or authored-specific class implementation.
