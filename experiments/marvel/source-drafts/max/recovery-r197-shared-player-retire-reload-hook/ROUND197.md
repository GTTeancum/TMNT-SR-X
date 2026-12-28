# R197 — shared original Player / WebUsingPlayer retirement and typed reload hook

Exact original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original #9593 Player.Uninit (117B), #9594 OnAssetReloaded (25B), #9967 WebUsingPlayer.Uninit (30B), #894 AttackList.RemoveReloadableAssetUser (literal ret). Generic source lifecycle, no actual reload/I/O, actor creation/retirement, asset, render/audio, state, root, native or held verification.

- #9593 original nonvirtual complete Character.Uninit #5364 first on same Player receiver. Requires actual complete parent source occurrence; prior partial component or shadow continuation receipt is not sufficient. Parent failure stops all Player tail work. Then actual _damageTaker, source HealthStat=null setter. Four distinct retained Animator field reads in original order (_specialHUDAnimator, _playerSpawnIDAnim, _swapOutFX, _swapInFX), each actual R183 #16899 Animator.Uninit literal body, with separate actual typed Animator source visit. No forced release or fabricated deallocation.
- Actual _grabReactionHUD test; if nonnull fresh same field getter and actual GameMenu.Uninit, then actual direct field null. Then Scene2d.Active (source does not guard null scene), exactly one CurrentCamera getter, source duplicate-stack nullable branch. Nonnull actual GameCamera2d.RemoveTarget(same Player source receiver), no fake target/selection. Tail #894 AttackList.RemoveReloadableAssetUser actual method in supplied EXE is literal ret; preserve no-op rather than invent a listener removal. #893 Add counterpart also literal ret but not added here.
- #9967 distinct WebUsingPlayer original nonvirtual Player.Uninit #9593, then actual _webPullTipAnimator field and original R183 #16899 Uninit, actual _webPullRopeComponent, actual Character.RemoveComponent #5367 (nullable input preserved; independent Character source owner external). No generic Web effect or source rope construction.
- #9594 genuine supplied Type argument and actual Type.GetTypeFromHandle(original AttackList type token), original System.Type.op_Equality. Only true calls actual virtual SetupAttacks, actual class resolution/provider remains external. No name comparison, actual reload, source file read, asset event, AttackList load, CharacterInfo reader or fabricated attack row. #9666 SetupAttacks remains separate original method; no implementation in this draft.

Direct unchanged R183 C linked for actual Animator.Uninit source bodies; same retained object/Animator reference and distinct source visit verified. Actual Character/GameMenu/camera/component/type/SetupAttacks providers external and require original source qualification. C false means unavailable/failed actual source callback, potentially partial effects, not invented no-op or permission to retry. No active integration.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **41/41 O0 and O2**. Host fixture verifies actual source parent prerequisite, exact four/five distinct Animator occurrences and literal body, nullable HUD/camera/rope branches and null scene failure, original literal AttackList tail, exact type equality match/nonmatch/null, actual same target and wrong nested identity, failure at every reached Web source callback. Opaque local references and trace only, no actual Character parent lifecycle or actor retirement, event/reload, asset, renderer/audio, native or gameplay. Original executable never run.

Reproduce:

    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" \
        marvel_original_player_retire_reload_hook.c test_player_retire_reload_hook.c "$M/marvel_original_animation_metadata_init.c" \
        -o /tmp/player-retire-reload-test && /tmp/player-retire-reload-test
    done
