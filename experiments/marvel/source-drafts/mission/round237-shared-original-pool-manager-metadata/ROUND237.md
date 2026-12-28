# R237 — shared original GameObjectPoolManager logical metadata and availability predicates

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent source-only retained logical metadata adjacent to R235
actual manager constructor. No actual pool preload, spawn, actor,
registry, scene, mutex, resources, assets, native/held.

* #12982/#12983 AcquireLock/ReleaseLock (24 IL each): fresh actual
  ContextManager.Singleton/EditorMode independently on each call;
  editor skips monitor, noneditor reads actual manager _lock
  field0x04001eea then original Monitor.Enter/Exit. No cached editor
  mode/lock or synthetic lock repair. Actual qualified providers
  required, fixture no actual lock.
* #12995 HasPool (13) actual _pools backing0x04001eec
  Dictionary<String,List<GameObjectData>>.ContainsKey; nullable
  original source String argument forwarded, no path or name
  conversion.
* #13008 PeakObjectInPool (25) actual _pools.TryGetValue,
  miss literal null, hit actual Enumerable.FirstOrDefault<GameObjectData>
  MethodSpec0x3c2 (generic signature0a0112abe4). Returns actual
  GameObjectData, not actor, not first disposed. That genuine
  standard collection provider callback required.
* #12997 IsPoolObject (2) literal false. No actual actor or pool
  lookup, no corrected behavior or inferred true.
* #12996 ObjectAvailable (91): direct shared source AcquireLock,
  actual dictionary.TryGetValue, miss result false; hit actual
  List<GameObjectData> enumeration and genuine each current Data
  receiver→GameObject getter→actual virtual Disposed. First true
  returns true after original enumeration finally Dispose; otherwise
  normal false. Original outer direct ReleaseLock on normal
  continuation only (not finally). If source fails before that,
  no fabricated return/unlock. Do not add a source outer finally,
  change editor recheck, or fix source exceptional behavior.
  No object selection/spawn/reset/mutation beyond actual readonly
  callbacks/monitor contracts. Fixture uses abstract references.

All source callbacks require genuine manager/collection/actor
reference authority, same original typed source values. Logical
source completion not an actual source receipt. No actual pool,
scene, actor, time, identity, asset, graphics, network, physics
or native/guest operation. R235/R236 existing startup owners
unchanged, no actual preload or resource gate change.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 "$m/round237-shared-original-pool-manager-metadata/verify-original-pool-manager-metadata.c" \
 -o /tmp/verify-r237 && /tmp/verify-r237
```
PASS76. Actual map/FirstOrDefault no actor fallback, literal false,
source exact availability result and first disposed break,
enumerator finally and original release only on normal path,
fresh context/editor/lock on both calls (changed abstract editor
mode to prove independent reads, not real state mutation), all
callback failure/ownership losses, nullable source values, wrong
receiver, output unchanged on failure. No live source operation.
