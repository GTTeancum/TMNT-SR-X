# R77 exact original GotoMainMenu/Fade-to-Section source evidence (read-only)

Game.exe #1865 GotoMainMenu: actual UpdateMenuNotifications0x2,
_nextState=3 at0x9, FSM.ChangeState(0)0x15. #1868 StateFadeToSection:
Enter 0x27..47 actual ContextManager.RequestFadeOut(.5,Color.Black,false),
then _localTimer=0. Tick 0x48..a3 only if actual TitleScreen.Visible &&
_nextState==3: float _localTimer += dt, convert timer to double, remainder
against exact IL double0.048 and compare against widened0.024000000208616257,
also float timer <0.23999999463558197, then actual PressStart.Visible.
First actual ContextManager.Fadestate getter0xa8; if 1 (opaque), Title
Visible=(next==1), MainMenuSelection.Parent.Visible=(next==3), actual
RequestFadeIn(.5)0xe7, return (no second getter). Else second actual
Fadestate getter0xf2; only if 0 actual FSM.ChangeState(next)0x106.
No extra source fadeInRequested latch. Actual state3 entry and tick
#1870 compare CurrentMusicName against typed MainMenuMusic.ID (PlayMusic
only on inequality), actual MultiDash.Visible, real selection focus,
parent visibility, CursorColor from source GameColors, ResetSelection
only PreviousState0, UpdateMainDescription, UpdateMenuNotifications,
ToggleMenuActions active mask33. Source Tick changes description only
when actual HasChanged. No unsupported menu/vault/achievement expansion.

R77 pure flash arithmetic is exact original source float/double and
visibility guard; host sample scan of 30,000 normal timer values found
no difference against legacy float approximation, so no false observed
runtime discrepancy. Actual boundary tests plus source guard and invalid
input checks passed. This does not write actual Main or Fader state.

Separate source read-only qualification for future original ordinary
WaitSave already-accepted branch and genuine subsequent state0 Tick.
It requires full original postboot source root (not Main-only), same
actual retained source Main context/ticket/generation and registered
actual fixed source dispatch, same actual local physical participant and
Save owner, no active EULA modal or source exit/worker. WaitSave branch
requires the actual R74 three getter/Ready accepted receipt from this
genuine source visit. Fade tick does not invent a raw input edge; it is
the original automatic source state. Both read the actual accepted bit,
Loaded, owner, and not-pending state under existing SaveSystem lock,
independent real persisted accepted row callback, then requalify actual
same root/row/visit. No current source accepted writer exists in this
scope; callback must fail closed until actual source persistence. R77
does not implement the result32 acceptance setter, modal callback
dispatch, write, source FSM transition, or root binding. Original
ConfirmEULA immediate source setter then GotoMainMenu remains distinct
and unimplemented, requiring explicit genuine user action. Actual
existing no-input and unaccepted title scope untouched.

Validation: two new C units native NXDK i386 COFF against exact
V32+R75/R76 headers; host UBSan pure source flash arithmetic and 30,000
timer cases PASS, no legal/user action, native root/guest or source
FSM invocation. Source-only optional prerequisite/reference for actual
Main section owner; no broad legacy route activation.
