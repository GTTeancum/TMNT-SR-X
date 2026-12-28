# Original shared Scene2d.Init bounded logical prefix and FlattenBaseScenes

Source-only original #13169 Scene2d.Init (1013 IL bytes) coherent prefix IL0000–0055 and its actual nonvirtual original #13221 FlattenBaseScenes (219 IL bytes). Original ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. No actual source root/Scene/actor/graphics/asset/native/held operation. Scoped result AWAITING_VIEW_RESOURCES is **not Scene2d.Init source return**, and no actual Scene.Reset invoked.

## #13169 original bounded logical source opening
- IL0000–0013 Started=false literal source setter, then actual effective SpawnerEnabled getter (direct existing R162 #13047, raw enabled AND no actual disabling requests AND ordered delay <=0), store result into actual SpawnerEnabledOnStart. Not raw flag copy or assumed true.
- IL0013–0047 actual static _openScenes field ref retained for Monitor.Enter(ref acquired); fresh static _openScenes ref and actual Contains(same Scene); if absent fresh static field and actual Add(same Scene). Actual finally Monitor.Exit on original retained lock object if acquired, even if Enter reports failure after acquiring. No guessed same latest list pointer or duplicate add.
- IL0047–0055 actual volatile static _activeScene=same original Scene source write, then direct original #13221 FlattenBaseScenes. The source callback is abstract only, no root/scene provider installed.
- Stops at IL0055: original static _hudViews test, potential new arrays sized fresh EngineSettings.MaxPlayers+1, separate original wipe/HUD render-target creation loop through IL0128. Actual graphics resource owner must be genuinely qualified before proceeding; this draft never invokes graphics/allocates arrays or simulates resource-complete receipt. Later IL0128 initializes collision/pool/playfield and original Reset at IL0264 before _initialized=true; not reached in this scoped source fixture.

## #13221 exact common class method
- Source IL0000–0017 read actual GameObjectData list.Count-1 once; backward outer i>0, inner j=i-1 down to0. Fresh original list->Item->GameObject->Id at each source comparison; actual System.Guid equality, no inferred GUID or name.
- If same original GUID, keep=i/remove=j by default; fresh actual earlier j actor IsBaseSceneObject true swaps keep=j/remove=i (original rule preserved, not authored-specific).
- Fresh removed actor.GetProperties(true,true), actual returned property list (nullable source result), fresh kept actor.InitProperties(properties,false), fresh kept actor.Init(), fresh list.RemoveAt(remove). All original actual typed callbacks, no property serialization/asset interpretation or actual actor construction here. Original loops decrement their own i/j without reindexing after removal, even if source list changes; do not invent dedup repair. Failure/inconsistent provider fails closed.
- Returns complete original #13221 only when its own qualified abstract/source callbacks returned. Original #13169 prefix still stops before graphics.

Host GCC C11 Wall Wextra Werror UBSan PASS125. Exact abstract source order: effective spawn enabled/raw disabled/actual request block/positive delay, openScenes duplicate absence/presence with fresh field identities and same retained lock release, original duplicate actor GUID both keep/remove branches and no duplicate, real abstract source properties/init/remove calls, empty list; failure at every reached callback, failed acquired/unacquired monitor, stale/unowned occurrence. No actual source scene actor/graphics/root or complete Init source return.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round160-shared-original-scene-get-player" -I "$m/round162-shared-original-scene-spawn-lock" -I "$m/round166-shared-original-scene-repopulate-groups" verify-original-scene-init-prefix.c -o /tmp/verify-r199 && /tmp/verify-r199

Uses R162 original spawner owner, R160 common source references, R166 actual Guid value; no duplicate map/roster or authored-specific implementation.
