# Original Player.DetectCutsceneLock and retained reset tail

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Independent original #9700 source: actual same Scene cached objects original R170 typed MethodSpec0x2b000072, source retained enumerator and castclass, original Active→IsPlaying→CanSendCutsceneLock gates, first matching current-cutscene store before finally Dispose; exhaustion Dispose then null clear; failure after acquired cursor still Dispose without fake clear. Original #9595 [01f0,0258) logical retained field sequence directly composes same #9700 and R25 #9601 camera target, genuine prior parent phase and actual source children required. This scope was independently proposed earlier and does not implement or run the held Character.Reset continuation. No whole parent, no actual actor/cutscene, camera, scene or input.

Strict C11 O2 UBSan PASS60 abstract source tests using actual shared R170 and R25 code, all reached callback failure prefixes, exact field order, complete enumeration/exhaustion/disposal, no gameplay or native/held. No actual movie or audio/video content accessed.

    P=marvel-drafts/jump/recovery-r34-shared-detect-cutscene-tail
    J=marvel-drafts/jump; M=marvel-drafts/mission; X=marvel-drafts/max
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections $(for d in "$J"/recovery-* "$M"/round* "$X"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c "$J/recovery-r25-shared-original-player-reset-util/marvel_original_player_reset_util.c" -Wl,--gc-sections -o /tmp/root-cutscene-tail && /tmp/root-cutscene-tail
