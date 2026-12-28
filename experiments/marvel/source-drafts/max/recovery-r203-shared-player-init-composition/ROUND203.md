# R203 — optional exact same-occurrence Player.Init composition

Original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. #9592 original 718B recovered segments R198 [0000,0088), R199 [0088,0119), R200 [0119,0232), R202 [0232,02ce). This package is an optional direct structural source composition, not native/root binding, an initialized live Player, or a claim whole source executed. No held CharacterInfo path, asset loading, renderer/audio/input/state activation or actual gameplay.

- Directly invokes unchanged actual R198, R199, R200, R202 bodies in original order on the same actual Player identity and source occurrence (object plus source_visit). R198 already requires actual **complete** Character.Init #5363 on that same receiver before any own logical work. No partial component/isolated receipt or independently restarted base substitutes. Existing R199 completed_prefix, R200 completed_animators and R202 completed_flash_definitions callbacks remain mandatory, do not skip or replace them.
- External actual source owner must claim a genuine current same-occurrence #9592 chain with actual chain identity and entry receipt, binding exact adapter objects. After each direct successful body, read genuine source-completion receipt from that actual owner for the exact reached next original offset. No exported synthetic phase writer, locally fabricated completion flags, callback that stands in for original segment, or automatic historical receipt. Each source body boolean success is necessary, not sufficient. Actual receipt read callback must itself prove current genuine completed occurrence; structure checks alone are **not source proof**.
- Pure structural checker requires exact same object, source visit, chain, method9592, offsets0088→0119→0232→02ce, exact predecessor, nonzero unique receipt across entire chain distinct from entry. Each prior chain link revalidated. Wrong, duplicated, skipped, historical/replayed (same identity) or missing receipt fails closed. The source owner must additionally prove freshness/actual source effects; arbitrary new-looking tokens cannot be treated as genuine. Final out receipt published only after R202 actually returns and genuine final receipt validates. No source completion is manufactured; no rollback or retry of potentially partial source effects.
- Optional composition contract requires all four adapter objects and real receipt reader before entry (configuration check). A missing reached actual callback or failed/gated source body stops before the next segment. No new dependency ownership: R198 parent/array, R199 typed Animator load, R200 actual external color/flash ctor, R202 actual CombatRing allocation/Trail/menu/attack providers all remain real required. Not bound to active root. Existing R201/R27/R28 and animation/shared dependencies linked unchanged.
- Test is **structural only**: algebraic opaque receipt-shaped identities exercise relation/order checks, not genuine source receipts and no successful full-source fixture. Actual composition direct-call path tested only for missing whole adapter, wrong lease, and genuine-required Character.Init callback returning unavailable; confirms no later callbacks or phase receipt request, final out remains zero. No fake complete parent, live actor, occurrence owner, asset access or actual source runtime proof.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **24/24 O0 and O2**, directly links unchanged actual R198/R199/R200/R202 and complete dependencies. No prior source or frozen package edits, original binary unexecuted.

Reproduce:
    set -e
    X=../recovery-r198-shared-player-init-prefix
    N=../recovery-r199-shared-player-init-animators
    F=../recovery-r200-shared-player-init-flash-definitions
    Y=../recovery-r202-shared-player-init-tail
    R=../recovery-r201-shared-combat-ring-constructor
    U=../recovery-r197-shared-player-retire-reload-hook
    B=../recovery-r196-shared-player-backbuffer-access
    J=../../jump/recovery-r1-shared-original-statejump-ctor
    C=../../jump/recovery-r27-shared-original-combat-ring-reset
    K=../../jump/recovery-r28-shared-original-attack-list-lookup
    A=../recovery-r162-shared-standard-attack-selection
    G=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    T=../recovery-r179-shared-animator-timeline
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$X" -I "$N" -I "$F" -I "$Y" -I "$R" -I "$U" -I "$B" -I "$J" -I "$C" -I "$K" -I "$A" -I "$G" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$T" \
    marvel_original_player_init_composition.c test_player_init_composition.c "$X/marvel_original_player_init_prefix.c" "$N/marvel_original_player_init_animators.c" "$F/marvel_original_player_init_flash_definitions.c" "$Y/marvel_original_player_init_tail.c" "$R/marvel_original_combat_ring_constructor.c" "$B/marvel_original_player_backbuffer_access.c" "$J/marvel_original_player_jump_ctor.c" "$C/marvel_original_combat_ring_reset.c" "$K/marvel_original_attack_list_lookup.c" "$G/marvel_original_animation_metadata_registration.c" "$M/marvel_original_animation_metadata_init.c" "$L/marvel_original_animator_data_lifecycle.c" "$P/marvel_original_animator_play_request.c" "$Q/marvel_original_animator_query.c" "$S/marvel_original_animator_setters.c" "$T/marvel_original_animator_timeline.c" -lm -o /tmp/player-init-compose-test && /tmp/player-init-compose-test
    done
