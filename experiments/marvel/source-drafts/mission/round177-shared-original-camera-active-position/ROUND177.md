# Shared original GameCamera2d Active and Position lifecycle setters

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12917 set_Active (70 IL bytes), #12911 set_Position (142 bytes). Complements R173 Scene camera-list owner and R174 actual camera Position setter callback. No live camera/scene/physics/activation, native/guest/root/held task.

#12917 actual nonvirtual base GameObject2d.set_Active #9421 first on every call (including same value); source base itself checks actual Scene.Active/collision manager and invalidates source object before backing _active write. This remains actual provider, not newly simulated physics.
Passed active=true: fresh actual Scene2d.Active, GameCameras, Contains(actual camera). True returns. False fresh Active again, invoke actual Scene.AddCamera #13211 with same camera. Composes unchanged R173 owner, including real second Contains/Add and adjust flag. No remembered old Active Scene.
Passed active=false: actual Targets getter, Clear; actual global Active getter, if null return; otherwise fresh Active then original Scene.RemoveCamera #13212 (R173), actual list Remove bool ignored and adjust flag true. Targets cleared before global Active test. No forced actor/scene state.

#12911 subtle original comparison:
- IL0001 actual camera.Position getter snapshots old local0. IL000e fresh actual Position getter, compare abs(old.X - fresh.X) to actual EngineSettings.Singleton.GameResolution.X /2; strict ordered >. It does **not** compare the requested position against current for this threshold.
- If X not greater, IL003c fresh Position getter, abs(old.Y - fresh.Y), fresh EngineSettings/GameResolution.Y /2. Source ble.un skip if <= or unordered. No Z threshold.
- If either exceeds, actual DisableAutoForceReset getter then set_ForceReset(!disabled) even if disabled=true (writes false, unlike AddTarget's skip behavior). Otherwise no force write.
- IL0075 actual ForceReset getter. Virtual ClampPositionToBoundaries #12943 takes two actual Vector3 arguments (signature verified): always requested first, second requested if ForceReset true else retained old. Return actual clamped value, call **nonvirtual** GameObject2d.set_Position #9385 using that value. Base #12943 ignores second operand, but original call is virtual and real override must receive both. No inferred clamp/physics/position result.
- Actual Math.Abs(Single) known signature; ordinary IEEE float arithmetic required, target precision edges unverified.

Actual typed source identity and virtual/base callback contracts; no real provider bound. Shared R173 source camera map direct composition, and R172 vectors, R160 refs. Authority validation not extra source properties. Incomplete not normal return, no rollback or replay of partial callback writes. R164/R174/R176 callers may bind actual owners only when proven. Dependencies: R160 manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b, R172 b56d76e5360037af67c4510b4583691b0f778606ddf7ed952a4229713ac8377a, R173 275f42f8c68cc2ddc11bd91f06082170bc3fcec52df9a1a849bb80e46093b8cd.

From this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player -I ../round172-shared-original-scene-screen-visibility -I ../round173-shared-original-camera-target-lifecycle verify-original-camera-active-position.c -o /tmp/verify-original-camera-active-position
  /tmp/verify-original-camera-active-position

Host abstract PASS 95: active already contains, second Scene adds/rechecks duplicate, deactivate no Active vs fresh second Scene Remove, actual R173 adjust side effects, every reached callback failure; position setter requested far but unchanged actual current reads no force write, X exceed skips Y, Y exceed disabled writes ForceReset=false, threshold equality/unordered no write, actual two clamp operands and returned base setter value, real order. No genuine camera activation or movement.
