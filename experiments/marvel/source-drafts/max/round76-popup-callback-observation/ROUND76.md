# R76: actual Popup callback source witness across all original EULA results

Original ParisEngine #9833 Popup.Accept: current popup, InputType<=1,
visible Selection and Items.Count2, actual callback selected row0→32,
other row→1 (0x50..62), then actual DequeueMessage0x7c and underlying
MenuAccept.Action.Reset0x9c. #9834 Popup.Cancel: current InputType1,
actual empty CancelSound request, visible Selection→callback 8 at0x4a,
then actual Dequeue0x65 and underlying MenuCancel.Action.Reset0x85.
Game.exe #1855 ConfirmEULA: 32 at0x0d→actual PlayerManager.GetSingleton,
LocalHost.Save.AcceptedEULA setter0x21 and GotoMainMenu0x27; 8 at0x2e→
delayTick=true0x33 then FSM.ChangeState(1)0x3f; other→actual source
ContextManager.Exit(1f,Black)0x54. Current support only the actual EULA
visible two-item scope and actual InputType1: no unsupported generic
Popup or fake null/other raw result.

This optional R76 retains a separate immutable raw callback witness from
the actual reached original Popup.Tick result, in addition to R75
strict prior-present Accept0 read-only evidence. Each of 32/1/8 must
match actual selected item, original actual raw source A/B action,
current native controller frame and same source/raw input observation,
same live modal/PlayerInfo/Save/context/receipt. Source result reader
requalifies exact same retained witness; synchronous nonaccept callback
reader additionally requires the same actual Popup.Tick phase and raw
source attachment/scan/frame. Original supported Cancel/Refuse callback
order and follow-up dequeue/action-reset remain unchanged; no fake state,
exit, sound or user choice. Read-only callback observation does not
itself call any original callback. R75 stricter completed prior presented
Accept0 proof remains independently required for legal candidate; R76
does not infer legal acceptance or implement the setter/GotoMainMenu,
nor write a save. The accepted writer gate remains unbound and result32
still pending/fail closed. Rearm after true existing nonaccept clears
the old callback witness before next actual source Show.

Exact no-fuzz3 private files after R75, byte-identical projection.
Actual NXDK i386 COFF PopupNative/PopupRuntime 2/2 PASS. Host UBSan pure
source observation function 4 positives / 29 negatives; no actual
native input, physical user action, Popup callback, legal acceptance,
write, or guest activation. Existing actual V33 passive untouched.
