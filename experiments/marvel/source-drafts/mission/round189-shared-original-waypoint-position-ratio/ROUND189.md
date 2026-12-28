# Shared original WaypointContainer.GetPosAtRatio #17235

Source-only original ParisEngine #17235, 147 IL bytes, SHA of original ParisEngine.dll ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. This is the actual reusable WaypointContainer method required by R181 target position, R182 line drag and R188 snap. Receiver is its own actual WaypointContainer ref/lifetime and actual Waypoints list/segment backing, not a level or camera-specific result. Actual provider not installed; no live camera, movement, scene, renderer, native test, guest or held work.

Exact source order:
- IL0000–0013 direct existing global ParisMath.Clamp(Single) #12378 (from actual shared recovery-shared-input-action-value source) with [0,1]. No duplicate Clamp or fake bounds.
- IL007d–008c every loop condition fresh actual get_Waypoints and Count-1, not cached count and not SegmentInfo.Count. Index starts zero. For each admitted index, fresh actual _segmentInfo field Item(index), retained local segment.
- IL0022–0032 ratio ordered >= actual segment StartRatio, then ordered <= actual EndRatio. Unordered/NaN skip, first matching interval wins including shared boundary overlaps.
- IL0034–0053 fresh same segment StartRatio for ratio-start, fresh EndRatio then fresh StartRatio for denominator, divide then multiply actual Length. No zero-denominator alternative or epsilon; retains source IEEE floating-point results.
- IL0055–0078 actual Direction field times distance (Vector2 * float), then fresh actual Waypoints and Item(index). Original WaypointInfo.Position. Original addition order scaled Direction + Position. Returns that result.
- IL0079–0092 next index when interval does not qualify; if none, original Vector2.Zero getter returns. No inventing waypoint or nearest fallback. No source position/field writes.

Typed retained callbacks mirror actual shared waypoint-list, indexed waypoint position, segment metadata and Vector2 ops already required by R182/R183. Explicit actual _segmentInfo backing getter (not a public computed substitute); no duplicate per-camera method. Missing/failed callback, bad backing/lifetime, negative count or null actual object results incomplete; no result commit. The code retains source read order; host scalar target floating-point precision caveat applies. Full original licensed game/runtime provider remains unbound. For future legitimate source root, route R181 waypoint_pos_at_ratio, R182 get_pos_at_ratio and R188 get_pos_at_ratio through this one source-method owner once actual receiver/context qualified.

Host source-only GCC C11 Wall/Wextra/Werror UBSan PASS215. Exact callback order and failure-at-every-reached-callback for 14 paths: first/second interval, shared boundary first wins, out-of-range and +/-inf Clamp, NaN/gap no interval, zero/single waypoint, fresh count changes, fresh list identity changes before waypoint read, fresh StartRatio changed during original repeated reads, zero denominator IEEE NaN; wrong receiver lifetime/owner and invalid segment fail closed without output. No actual game data, camera movement or native/runtime test.

Compile from this directory:
    m=..;a=../../assets
    inc=$(printf -- ' -I %s' "$m"/round160-shared-original-scene-get-player "$m"/round172-shared-original-scene-screen-visibility "$a"/recovery-shared-{input-action-value,input-scalar-source,input-repeat-lifecycle,controller-actionset-lifecycle,input-direction-source,input-action-edges})
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -ffunction-sections -fdata-sections -Wl,--gc-sections $inc verify-original-waypoint-position-ratio.c "$a/recovery-shared-input-action-value/marvel_source_input_action_value.c" -lm -o /tmp/verify-r189 && /tmp/verify-r189

Existing global Clamp original source C SHA bef1dd199d023b0f3e324ca2f118066203bae6c48f97daba888e40cc46e0682d, H SHA 4857263789399eb1c52dd5b5f22ef571ab9c040b3af537e53b736befe27cdca8. Ordinary dead-section elimination of irrelevant original source library routines, no copied Clamp or stubs.
