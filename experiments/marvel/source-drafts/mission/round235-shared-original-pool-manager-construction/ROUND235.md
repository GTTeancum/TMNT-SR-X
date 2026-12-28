# R235 — shared original GameObjectPoolManager constructor/singleton source

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #13169 Scene.Init R200 prerequisite, actual GameObjectPoolManager
Singleton #12978 and Init #12980. Scope strictly original logical
class/retained collection initialization, no actual pool preload,
actor/scene/identity or resource operation.

* #13009 constructor (62 IL bytes): actual new Object lock
  field0x04001eea; actual Dictionary<String,Int32> TypeSpec920
  into _poolMaxes0x04001eeb; actual Dictionary<String,List<GameObjectData>>
  TypeSpec1165 _pools0x04001eec; actual
  Dictionary<PlayerInfo,Dictionary<String,List<GameObjectData>>>
  TypeSpec1168 _ownedPools0x04001eed; actual HashSet<String> TypeSpec871
  _poolStack0x04001eee; direct Object base ctor after all five fields.
  Fresh actual typed allocation callback per source occurrence, no
  real collections, PlayerInfo/actors or population. No fake source
  pool max/count, actor selection, loading or source assets.
* #13010 static ctor (11): actual NLog.GetCurrentClassLogger then
  actual static _log0x04001ee8. No logger message emission.
* #12978 Singleton (25): first actual static _singleton read
  field0x04001ee9. Nonnull leads fresh second read and return
  (even genuine nullable second value). Null leads actual newobj
  #13009 unconstructed receiver and genuine constructor occurrence,
  direct shared source ctor, static field store, and return same
  captured newobj (original dup), not a fresh singleton read.
  No cache repair/synthetic manager.
* #12979 PreloadingStarted (23): first complete actual Singleton
  getter, genuine null false; present means fresh complete second
  Singleton getter, direct actual _poolMaxes field nonnull test.
  Not a Count test and no actual preload/actor creation. Fresh null
  second getter fails original field dereference, no fallback.
* #12980 Init literal ret, explicit actual qualified instance and
  Init occurrence. No other source work implied. Actual R200 Scene
  continuation/view resource gates unchanged, not invoked here.

All source logical callbacks require genuine actual class/backing/
constructor owner and same context, unbound. No actual source
constructor receipt, runtime manager or source pool allocation.
No actual actor/Scene/identity/network/physics/resources, asset
path lookup, graphics/native/guest/held operation.

Strict source abstract host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 "$m/round235-shared-original-pool-manager-construction/verify-original-pool-manager-construction.c" \
 -o /tmp/verify-r235 && /tmp/verify-r235
```
PASS63 abstract callbacks: original five typed fields before base,
static logger source order, all ctor/new-singleton failure and
ownership loss, captured created manager even if source field
changes during publication, fresh existing singleton second lookup
and nullable result; actual PreloadingStarted full fresh getter twice
and retained _poolMaxes nullable test; literal Init actual occurrence
check, wrong provider/context/occurrence. No actual pool or source
completion proof.
