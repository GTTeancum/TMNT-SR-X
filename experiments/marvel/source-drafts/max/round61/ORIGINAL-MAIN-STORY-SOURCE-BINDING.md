# R61 optional original Main Story callback binding

Source-only successor to R58/R60 and Mission R67 final MainStorySwitch.
Separate from the active V28/V29 boot and Main-only regression. No new
native root or guest.

## Exact original methods

Independently checked original Game.exe #1849 MainMenu.Accept, #1852
HasStoryProgression, #1848 ShowProloguePrompt, #1856
ConfirmPrologueSelection, and ParisEngine #9826/#9827 Popup.Show overloads.
Original state4 Accept at 0x145 tests HasStoryProgression BEFORE actual
StorySelection getter. #1852 reads actual LocalHostPlayer.Save cast
Game Save, LastStoryStagePlayed, !String.IsNullOrEmpty, or false on
no host. Fresh-save branch calls ShowProloguePrompt before any selection
getter (both fresh rows share it). True progression obtains actual
StorySelection at 0x158, Continue row0 sets actual GameInfo GameMode0,
SwitchToContext actual MissionSelect type, 1f black false true, then
MenuSettings.MenuConfirmSound player -1. Existing progressed NewGame
overwrite-confirm branch remains deliberately unsupported.

Original #1848 reads actual Main ButtonDisplay.Origin, then Background,
sets Popup ButtonDisplay origin and background Point(0,2), Point(0,-1);
constructs actual LocID list mnuYes,mnuNo, actual localized mnuDoPrologue;
calls actual Popup.Show priority1, type0, input1, same current GameMenu
controller, ConfirmPrologueSelection callback, tickBase=false,
customPrompt=false. ParisEngine message-only #9826 delegates full #9827
with title="", playWarningSound=(type==1)=false, centeredText=false.
Only after Show returns original Main FSM.ChangeState(8). This is a
distinct ordinary source prompt, not EULA and not consent.

Original #1856 first actual GameInfo singleton writes GameMode0,
including on Cancel8. Result32 writes mode0 again and actual
StageList.GetStageDataByName("Prologue"), SwitchToStage(stage,true,false);
8 returns exact FSM.ChangeState(4); 1 clears actual CurrentStageData and
requests exact MissionSelect. Mission R67 owns those mutation/source
request branches. Never use cursor index as result, nor redirect Yes
to Stage01. Popup actual callback is BEFORE source Dequeue/Action.Reset
(#9833/34), and ContextManager.Popup.Tick is before current Main Tick.

## Binding and remaining actual source leaves

New marvel_product_main_story_source.[ch] direct combined preparation
binds same actual Mission R67 Switch owner with the complete exact ops
table, same real postboot Main/TitleInput/EULA source owners and High
StageSelectionStore. Full source postboot root only; explicit Main-only
mode rejected. No new source registry, Save, participant, hero or context.

The real source virtual Accept must call ...source_accept only at its
reached original Main context callback. It independently verifies the
current source Main registry/ticket/existing actual tree, typed focused
Story control owner, actual same fixed Paris.Context source visit, and
actual current physical controller frame and source action sample vs same
raw HID observation (no scan, no injection) with fresh actual A.
HasStoryProgression is one actual source Save getter in R67 progress
phase. It reads the same owned current LocalHost Save under its actual
SaveSystem mutex; existing AcceptedEULA must independently already be
true and SaveBase.Ready flags clear, then the mandatory genuine native
persisted-accepted Save authority must prove that exact row. This is not
an acceptance owner and cannot make the current unaccepted Save pass.
The later selected-row getter is only at the original true-progress
branch; actual typed selection owner and actual enabled/unhidden item
plus matching flow index are required.

On fresh progress=false, actual distinct Popup provider must implement
original #1848 request above and return its own real prepare receipt,
same actual global Popup queue. Source FSM8 is actual provider-mediated,
verified in both retained original MenuContext and Flow. On actual
Popup callback ...source_popup_callback requires same queued
non-EULA Popup/source receipt, actual selected item, preceding completed
same Main modal frame and real source exact fixed callback before current
Main Tick; source raw result32/1 must correspond to actual selected
index0/1 with fresh actual A, result8 requires real fresh B. Separate
provider owns actual Popup-native typed receipt and independently
qualifies actual notice, selected item and draw provenance. Current
global source EULA owner is checked inactive, never reused. The source
owner observation does not create a choice, publish raw input,
accept legal consent, or write Save data. ...finish_dequeue only after
actual source Popup removes actual queue item in same fixed Popup gate;
clears retained frontend projection, leaves real Action.Reset to
original Popup provider.

A real Continue source confirm callback after genuine request is
through same existing Flow source_audio one-shot occurrence and
actual AudioManager; narrow allowance only same actual accepted R67
request/ticket and prior Main remains current loading0 before worker.
Unsupported sound/provider remains fail-closed, no silent substitute.

original-main-story-confirm-source-audio.opt-in.patch adds
TMNX_MARVEL_PRODUCT_MAIN_STORY_SOURCE exact source confirm wrapper
and refuses the old fixture-style original product Main section poll
under that opt-in. A complete actual native MenuContext section FSM,
virtual action source dispatch and presenter must replace that old
route before enabling. No production activation. Mandatory concrete
root leaves still pending: exact actual Main.MenuContext.Accept gate,
real persisted accepted Save provider (current native writer rejects
accepted legal state), original distinct Prologue Popup retained
Show/typed layout/render/input/callback/Dequeue, source FSM state
transitions, exact StageList Prologue getter/switch and full Story
postboot root. No legal acceptance implementation or dispatch tests.

## Verification

- Direct exact source files plus 2-file Flow opt-in patch dry-run
  no-fuzz against cumulative R58 source and actual V28 native source.
- Genuine NXDK i386 COFF compile 2/2 actual MainStorySource and patched
  SourceFrontendFlow with exact original V28 headers, Mission R67 final
  source header and High StageStore header. No native link or guest.
- Original IL independently read from actual authorized Game.exe/
  ParisEngine.dll. No fake source input or Save/consent fixture.
