# Shared original Scene2d object insertion and post-insertion lifecycle

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805: #13190 AddGameObject (50 IL bytes), #13191 InsertGameObject (51 bytes), #13192 OnObjectAdded (96 bytes). Reusable Scene2d original method owner, not another Stage01 actor/spawn/typed post-insertion adapter. No format work, actual object insertion or editor activation, root/native/guest/held startup operation.

#13190/#13191 exact source shared path: actual _goListMutex field 0x04001eff retained local, lockTaken initially false, Monitor.Enter(ref lockTaken) at IL000c; while acquired, actual Scene.GameObject2dList getter, original Add(data) IL0018 or Insert(index,data) IL0019; call same OnObjectAdded(data,generateName) IL0020/0021. Source finally Monitor.Exit at IL002b/002c only if actual lockTaken true. If Enter fails after real acquisition the finally still releases the actual acquired monitor while authority valid. No synthetic mutex or unguarded append, no rollback of partial insertion, no invented source index.

#13192 exact normal path:
- IL0001 actual GameObjectData.GameObject getter, original virtual set_Scene(actual Scene) IL0007.
- IL000d fresh GameObjectData.GameObject getter, actual static Scene.LoadingBaseScenes IL0012, original set_IsBaseSceneObject IL0017. No cached actor or constant false.
- IL001c actual ContextManager.Singleton then EditorMode. False returns. True re-reads actual LoadingBaseScenes IL0028; true returns.
- Only editor and not loading base: original ResetCache #13204 IL0030 then if original generateName true retain fresh GameObjectData.GameObject target at IL0039; actual Scene.Playfield, Playfield.GOLayer; another GameObjectData.GameObject argument getter IL004a; actual GenerateObjectName, then actual target set_Name IL0054. The two getter results need not be guessed equal; preserve actual target and argument. Then original EditorNotifyGameObjectListResized #13174 at IL005a regardless of generateName.
- #13204 and #13174 remain actual submethod callbacks, not invented cache clearing/event order. #13204 enumerates dictionary _getGameObjectCache.Values, calls each GameObjectCache.Reset (#13257 sets Updated=false then clears Objects), finally Dispose. #13174 itself rechecks actual ContextManager.Singleton.EditorMode then actual nullable event delegate, new EventArgs, Invoke(Scene,args) only if nonnull. Do not flatten these into unqualified UI/cache mocks.

Retained actual Scene/mutex reference identity and actual source list/data/actor/target callback contracts. Authority checks do not read original properties; providers must return actual original backing/ref results including genuine current virtual reads. A callback failure/invalid source reference is incomplete, not returned or retry permission; no stale monitor access. Authoritative original shared helper can be used by actual source owner once bound, but no real provider inserted or changed here. Existing optional Stage01 adapters do not gain activation.

R160 unchanged shared ref declaration dependency, manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b. Host abstract fixture from this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-object-insertion.c -o /tmp/verify-original-scene-object-insertion
  /tmp/verify-original-scene-object-insertion

PASS 75 cases: add/insert exact monitor scope, normal and base-scenes branch, editor recheck and generate/notify branches, fresh changed actor getter identities, different generated-name target/argument, failures at every reached callback and monitor release, failed Enter with actual lockTaken=true still Exit, invalid mutex lifetime. These are abstract source callback tests only, not editor/game runtime proof.
