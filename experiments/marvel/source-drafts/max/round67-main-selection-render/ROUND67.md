# R67 optional exact original Main/Story dynamic SelectionMenu render leaves
Source-only future full normal Main section successor to R61..R66.
Not part of V31 or V32 actual Main-only no-input source regression.
No source action, consent, Save write, selected HeroInfo or extra guest.

Original ParisEngine #15439 SelectionMenuControl.Render:
0xd virtual UpdateCursorPosition, 0x13 base MenuObject.Render (actual
children), then source current cursor pose, RenderScrollArrows, scroll
thumb, source draw limit and base position, CursorDrawnOver conditional,
ordered visible original items, selected/Ready/Disabled/Focus conditions.
Game.exe #2198 GameSelectionMenuControl.UpdateCursorPosition first calls
base #15437, then actual visible cursor NinePatch selected-item zone and
authored paddings; modifies original mutable CursorOffset.X at0xfd.
Source #15380 SelectedItem null when no items/out of range/all hidden
or disabled; #15411 exact authored AllowSelectingDisabled=false check.
Source #15327 ctor literal Ready=true at0x8e; this is not app/gameplay
readiness. Actual typed Main and Story source controls show this ordinary
non-dropdown, non-individual, CursorDrawnOver=false, no scroll raw/
animation/thumb or offcursor source branch, actual original native
CursorNinePatch and independent native cursor Animator lease.
Earlier exact R40 optional source scheduler (existing source repository
original-main-selection-draw-order.opt-in.patch) supplies pre-child and
post-child callback order through same actual native presenter; no-fuzz
verified actual V31. R67 callbacks require this source scheduler.

Original #15074 TextSelectionItem.GetSelectionZone uses actual current
unselected/disabled source FontID, source string MeasureString(false),
integer width/height and baseline rectangle, source alignment 1 right
or2 center. Original SelectionItem ctor #15322 item Alignement CLR0,
no Main.Init override; typed control alignment actual Main1/Story2.
#15072 raw actual TextLocID.GetString, #15073 Case2 uppercase preserve
special codes. Original #15081 TextSelectionItem.Render: base literal ret,
real current source color/outline/shadow/font; actual no-mouse ordinary
single-line path, text offset0, actual current Item.Position2D + control
origin, actual shadow/text aligned. #13867 MenuHelper original retained
default style Groundhog, selected/unselected RGB247,211,7, disabled147,
black outlines, shadow offsets(0,1), Case2; #15111 TextSelectionStyle
ctor all three shadows black. Asset R69 independently verified actual
physical V31 FontList/English and all72 Groundhog native tile hashes:
mnuStory CAMPAIGN75, mnuArcade ARCADE56, mnuExtras VAULT46,
mnuOptions OPTIONS62, mnuHowToPlay HOW TO PLAY96, mnuExit EXIT29,
mnuContinue CONTINUE68, mnuNewGame NEW GAME73 (all actual baseline
and draw height13). No new art/font conversion. Actual original Main
six rows contains genuine hidden HowToPlay; render loop skips actual
hidden rows. Actual Story two rows; actual source disabled property
driven only by real source Main state (not inferred here). Current
supported English ordinary case path rejects unsupported non-ASCII
or markup rather than substitutes.

Direct actual Main native source callbacks:
marvel_product_main_selection_pre_children validates same full
non-Main-only retained current Main source object/tree/typed controls,
actual source target/frame, actual original source pre-child visit and
independent real accepted persisted Save authority (currently absent).
Applies base actual selected-item cursor-child visibility/position,
actual virtual GameSelectionControl NinePatch padding/rectangle and
actual mutable source CursorOffset.X. Same actual Cursor child and
actual raw native NinePatch owner, no duplicated visual tree.
marvel_product_main_selection_post_children verifies same pending actual
source control/frame, computes exact current cursor pose after base
children, source cursor drawn before ordered visible actual TextSelectionItems.
Native same real Groundhog font/current frame pins, source styles and
actual item positions, exact source alignment and source selected /
disabled gating; no selection change or input. Original #2265
NotificationSelectionItem.Render adds same independent source Animator
only when actual !Disabled && HasNotification, after text, actual
measure and alignment-adjusted x+5,y-10. Existing genuine notification
constructor receipts remain mandatory; original flags require separate
actual UpdateMenuNotifications source owner and read proof.

Source cursor/notification noarg Animator2d.Render #16919 passes actual
source priority argument0; new callback requires real renderer/native
conversion and same actual retained lease/Animator. Do not conflate
with incoming selection text depth. This physical source Animator draw
callback and actual source exact UpdateMenuNotifications flags still
mandatory root source dependencies, not stubbed. Full actual Main
section virtual actions/Focus=new/FSM and source GameMenu.Render #14037
clear JustSwitchedFocus after genuine tree traversal also remain.
Future root wrapper must bind these direct callbacks into exact R40
pre/post-child scheduler; current active title-only renderer remains
unchanged/new source not activated.

Exact three-file opt-in source patch after R64 adds actual constructor
Ready=true and initial authored mutable cursor X fields to source
Selection owner, and corrects R64 actual Focus RefreshPositioning
to consume mutable source CursorOffset.X from current actual source
owner after #2198, never restores typed X every focus visit. Later
full original ResetSelection must still implement actual mutable source
selection/base/hidden row logic, no legacy initial reset promotion.

Verification exact 3-file no-fuzz dry-run onto R64 predecessor and
COFF3/3 on actual V30 headers with optional R63..R65 source fields
(new actual render provider, source Selection owner, R64 source Focus
owner). R40 no-fuzz dry-run actual V31. Actual source metrics independently
verified host as above. No actual new native Main selection frame,
full link or extra guest. No source consent/write.
