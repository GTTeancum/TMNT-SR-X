# R208B — canonical shared DoubleTapTrackAction constructor/reset

**Supersedes unpushed R208 completely.** Do not back up or use the duplicate default InputActionID implementation in R208. This successor contains only actual Engine #11581 DoubleTapTrackAction ctor (52B) and #11582 Reset (23B), directly composing the Recovery canonical #11585/#11827 default ctor and #11836 virtual binding. Read-only ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805; Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. R204 Player ctor #9581 actual child call at 00c9, Jump Reset source can reuse #11582. No live input/controller/Steam API/action tick, actor, asset/native/root/held.

- #11581 writes _lastTrigger then _currentTrigger to Single.MaxValue, actual new InputActionID child separate source receiver/visit. Explicit cross-owner genuine identity qualification maps existing common MarvelOriginalAnimatedObjectCall and actual Recovery MarvelSourceScalarId opaque reference to same original allocation and exact #11585 source occurrence. No numeric-to-pointer cast, guessed source ID, second owner, or constructor body duplication. Direct canonical marvel_source_input_action_id_ctor actual #11585→#11827 including actual inherited default virtual ID binding, no named ctor or UpdateSteamInputHandle tail. Publish actual same _action ref only after full method returns, then actual Object ctor.
- Original fresh read of actual _action and canonical ref must equal same previously retained child; qualify actual same #11836 virtual source owner and directly invoke canonical marvel_source_scalar_id_virtual_set_id with supplied actual source String (nullable). This is a second genuine ID binding after default ctor's own inherited binding; no collapsed lookup, fake default or duplicate implementation. Existing canonical owner supplies all actual source manager/set/property dependencies; no real platform or input queried. Missing bridge or dependency stops before later source effect.
- #11582 reverse source field order (_currentTrigger then _lastTrigger), both Single.MaxValue, no replacement or read of retained action. No Tick/IsDoubleTapTriggered or input simulation. Actual root not bound.
- Canonical binding requires the already-existing exact recovery-shared-direction-id-binding/direction-id-binding-source.opt-in.patch applied to fresh copies of unchanged frozen base input ID binding C/H. No changes to any frozen Recovery source. Exact 2/2 zero-fuzz replay reproduces Recovery's canonical replay byte-for-byte. Patched C SHA256 f4c94a248eb2dba98160d9689f7af2f71b28b1b0a45543986378f4681d4186d5 Git 0f419277fdf187b78be8f5fe2fed29857b7a42ee; H SHA256 a243e67e585137b478ae36cfc7c56d31c0d3d89bc97387a3650528e20a223d93 Git 239483ce1cda4c4a99d23be3dda6f967c9d92516. Existing patch SHA256 e7e6e183d8c695e2b956627ab1fcf8cf2c643580d59f2855c9822333e8dbc05b. Not a new patch or workaround of any held operation, only ordinary already-verified shared source opt-in dependency.
- Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **73/73 O0 and O2**, directly links canonical actual #11585, #11827, #11836 and prior shared input lookup/lifecycles/scalar source. Reuses frozen canonical opaque provider fixture; only unused renamed original test main has narrowly scoped return-type suppression (renamed ordinary C function loses special main implicit return). Exact two canonical source ID bindings including nullable repair, actual tracker sequence, every reached tracker and canonical callback failure, wrong child/visit/identity/bridge and reset leaves action unchanged. Abstract local source refs and scalar trace only, no actual source input/actor/runtime proof. Original binaries not executed.

Reproduce:
    set -e
    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    A=../../assets/recovery-shared-input-action-id-constructors
    B=../../assets/recovery-shared-scalar-id-constructors
    C0=../../assets/recovery-shared-input-id-binding
    C=$(mktemp -d /tmp/doubletap-binding.XXXXXX)
    cp "$C0"/marvel_source_input_id_binding.[ch] "$C"/
    patch --batch --fuzz=0 -d "$C" -p1 < ../../assets/recovery-shared-direction-id-binding/direction-id-binding-source.opt-in.patch
    D=../../assets/recovery-shared-input-action-lookup
    E=../../assets/recovery-shared-controller-actionset-lifecycle
    F=../../assets/recovery-shared-input-repeat-lifecycle
    G=../../assets/recovery-shared-input-scalar-source
    H=../../assets/recovery-shared-input-direction-source
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$A" -I "$B" -I "$C" -I "$D" -I "$E" -I "$F" -I "$G" -I "$H" marvel_original_doubletap_constructor_reset.c test_doubletap_constructor_reset.c "$A/marvel_source_input_action_id_constructors.c" "$B/marvel_source_scalar_id_constructors.c" "$C/marvel_source_input_id_binding.c" "$D/marvel_source_input_action_lookup.c" "$E/marvel_source_controller_actionset_lifecycle.c" "$F/marvel_source_input_repeat_lifecycle.c" "$G/marvel_source_input_scalar.c" -lm -o /tmp/doubletap-canonical-test && /tmp/doubletap-canonical-test
    done
