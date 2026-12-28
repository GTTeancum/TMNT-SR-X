# R196 — shared original Player action backbuffer access and pre-activation count methods

Exact original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original #9409/#9830 ActionBackBufferCount, #9648 IsBackBufferActive, #9650/#9651/#9652 Get/Set/IncrementBackBuffer, #9632 ClearMenuPauseBackBuffer. Source ActionBackBuffers enum TypeDef639 underlying Int32 confirmed. Independent generic retained Player array source ownership; no actual input/controller, actor, selected Player, gameplay or native activation. Jump R1 already owns #9649 base / #9982 Web ClearBackBuffer; Jump's separate #9646 ClearBackBuffers initializer is not duplicated.

- Original #9409 Player ActionBackBufferCount literal8, #9830 WebUsingPlayer literal10. Actual virtual source count resolver must qualify exact original resolved method, never choose by hero name or default unknown class. No actual source array allocation; larger source Init stays external.
- #9648 reads actual _actionBackBuffers[action] and source positive test (zero/negative/unordered NaN false). Positive with clearRequested true independently obtains fresh same actual retained array and directly writes slot0. No virtual ClearBackBuffer invocation, so Web extra slot9 is not cleared by this direct consume. Same retained actual array field identity required across this field-only source occurrence, mismatched array fails, no guessed replacement.
- #9650 direct actual array slot getter, #9651 direct actual slot write, #9652 one actual array read then byref element-address read/float plus supplied increment/same byref element write. Same actual array/index retained; no fresh array lookup or clamp in Increment. Invalid source index is provider failure, not ignored. Genuine scalar unusual values propagate.
- #9632 original virtual ClearBackBuffer(ActionBackBuffers.MenuPause=6). Actual class-resolved original clear body callback must choose qualified R1 base #9649 or Web #9982; invoke unchanged actual helper. Original Web #9982 calls base for actual index then only index3 clears slot9. Existing R1 source helper reused directly, no duplicate source clear.

Standalone C/H uses Jump R1 actual MOOriginalClearOps retained array getter/write and source clear bodies; new actual read_float_cell callback for same retained array/index. Source method proof required on same actual opaque Player. Includes unchanged R1 header SHA256 00845cde2be31411ae666285ba3251215aad31d8a8c60c6b42cfc827e2fb950a Git 5559bc6abe9180eab83662ec904e42f8fa3c43b8; links unchanged R1 C SHA256 0bcccbd0c635332710c9ff803f39ec2ea502b5157f8e40b3b24ec92917746f59 Git 5acb32f6a802b3b4f823b1bfba3a10ef07f1b136. Separate #9646 owner can share same ClearOps; no held startup or source root activation. C false means unavailable/failed genuine callback, not valid inactive/no-op or permission to retry.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **25/25 O0 and O2**. Host fixture exact base/Web count and unknown resolver, positive/non-consuming/consuming source direct slot clears, wrong retained array, zero/negative/NaN, every reached consume callback failure, source signed scalar access/increment and same retained slot, direct original R1 menu clear dispatch both classes and separate existing Web slot3→slot9 proof. Opaque local array/actor tokens and scalar trace, not actual actor/input/selection. No original executable execution, native/guest/root/held.

Reproduce:

    J=../../jump/recovery-r1-shared-original-statejump-ctor
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$J" \
        marvel_original_player_backbuffer_access.c test_player_backbuffer_access.c "$J/marvel_original_player_jump_ctor.c" -lm \
        -o /tmp/player-backbuffer-access-test && /tmp/player-backbuffer-access-test
    done
