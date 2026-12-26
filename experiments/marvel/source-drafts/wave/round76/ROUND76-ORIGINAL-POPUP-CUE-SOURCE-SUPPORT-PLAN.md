# R76 – exact original three Popup cue owner/input support plan

Only actual already-identified source Popup occurrences from Max R56 and Wave
R75. Source evidence and read-only actual native file qualification;
no new asset decode, generated audio, playback, guest, legal acceptance or
independent format discovery. Existing title/music and PressAnyButton cue
unchanged. The three Popup cues are NOT supported for actual native playback
by the current V24 PCM package. No source action has reached these cues in
the actual guest.

## Source occurrence, source list identity and exact metadata

Original Game.exe MainMenu.StateWaitForSaveToValidateEULA #1875 creates
actual source EULA Popup arguments after genuine controller/save readiness.
Popup.Tick/Accept/Cancel source call order recovered R72/R75/Max R56, not
synthetic UI input. Original Popup.Cancel #9834 first attempts actual
CancelSound (MenuContext ctor #13895 empty SoundID; no original setter
callers), which resolves negative index and does not play. Original
MenuContext.Tick #13929 after true Cancel result checks empty then calls
MenuSettings.MenuExitSound. Confirm and move exact source occurrences
separately claimed at actual Max Popup native fixed source visit, not Main
flow audio serial or a fallback cue. Both network flags false; original
global Message25/29 owner remains unchanged.

Fresh strict authorized original typed MenuSettings, exact current approved
native MAUD/MAIO/MADP/MLY and existing SoundSettings checked by actual source
C readers under host UBSan; hashes pinned to actual V24 ProductAudio config.
Original current catalogue identifies three exact ordinary SFX rows, chance1
cooldown0, source raw flags0x1c41 (actual cache Oneshot true, 3D false,
Stream false), EventDescription timeline/length0 and exact global Pause
parameter slot. Native opaque handle is NOT original SFX category index.

| Setting | Exact original event | Original SFX index / opaque native handle | GUID |
|---|---|---|---|
| MenuMoveCursorSound | SFX/UI/CursorMove_Vertical | 1843 / 1588 | 2ae77aaa-edcd-4a5b-99a8-ffd9862ce7a5 |
| MenuConfirmSound | SFX/UI/Confirm | 1687 / 1584 | bcd3809c-6b7f-4ea5-9efd-cb3832d9e2a7 |
| MenuExitSound | SFX/UI/Exit | 1664 / 1590 | 2e70579a-f67b-4119-ace7-134c5a1dcea0 |

Actual current MAUD plan0 and MLY no plan for all three independently verified;
cannot use existing CharacterSelect/PressAnyButton merely because waveform
keys overlap. Exact original metadata graph reader reused (not new format):
all three source timelines empty, no locked/triggered timeline region,
sustain/transition/marker; direct event instruments or singleton playlist
owned below. No fake positive original event description duration.

## Exact source instruments and existing physical bytes

- Confirm: two simultaneous direct event-triggered instruments, exact
  SFX subsound1962 SFX_UI_Confirm waveform GUID
  ddaa965c-c71b-4397-87b3-de5d9c4681dd, instrument
  0ee41b78-30e2-4e82-8115-49e81cd32e4e pitch0; and subsound181
  SFX_UI_Beep waveform f34df308-d640-4df5-8ceb-b763ff61e602,
  instrument 6c8b06eb-8322-48f0-9638-f83db17df731 pitch−1 semitone.
  Both exact original PCM physical files ALREADY staged from prior approved
  source events. Native retained resident loader actual proof validated:
  1962 stereo 48000Hz 38400 frames extent153644
  SHA ab8db64e8dd23fcbe4879d33666d5dda09df1efd632c03c977f95153cc03b63d;
  181 mono 48000Hz 2400 frames extent4844
  SHA cf6f4b2bfa8006bc90897ca94d57369f1020b7bce2689584f8199a95daaa87b5.
  Existing MLY actual waveform GUID and exact WAV proof matched, native
  resident loader loaded/authenticated exact file, wrong SHA rejected.
  No native stream/voice/queue created in fixture. Both nonzero source
  sample ranges despite original EventDescription timeline length0.
