# R228 — original shared Playfield child ColorOverlay construction composition

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #16502 Playfield constructor source, actual child newobjs
ColorOverlayGameObject #17653 at IL0022 and IL0048; original post-child
Name then priority and field publication. No fabricated child returns.

Exact one-file optional R220 follow-up patch after R227 extraction,
no change to original sequence. Extract three shared source pieces:
pre-overlay typed collections/RenderList; post-actual-child Name and
priority sequence (canonical Wave source method); after both actual
fields Object ctor and false/true special-layer boundary. Existing
R220 full logical callback path directly calls these same helpers,
not duplicate source. R227 exact header predecessor SHA256
02b47bb2b8248c89b63e9a25d5c4d12cc6441a01b6a6e4779d198d102119cf0b,
new patched SHA256
c9208b8660592f6f82271a6e65259ce261cf10d32cd1fb26961d988cda822d2c.
Independent R220→R227→R228 zero-fuzz replay byte-identical.
Original R220 unmodified.

Direct parent source composition:
* Same actual Playfield constructor occurrence, shared direct pre-overlay
  logical source prefix; wait actual background newobj occurrence at
  #16502 IL0022/#17653, not a new object inferred from source fixture.
* Actual unconstructed child with distinct actual ctor occurrence and
  same parent source call, independently qualified actual receiver
  and call authority. Direct R227 child begin (shared original padding).
  Caller drives that same retained R227 child state through its actual
  #9330 base-call/actual nested #9358/actual base-return gates,
  all external genuine provider contracts. Parent waits for actual
  derived source return; no source child or receipt synthesized.
* Parent finish-child requires exact R227 child state/reference,
  original derived receipt structure, independent parent newobj
  return authority AND direct R227 actual observed derived-return
  check. Only then original same retained overlay's shared Name/
  priority/field publication suffix. Background first; foreground
  may be admitted only after background publication, different
  genuine child identity and ctor occurrence; exact IL0048/#17653.
  No child source callback completion stands in for real return.
* After both real qualified child returns and source field operations,
  shared R220 actual Object ctor and original bool branch. False
  waits for actual Playfield return, true yields unchanged exact
  IL0082/#16527 structural special-layer call boundary. No resource
  setter/Description/insertion or complete actual Playfield ctor
  receipt fabricated or observed here.

No actual actor/Scene/UI/map/layer/assets/resources, identity/time,
retirement/physics/network, native/guest or held work. Actual
provider authority remains unbound. Tests are pure structural
admissions/negative return gates and abstract source prefix callbacks;
no actual child/base receipt accepted. Existing R220 and R227
source/body fixtures independently rerun.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
r=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
cp "$m/round220-shared-original-playfield-construction/"{marvel_original_playfield_construction.h,verify-original-playfield-construction.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round227-shared-original-color-overlay-base-composition/0001-color-overlay-logical-prefix.opt-in.patch"
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round228-shared-original-playfield-overlay-composition/0001-playfield-shared-overlay-boundaries.opt-in.patch"
for spec in "$m/round228-shared-original-playfield-overlay-composition/verify-original-playfield-overlay-composition.c" "$r/verify-original-playfield-construction.c" "$m/round227-shared-original-color-overlay-base-composition/verify-original-color-overlay-base-composition.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$c" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round162-shared-original-scene-spawn-lock" \
  -I "$m/round166-shared-original-scene-repopulate-groups" \
  -I "$m/round168-shared-original-scene-cache-reset" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round197-shared-original-scene-reset-prefix" \
  -I "$m/round224-shared-original-game-object-construction" \
  -I "$m/round225-shared-original-game-object-disposed" \
  -I "$m/round226-shared-original-game-object-constructor-composition" \
  -I "$m/round227-shared-original-color-overlay-base-composition" \
  "$spec" -o /tmp/verify-r228
 /tmp/verify-r228
done
```
PASS34 new structural/prefix, R220 PASS134 and R227 PASS34 regressions
unchanged (202 aggregate). Exact original source newobj ILs and call
identities, order/phase/distinct child, actual parent authority denial,
wrong child/receipt state, no source Name/priority/publication attempted
when actual child return denied, every prefix callback failure, mismatched
provider context. No full source return or live child invocation.
