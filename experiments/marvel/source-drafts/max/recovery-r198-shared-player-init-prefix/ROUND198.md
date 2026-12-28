# R198 — shared original Player.Init logical prefix / Animator palette metadata

Read-only original managed sources: Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58, ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Game.exe #9592 Player.Init 718B, recovered bounded [0x0000,0x0088) only; Engine #16868 Animator2d.get_ShaderPaletteIndexMax 42B complete. Original source receiver and genuine source operations, no authored hero/Stage constants. No live actor, asset load, actual allocation, state/input activation, native/guest/root or held CharacterInfo gate.

- Player.Init starts with nonvirtual Character.Init #5363 (complete actual source parent required, not partial isolated scope). Fresh actual AnimatedGameObject.Animator → AnimationData → PaletteNames → exact managed literal Silhouette → IndexOf → store actual _silhouettePaletteID and reread field. If negative only: fresh same actual Animator → original max palette query → store fallback; fresh same Animator path → source String.Concat("Missing silhouette palette ", path) → actual Assert.Throw(false,message). True from that callback means actual original diagnostic returned; no fabricated error/no-op or arbitrary palette. Null path is permitted at source concat.
- Engine #16868 actual data getter first (null→0), second same getter then nullable ShaderPaletteTexture (null→0); successful both tests read data a third time then texture a second time, source actual Height minus one with unchecked Int32 arithmetic. No max/clamp or inferred texture geometry. Callback only reads genuine retained source metadata; no actual texture, renderer, asset load or graphics initialization.
- After either original palette branch: actual GameSettings.Singleton → QuickHitCountForPlayerKnockdown #3120 (Int32) → Character.set_KnockdownThreshold #5026. Actual virtual ActionBackBufferCount resolved by already-written R196 #9409/#9830 (base8/Web10) on same actual Player; direct R196 source link, no duplicated class choice or default. Actual typed source newarr Single[count] with zero initialization and field publication through explicit external callbacks for genuine source allocation/identity; no actual allocator or placeholder source. Then actual Character._damageTaker → BlinkWhenInvulnerable=true.
- Stops before next source call at offset0x0088, actual special HUD Animator path/init, later spawn/swap Animators, flash definitions, CombatRing and editor-dependent trail/HUD load/thrown attack. No claim complete Player.Init, no skip into next source operation, no #9595 or held reader. Existing R194/R195 AddStates is reached within genuine earlier parent Actor2d lifecycle and must not be redundantly called here. C false means missing failed callback/qualification, not completed source phase.
- Source call contract reuses R176 Animator query retained data getter, R177 common actor/Animator source reference and occurrence types, and direct R196 count plus original Jump R1 code linkage. Fixture uses only opaque local callback references and scalar traces. No source state is live or native.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **44/44 in both O0/O2**: exact normal and negative palette fallback callback order, every reached fallback callback failure, real class resolver unknown stop, wrong Animator visit, metadata nullable tests and unchecked Int32 edge, missing initial data. All external source effects remain explicitly unbound.

Reproduce:

    J=../../jump/recovery-r1-shared-original-statejump-ctor
    B=../recovery-r196-shared-player-backbuffer-access
    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$J" -I "$B" -I "$Q" -I "$P" \
        marvel_original_player_init_prefix.c test_player_init_prefix.c "$B/marvel_original_player_backbuffer_access.c" \
        "$J/marvel_original_player_jump_ctor.c" -lm -o /tmp/player-init-prefix-test && /tmp/player-init-prefix-test
    done
