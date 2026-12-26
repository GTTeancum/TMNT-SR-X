# R64 optional exact Main Story panel Focus clear native leaf
Source-only successor to R61/R62/R63 optional retained Main full section.
Not applied to V30; no full link, guest, user input, consent, Save write
or source Story transition.

Original ParisEngine #14006 GameMenu.set_Focus:
0x13 same existing/new object returns; otherwise existing virtual
IsMenuFocus(false) at0x24, store new _focusedObject at0x2b, if new
nonnull virtual IsMenuFocus(true) at0x3f, write _justSwitchedFocus=true
at0x46, InputActionManager.Singleton.GetActionSet("Menu").Reset at0x4b..5a.
Virtual SelectionMenuControl #15337 IsMenuFocus setter invokes base
#14052 actual field write, then previousSelection = actual Selection
#15383 at0xe, RefreshPositioning #15442 at0x15. Full methods scanned
actual ParisEngine and Game: neither GameSelectionMenuControl nor
Game dynamic SelectionItem subclasses override these setter methods.
Source SelectionItem.Position2D actual backing property #15300.

#15442 exact non-dropdown/no-scroll-art branch: local position =
-(BasePosition * Offset); actual MaxShownItems>0 else Items.Count;
each item gets current Position2D before Hidden test. Advance Offset
if not Hidden or original index < BasePosition. Source none of
ScrollArrowPath and ScrollArrowAnimationPath implies arrow size zero.
ArrowDown = shown*Offset + (ArrowOffset.X,-ArrowOffset.Y-height),
ArrowUp = ArrowOffset + (0,-height), real cursor source local pose =
(CursorOffset + SelectionMenuControl.Position2D) + actual selected
item.Position2D. Existing cursor source owner retains that exact pose.
Typed actual MainMenuSelection ordinal4 and StoryMenuSelection ordinal14:
both DropdownMode false; both ScrollArrowPath and ScrollArrowAnimationPath
empty; Offset(0,24); MaxShownItems6 and7, ArrowOffset(0,-5) and (70,-5),
CursorOffset(-106,-6) and (-66,-6), actual typed source key and actual
complete native source cursor lease. Verified actual V30 physical XISO
source by Asset R66 typed EOF38/479. No hardcoded authored values in
new native binding; pure source fixture uses authored known examples.

Native direct callback marvel_product_main_focus_native_clear
(ctx=actual retained NativeMainServices) only exact Source Slide.Enter
with same full postboot Main source and current fixed visit, same
retained actual control/tree/row and real source old focused selection
Main or Story. Old focus null returns without reset exactly. Otherwise
writes old IsMenuFocus false in actual control state mirrors, stores
previous selection, actual retained dynamic ordered item Position2D
writes, arrow/cursor pose, new Focus null, source justSwitchedFocus
true, real retained Menu ActionSet.Reset. Existing selected index,
current controller, current physical sample, Save and both HeroInfo
are not changed. No synthetic focus/selection result. Strict
unsupported types, missing retained owner, invalid selected/base/items
or real source mismatch fail closed.

Actual full Main source FSM must still supply source Enter/Exit/Tick
and exact GameMenu.Render #14037 clears justSwitchedFocus at 0x94 in its own
source opportunity, actual Focus=new counterpart for real section
enter, complete Main/Story selection item render and ActiveButtons
layout and source notification flags. This callback cannot authorize
a section action, consent or source handoff. Existing title-only
set_focus is untouched. Two opt-in source field header changes
and new source C/H separate payload, full future ABI consumers must
be rebuilt. No source activation.

Verification: exact 2-file no-fuzz patch dry-run V30 native source;
native i386 COFF4/4 new pure and binding units plus actual MenuContext
and Selection owner units; host pure source geometry 3+/8- UBSan
passed. Not a physical input/source control test.
