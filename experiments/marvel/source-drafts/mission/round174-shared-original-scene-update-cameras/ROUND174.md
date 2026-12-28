# Shared original Scene2d.UpdateCameras and CurrentCamera getter

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805, actual #13239 UpdateCameras (334 IL bytes) and #13108 get_CurrentCamera (48 bytes). #13213 is instead Scene2d.RegainFocus, not camera adjustment. This shared owner complements R173 camera collection lifecycle and R172 visibility, no authored camera/stage one-off, actual renderer/camera movement, physics, guest/native/root/held verification.

#13239:
- Original Vector2.Zero; fresh GameCameras.Count first sets zoom=count>1?0.5:1.0. Actual Renderer.Singleton.ScreenSize retained. Fresh GameCameras.Count second; if >1 halve height and width separately. Different actual counts can yield different zoom and dimensions, don't snapshot.
- Loop index0 and actual fresh GameCameras.Count each condition. Fresh actual list.Item then original SetRenderView(conv.i4(offset.X),conv.i4(offset.Y),conv.i4(width),conv.i4(height)). Source int truncation in qualified finite domain from R172. Original virtual method provider owns actual render-view effects.
- Fresh ContextManager.Singleton.EditorMode for each entry; false fresh list.Item then actual set_Zoom(retained source factor), true skip. No forced EditorMode.
- Fresh list.Item for **setter target**, fresh list.Item for **getter source**, source get_Position then target set_Position(original returned value). Preserve separate source call occurrences rather than same-pointer optimization; no new movement equation.
- offset.X += width; if ordered offset.X >= retained ScreenSize.X, reset X=0, fresh Count; if exactly3 and current index1 add width to X; add height to Y. Thus 3-camera source layout uses lower-right slot for third. This is original source algorithm, not authored camera count assumption. Original blt.un means unordered skips wrap.
- Fresh list.Item, actual Scene.CameraType then original camera.set_CameraType. CameraStyle TypeDef2590 underlying Int32 verified metadata. No guessed enum filter. Next condition fresh Count.
- No new adjust flag clear; R173 source list methods set actual _adjustCameras, actual caller decides update occurrence. No renderer/physical display or original movement run.

#13108 current camera index backing field 0x04001efe: first actual read negative returns null. Otherwise fresh read, actual list getter/Count comparison; >= Count returns null. In-range fresh list getter then third actual index field read and actual Item(index), unchanged actual reference including null. Do not snapshot index, invent camera0, or recheck range beyond original actual list operation. Compatible with R164 actual CurrentCamera callback and other retained camera providers.

Typed actual per-Scene/camera/list/renderer/context authority, actual setters and getter bindings. No duplicate renderer/camera state; callbacks preserve real source virtual/lifetime identity. Source-only qualified finite signed conv.i4 inherited R172; original target edge precision unverified, no fallback geometry. Incomplete is not actual normal result, no rollback or replay of partial actual source calls. Actual provider unbound. Unchanged R160 ref manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b, R172 manifest b56d76e5360037af67c4510b4583691b0f778606ddf7ed952a4229713ac8377a.

From this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player -I ../round172-shared-original-scene-screen-visibility verify-original-scene-update-cameras.c -o /tmp/verify-original-scene-update-cameras
  /tmp/verify-original-scene-update-cameras

Host abstract PASS 185: empty/one/three and editor-two camera paths, original three-camera special layout with odd source ScreenSize truncation, distinct fresh camera Item results (setter target and getter source), per-entry editor and type calls, changing initial counts, every reached callback failure stops, original CurrentCamera negative/out-of-range/actual nullable result and fresh index occurrences, output preserved on failures. No actual renderer/camera state generated.
