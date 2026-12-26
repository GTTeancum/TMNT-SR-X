# R70 optional original Main/Story dynamic Selection reset/tick source logic
Independent source-only successor to R64/R67/R69 optional full Main path.
Not applied to V32 sole native Main-only no-input regression. No real
user input, consent, save write, Story acceptance, hero selection or guest.

Original ParisEngine #15435 ResetSelection order: BasePosition=0 setter
(which always RefreshPositioning #15404), backing _selectedItem=0,
set_Selection(0), then HasChanged=false. Source #15384 set_Selection:
direction = requested-oldSelected, direction=+1 if abs(direction)>1
or zero; authored CanSelectionLoop=true wraps outside list. Set actual
selected backing; if not AllHiddenOrDisabled and actual row hidden or
disabled with AllowSelectingDisabled=false, recursively call setter
with current selected+direction. Source ShowSelection=true (typed
Main/Story), so no special hidden selection clamp. UpdateBasePosition
#15431 after each recursive call on unwind. Actual original
OffsetList=1 constructor #15327. Exact supported UpdateBasePosition:
count actual visible rows before selected at/after actual BasePosition;
if before<min(count,OffsetList) or before>=MaxShownItems-OffsetList,
scan forward visible rows by source remaining offset, then backward
visible rows up to MaxShownItems, set actual BasePosition; else if
selected<BasePosition+OffsetList backward scan visible rows and set;
otherwise no write. Source BasePosition setter always RefreshPositioning
even if unchanged. Source Ready field and CursorOffset.X from R67
retained actual source owner.

Original Game.exe #1870 StateMainMenu Enter only ResetSelection
when previous state0; #1871 Story Enter actual Continue.Disabled =
!HasStoryProgression then ResetSelection unless previous8. Actual
Main Story opening previous state9. Original fresh Continue disabled
and NewGame enabled means original internal reset/selection setter
may set source Story cursor1 via recursive skip. This is ordinary
source visual cursor, not physical acceptance, story selection by
the user, or a selected hero. Native callback accepts only exact
source actual Main/Story Enter reset occurrence with prior 0/9,
same actual full Main current source fixed/registry/typed owner
and actual independently accepted already persisted Save. No
current source accepted persistence available, thus fail closed.
Source GameInfo/Save disabled status read/writes remain real future
root source dependency, not inferred here.

Original #15418 SelectionMenuControl.Tick source order:
HasChanged=false, base children, Cursor and OffCursor.Tick, source
mouse branch (actual MenuAllowMouse=false), focused SelectedItem
disabled && !AllowSelectingDisabled && !AllHiddenOrDisabled ->
set_Selection(current+1). Then Tick every actual SelectionItem in
ordered source list, even hidden/disabled rows, actual source selected
comparison and no-mouse flag. #15316 SelectionItem.Tick literally
Changed=false. Game.exe #2264 NotificationSelectionItem.Tick calls
base then actual independent notification Animator2d.Tick(dt)
unconditionally (not only visible/HasNotification). New native
callback invokes only exact tail after genuine base+cursor visits
owned by existing native presenter source callback; no duplicate
ticks, no input poll or emitted accept/move sound. Actual source
Main notification row2 uses exact retained original constructor
Animator/receipt; original alternate Extras section not promoted.
Source actual native UI flow selected index mirror follows the
actual original source setter, not caller supplied choice.

New pure source plan records actual recursive selected backing writes
on descent and BasePosition writes on unwind. Native source owner
applies actual in-order writes and exact shared R67/R64 current
RefreshPositioning using mutable CursorOffset.X and real ordered
source items. Native root eventual caller must authenticate exact
source occurrence/actual disabled flags/real current source section
CB; no direct arbitrary selection route enabled. Explicit R70
optional source fields: OffsetList=1 source ctor, SelectionItem
Changed backing, shared actual RefreshPositioning leaf exported
under existing checked Focus/actual BasePosition source callers.
Other current bootstrap native source operations unchanged.

Verification: exact R67/R64 five-file no-fuzz dry-run; native NXDK
i386 COFF5/5 actual V32 headers plus optional source ABI; host
pure original source setter/reset/disabled/hidden/wrap arithmetic
7+/5- UBSan PASS, no source input. No full native link/guest or
actual legal acceptance/Story choice. Full root actual source
Main FSM, genuine absence/persistence and current source
notification flags, user input navigation still explicit pending.
