# R63 optional retained source Main panel native leaf binding
Source-only successor to optional Max R61/R62 full Story source; V30
retained Main-only regression is unchanged. No guest, user input, legal
acceptance, Save write, Story selection or source FSM invocation.

Actual V30 physical original MainMenu strict typed 38/479, RightPanel
ordinal7 AnimatedObjectControl, source Panelbgr clip1 one frame,
frame rect(188,0,292,270), Scale1 and horizontal flip false; Fade
ordinal6 exact black rectangle alpha128, (0,0,480,270). Independent Asset
R66 current native XISO physical verification. Native owner uses actual
live retained source frame rect, not constants or padded art dimensions.

Original ParisEngine #16900 Reset: scale=1 at88..8e, HorizontalFlipped
false at93..9b, VerticalFlipped false at9e..a2, Rotation=0 at a1..a7,
and PlaySpeed=1. AnimatedObjectControl #15146 Reset restores actual
authored horizontal flip at1d..29, then animation/color/texture/palette.
Original #15116 .ctor creates actual Animator2d and Scale1; #16808
Animator ctor explicitly sets both flips false. Original #16915 GetCurrentFrameRect
gets actual current animation and frame then #16916 Frame.Rect and Frame.Pos
cast X/Y, then #16938 TransformBox passes source position, scale, rotation
and both flips. #12488 skips rotate/scale corners branch iff scale1
and rotation0, optional flip modifies X/Y only, and source position
adds integer X/Y. Thus actual original width equals retained source
frame rect width for this actual identity transform.

New exact opt-in two-file presenter source patch retains the explicit
original Animator.Reset rotation0 and vertical flip false with a source
reset marker. Future root callback marvel_product_main_panel_native_width
proves same live retained actual Main object/tree/presenter/RightPanel
reset visit, same actual source identity transform, actual current clip
and frame and retained source lease, exact genuine source section fixed
visit, full non-Main-only postboot. It returns actual native source rectW,
not constant 292. Unsupported transform/source is rejected.

Second direct actual callback marvel_product_main_panel_native_active_buttons
binds same retained Main source #1877 Enter after actual Focus=null and
same genuine fixed source scope, #1846 mask33 only. Original ParisEngine
#14611 setter writes _activeButtons then _layoutDirty=true, literal ret.
No layout refresh, input, or draw is synthesized here. Later actual
ButtonDisplay.Render must refresh dirty layout, draw actual icons/fonts
and actual held action visits. Use callback ctx = same NativeMainServices.

Full source Main section provider remains blocked, not activated.
Original ParisEngine #14006 GameMenu.Focus setter old!=new: old
virtual IsMenuFocus=false; store actual focused object; new virtual
IsMenuFocus=true; _justSwitchedFocus=true; Menu ActionSet.Reset.
Exact #15337 SelectionMenuControl.set_IsMenuFocus calls base then
copies current selection to _previousSelection and RefreshPositioning.
Current native menu_context_set_focus only assigns focus and is NOT
a sufficient source provider. Existing Popup ButtonDisplay layout/draw
is exact current Popup queue-specific; main active source mask path must
not pretend the Popup queue or call its owner. Current actual native
Main renderer draw_selection=draw_unsupported, main button_layout
and main_tick_tail reject nonzero ActiveButtons. Required complete
source action/FSM and source actual selection item geometry/positioning,
Focus/ActionSet reset, ButtonDisplay and mandatory notification read
remain explicit dependencies. No source consent/select or readiness
faked to reach them.

Verification: exact opt-in presenter patch no-fuzz dry-run on actual V30
native source. Native NXDK i386 COFF3/3 for actual patched presenter,
new direct leaves, and prior R62 panel owner; no full link/guest/source
action. Current V30 actual root source remains unchanged.
