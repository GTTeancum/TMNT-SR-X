# R217 — original shared FontID logical constructors and inherited ID owner

Independent frontend source, no actual fonts, font lookup, Renderer, input/save, native/root/held or interrupted source lane. Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact original FontID #16192 default ctor (7B), #16193 String ctor (14B), inherited CollectionIDStringIndexed #9168 get_ID and #9169 set_ID. Direct existing Wave canonical R182 indexed patch, no duplicated collection/index/base/property source. Distinct actual typed FontID receiver/lifetime owner required; no other indexed or network class fallback.

- Original #16192 calls actual default #9166 only, direct canonical indexed ctor with its genuine base Object/default ID virtual setter. Original #16193 String ctor **also** calls default #9166 first, not #9167 named base, then actual virtual set_ID supplied original typed String value. Default initialization and later supplied ID binding remain two separate source occurrences, preserving actual index invalidation and source property notifications. No collapsed ctor or fabricated default/FontID.
- Actual inherited #9168 getter composed directly from canonical indexed get_id; #9169 virtual setter exact existing indexed dispatch, index=-1 then generic source setter and original extra final ID raise (null repair through exact existing virtual source). Original source typed String value/lifetime including genuine null supported through canonical typed value. Actual FontID method ownership proof before/after source operation. Unknown virtual target or missing provider fails, prior source effects may be partial.
- Prior R216 actual ButtonDisplayStyle ctor and SetupStyle FontID external genuine providers can bind these source methods with actual same FontID typed identity; no replacement or duplicate root. GetFontIndex #16194 and GetFontInfo #16195 deliberately outside scope (actual Renderer/font manager dependency); no resource load, actual font render or default fabricated font. Original DLL not executed.
- Canonical existing Wave patch recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch replayed 2/2 exact no-fuzz against frozen Mission R182 header/fixture, SHA256 efe070e5427763573ac5a5609e1f6fff99aea576ad8467cb3c1a7390ce17ad41. No canonical dependency edits, ordinary source opt-in only.
- Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **41/41 O0 and O2**. Direct actual canonical header source; reused canonical patched fixture callbacks with abstract opaque refs only, no duplicate source implementation. Exact default vs named source order and all reached named callback failures, null supplied name nested repair, standalone setter/getter and genuine null typed value, wrong typed FontID/virtual body rejects. No actual font, menu, actor, input, asset, render or runtime proof.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    S=../../mission/round160-shared-original-scene-get-player
    R=$(mktemp -d /tmp/fontid-indexed-check.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$R" -I "$S" marvel_original_font_id_logical.c test_font_id_logical.c -o /tmp/font-id-logical-test && /tmp/font-id-logical-test
    done
