# Actual typed StageID, LocID and SoundID constructor entry source

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original StageID #10745/46, LocID #11572/73, SoundID #20431/32 actual direct #9166/#9167 calls. Shared indexed implementation remains canonical; genuine typed source receiver/constructor occurrence and actual resolver are required, no guessed class/asset, no duplicate ID setter. Distinct original default/named overload, nullable original argument and final owner proof. No registry, actual resource, audio content/playback, selection, locale, or network.

GCC C11 O2 UBSan PASS16 new abstract source qualification/canonical constructor cases, direct existing patched R182 source with existing fixture providers. Exact canonical 2-file replay required, no duplicated owner. No native/held.

    B=marvel-drafts/mission/round182-shared-original-collection-id
    U=marvel-drafts/wave/recovery-shared-string-indexed-constructors
    P=marvel-drafts/wave/recovery-shared-indexed-id-ctor-entry
    R=$(mktemp -d /tmp/indexed-entry.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$U/string-indexed-constructors.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$R" -I marvel-drafts/mission/round160-shared-original-scene-get-player "$P/verify-original-indexed-id-ctor-entry.c" -o /tmp/root-indexed-entry && /tmp/root-indexed-entry
