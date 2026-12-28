# R183 — shared original Animator/Data/Animation/Frame metadata initialization chain

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #16898 Animator2d.Init, #16988 Animator2dData.Init, #17046 nested Animation.Init, #17034 nested Frame.Init; #16899/#16989 literal-return Uninit bodies. Authentic loaded metadata lifecycle, no actual loading/format conversion, playback, audio, renderer, dispatch, physics or authored instance.

- #16898 actual Visible=true, BlinkType0, BlinkTexture0, actual Color.White to BlinkColor, BlinkTime=.1, direct _playReversed=false, AudioMessageEnabled=true logical field (no audio call). Actual AnimationData test, present independently re-read actual source data then #16988 Init; absent original AnimationSetPath warning and return. Distinct actual Animator and Data occurrence/identity required, not cast same source receiver. Uses R181 metadata setter contracts and R177/R176 actual Animator callbacks.
- #16988 if actual Data._initialized true, return. Otherwise actual field=true before any child operation; actual AnimationIndexesByName dictionary.Clear, iterate actual Animations.Count each bound then fresh actual Animations[i] retained local; original #17046 Init; fresh actual dictionary, actual local animation.Name and original indexer assignment [name]=i. Duplicate names overwrite in source visit order, not generic reject or synthetic reorder. Guard is not deferred to success; source failure can leave initialized=true.
- #17046 if actual Animation._initialized already true return, else true then actual Frames list enumerator. MoveNext→Current→actual #17034 child Init, finally Dispose on normal exit or early failure. Same frame shared by multiple animations retains its own original guard; no repeated setup.
- #17034 if actual Frame._initialized already true return, else true. Original three sequential foreach loops: AttackBoxes, VulnerabilityBoxes, AnchorPoints. Actual attack/vulnerability box HitBox.Setup before fresh respective dictionary and actual typed Name→dictionary indexer assignment (no clear). AnchorPoints only actual fresh dictionary and actual Name→indexer, no HitBox setup. Each entered enumerator gets exact finally Dispose, nested failure retires own and outer cursor naturally; no synthetic cursor or replay. Actual HitBox.Setup remains external (no collision/geometry or inferred semantic classification). Original #16899/#16989 are literal ret, no forced release or reset.

Standalone source C/H: actual typed metadata receiver/source visit and original body proof, genuine child occurrence mapping to exact same child reference, actual list/dictionary/cursor/name/provider callbacks remain external. C false means unavailable/failed source callback, possibly after original initialized field writes; no rollback/retry/fabricated completion. No active integration or loader path changes.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **84/84 O0 and O2**. Fixture exact nested Data→Animation→Frame order, same frame reused through independent animations, duplicate authored name index assignments, correct dictionary clear and three typed cursor loops, HitBox.Setup only box types, every reached callback failure including nested finally unwind, actual preinitialized skip, wrong child rejection, null-data warning and literal-return Uninit. Opaque local metadata tokens and trace only, no actual Animator, loaded data, hitbox, actor, playback, audio/render/dictionary side effect or gameplay proof. Original DLL never executed. No native compile, guest, root or held verification.

Reproduce:

    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$L" -I "$P" -I "$Q" -I "$S" \
        marvel_original_animation_metadata_init.c test_animation_metadata_init.c -o /tmp/animation-metadata-init-test && /tmp/animation-metadata-init-test
    done
