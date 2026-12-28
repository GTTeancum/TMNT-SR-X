# Original shared StageData raw metadata getters

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #10693/10697/10699/10701/10703/10705/10707/10709/10711/10713/10722 plus #10728/10730 original raw retained metadata getter bodies. Exact underlying source field selectors, nullable String/typed SoundID/LocID refs, four Bool selectors, two Int32 selectors and Single delay value. No authored stage values, audio/locale resolution, selection/progression/Save, live objects, no mutation or native.

Exact optional two-file patch on existing recovery-shared-stage-metadata; no fuzz, byte-identical replay. Strict C11 O2 UBSan PASS83 total (43 previous,40 new). Abstract raw nullable references and typed values, raw Single bit patterns and failure output preservation. No actual audio/resource/scene/held.

    B=marvel-drafts/wave/recovery-shared-stage-metadata
    P=marvel-drafts/wave/recovery-shared-stage-metadata-raw
    R=$(mktemp -d /tmp/stage-raw-replay.XXXXXX)
    cp "$B"/marvel_original_stage_metadata.h "$B"/verify-original-stage-metadata.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/stage-raw-metadata.opt-in.patch"
    M=marvel-drafts/mission; W=marvel-drafts/wave
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$M"/round* "$W"/recovery-*; do printf '%s ' "-I$d"; done) "$R/verify-original-stage-metadata.c" -o /tmp/root-stage-raw-replay && /tmp/root-stage-raw-replay
