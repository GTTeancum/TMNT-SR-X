# R72 – original title input and retained Main menu music source binding

Scope: exact original managed source call order and optional read-only source
AudioApp root binding for later MainMenu FSM entry/tick. No physical audio,
media, sampler, input, consent or renderer changes. No new guest or asset
conversion. V24 actual normal title terminal record SHA
bf146a5d25ce996b7bd46908a8bdc4212a38621de01d0e316b9331425a9ee82d
confirmed the R71 title stream evidence; actual loop wrap still not observed.

## Original calls from Game.exe

- MainMenu.StateTitleScreen #1869 entry: CurrentMusicName at IL 0x127,
  MenuSettings.PressAnyButtonMusic.ID then op_Inequality at 0x13b; only on
  inequality PlayMusic(name,true,true,1.0f) at 0x160. On an actual title
  edge with input enabled and non-None input type, RemoveAllPlayers at 0x27d,
  AddPlayer at 0x28a, Set_Controller at 0x2a5, real label alpha/Visible
  writes, FSM.ChangeState(2) at 0x311, then actual
  PlaySound(MenuSettings.PressAnyButtonSound,-1) at 0x326.
- MainMenu.StateWaitForSaveToValidateEULA #1875: require actual LocalHostPlayer
  and its Save.Ready at 0x4f AND actual SaveSystem.Ready at 0x5e. AcceptedEULA
  read at 0x77; if false actual source localized two-choice popup Show at
  0xeb with actual ConfirmEULA callback. No music replacement. Never set
  AcceptedEULA for a test. #1855 genuinely accepts on user callback enum32;
  refusal enum8 returns to title; other branch source exit.
- MainMenu.GotoMainMenu #1865 calls UpdateMenuNotifications then sets next
  state3 and actual FSM.ChangeState(0). StateFadeToSection #1868 source
  request fade out 0.5s, actual label flash, title/main parent visibility at
  true opaque fade, request fade in 0.5s, actual next FSM when faded in.
- MainMenu.StateMainMenu #1870 entry FIRST sets actual MultiDash.Visible=true
  at 0x32, reads CurrentMusicName and MainMenuMusic.ID (0x3c,0x46,0x4b),
  inequality 0x50, PlayMusic(name,true,true,1.0f) only if unequal at 0x72.
  Then actual selection visibility/focus/parent/cursor/previous-state reset,
  description/notifications/toggle. Tick repeats inequality 0xfa and
  PlayMusic only if unequal 0x11c.

Original ParisEngine AudioManagerBase.PlaySound #20295 SoundID.GetIndex,
negative return, otherwise virtual PlaySound(index, player); #20355 reads
actual _sfxEvents[index] and invokes Play. Existing AudioApp typed source
occurrence path supports the exact PressAnyButtonSound cue and existing
approved seven-record layered plan (three direct, four smart-random
alternatives; original event GUID d242f690-80e1-4d86-9dc7-168a4958011d,
timeline 145500). Actual title press SoundID/event not yet reached in guest;
no claim cue sounded. Existing global audio Message25 route must remain the
same actual registered MessageSystem and ordered actual receiver/context tail.

## Actual typed settings and read-only binding

Independent strict native source reader host UBSan checked the exact
authorized original typed MenuSettings after existing raw DEFLATE decode
(no new format work): PressAnyButtonMusic.ID and MainMenuMusic.ID BOTH equal
MUS/Menus/MainMenu byte-for-byte. PressAnyButtonSound.ID is
SFX/UI/PressAnyButton. One-byte truncated typed source rejected.
Thus after the retained V24 title event, genuine #1870 normally sees
equality: no PlayMusic/Message25/physical restart, no music replacement
callback. The old frontend flow fade_main unconditionally requests MainMenuMusic
at entry; do not preserve that false source occurrence in actual MainMenu FSM.
On a later genuine unequal current song state, retain the original retry and
fail closed until actual replacement source owners are implemented.

ParisEngine #20261 get_CurrentMusicName literally reads field 0x04002B8A;
#20262 stores that field. #20356 actual PlayMusic starts actual matching event,
stores requested name, stores current song, invokes UpdateMusicVolume.
#20357 clears actual song and logical CurrentMusicName after source Stop.
This is stored logical name, not IsPlaying, not physical source clock.

Optional two-file patch exports
marvel_original_product_audio_app_root_menu_music_matches(root,setting,&matches).
It checks the same actual selected source AudioApp root and existing source
lock, authenticated source typed setting, actual stable current song slot,
same catalog/music_ops, actual retained requested string, published source
category/event handle/name and source OnPlay completion. A genuine null
logical current song is mismatch; a retiring physical release is not
CurrentMusicName. No source pending occurrence claimed; no physical playing
query, sample advance, restart or mutation. Exact known MainMenu settings only.
Future actual MainMenu native service wrapper should call this at real source
entry and tick, before deciding whether to request music. No stock fallback
and no synthetic source callback. Current title→WaitSave requires no patch.

Exact V24 predecessor patch applied with --fuzz=0 (2 files byte identical)
and native NXDK i386 COFF compile PASS for changed root C with actual V24
native headers/feature flags. Host typed alias fixture UBSan PASS with
truncated negative. No live source getter/actual post-EULA Main guest
claim: neither EULA nor MainMenu section entered, no guest modification.
