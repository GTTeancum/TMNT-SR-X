# Shared original GameCamera2d base initialization/reset/retirement lifecycle

Authorized ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original methods #12934 SetScreenSize (14 bytes), #12935 Init (18), #12936 Reset (385), #12938 RestoreMovementSettings (34), #12939 RestoreFollowSettings (34), #12940 Uninit (51). These are exact original shared base methods, not the derived Marvel #4112 Reset (distinct later owner), not a new stage-specific camera. No actual camera movement, renderer/resource/Scene activation, native/guest/root/held startup operation.

#12934 returns actual old Size getter value after real set_Size(passed value), not void. #12935 actual Vector2.Zero then nonvirtual base GameObject2d.set_Position2D and base Init; no fabricated body or actual root.

#12936 source sequence:
- Actual virtual Position snapshot, original nonvirtual GameObject2d.Reset, actual _cheatValue field. If nonzero, actual CheatManager.Singleton.GetValue(7), if nonzero fresh second same query, if value!=4 actual virtual Position restore(snapshot). No guessed current preference or actual cheat mutation.
- Actual Targets getter/clear; original fresh Zero calls and distinct retained fields in order: _shake, _shakeTimer=0, _shakeOffsetPerTick, Rectangle.Empty→_lockedZone, Vector3.Zero→_previousPosition, _destPosition, _speed, Vector2.Zero→_destFollowOffset, _currentFollowOffset, _followOffsetSpeed, _followAdjustTimer=0.
- Actual fresh three source List constructors, store _tempGroupTargetPositions, FarPlacements, NearPlacements in order. **New lists, not clear existing temporary lists**. _groupTargetDirection=0; fresh Vector2.Zero→_groupTargetPosition; HorizontalDirection=0; fresh Zero→ShakeOffset.
- Original shared nonvirtual calls #12938 MinSpeed100/MaxSpeed280/Accel400; #12939 FollowMaxSpeed60/FollowAccel400/FollowAdjustDelay0. Actual source literals, not authored per-level tuning. Actual CustomDeadZone nullable initobj/set.
- Fresh CheatManager.GetValue(7), if zero or fresh second query==4, actual ForceReset=true, UseLastVerticalDelta=false, virtual UpdatePosition(0). Source call only, R185 can bind actual derived update if source body qualified; no actual position operation run in this draft.
- Actual StartFadedOut getter, actual Fader getter. True actual Color.Black then StartFade(0,black); false Reset. Finally actual StartFadedOut=false. No real fade/render output generated.

#12940 actual RenderTarget nullable get, if nonnull fresh getter then actual GraphicsResource.Dispose and backing null; actual Targets getter/clear, HUD=null, original nonvirtual GameObject2d.Uninit. The real resource owner must be supplied; no fake graphics disposal.

Actual provider identities, exact retained backing writes, constructors and original virtual/base methods required. Typed field enum names preserve source field identity but do not allocate fake fields. All callback failure incomplete, no rollback, no replay; actual scope still requires genuine virtual method/actor owner. Actual renderer/camera/scene providers unbound. R160 refs and R172 vectors unchanged dependency manifests 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b and b56d76e5360037af67c4510b4583691b0f778606ddf7ed952a4229713ac8377a.

Host abstract fixture:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player -I ../round172-shared-original-scene-screen-visibility verify-original-camera-reset-lifecycle.c -o /tmp/verify-original-camera-reset-lifecycle
  /tmp/verify-original-camera-reset-lifecycle

PASS 177: three reset source branches including old virtual Position restore or skip, fresh cheat queries, all actual field/store/constructor/default order, update gate true/false, fade/reset branches, every reached reset callback failure, old Size return, base Init, actual fresh RenderTarget getter/Dispose or null skip and base Uninit. No actual movement, source camera or resource objects operated.
