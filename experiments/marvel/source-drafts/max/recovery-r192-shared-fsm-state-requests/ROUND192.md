# R192 — shared original FSM state registration, query and logical request source methods

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9753 AddState, #9754 IsInState, #9743 HasState, #9741 IsChanging, #9756 GetStateName, #9744/#9745/#9746 Current/Next/PreviousStateName, #9757 SetState, #9758 ChangeState. Generic original FSM, not selected Player or authored state list. Actual Byte argument and fields verified by original metadata, StateStep enum TypeDef2233 Int32 underlying. No actual state dispatch/activation, actor, initialization, input, collision, playback, native or held work.

- #9753 direct actual retained _states collection Add(supplied State delegate), no arbitrary ID/name/index assignment, no duplicate/null rejection added. #9754 actual current byte equals requested. #9743 current!=255, #9741 next!=255. No derived interpretation.
- #9756 actual input255 directly original managed string literal None; else actual retained list Count, >= returns original Invalid literal; valid fresh list indexed actual delegate, actual Delegate.Method then MemberInfo.Name. Null delegate is failed source access, no guessed display name. #9744/45/46 first actual respective byte getter then exact #9756 body.
- #9757 SetState direct PreviousState=255 then CurrentState=request, actual retained list Count (negative check unreachable for Byte); valid request fresh list and current field, actual source delegate Invoke(StateStep.Constructor=0,dt0). Invalid request still stores current and sets HasChanged=true without delegate invocation. No NextState write. No actual state effects invoked in this draft.
- #9758 ChangeState actual Count first, invalid returns normally with no writes. Valid writes NextState=request, original reads current field for redundant negative test (Byte), then fresh current vs fresh Count. If valid old state, fresh list and actual current delegate Invoke(StateStep.Destructor=4,dt0). Original next reads actual current field *after* that callback to PreviousState (not cached old), then CurrentState=request, fresh actual list/current delegate Invoke(Constructor=0,dt0), HasChanged=true, NextState=255. Same-state request still invokes both. Source 255 special name/boolean queries do not imply generic transition guard: if actual Count>255, original ChangeState(255) still executes. No new guard or source state chosen.

Standalone C/H reuses exact R191 FSM common field/collection callback contract and actual object/source visit. Real same retained delegate, collection and source occurrence providers stay external; actual StateStep invocation callback is only source orchestration and must qualify actual original state delegate, no synthesized callback/dispatch or actual activation. C false means unavailable/failed source access or callback, possibly after earlier writes, not valid invalid-state return or permission to retry. Original Game.exe Player.SelectStartState #9596 remains separate existing selected source; no duplication.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **41/41 O0 and O2**. Fixture opaque retained collection/delegate references and source callbacks trace only: null/supplied registration, actual Byte query/sentinel, source names and invalid/missing delegate, valid/invalid SetState, true invalid ChangeState no-op, exact source Exit/Enter ordering, local callback mutation demonstrates fresh previous-state read, same state, sentinel and 256-entry list scope, every reached complete source request callback failure. No actual actor/FSM/registered states/dispatch/initialization/gameplay or native. Original DLL never executed.

Reproduce:

    F=../recovery-r191-shared-actor-fsm-constructor; C=../recovery-r186-shared-animation-constructors
    B=../recovery-r190-shared-actor2d-lifecycle; G=../recovery-r189-shared-game-object-lifecycle
    O=../recovery-r188-shared-animated-object-reset; A=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration; M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle; P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query; S=../recovery-r178-shared-animator-setters; I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$F" -I "$C" -I "$B" -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_fsm_state_requests.c test_fsm_state_requests.c -o /tmp/fsm-state-request-test && /tmp/fsm-state-request-test
    done
