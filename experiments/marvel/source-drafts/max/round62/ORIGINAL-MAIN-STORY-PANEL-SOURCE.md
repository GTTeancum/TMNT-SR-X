# R62 optional exact original Main Story panel slide source leaf

Independent source-only successor to R61 actual MainStorySource/Mission
R67. Not part of V29 or V30 retained Main-only regression, no native
root, user input, consent, Save write, Story selection or guest.
This is the actual Story right-panel portion of future complete
Main section FSM, not a claim full Main menu or complete presenter.

Original Game.exe #1849 state3 Main Story selected row0 invokes exact
#1843 ShowRightPanel(4,.3f), and #1850 state4 Cancel calls #1844
HideRightPanel and returns true; following source MenuContext.Cancel
sound handling remains its own original occurrence (not duplicated).
#1843 source exact order: actual Fade Black alpha0; next=4,
localTimer=.3; existing RightPanel Position2D=(actual resolutionX,0),
retain start X; actual UpdateMenuNotifications; hide ExtrasGroup,
OptionsGroup and StoryMenuGroup; reveal StoryMenuGroup; FSM.ChangeState9.
#1844 source next3, localTimer=.3, retain actual right-panel x,
FSM.ChangeState9. No synthetic selection or timed input.

Original #1877 StateSlideRightPanel enter: actual GameMenu.Focus=null,
RightPanel.Visible = next!=6 && previous!=6, ToggleMenuActions(true).
Original #1846 writes exact active button mask33 (or 0 on false). The
future root must own actual source Focus/ActiveButtons layout callbacks,
not fabricate layout. Tick: float localTimer -= dt; only closing
(next3) reads Animator2d.GetCurrentFrameRect(true).Width, opening
target0. Then float t = Clamp(1-localTimer/.3f,0,1). Source easing
enum2 and2 dispatches ParisEngine #12214/#12217/#12218/#12230 Sine:
(float)(Sin(double(t)*3.1415927410125732 - 1.5707963705062866)+1)/2f.
Interpolates in double using float eased amount, narrows to float. Sets
existing RightPanel.Position=(x,0,0), Fade Black alpha easing 0→.5 open
or .5→0 close; actual ColoredBoxControl runtime setter. Original condition
strict localTimer<0 (exact zero does NOT change state yet). Clamp remaining
to0 then actual FSM.ChangeState(next). Exit sets existing RightPanel
Visible iff next!=3 && next!=6. Existing state3/4 source enter callbacks
must run at actual FSM order; no synthetic state assignment.

Original #16915/#16916 GetCurrentFrameRect(true) delegates TransformBox
(#16938/#12488), actual frame width before texture trimming, including
source scale/rotation/flip. Strict host typed actual MainMenu EOF38/479:
RightPanel source ordinal7 AnimatedObjectControl, source
Animations/Menu/Panel/Panel, StartAnim Panelbgr, frame0, Scale1,
StartHorizontalFlipped=false, LeftRight=false. Fade actual ordinal6,
black alpha128, exact Dimensions0,0,480,270. Native V29 actual disc
readback Panel.anm v4 source set 3 clips/3 frames: Panelbgr clip1 single
frame source rect(188,0,292,270). This is source/native metadata, not
reached guest panel. New native owner doesn't hardcode width292; verifies
actual retained native original lease, actual source typed key/clip,
current real animator frame, scale1/flip=false, then actual independent
original transform-width provider (must prove actual remaining transform)
must equal that live frame's rectW. No padded sheet dimension fallback.

Source R61 successor exact authorization helpers retain same full
non-Main-only current ContextState/registry/visit and actual native
physical sample, exact actual already-persisted accepted source Save
authority, and actual source #1849 state3 focused Main selection row0
enabled visible mnuStory or actual #1850 state4 Cancel from same focused
Story owner. No control or action simulation. Source virtual action and
actual FSM Enter/Tick/Exit authority remain mandatory root callbacks.
The direct visual leaf uses existing native original Main tree, Menu
Context visibility/position and live actual ColoredBox/presenter; it
does not create duplicated menu or native animator. Root actual
source Focus/ButtonDisplay, notification flag read, frame transform,
actual original FSM change and actual real first Main section actor
still pending. Actual physical and consent routes remain blocked.

Original future section state audit: #1865 GotoMainMenu calls original
UpdateMenuNotifications, nextState3 then FSM0; #1868 actual enter
RequestFadeOut(.5,Black,false), title blink .048/.024 and timer<.24;
opaque original FadeState1 sets title/main group visible from next state,
RequestFadeIn(.5), only source FadeState0 changes FSM. #1870 Main state3
Enter actual MultiDash.Visible=true, conditional CurrentMusicName vs
MainMenuMusic.ID, selection.Visible=true/focus/parent visible/cursor color,
ResetSelection only previousState0, actual description+notifications
then ActiveButtons33. Tick conditional music inequality retry and
description on actual HasChanged. Exit ActiveButtons0, hide MultiDash
only nextState0, clear focus. #1871 Story state4 Enter ActiveButtons33,
actual Continue item Disabled=!HasStoryProgression, ResetSelection
unless prior state8 (return from Popup), focus, description; Tick on
HasChanged; Exit ActiveButtons0. #1876 state8 Enter focus null, mask0,
RefreshLayout, Exit RefreshLayout. #1847 description BG conditional actual
LocID.IsValid AND state3 or state4/5 respectively AND !actual DisableInput.
#1836 DisableInput source base/Debug HasFocus/state0/Popup.Visible/
MultiDash.HasFocus. These later concrete providers remain incomplete:
no generic synthetic section polling or fake acceptance activated.

Verification: new source C/H files plus exact 2-file R61 authorization
patch no-fuzz dry-run; native NXDK i386 COFF3/3 actual V29 source headers
and Mission R67 same owner; host original Sine/strict-timer arithmetic
6 positive/8 negative UBSan, no source actions. Independent actual
Main typed source host parser UBSan 38/479 and native Panel metadata
readback above. No native link/guest.
