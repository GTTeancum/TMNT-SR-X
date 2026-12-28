# R219 — original shared MenuContext logical constructor prefix

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. General original #13895 MenuContext::.ctor 220B, bounded [0000,0027), actual first three logical children and base Context constructor, before ContextManager/menu asset operations. Not a whole MenuContext ctor, no live menu, resource/texture/font/audio, renderer, input/save/network action, native/root/held or interrupted source lane.

- Original FSM newobj at 0001, directly exact R191 #9747 FSM ctor on separately reserved genuine child/occurrence, actual _fsm field publication only after original constructor success. No registered States or transition/tick/source activation.
- Original new SoundID default ctor #20431 at 000c and 0017, distinct actual source confirm and cancel SoundID children, direct verified Wave canonical typed SoundID entry #20431 → #9166 plus exact indexed/generic/default virtual ID source chain. No duplicated SoundID/collection source. Actual cross-owner bridge qualifies same logical numeric ref/representative lifetime and original typed source occurrence, distinct from parent, FSM and other SoundID, no numeric pointer cast. Publish exact corresponding ConfirmSound/CancelSound backing field after full child success. No actual audio resource or playback.
- Original nonvirtual Context::.ctor #19955 at 0022 on same actual derived MenuContext allocation. Source bridge qualifies actual same original allocation and actual distinct constructor occurrence in canonical Mission types, direct Mission R213 existing NetworkChannelID/Context composition. Original child NetworkChannelID default ctor #10905, actual source publication, Object ctor, fresh actual retained ID field, actual runtime GetType().Name of same derived receiver and exact virtual setter #10908 retained metadata; all in canonical prior owner unchanged. No synthesized type name, guessed channel identity or actual networking.
- Stops at 0027 before ContextManager.Singleton and potential typed GameMenu load, static transparent pixel, ButtonDisplay/assets and RenderTarget. No complete MenuContext ctor claim, no early MenuContext root/asset loading or interaction. Actual external typed allocation/identity/method providers still mandatory, C false unavailable or failed source callback, potentially partial original fields, no retry/rollback. Original DLL not executed.
- Direct canonical Mission R213 header and R191 source C; direct canonical Wave typed ID entry and exact existing indexed patch replay of prior R182 header/fixture, no duplicate code or prior edits. Source patch exact zero-fuzz 2 files reproduces patched H SHA256 4a921d53b19bfa20bb719d5fa16448eff4e41ae2ba6f08044cc1fe246aff7fb2.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **102/102 O0 and O2** with unchanged actual R191 C, Mission Context and Wave typed SoundID canonical headers inline, unrelated actor ctor code discarded by GC-sections. Exact source outer order, both actual canonical SoundID default metadata chains, canonical complete logical Context child order, every reached callback failure across outer/SoundID/Context owners, wrong context/FSM occurrence, duplicated SoundID and missing initial child provider. Frozen Mission opaque source test fixture reused; only unused renamed original main has narrowly scoped return-type suppression because ordinary function no longer receives implicit main return convention. All fixtures abstract source reference tokens and scalar traces: no actual Context, menu, FSM, channel, network, sound, assets or runtime proof.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    M=../../mission/round213-shared-original-context-network-id-composition
    F=../recovery-r191-shared-actor-fsm-constructor
    R=$(mktemp -d /tmp/menucontext-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R" "-I" "../../wave/recovery-shared-indexed-id-ctor-entry");for dir in ../recovery-* ../../mission/round*; do incs+=("-I" "$dir");done
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -ffunction-sections -fdata-sections "${incs[@]}" marvel_original_menucontext_constructor_prefix.c test_menucontext_constructor_prefix.c "$F/marvel_original_actor_fsm_constructor.c" -Wl,--gc-sections -o /tmp/menucontext-ctor-prefix-test && /tmp/menucontext-ctor-prefix-test
    done
