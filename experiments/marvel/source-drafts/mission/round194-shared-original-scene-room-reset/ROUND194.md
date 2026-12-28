# Shared original Scene2d.Reset room lifecycle and Playfield/DamageDisplay reset

Source-only original coherent Scene2d.Reset #13172 IL0132–01d1, after actual registry/object scene ownership restoration and before subsequent speed/freeze/shader/ambient settings. Direct original shared Scene2d.RepopulateGroupInfo R166 #13187, original Playfield.Reset #16536 (54 IL bytes) and DamageDisplay.Reset #18709 (26 IL bytes). Original ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. No duplicate R193 pre-spawn event or R192 post-spawn tail, no actual player/save/network/scene/native/held work.

## Source Room reset continuation
- #13172 IL0132–015d direct existing R166 #13187 original same Scene grouped/untagged owner, actual optional HUD getter and original virtual ParisObject.Reset, HideHUD=false, AllowSpawningOverPits=false, then actual ShouldReset.
- IL015f–0196 only actual ShouldReset true: fresh PlayerManager.Singleton and Players, original enumerator, actual ordered Current and virtual PlayerInfo.StartGame for every source entry (no selected/active/local filter, no forced roster); actual finally Dispose once. This is separate original all-player reset occurrence from R193 #131 first-roster method. No actual player method run or seat selected; virtual callback requires qualified source body. Do not invoke StartLevel separately, that belongs to actual derived StartGame method.
- IL0196–01bc actual nullable Playfield; if present direct new shared #16536, then actual mandatory DamageDisplay direct #18709, then actual CollisionManager.Reset #13534 callback. No invented caches/physics, no collision test executed; actual #13534 source body recoverable separately. Actual object identities preserved across calls.
- IL01bd–01d1 actual ContextManager.Singleton/CurrentContext. Reference-equal to same actual reset Scene means original Scene2d.PlayMusic(false) #13178 callback; null/different context skips. Equal address but stale different lifetime fails closed. No actual audio playback, no protected assets fetched/generated, no music asset or name data included.
- Stop at IL01d1, before original speed/freeze/shader/ambient setters and previously recovered R193 events. Required actual source occurrence after object ownership restored; no separate root/activation or simulated prior return.

## Shared methods
- Playfield.Reset #16536: actual FreezeTileAnimations=false then HideOverlayLayer=false. For i=0 through fresh actual LayerList.Count-1, actual fresh LayerList.Item(i) then original virtual Layer.Reset; preserve per-iteration fresh count, no copy/clear or synthetic layer.
- DamageDisplay.Reset #18709: original loop i=0..3 source class's fixed four display lists. Fresh actual _displayItems array field each iteration, original array element and List.Clear. No list reallocation or display actor construction. Source fixed four from original literal, not an authored count.

Host GCC C11 Wall Wextra Werror UBSan PASS142. Direct R166 actual source group repopulate with abstract empty retained lists (its prior fixture covered real abstract nonempty grouping), optional HUD and ShouldReset all-player enumeration, two abstract layer refs through actual #16536, all four actual abstract display lists through #18709, actual collision Reset callback and same/different context PlayMusic gating. Exact complete order and every reached callback failure incl finally for actual group/player enumerators, absent HUD/playfield, zero actual players/layers, different context and same-address stale context, stale reset occurrence. All references are abstract source fixtures. No actual live actor/player/scene, resource, renderer/audio, movement, native, guest or held work.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round160-shared-original-scene-get-player" -I "$m/round166-shared-original-scene-repopulate-groups" verify-original-scene-room-reset.c -o /tmp/verify-r194 && /tmp/verify-r194

Uses original previously verified R166 shared group owner, not a parallel Stage01 implementation.