- CursorMove_Vertical: two simultaneous direct event-triggered instruments,
  subsound1280 SFX_UI_CursorMoveVertical waveform
  44fa923d-865b-41e8-9623-04a92ae838fc, instrument
  8ccac469-68d0-4149-b101-672122378700, pitch0; existing beep181,
  instrument 67cdfc9a-9ad6-455c-9e3e-592079d8eb12 pitch+11 semitones.
  Exact 1280 PCM not staged in approved package. No substitution.
- Exit: one direct event-triggered source playlist
  4ac9f092-b382-4f97-b80d-673830a41530, raw play0 selection1,
  one exact authored weight100 member (no invented random additional
  variant) instrument 4b2500f5-93f0-4be4-b3e5-3596cc886a92,
  subsound174 SFX_UI_Back waveform 715e5908-9d40-4209-a08a-5e3b59b300a2,
  pitch0. Source required 174 PCM not staged. Existing source layer
  native direct 2/3 constraints do not qualify this singleton playlist.

Existing native layer owner can express simultaneous direct pair and actual
source semitone rate via 48000*2^(pitch/12), shared source resident proof
and atomic group start, actual physical completion; the current graph
reader/plan producer deliberately refuses the unresolved Pause layout/
routing automation. Do not silently discard it or use existing unrelated
sound plan. Existing queue starvation guard remains; no generic buffer or
proposed new queue size absent actual reached source evidence.

## Actual original Pause ownership / unresolved projection

Existing original parameter layout reader, exact raw property/curve/mapping
reader and actual source description owner: same global Pause GUID
ba4457fc-997e-42a9-875c-d71458e29d60, raw flags1 type0, Master/SFX bank mask5,
range0..1/default0/seek3. All three actual source event master volume
controllers use property index0/method2/type1, exact same known mapping
pairs (-42,-80),(-39,-60),(-36,-50),(-32,-40),(-27,-30),(-20,-20),(-10,-10),
(0,0),(10,10). Source curves and *unautomated* route sum:

| Event | Master stored base | Curve source points | Unautomated route total |
|---|---|---|---|
| Confirm | -10 | (0,-6.5),(1,-8.5) | -27 |
| CursorMove_Vertical | -8 | (0,-10),(0.9957627058029175,-14) | -25 |
| Exit | -12.5 | (0,-8),(0.9872881174087524,-11.5) | -29.5 |

Do not label these sums actual audible output: property method/mapping
application, inherited track/bus/effects, global current/seek and source
native physical scalar projection still need exact qualified owner.
Existing route has UI_Menus, UI, Master and original VCA strips (UI and
Master). Existing original source static pitch sum zero, separate authored
per-instrument semitone values above. No full proprietary Studio DSP claim.

Fresh original managed ldstr Pause token census only Game.exe MainHUD
ctor #1615 IL0x50 stores actual _audioPauseParam. Exact field readers:
MainHUD.Reset #1565 IL0x284 SetGlobalParameter(Pause,0), Uninit #1566
IL0x22 same; UpdateAudioPause #1568 IL0x32/0x3e PauseAllSounds/ResumeAllSounds,
IL0x58 SetGlobalParameter(Pause,actual Paused?1:0). Original first retained
Main EULA before actual Stage MainHUD and no prior Stage source, so actual
native source AudioManager.Init Pause backing default0 can be qualified
rather than invent assumed value. R77 narrow read guard separately validates
actual retaining source owner, exact descriptions and actual stored global
value0; no source writes/slew simulation. Actual source active Pause changes
after Stage fail closed unless proper original parameter timeline owner.

R77 also separately corrects future exact direct Confirm/Move source
zero-timeline after-start guard only with actual native started nonzero
sample group and actual Popup source claim; no fake source duration.

## Verification / next reached source boundary

verify_original_popup_audio_source_inputs.c native source C readers host
UBSan PASS exact current three catalog/identity/description/MLY rows and two
actual retained PCM file proofs; optional R77 source-only guard fixture PASS
zero default positive, nonzero Pause/wrong duration/GUID/unready negatives.
verify_original_popup_audio_source_graphs.py exact three original metadata
event graphs PASS using existing source readers, no PCM extraction.
No source audio generation, actual guest/voice/physical playback or source
format experiment. Supporting source patch cannot create missing PCM;
when actual source modal action is reached, stage exact authorized missing
174/1280 as applicable and source-qualified projection only, no generic
expansion. Confirm already has both physical samples, but remains blocked
by exact property projection qualification plus actual reached source owner.
