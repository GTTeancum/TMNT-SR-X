# R224 — shared original ParisObject and GameObject2d logical construction

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual reusable #9685 base constructor, then genuine general #9330
GameObject2d constructor source bounded before disposed lifecycle.
Relevant R220 ColorOverlay #17653 real base callback, R191 and frontend
constructors. Coordinated character-result helper, no duplicate owner.

* #9685 ParisObject (32 IL bytes): own instance SavedDataScope=3
  field0x040018cd, _hasFocus=true 0x040018ce, actual new
  List<String> TypeSpec790 and _instanceProperties field0x040018d2,
  actual Object constructor. **Own instance SavedDataScope is not
  global SerializingScope**; no global scope/read/serialization change.
* #9330 IL0000–008d: raw _active=true, _startActive=true, distinct
  source Vector3.Zero reads for linkOffset, linkPreviousPos, position,
  initialPosition; actual new Dictionary<Int32,HitEvent> TypeSpec805,
  _hitsProcessed; actual Vector2.Zero sectorPos; actual GuidHelper
  #12234→Guid.NewGuid result and raw _id; raw empty Filename; genuine
  DateTime.Now source typed value and raw DisposedTime. Source identity
  and source time require actual external typed providers, no C-generated
  GUID, host time fallback or actor creation. Two separately allocated
  actual RenderPriorityID receivers and direct canonical Wave #18607
  default nonindexed constructor, store actual RenderPriority and
  OverrideRenderPriority separately. Then direct shared #9685 base.
* IL008d–00f3 original true/false and fresh value setters:
  actual virtual HorizontalFlipped(false), actual new List<GameObject2d>
  TypeSpec786 and set_Children, Dirty(false), actual source empty
  string and set_ObjectType, separate empty string and actual virtual
  set_Name, MarkForRemove(false), fresh Vector3.Zero and actual virtual
  InitialPosition, Locked(false), EditorHidden(false), Selected(false),
  logical source ForceNetworkSync(true) and actual virtual
  SendReliable(false). The last two are raw logical boolean setters in
  base (#9348/#9353); no actual channel, sync or network operation.
* Original #9330 IL00f3 virtual #9358 set_Disposed(true) is distinct
  lifecycle dependency (actual Disposed writes, UnlinkAllMessages,
  set_Scene(null), set_Creator(null), second DateTime.Now). It is
  **not executed here**, no actual actor/scene/retirement proof.
  Exact structural call boundary same constructor occurrence/object,
  method9330, IL00f3, callee9358, true. No complete #9330 actual return
  or live ColorOverlay constructor receipt.

R166 shared GUID value, R172 vectors, canonical Wave exact header
7741e08738f5c931e7015d690a447e57565f749a53e0b7c5b906e6b039bfc910
from R219 exact indexed and RenderPriorityID patches. Actual same
source constructor/typed owner context, all genuine callback contracts.
No source actor or list allocations, GUID/time generation, assets,
resources, graphics, network, scope/file/serialization, native,
root/guest or held verification performed. Source-only abstract fixture.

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
 -I "$m/round166-shared-original-scene-repopulate-groups" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 "$m/round224-shared-original-game-object-construction/verify-original-game-object-construction.c" \
 -o /tmp/verify-r224 && /tmp/verify-r224
```
PASS165. Full abstract original source order, distinct source Zero
callback sentinels (not actual different Zero values), typed GUID/time
values passed unchanged, two separately qualified default priorities
and canonical nonindexed source callbacks, actual base prefix,
logical post-base setters, exact Disposed boundary and every callback
failure/authority loss prefix, wrong source typed target/indexed
fallback/provider/occurrence rejection. No complete actor ctor return.
