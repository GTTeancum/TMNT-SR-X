# R75 – actual Popup source menu sound occurrence, no new waveform plans

Source-only optional Wave R72 successor + Max R56 genuine in-flight actual
Popup source claim. Same original typed AudioManager, current source
published event list, original global MessageSystem, existing PCM owner
and physical source lock. No source music changes, no new PCM, no synthetic
silence; no actual guest Popup input or consent.

Exact original Game/ParisEngine source:
- Popup.Cancel #9834 reads its CancelSound at IL0x25, calls PlaySound(-1)
  at0x2b before callback/dequeue. MenuContext ctor #13895 initializes
  CancelSound as new empty SoundID at0x28, getter #13907 reads backing field.
  Full original Game.exe/ParisEngine setter-call census no
  set_CancelSound callers. Actual empty SoundID GetIndex -1 is source
  no-op, not a played sample.
- Outer MenuContext.Tick #13929 calls actual virtual Cancel 0x35c; on true
  checks CancelSound.IsEmpty at0x369. Actual empty uses original
  MenuSettings.MenuExitSound PlaySound(-1) at0x380 after source nonaccept
  callback/dequeue; distinct from internal empty request.
- Original Selection/accept/move actual source event scopes are owned by
  Max R56 exact Popup source sequence and one-shot pending key/serial,
  including after actual nonaccept dequeue. No fake acceptance.

Actual strict typed authorized MenuSettings readback:
MenuMoveCursorSound=SFX/UI/CursorMove_Vertical;
MenuConfirmSound=SFX/UI/Confirm; MenuExitSound=SFX/UI/Exit.
These three are known original catalog rows, but current exact authorized
runtime package 20 source scalar plans and four layered plans do NOT
include these three PCM execution plans. Existing genuine title
PressAnyButtonSound SFX/UI/PressAnyButton remains existing supported
layered plan. No new conversions before actually reached source action.
Actual unsupported cue fails closed at unchanged source catalog/PCM plan
qualifier; do not report played/muted/succeeded.

Direct actual Max R56 source_menu_sound adapter calls
marvel_original_product_audio_app_root_popup_sound(audioRoot,popupNative,key).
App verifies same source root/global provider/actual message bus/actual
retained MainFlow and native popup owner, exact in-flight source key and
source global serial. Under existing physical source lock, actual frontend
menu cue consumes actual PopupNative.claim_sound exactly once; independent
source popup occurrence serial from MainFlow's source occurrence serial
(Popup Tick before or instead of real Main Tick). Only three exact original
settings accepted. No overwrite of logical title event, no new playback
path or generic cue authorization. Duplicate/foreign scope rejects.
Existing source before/after event/actual Message25/29 checks remain intact.

Exact Wave R72 root C/H + V24 app C/H predecessor patch --fuzz=0 and readback
4/4, native NXDK i386 COFF PASS 2/2 actual source C against coherent R73/R74
Mission R60/R61 and Max R56 actual headers. Whole original source typed
settings verified separately on host. No native Popup sound or movement
claim, no guest or private assets committed. Root can select source route
for actual future reached source after corresponding real PCM plan exists.
