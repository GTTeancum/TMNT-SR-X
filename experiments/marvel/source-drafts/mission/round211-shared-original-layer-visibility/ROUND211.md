# R211 — original shared Layer logical visibility predicates

Independent original ParisEngine.dll (SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805).
No renderer or editor activation; only original boolean source control flow.

* #16487 Layer.ShouldRender (20 IL bytes): raw Hidden getter #16470 then
  immediately false if true, otherwise ForceHidden #16472 and invert.
  No other field or draw calls.
* #16431 GameObjectLayer.ShouldRenderGameObject (161 IL bytes): IL0000–003f
  actual nullable EditorGroup read, if nonnull fresh second getter and
  actual Type; Type=0 directly false. Otherwise TagGroupMode true bypasses
  membership filtering. False mode obtains fresh third EditorGroup, Members,
  actual actor Id, dictionary ContainsKey; only if absent query
  IsVisibleWhenEditingOtherGroups, false rejects. Member dictionary receiver
  and actor ID evaluation order retained.
* IL003f–0057 actual nullable EditorFilter getter; present means fresh getter,
  invoke same actual returned delegate with original actor argument; false
  rejects. This can receive an original null actor if earlier branches did
  not dereference it.
* IL0057–008f actual nullable EditorDifficultyFilter, HasValue, fresh
  second getter Value (absent second value cannot succeed), original
  `1 << (Value & 31)` using uint32 bit pattern, actual virtual actor
  GetDifficulties #9500. Reject only when both nonzero and no common bit.
  No source difficulty selection, range clamp, or authored stage default.
* IL008f–00a1 actual actor EditorHidden true rejects, otherwise actual
  argument Scene virtual ShouldProcessGameObject #13188 returns result.
  Base #13188 literal true is not assumed for a derived dispatch; keep
  actual virtual callback authority. No draw, renderer or editor action.

Uses R160 representative and R166 exact GUID value type. R159 shares the
same actual Scene virtual ShouldProcessGameObject dependency but no need to
duplicate its original base or override. No active source binding. On
unavailable callbacks/invalid dereference, incomplete with untouched result,
not managed exception simulation.

Strict isolated host fixture:
```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I experiments/marvel/source-drafts/mission/round160-shared-original-scene-get-player \
 -I experiments/marvel/source-drafts/mission/round166-shared-original-scene-repopulate-groups \
 experiments/marvel/source-drafts/mission/round211-shared-original-layer-visibility/verify-original-layer-visibility.c \
 -o /tmp/verify-r211 && /tmp/verify-r211
```
PASS 133. Exact fresh returned group/filter identities, actual GUID argument,
full ordered boolean trace, every true/false branch, all full-path failure
and ownership-loss prefixes, nullable second difficulty getter, shift bit31
and masked out-of-range enum, zero actor difficulty mask, null scene/actor
short circuit and output nonpublication. Abstract fixture only: no real
actors, layers, graphics, physics, network, native link, guest, root or
held CharacterInfo activity.
