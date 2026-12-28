# R200 — shared original Player.Init flash definition / logical network-frequency field

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58, ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Game.exe original #9592 Player.Init 718B, bounded [0119,0232), following actual same source visit R199 [0088,0119) receipt. No parent Init/repeated Animator/State registration. No entire Player.Init claim. Generic shared Player source, no hero or authored stage branch.

- 0119 begins source newarr Color[4], actual source White value then explicit original Color RGBA ctor operands (255,238,136,192), (255,204,85,128), (255,136,102,64), each source array cell store in order. Original source array reference supplied by real typed allocator callback. Original Engine #17968 TintedFlashAnimation(mode=2, delay=0.03333333507180214f, same array) at 018b; publish _spawnOutFlash at 0190. No actual allocation, color conversion or rendered FX.
- 0195 original CreatePulse arguments: mode0, source custom Color getter #9423 → Color.Transparent → Color.op_Inequality. True fresh custom getter; false fresh GameSettings.Singleton→#3378 default Color. Actual typed provider retains packed value, no guessed byte/alpha layout or color comparison. Custom fade-in #9419 and fade-out #9421 separately: ordered >0 branch rereads corresponding custom getter, else fresh settings with #3374/#3376 default. Zero, negative and NaN choose default; second custom getter is not normalized. Original hold durations both0. Custom step count Int32 #9425 truthy (any nonzero including negative) rereads actual getter; zero uses fresh settings #3380. No invented clamp or adjusted steps.
- Engine #17976 actual CreatePulse(mode, color, fadeIn, fadeInHold, fadeOut, fadeOutHold, stepCount) external typed source callback. Non-null distinct new actual flash reference published to _passiveAbilityFlashingAnimation at 0222. Source #17968 ctor and #17976 pulse algorithm remain external; this package does not create any flash frames/effects or actual output and does not duplicate Character.Init source. 
- At 0227 source UpdateNetworkFrequency=.1f via Engine #9370 direct backing field setter. No network send or activation. Next explicit original owner at 0232 is CombatRing ctor #3849, actual retained Player, and later editor branch trail/HUD/thrown attack and AddReloadableAssetUser. Not attempted here. C false means unavailable/failed actual source callback, not complete Init, optional fake effect or retry.
- Same actual source visit identity, genuine preceding R199 completed evidence, real typed source callbacks and object allocation/creation remain external. No actual actor, color array allocation, generated FX/music/render, gameplay, native/guest/root or held reader. Original executable not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **62/62 O0 and O2**: exact default and all-custom callback order, every reached callback failure on both branches, source distinct custom re-read values, NaN/negative duration branch and no extra normalization, actual nonzero negative count semantics, prior source missing and duplicate flash identity. Abstract local opaque refs and scalar callback observations only.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" \
        marvel_original_player_init_flash_definitions.c test_player_init_flash_definitions.c -lm \
        -o /tmp/player-init-flash-test && /tmp/player-init-flash-test
    done
