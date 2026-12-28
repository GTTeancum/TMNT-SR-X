# Canonical shared CollectionIDStringIndexed constructors and setter

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805, Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Exact original #9166/#9167 typed constructors, #9169 indexed setter calls direct generic #9673 with actual virtual property change #9158 (same existing R182 source), extra final ID raise. Direct base #9677/#9678 and #9156/#9157 retain distinct default/named overload and null repair. Actual NetworkChannelID #10905/#10906 writes channel byte255 before indexed ctor, #10908 typed original #9168 getter + actual String inequality; equal returns without writes, unequal channel255 then direct nonvirtual #9169, true recursive virtual normalization only when original source invokes. Game.exe CosmicCubeID #2807/#2808 both use default base then named virtual setter. Actual typed ownership required; indexed/network class not accepted as base/group fallback. No live registry, actual channel/network, music content, asset loads, game state or cube state.

Exact 2-file opt-in patch against original mission/round182-shared-original-collection-id header and fixture; zero fuzz verified byte-identical. GCC C11 O2 strict UBSan PASS139 total (prior 41 unchanged, 98 new cases incl derived owner rejection, named/default/null, failure at each reached callback). No actual source root or native.

    B=marvel-drafts/mission/round182-shared-original-collection-id
    P=marvel-drafts/wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/string-indexed-check.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/mission/round160-shared-original-scene-get-player "$R/verify-original-collection-string-raise.c" -o /tmp/root-indexed-replay && /tmp/root-indexed-replay
