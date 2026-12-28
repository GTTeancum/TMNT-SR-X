# R229 — original shared Scene2d static class initialization and SceneInfo/StageRoom constructors

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent retained logical source prerequisites for actual normal Scene
construction R203/R199/R202. No actual scene, actor, music, resource
loading, graphics/device or source runtime activity.

* #13252 Scene2d .cctor (118 IL bytes):
  - actual NLog.GetCurrentClassLogger then raw _log0x04001ef7;
  - original float Color(0,0,0,0) then SCENE2D_FLASH_OFF0x04001ef8;
  - genuine source string literal "MUS/Levels/" then static
    LEVEL_MUSIC_EVENT_PATH0x04001ef9 (metadata only, no path lookup,
    file, sound generation or playback);
  - actual _hudViews=null0x04001efc, _wipeTransitionViews=null0x04001efd
    independently, not allocated views;
  - actual new List<Scene2d> TypeSpec998 and static _openScenes0x04001f01
    publication. This is real collection dependency for #13022/R203
    and #13169/R199 monitor/current source list use, not a fake scene;
  - genuine empty source string, _sceneBeingLoaded0x04001f03;
  - exact TypeDef token0x02000a1c SceneInfo, actual Type.GetTypeFromHandle,
    raw SceneInfoType field0x04001f15;
  - actual new List<MinimapOverride> value type TypeSpec1177, static
    backing0x04001f17; actual Vector3.Zero and static ForcedSpawnPos
    field0x04001f18. No active Scene field assignment or actor spawn.
  Actual source static constructor occurrence and retained backing
  required, no substitute zeroed static collection, no actual logger
  emission, minimap rendering, sound or lookup.
* #12856 SceneInfo ctor (7): direct nonvirtual Object ctor on actual
  receiver. #10796 StageRoom ctor (18): actual new
  Dictionary<String,GameObject2d> TypeSpec999 then Entrances backing
  0x04001a99 before direct shared #12856 on same derived receiver.
  No entrance insertion, actor/room initialization, stage selection
  or source event. R202 actual SceneInfo Type/Activator/Init callbacks
  still require actual qualified source owner; unchanged.

Uses common R160 representative, R172 vectors and R186 Color type.
All static/backing/list/type/constant values are exact typed external
source callbacks, fixture abstract tokens only. Actual source
constructor return not independently observed; logical callback
completion cannot prove it. No actual source allocation, scene,
UI, actor, path/load, graphics, network, native/guest or held.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round186-shared-original-camera-reset-lifecycle" \
 "$m/round229-shared-original-scene-static-construction/verify-original-scene-static-construction.c" \
 -o /tmp/verify-r229 && /tmp/verify-r229
```
PASS48. Exact source static order, genuine original literals and
Type token, null view writes, actual retained collection refs,
nullable direct source logger/type results, all callback failure
and ownership-loss prefixes, wrong static/SceneInfo occurrence,
exact StageRoom dictionary→shared base order. No actual source
operations, resources or receipts.
