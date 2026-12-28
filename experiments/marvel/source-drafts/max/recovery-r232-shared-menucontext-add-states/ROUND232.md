# R232 — original shared MenuContext AddStates source registrations

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805 and Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Actual general **Engine #13926 MenuContext.AddStates is literal ret (1B)**; no registration or state changes. Six original Game.exe derived overrides directly call that nonvirtual base then perform distinct class source delegate registrations. Only logical shared source owner, no functional state callbacks invoked, no actual FSM initialization/state transition, no UI/menu interaction, input, legal action, network, native/root/held or interrupted lane.

Exact original nonvirtual ldftn target method rows in actual registration order (hex MethodDef rows, no authored data or guessed state IDs):
- #1840 MainMenu (237B), 10: 74c,74d,753,74e,74f,750,751,752,754,755.
- #1900 MissionSelect (76B), 3: 772,773,774.
- #1633 CharacterSelect (122B), 5: 677,678,679,67a,67b.
- #1966 MultiplayerDash (306B), 13: 7d4,7d5,7d6,7d7,7d9,7da,7db,7dc,7dd,7de,7e0,7df,7d8.
- #1810 HeroLab (53B), 2: 718,719.
- #2058 PlayerHUD (30B), 1: 811.

All original methods independently reread actual retained MenuContext._fsm, bind original same receiver State delegate via exact original nonvirtual ldftn (not ldvirtftn or guessed class resolution), newobj State delegate, call original Engine #9753 FSM.AddState. Genuine actual class/source method qualification and actual new delegate allocation/occurrence required; explicit exact source identity table is method-code data, not a menu-name/level-specific behavior substitute. Same shared registration loop handles the actual distinct source method order; original base literal ret called directly. Direct unchanged R192 shared #9753 source reads actual retained state list then adds exact delegate via source provider. No guessed state ordinal, state activation, duplicate authored records or invocation. Actual same FSM captured per original call/visit, no fabricated live FSM, distinct created delegate/source visits with actual provider. Other non-MenuContext owner AddStates bodies (e.g. CharacterSelectionPanel, ArcadeVotePanel, MainHUD) remain distinct; not flattened.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **228/228 O0 and O2**, links actual unchanged R192 C. Abstract fixture verifies all six exact distinct registrations and base ret, every reached source/delegate/FSM/list/Add callback failure location, original class source sequence, denied base, wrong retained FSM, duplicate delegate/visit and unknown override refusal. 34 total original delegate registrations across six class methods, no actual FSM/registration, current state changes, legal acceptance or input. Original DLL/EXE not executed, no native.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    P=../recovery-r192-shared-fsm-state-requests
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_add_states.c test_menucontext_add_states.c "$P/marvel_original_fsm_state_requests.c" -o /tmp/r232-test && /tmp/r232-test
    done
