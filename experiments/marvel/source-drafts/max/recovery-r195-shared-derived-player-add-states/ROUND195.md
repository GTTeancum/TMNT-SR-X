# R195 — shared original derived Player.AddStates source bodies

Exact original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original actual class source overrides, no per-hero flattened arrays, no selected Player, no actual registrations/activation.

- #9970 WebUsingPlayer actual nonvirtual Player.AddStates #9582, then four source method registrations #9997 direct, #9993 direct, #9995 direct, #9996 virtual. Distinct #10003 Venom and #10024 Spiderman each call actual #9970 shared base then their own single direct #10012 or #10029 append. No duplicated base/Web registration or inferred rope/hero behavior.
- #9131 BlackPanther calls Player then direct #9138; #9183 CosmicGhostRider calls Player directly (not WebUsingPlayer) then direct #9206/#9207/#9208/#9201/#9203 in that exact original order. #9221 Phoenix then direct #9235; #9273 SilverSurfer then direct #9280/#9283; #9316 PhylaVell then virtual #9326/#9327; #9345 RocketRacoon literal call Player only, no appended state; #9373 CaptainAmerica then direct #9394; #10050 Wolverine then virtual #10061/#10059 then direct #10063. These are separate actual original source methods and MethodDef operands, not authored roster dispatch.
- Each exact method requires actual source class/body proof, invokes explicit original nonvirtual parent, then uses same shared source single registration helper. Optional exact patch exports/refactors R194 single occurrence helper without changing existing #9582 41 method list or callback chronology; R194 frozen original not modified. Each registration retains actual _fsm read, true virtual resolution only for original ldvirtftn, actual State newobj delegate target same retained Player, same actual FSM visit and original R192 #9753 collection Add. No guessed derived implementation or actual state invocation. Actual provider must bind resolved class/method/receiver.
- Original R160-era flattened per-native-hero diagnostic table is evidence only, not used as executable registration. Original selected #9596 remains separate untouched. No current-state initialization, list clearing, duplicate suppression or other source work inserted.

Apply exact shared-register-state.opt-in.patch to a fresh copy of R194 C/H. Tested patch -p1 --fuzz=0, 2/2 hunks exact/no offsets. Result C SHA256 99655d5b57ac72caa5ed517d473af6dd1ea743e1097b9a8427ea02f6452e6f0c, Git blob 14427f94c13d8f86f4f5255a0e06cf687b857011; H SHA256 7be9d7355b2a9222f74a503e3d6bbbf9ddc1a5ddf4f3ffea19b166d64621fdac, Git blob 460bab0ca1863b38166a14492d4cad140014577f. Actual R194 base fixture rerun unchanged **277/277 O0 and O2** with exact patched source. Derived fixture **318/318 O0 and O2**, links exact patched R194 and unchanged R192 C. Tests all 11 original derived source chains, distinct Web parent, distinct CosmicGhostRider direct Player parent, actual per-method virtual/direct append ordering, true inherited virtual resolution callback for known original Spiderman SwingingKick #10030 source token, unresolved virtual/wrong retained FSM failure, failure at every reached whole Spiderman registration callback. Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan. Opaque refs/trace only, not actual Player/FSM/delegates or registrations. No native/guest/root/held, original assembly not executed.

Reproduce from this folder with R194 copy patched at exact repository-relative path:

    BASE=/tmp/r195-exact/experiments/marvel/source-drafts/max/recovery-r194-shared-player-add-states
    mkdir -p "$BASE"
    cp ../recovery-r194-shared-player-add-states/*.c ../recovery-r194-shared-player-add-states/*.h "$BASE/"
    patch -d /tmp/r195-exact -p1 --fuzz=0 --batch < shared-register-state.opt-in.patch
    T=../recovery-r192-shared-fsm-state-requests; F=../recovery-r191-shared-actor-fsm-constructor
    C=../recovery-r186-shared-animation-constructors; B=../recovery-r190-shared-actor2d-lifecycle
    G=../recovery-r189-shared-game-object-lifecycle; O=../recovery-r188-shared-animated-object-reset
    A=../recovery-r185-shared-animated-object-init; R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init; L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request; Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters; I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$BASE" -I "$T" -I "$F" -I "$C" -I "$B" -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_derived_player_add_states.c test_derived_player_add_states.c \
        "$BASE/marvel_original_player_add_states.c" "$T/marvel_original_fsm_state_requests.c" \
        -o /tmp/derived-add-states-test && /tmp/derived-add-states-test
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$BASE" -I "$T" -I "$F" -I "$C" -I "$B" -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        "$BASE/marvel_original_player_add_states.c" "$BASE/test_player_add_states.c" "$T/marvel_original_fsm_state_requests.c" \
        -o /tmp/base-add-states-test && /tmp/base-add-states-test
    done
