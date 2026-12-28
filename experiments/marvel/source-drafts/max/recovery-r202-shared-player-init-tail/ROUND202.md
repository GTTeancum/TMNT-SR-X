# R202 — shared original Player.Init tail and exact AddReloadableAssetUser return

Read-only original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9592 Player.Init 718B, tail [0232,02ce), plus exact Game.exe #893 AttackList.AddReloadableAssetUser literal ret. Requires same original source call's genuine completed R200 preceding source phases, not restarted parent or substitute root. Actual entire Player.Init not executed: ordinary branch remains dependent on genuine external Trail, typed content/menu, cast and attack source callbacks. No actual allocation, asset, renderer/audio/input/state/native/held.

- Original newobj CombatRing #3849 at 0234 on same actual Player, direct R201 full shared constructor (and R27 actual #3853 reallocate, #18377 DifficultyInt). Source new allocation reference and precise source child claim external, must complete actual constructor before #9515 store same ring at 0239. Failed child never publishes. Then ContextManager.Singleton → actual EditorMode at 0243. True branches directly to common literal-return registration #893 at 02c7.
- Ordinary noneditor actual retained _heroSwapTrail, actual AnimatedGameObject.Animator and AnimationData → HasIndexedShader, then complete actual #2349 Trail.Init(trail,indexed) at 0260. Typed genuine source callback must perform original filter owner (indexed/standard) and retain real shader identity; currently not supplied here. Missing callback stops before HUD, no fake success or alternate path.
- Fresh ContextManager.Singleton; managed literal Menu\\Project\\GrabReaction; original MethodSpec row0x71 resolved ContextManager.LoadContent<GameMenu>(string,bool,bool), exact Engine #20055 signature, true,false; actual typed loader external. Store actual result _grabReactionHUD even if null. Fresh same HUD field → ButtonToPress source literal → GetMenuObjectByName → actual castclass MenuTextControl (identity-preserving, nullable) → store _grabReactionButton. Genuine same HUD fresh getter then complete source Init; fresh HUD then complete Reset. Missing real menu/load/cast callbacks stop at actual reached operation. Null HUD reaches actual field publication but cannot call instance GetMenuObjectByName; null button is valid cast/store result.
- After actual menu reset: actual AttackList.Singleton, literal PlayerThrownOnOthers, direct unchanged Jump R28 #903 GetAttack (actual typed source Find closure and original Init of found row), nullable result original castclass PlayerAttackStats retains same source identity or source failure; store actual Character._thrownAttack. No default attack, attack activation or damage. Null valid result preserved.
- Both original editor/normal branches reach static AttackList.AddReloadableAssetUser #893 literal ret. Requires exact source method occurrence proof; no fake reload tracking or actual asset reload.
- Source adapter reuses R177 actual object/Animator reference contracts, R176 animation data getter, R201 constructor and Jump R27/R28 original code. All normal source external dependencies remain real-required boundaries; C false means actual unavailable/failed provider, not normal editor or ordinary successful Init. No actual gameplay, held CharacterInfo, root activation or native.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **47/47 O0 and O2**. Direct unchanged R201, Jump R27, Jump R28 source linked. The test includes frozen R201 opaque callback fixture to avoid duplicated fixture logic; only unused renamed original test main has narrowly scoped GCC return-type suppression because ordinary C renamed main loses implicit return convention. Exact outer chronology and nested constructor outcome, every reached ordinary outer callback failure, editor skip, missing predecessor, missing Trail, nullable HUD/button/attack, nested constructor stop-before-publication. No source object or asset provider is actually live. All success in this fixture is abstract callback composition, not product startup.

Reproduce:

    R=../recovery-r201-shared-combat-ring-constructor
    J=../../jump/recovery-r1-shared-original-statejump-ctor
    C=../../jump/recovery-r27-shared-original-combat-ring-reset
    L=../../jump/recovery-r28-shared-original-attack-list-lookup
    A=../recovery-r162-shared-standard-attack-selection
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$R" -I "$J" -I "$C" -I "$L" -I "$A" -I "$P" -I "$Q" \
        marvel_original_player_init_tail.c test_player_init_tail.c "$R/marvel_original_combat_ring_constructor.c" \
        "$C/marvel_original_combat_ring_reset.c" "$L/marvel_original_attack_list_lookup.c" -o /tmp/player-init-tail-test && /tmp/player-init-tail-test
    done
