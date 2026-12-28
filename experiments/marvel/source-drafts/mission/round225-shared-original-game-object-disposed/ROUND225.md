# R225 — original shared GameObject2d.Disposed source sequence and message unlink owner

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent source-only shared methods #9358, #9718 and #13797. No
actual actor/scene/message unlink, retirement, DateTime, identity
generation or source execution. All operations below are qualified
abstract source callback contracts; no actual runtime providers bound.

* #13797 MessageSystem.UnlinkAll (31 IL bytes): i=0, fresh actual
  _links field0x04002098 Count each original condition, original
  direct #13796 Unlink(i,actual object), increment. No real link
  mutation, source dispatch, packet or network; actual #13796
  callback remains external and mandatory.
* #9718 ParisObject.UnlinkAllMessages (12): actual MessageSystem
  Singleton #13790; actual receiver, original virtual #13797 target
  directly composed shared loop, actual this. Original Singleton
  can create on null; actual provider authority, no fake singleton.
  Reusable general ParisObject source owner independent of disposal.
* #9358 GameObject2d.set_Disposed (47): raw _disposed field
  0x04001835 write then **fresh raw field read**, false returns,
  true original direct #9718 UnlinkAllMessages then direct
  #9360 set_Scene(null) using exact shared R197 owner (old actual
  Scene nonnull unregister(false), write null, fresh field re-read,
  register actual Id only if fresh resulting field nonnull). Original
  #9388 Creator(null) raw backing field0x0400184f, actual typed
  DateTime.Now provider, direct #9356 DisposedTime raw backing
  0x04001849. No equality check or skipping on repeated true, no
  actor or source time value generated in this source-only owner.
* Optional exact R224 constructor boundary composition requires
  actual #9330 method IL00f3→#9358, requested true, same retained
  GameObject/actual constructor occurrence and independently
  qualified actual setter occurrence and resolved source target.
  Authority checked before/after. A structural boundary alone is
  insufficient and logical callback sequence completion is **not**
  an observed full source constructor return (nor R220/other
  derived ctor actual-return receipt).

R197 original shared #9360 method reused unchanged (R200 optional
neutral rebind extraction does not alter it); R224 source boundary
retained unchanged. Same actual provider contexts, fresh source object/
list/field handles, typed time promise only; no real source object
or scene transition, no resource work, graphics, network, assets,
native build/guest/held verification. Coordinate with frontend
helper: full actual #9330 base receipt still required.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$c" -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round162-shared-original-scene-spawn-lock" \
 -I "$m/round166-shared-original-scene-repopulate-groups" \
 -I "$m/round168-shared-original-scene-cache-reset" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round197-shared-original-scene-reset-prefix" \
 -I "$m/round224-shared-original-game-object-construction" \
 "$m/round225-shared-original-game-object-disposed/verify-original-game-object-disposed.c" \
 -o /tmp/verify-r225 && /tmp/verify-r225
```
PASS56 abstract checks: full source order, fresh disposed field not
argument, true/false and changed read, actual fresh link collection
and count, direct R197 null scene set (old null/non-null and changed
fresh field branch), typed DateTime token unchanged. Every full-path
callback failure and ownership-loss, mismatched typed contexts,
actual parent constructor occurrence and nested dispatch gate,
lost parent authority after child callbacks. No actual scene/actor
unlink or constructor completion claimed.
