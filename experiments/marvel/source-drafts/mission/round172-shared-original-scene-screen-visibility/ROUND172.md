# Shared original Scene2d.IsVisibleOnScreen and GameCamera2d.GetScreenZone

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Source-only #13227 IsVisibleOnScreen (75 IL bytes), composing #12961 GetScreenZone (68 bytes). Shared original method behavior, no authored stage/camera data substitution, actor or physics simulation, root/native/guest/held operation.

#13227 source index starts zero:
- IL0038 actual fresh static Scene2d.Active, actual GameCameras getter, actual Count each loop condition.
- If in range, IL0004 fresh Active again, GameCameras again and actual Item(index). A genuine null camera skips. Otherwise virtual ForceReset property at IL0019; true skips. ForceReset is original retained backing getter #12879 field 0x04001ebe; no extra camera Active flag, enabled, visibility, or room-name gate.
- Actual #12961 GetScreenZone source method at IL0021, then existing XNA Rectangle.Intersects at IL002a against actual supplied rectangle; first true returns immediately. No match returns false. No camera activation or coordinate guess.

#12961 original source camera rectangle:
1. virtual Position getter, X then conv.i4;
2. fresh virtual Position getter, Y then conv.i4;
3. actual Size getter (#12907 backing 0x04001ec9), X, actual Zoom getter (#12860 field 0x04001eb7), float division then conv.i4;
4. fresh Size getter Y, fresh Zoom getter, division then conv.i4;
5. construct rectangle(actual x,y,width,height). No extra offset, shake, clamp, center subtraction, forced positive dimension, or cached Position/Size/Zoom.
The supplied original virtual camera getter provider must bind same genuine camera occurrence and retained data. Ordinary finite representable conv.i4 inputs use signed truncation; out-of-range/NaN or zero denominator is incomplete rather than guessing CLR platform-specific conversion. IEEE ordinary float behavior required; original platform precision near rounding boundaries has not been established by these host fixtures. This draft does not implement the external XNA Rectangle.Intersects method; uses its real provider callback, not an inferred geometry rule. No actual camera/provider is bound or claimed.

Source ownership guards must perform authority checks only, not additional source reads. The Active Scene and camera list may differ across actual getter calls; no snapshot/reordering. Result only published on complete source return, failure not false and no replay. R160 unchanged ref declarations manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b.

From this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-screen-visibility.c -o /tmp/verify-original-scene-screen-visibility
  /tmp/verify-original-scene-screen-visibility

Host abstract PASS 94: empty camera list, genuine null skip, ForceReset skip, first eligible miss then match and early return, all miss, distinct fresh Active/Cameras getters, distinct Position/Size/Zoom reads and truncated actual rectangle operands, callback failures every reached operation preserving output, unqualified zero zoom/NaN and conversion edges incomplete. Fixture Intersects records supplied original rectangles and controlled boolean; it is not an actual gameplay visibility or XNA rendering proof.
