# R207 — optional exact same-occurrence Player constructor source composition

Read-only original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original #9581 Player::.ctor 545B, source R204 [0000,00f4), R205 [00f4,01fc), original nonvirtual Character::.ctor #4989 call at 01fd (body 1025B, exact full end 0401 and Player return 0202), R206 [0202,0221). Optional source composition only. Actual complete Character constructor currently incomplete/unbound; no actual Player or Character construction, root/native/held, resources, FX/audio, input, state, network or gameplay.

- Direct unchanged R204/R205/R206 exact source bodies on same Player receiver and original source visit. Genuine external actual occurrence chain claim binds all adapter refs before work. R205 existing completed_prefix source gate retained, R206 existing completed_character_base gate retained. Actual independent genuine receipt required after each successfully returned direct segment; no locally written phase flags or inferred completion through bool alone.
- Original genuine full Character base #4989 nonvirtual call happens only after both pre-base fields phases return and actual receipts at 00f4 / 01fc. At original 01fd, require external complete source owner callback and precise actual child claim with same original allocation but distinct child source visit, tied to actual previous receipt. Missing owner stops here. Callback must run complete #4989, not partial field initializer or proxy; source return receipt must independently prove actual full #4989 completion, exact body end 0401, corresponding Player next offset 0202, same original Player and exact claimed child. No complete #4989 implementation here or manufactured receipt to substitute it.
- R206 then independently requalifies genuine complete parent receipt at same original Player visit; true direct body plus final real source receipt at 0221 required to publish final out receipt. No synthetic parent success, retry, rollback or jump to post-base. Source stopped earlier never exposes final completion.
- Pure structural chain checker requires actual original parent Player object/visit, chain, method, body occurrence, body end, Player continuation offset, predecessor, nonzero unique receipt distinct from entry; checks all previous links and rejects skipped/reordered/mismatched parent, short parent end, wrong parent receiver, same child visit as Player, wrong child method, reused receipt and wrong post-base continuation. Shape checks are not source completion proof; genuine freshness/actual source ownership must come from external source receipt authority. No arbitrary token is a valid live receipt by structure alone.
- Direct source bodies and existing genuine-required owners reused; no root binding. Source-only adapter, no real source allocation, actor, asset, HTTP/network, simulation, native or held path.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **30/30 O0 and O2**, directly links unchanged R204/R205/R206 and canonical R186 source. Pure algebraic structural/receipt tests only; actual composer tested on missing config, wrong lease and actual first prefix owner unavailable, no later callback and zero final receipt. No positive prefix/parent/whole-source fixture, no forged Character constructor return and no actual runtime proof. Original executable not executed.

Reproduce:
    set -e
    X=../recovery-r204-shared-player-constructor-prefix
    N=../recovery-r205-shared-player-constructor-fields-tail
    Y=../recovery-r206-shared-player-constructor-postbase
    F=../recovery-r200-shared-player-init-flash-definitions
    C=../recovery-r186-shared-animation-constructors
    O=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    D=../../character/recovery-shared-damage-state
    for OPT in 0 2; do
    cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$X" -I "$N" -I "$Y" -I "$F" -I "$C" -I "$O" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" -I "$D" marvel_original_player_constructor_composition.c test_player_constructor_composition.c "$X/marvel_original_player_constructor_prefix.c" "$N/marvel_original_player_constructor_fields_tail.c" "$Y/marvel_original_player_constructor_postbase.c" "$C/marvel_original_animation_constructors.c" -o /tmp/player-ctor-compose-test && /tmp/player-ctor-compose-test
    done
