# R74 optional real source WaitSave singleton visits and Popup.Show argument

Game.exe StateWaitForSaveToValidateEULA #1875 actual State.Tick:
0x27 PlayerManager.GetSingleton -> LocalHostPlayer; null -> FSM.ChangeState1
0x40 second actual PlayerManager.GetSingleton -> LocalHostPlayer.Save.Ready
0x54 false returns
0x59 ContextManager.GetSingleton.Ready (FadeState0, not SaveSystem.Ready)
0x63 false returns
0x68 third actual PlayerManager.GetSingleton -> LocalHostPlayer.Save.AcceptedEULA
0x7c accepted jumps GotoMainMenu; otherwise mnuAccept/mnuRefuse, original
eulaTitle/eulaMessage Popup.Show source. 0xcf..0xd5 uses actual GameMenu.Controller,
not merely MenuContext.Controller; original same retained physical source
controller must be independently proven.

R74 continues current original one-live-local physical joined source scope
only. Real Main source FSM2 fixed Tick and actual registered current
Main source, same live controller/frame/participant. Exact original
sequential singleton visits through existing R73 root getter authority,
separate WaitSave occurrence/phase/count (one source fixed, cannot replay),
actual source SaveReady lock and actual existing ContextReady callback.
First two visits before Ready, third only after both Readys. Null host or
disconnect still unsupported and fails closed; it is not inferred from a
missing native callback. Actual Popup.Show requires same fixed 3-visit proof,
same retained actual GameMenu.Controller and unaccepted source state, no
legal result or write. No actual input, EULA action, or new storage state.

Apply after R73. Exact private predecessor no-fuzz on three files, actual
NXDK native i386 COFF title input and EULA owner 2/2 PASS. No link/guest.
V33 passive actual candidate unchanged, no interactive root enabled.
