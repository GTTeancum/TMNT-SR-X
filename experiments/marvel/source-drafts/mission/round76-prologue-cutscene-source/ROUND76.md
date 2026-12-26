# R76 distinct original Prologue CutsceneContext source/registration
Isolated source-only opt-in. No actual user input or selection, EULA,
Save mutation, Prologue source context creation, renderer or guest run.
Actual V33 strict/passive and separate future compile scope immutable.

Original ParisEngine TypeDef0xbe7 is
Paris.Engine.Cutscenes.CutsceneContext, assembly ParisEngine 1.0.0.0,
neutral culture/no public key. Source .ctor #19692 constructs actual
CutscenePlayer, HoldToSkip, DialogBubble, THEN base MenuContext(false,
"Menu\\Project\\Cutscene"). #19693 ClearColor is Color.Transparent.
#19694 original actual base.Init, dialog.Init(menu), player
NetworkHostSynched=false, first actual CutscenesToLoad path if nonempty,
StartOnReset=false, CanStartWithoutAuthority=true, actual player.Init
and HoldToSkip.Init. #19695 actual base Reset, dialog Reset, player
Reset, Active=true, static CutsceneIndex=0, Hold reset, _endCalled=false.
Original .cctor #19708 actual DefaultContext empty, new empty list,
index0, DisconnectOnStart=false, AllowAnyButtonToSkip=false, NextContext
empty, fadeOutMusicEnd=true; these are process static state and NOT
fabricated per-context. The new source adapter requires actual independent
retained statics owner and actual original one-entry Prologue route:
Intro and typed NextContext from the original reached StageList source.

#19699 actual base.Tick, dialog.Tick, if actual DisconnectOnStart clear
then Network.Disconnect(false), player.Tick, HoldToSkip.Tick. Check
IsDone first; only if false read Active. One actual Prologue path on
natural Done or inactive emits Message20 for same current entry if in
range, increments actual index, then actual End because no next entry
and NextContext nonempty. The separate HoldToSkip.Triggered branch
requires actual retained source input provider; never force skip.
#19702 End actual latch, AllowAnyButtonToSkip=false, Message20 for each
remaining list item (natural end index1 emits no duplicate), actual
optional delegate if present, actual host branch context message0 /
Packet14 reliable/recipient null, actual source NextContext switch
(duration1,Black,false,actual fadeOutMusicEnd). Original fallback if
NextContext empty goes DefaultContext; outside this exact nonempty
Prologue scope, not synthesized. #19703 player.Render then base
MenuContext.Render (transparent base; no forced black clear).
#19704 base RenderOverDrapes then actual ContextManager.Loading check;
HoldToSkip.Render only not loading. #19705 base.Uninit, player.Uninit,
actual Type.GetType(NextContext); if null or different from CutsceneContext,
new empty CutscenesToLoad and NextContext empty. Exact supported natural
Prologue route has actual distinct Stage type, so clear via actual source
callbacks after actual Uninit. Resource retirement remains actual
ContentManager owner, never fake release.

New C/H `marvel_product_prologue_cutscene_source` implements exact source
phase order for distinct one-entry Prologue; all actual source objects,
statics, callbacks for menu/dialog/player/hold, message, network, native
render and real NextStage capability mandatory. Requires actual exact
registered ContextInfo and loader/native phase proof. Source callback
providers still unbound; no dummy callbacks supplied or source execution.
Existing Stage01 illustration owner has fixed actual 6 casts/35 actions
and Stage01-specific path; this is not that owner or any substitute.

## Distinct registration source path
Opt-in `TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT` adds distinct appended
MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE, no changed existing kind values.
Actual full-native async frontend request may only take source Main→
this distinct context with fadeOutMusic=true, independently actual
owns_frontend_switch as existing source. Current Main-only explicitly
refuses before any request. ContextState accepts this distinct next
target; actual original source worker/ContextInfo phases remain unchanged.
Actual postboot registry may append this only as first real post-Main row
on exact original source loader, typed source AssemblyQualifiedName
from actual reached request and separate real owns_actual_prologue_request
proof from source provider (not path string alone). Main-only registry
rejects that callback. If first row is Prologue, future existing Mission/
Character/Illustration/Stage ordered path is explicitly refused;
no Stage01 substitution, no subsequent Prologue Stage route yet.
Existing default macro path remains exact old order and ABI.

## Exact next source requirement
R75 sole actual typed Prologue StageData lookup source ordinal15.
Fresh MethodSpec0x388 of StageList.SwitchToStage #10763 resolves
PlayerManager.GetUniquePlayerSaves<PlayerSave> #10306, **not**
all SaveSystem rows. Actual source ordered Players list; Save nonnull,
type match, identity Contains dedups, then actual Add. For supported
one-local Player this is same genuine accepted Save only, not all4.
Actual source order: if resetArcade=true enumerate Players.ResetArcade
(Yes passes false), each actual unique PlayerSave.SetLastStagePlayed,
SaveDisabled=false, RequestSave=true, then distinct GameInfo.Singleton
CurrentStageData setter (source prior Uninit), then actual CutscenesToLoad
one-entry array and NextContext typed Stage at reached nonempty Intro,
actual CutsceneContext request; actual IsPrologue -> RemoveLocalGuests
then Network.Disconnect(false) and return, no ordinary host Packet17.
This actual later Save/progress write and Stage/complete context owner
must be independently present before enabling any real Prologue switch;
current future physical branch is fresh initial source only, no accepted
Save writer or native real frontend. No source callback is replaced by
a guessed success or redirected into Stage01. Future Prologue Stage
needs separate actual StageData/room/PlayerInfo/renderer provider.

Verification: exact opt-in source patch built privately against actual
future V33 source headers, previous enum values unchanged. Pinned native
i386 COFF6/6 context/state/registry/loader/root/application + 1/1 new
CutsceneContext lifecycle unit. No full link, guest, user choice,
native asset conversion or source Prologue claim.
