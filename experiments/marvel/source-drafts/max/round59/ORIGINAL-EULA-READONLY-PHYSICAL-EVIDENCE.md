# R59 optional physical modal observation (source-only)

This is an independent opt-in successor to Max R58's exact TitleInput,
PopupNative, PopupRuntime source. It does not modify the native application
root, postboot route, current V26 source stage, or the legal gate. A coherent
Main-only root remains Mission/Xbox's separate source task.

## Original source and deliberate authorization boundary

Re-read the original shipped Game.exe #1875
StateWaitForSaveToValidateEULA. Its 0x4f call is SaveBase.get_Ready;
0x5e ContextManager.get_Ready, 0x77 PlayerSave.get_AcceptedEULA. Original
ParisEngine #13374 SaveBase.Ready checks RequestLoad, RequestSave, RequestMerge
and RequestDelete; #13359 returns the actual AcceptedEULA backing field.
No inferred Loaded or SaveSystem Ready condition. R58 already owns the actual
ContextManager Fadestate == 0 read; no change here.

ParisEngine #9833 Popup.Accept reads current Popup; InputType <= 1 and
actual visible Selection with two items, gets actual callback and Selection,
chooses result 32 for selection zero, otherwise 1 (0x50--0x62), then
DequeueMessage (0x7c) and underlying MenuAccept Action.Reset (0x92--0x9c).
Game.exe #1855 ConfirmEULA explicitly dispatches result 32 to real
PlayerManager.LocalHostPlayer.Save.set_AcceptedEULA(true), then GotoMainMenu.
That setter and the result dispatch both remain absent here. A stored native
physical candidate is **not user legal authorization** and does not itself
authorize any consent, transition, or file write. No fixture or runner can
publish input through this interface.

R59 tightens only the future read-only candidate proof, beyond the original
ordinary source action. The retained modal presentation must have shown
actual Accept item zero and have been physically completed by the same Main
renderer before the actual later Popup.Tick. The actual native source
controller's latched source and raw samples are compared exactly to the
same actual HID observation used by the reached source action (including
native raw axes and physical low-15 button bits; virtual axis bits remain
separate). Fresh actual physical A edge; no held/swap/disconnected case.
Previously attached native source pad required for a legal candidate. The
hardware XID root port is 1..4 (separate from logical seat 0..3), compared
to its actual retained value, not assumed equal to the seat.

At the genuine synchronous Popup.Accept path only, a read-only evidence
record can retain the exact actual modal/prepare receipt, item, completed
frame, source player ID/join, real Save/controller/current Main, and
attachment/scan/source action provenance. At candidate read, requalify
the same actual queued popup, selected item, actual pending result 32,
Main.WaitSave owner, same actual live unselected local source player,
same previous frame and actual native attachment/instance. Under the
existing actual SaveSystem mutex, read the same native source Save's
current request flags and existing AcceptedEULA=false. No new input scan;
tmnxOriginalPadRead is only an observation. On a later actual nonaccept
rearm, clear old evidence. Missing stricter evidence leaves the original
pending unsupported result unchanged; no action is substituted.

This is still not a persistence provider, consent acceptance route,
interactive guest proof, or any authorization for self-triggered input.
Actual root owner, user input surface, explicit legal user action and
native accepted-save persistence remain separate missing capabilities.
R58 modal/source actions remain fail-closed, including unsupported original
audio events. The normal no-input V26 title does not use these APIs.

## Verification

- Six files no-fuzz dry-run against exact cumulative Max R58 source.
- Genuine NXDK i386 COFF compilation of all three changed C translation
  units (TitleInput, PopupNative, PopupRuntime) against coherent original
  source headers. No native link/guest; enlarged native C structs require
  complete consumer recompilation if ever selected.
- Host UBSan pure observation predicate fixture 2 positive consistency
  cases and 35 negatives (zero/mismatched identity, stale visit, wrong
  selected item, incomplete frame, sample/physical mismatch, held/B,
  changed attachment/seat/port, disconnected or swapped source action).
  This is arithmetic/consistency only; no native input publication,
  actual Popup invocation, acceptance setter, callback, or save writer.
