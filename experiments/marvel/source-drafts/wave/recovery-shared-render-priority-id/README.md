# Original shared non-indexed RenderPriorityID source

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #18607/#18608 direct nonindexed String ctor #9156/#9157, shared source generic constructor reused by indexed owner instead of duplicated body. #18609 getter aliases actual generic #9672. Original #18610 override always clears cached=false then info=null followed by actual direct #9673 and final #9158 ID, no equality guard and no index/channel writes. Actual virtual resolver preserves existing null normalization and same genuine typed owner. No renderer, priority resource or scene/drawing; #18611 actual lookup excluded.

Exact two-file patch after existing verified string-indexed-constructors.opt-in.patch; no fuzz replay byte-identical, 181 total strict C11 O2 UBSan (139 previous,42 new). Exact shared default/named/null/same value, cached fields, callback failures and type mismatch; no actual resources or native/held.

    B=marvel-drafts/mission/round182-shared-original-collection-id
    W=marvel-drafts/wave/recovery-shared-string-indexed-constructors
    P=marvel-drafts/wave/recovery-shared-render-priority-id
    R=$(mktemp -d /tmp/render-priority-replay.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$W/string-indexed-constructors.opt-in.patch"
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/render-priority-id.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/mission/round160-shared-original-scene-get-player "$R/verify-original-collection-string-raise.c" -o /tmp/root-renderpriority && /tmp/root-renderpriority
