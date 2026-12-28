# R213 — direct original Context constructor / canonical NetworkChannelID source composition

Independent source-only original ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Original #19955 (40 IL bytes): actual newobj #10905 at IL0001, store
_context._channelID field 0x04002adf, System.Object ctor IL000c, fresh
field load IL0012, actual Object.GetType then actual MemberInfo.Name,
virtual set_ID IL0022 (NetworkChannelID #10908 for genuine typed receiver).

This new adapter **directly calls existing R206 #19955** for control flow;
constructor and setter callbacks directly call the Wave canonical indexed
extension's shared #10905 and virtual #10908 owners. No duplicate source
constructor or string/index/notification body. Original #10905 writes channel
255 then direct #9166 indexed constructor; original #10908 genuine current
ID comparison, equal no write, unequal writes channel255 and direct #9169
set. Source null normalization follows that common implementation.

The newobj callback only returns the genuine unconstructed typed receiver;
common ctor must complete before original field publication. Actual field
reread after Object ctor may give a different qualified NetworkChannelID:
use it for setter, never substitute the initial constructed ID. Type/name
is the genuine runtime source getter, not a derived C name. String-value
bridge requires actual value token corresponding to the returned name,
including canonical source null if any, independently checked by typed
provider. Same Context source occurrence and same owner context for
canonical typed collection and current getter. The common owner callbacks
must themselves retain actual typed receiver and active Context occurrence
through all source operations. No caller-supplied ID target override,
collection identity fallback, new network channel, or network operations.
R206 fail-closed handling of unqualified/null ID receiver retained; no
managed exception-path emulation and no claim of source return in such
cases. No actual Context/Scene constructor invocation or provider binding.

Exact Wave patch against R182 replayed zero fuzz into private scratch
(the existing source files were not modified). Result:
- patched header SHA256 4a921d53b19bfa20bb719d5fa16448eff4e41ae2ba6f08044cc1fe246aff7fb2
- patched fixture SHA256 882371f2613b0511012127739e1e028d5b647fdc47b8fc963a14e52d193290b9
- unchanged canonical fixture replay PASS139.
- new direct Context composition fixture strict UBSan PASS108: actual
  full source callback sequence, every callback failure, fresh changed
  field receiver and source equal-ID case, original nullable name/typed
  normalization, invalid value bridge, wrong typed target, wrong network
  type/occurrence and mismatched owner context.
No actual live objects, scenes, networking, graphics, assets, root,
held CharacterInfo verification, native compile or guest.

Reproduce from private repo using exact known source paths:
```sh
m=experiments/marvel/source-drafts/mission
p=experiments/marvel/source-drafts/wave/recovery-shared-string-indexed-constructors
r=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$p/string-indexed-constructors.opt-in.patch"
gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" "$r/verify-original-collection-string-raise.c" -o /tmp/r213-indexed-test
/tmp/r213-indexed-test
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$r" -I "$m/round157-shared-original-scene-ready-method" -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" -I "$m/round186-shared-original-camera-reset-lifecycle" \
 -I "$m/round203-shared-original-scene-constructor-prefix" -I "$m/round205-shared-original-scene-constructor-tail" \
 -I "$m/round206-shared-original-scene-constructor-composition" \
 "$m/round213-shared-original-context-network-id-composition/verify-original-context-network-id-composition.c" -o /tmp/verify-r213
/tmp/verify-r213
```
