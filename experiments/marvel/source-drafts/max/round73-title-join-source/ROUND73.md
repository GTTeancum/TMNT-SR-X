# R73: source-only real Title singleton occurrences and first route capability

Original Game.exe #1869 StateTitleScreen:
0x256 InputManager singleton/SomeonePressedSomething(false,false,out uid)
0x25f; 0x266 DisableInput and 0x273 InputType11 gate; 0x278 real retained
PlayerManager.GetSingleton, 0x27d RemoveAllPlayers; 0x282 actual second
GetSingleton, 0x28a AddPlayer(actual type,uid,false); 0x2a5 MenuContext.Controller
setter; source label colors/Visible, 0x311 ChangeState2, 0x326 original
PlaySound(MenuSettings.PressAnyButtonSound,-1).

ParisEngine #12068 raw edge source A/B/X/Y/Start/Back; six desktop logical
pad indices, actual supported native 4 XID ports, no axis/dpad for false
second argument, no native keyboard input fabricated. Existing real raw
scan guard and R71 phase/read authority retained. #10329 RemoveAllPlayers
iterates backwards real Player list calling #10322 RemovePlayer; scoped
current retained normal Main has one initial logical or one prior physical
participant (no unsupported multi-participant source branch). #10322
actual list mutex, Message5 actual PlayerInfo before RequestSave=true,
MarkSaveUsed(false), Dispose and RemoveAt; #10324 sets SaveDisabled then
Used if same Save not shared by another actual participant. Existing source
remove/add implementation retains exact actual order, actual Save request
and source notifications. #13929 after source FSM.Tick runs ButtonDisplay.Tick,
actual GameMenu Controller setter and Tick; FSM.HasChanged takes final
ResetController branch (new participant source active set Menu); #14004
GameMenu.Controller setter is literal backing write.

This optional R73 supplies the two exact reached source singleton getter
visits, independently authenticated by explicit in-flight phase/ordinal,
current actual source raw press and exact old row/empty-list source state.
It cannot construct a new manager or authorize other getter sites. Root
callback adds only this exact in-flight source leaf. First nonrepeat route
must pass explicit independent read-only capability before original
RemoveAllPlayers; exact current old initial logical keyboard row, actual
same SaveGame/registry, original constructor/load complete, Used owner,
fresh unaccepted source state, no pending operations, then independent
root actual storage/writer/readiness and Message5/Add3 authority. This
is a scoped support capability, not a replacement for original runtime
WaitSave SaveBase.Ready and ContextManager.Ready. Existing repeat route
remains independent actual persisted unaccepted receipt. Absent capability
refuses before removing a real row. No root writer or actual join enabled.

Apply after R71 (round71-retained-title-input); root getter hunk is
independent of Mission R72 input-scope registration. The R73 first-route
callback must later be bound to actual High native port writer/SaveSystem
and MessageSystem prior-row proof from Mission's real source root:
bool owns_actual_first_title_route(void*,const MarvelProductNativeTitleInput*,
    const MarvelFrontendTitlePress*,const MarvelSourcePlayer*)
No actual button edge, user choice, legal acceptance, or persistence tested
or created. Current V33 passive root/guest unchanged.

Validation: exact V32 private predecessor + R71 then R73 three files no-fuzz
patch and byte-identical private projection; actual NXDK i386 COFF compile
native title input and root in no-input regression macro mode (2/2).
No link or guest for optional code. Existing root warnings unchanged.
