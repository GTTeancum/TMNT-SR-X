# R52: original ContextManager current-subtype Tick gate after a source switch

Source-only correction for the **actual reached V17 failure**. Parent owns
publication and Xbox owns the sole native builder/runtime. No original
assembly, asset, native binary, private record, or media is in this draft.

## Actual V17 terminal

The actual native 576-word terminal record was
`f2a9741ac2319aeff50c5ce95f17482bf8ed5b4b71f22cf638229fbbfcad2a5f`.
It reached phase 26; original preload bits63 and all nine workers completed,
with the same attached PlayerManager. Real source Logo frame 1238 was
completed, checksum2147160773 over129600 pixels (index0). At failure all
three authored logos had been reached, both original finite native Logo
cues consumed exactly 158391/158391 and 248000/248000 source PCM frames,
and the third static logo's empty sound Play/Stop branches were reached.
This is not a missing media, queue underrun, or duplicate request failure.

Word299..310:
`[1199,0,0,0,1,356,354,296,2,2,1,1]`: current Logo1199,
loading_state0, worker0, pending1, third source Logo index2, native
Fader state2 (original source Covered1 per R47), original loader only
one entry/finish. Words546..559:
`[100,100,105,5,5,895,2,11,2,100,100,2,100,5]`.
Paris actual ContextManager.Tick visit5 frame895; manager diagnostic11
current registered subtype Tick; session failure. Actual pending source
Logo→Video request succeeded, but Video worker did not start. No Video
or MainMenu, user selection/legal acceptance or controllable gameplay.

## Independent original managed IL review

Both Mission and Max independently decoded the authorized original
ParisEngine.dll MethodDef #20065 (one-based). The decisive branch offsets
are interpreted as byte offsets, including decimal operands from dncil:

- 0x29b..29c reads actual `_loadingState`.
- 0x2a1 `brtrue.s 684` has target decimal684 = 0x2ac. Any nonzero
  loading state reaches the subsequent real `_shouldRenderLoading` gate.
- Only zero falls to the second read at 0x2a4, compares literal5 at
  0x2a9, and `bne.un.s 768` at 0x2aa branches to decimal768 = 0x300,
  skipping current subtype Tick.
- Therefore exact predicate is `state != 0` (the redundant second test
  cannot pass zero). It is **not** `state==0 || state==5`.

All the other source gates (actual popup, cheat/debug/freeze, current,
noneditor, worker, render-loading) retain their existing native behavior.
Source #20065 reads FadeStateChanged at0x1a5..1df, dispatching real
covered1 pending request before FadeFX.Tick at0x203. Original #16086
clears changed, then actually changes to Covered1 when timer expires.
Source #20093 string SwitchToContext writes StartFade/StopMusic, false
requestFadeOut, actual next context, loading state0. This is precisely
the state which excludes the prior subtype Tick during the request.

Game.exe LogoScreen.Tick #1832's source fade1 branch increments the
index then calls #1834 LoadNextLogo; source #1834 clears the texture,
returns when index >= actual list length, and otherwise loads a real
next logo. #1832 then invokes FadeIn (original #16092 StopFade writes
source revealing2 immediately for positive duration and noneditor).
There is no legitimate fourth static logo and no reason to invoke that
body once state0 source request gates it out. The original source
therefore does not need an invented final compatibility branch, source
readiness flag, early loader, duplicate-switch suppression, or fake
retirement. We correct the actual original manager predicate instead.

## Draft and verification

`original-context-tick-loading-state-source.opt-in.patch` changes one
source predicate and its explanatory comment, plus existing explicit
HOST fixture expectations/negative checks. No ABI changes. Apply from
the native egr-stage after the actual V17 recovered historical source
and R47 enum mapping (it is independent of Wave R66/67 custom renderer).

- Actual V17 source predecessor SHA256 manager
  `084a0d9967676192274d8bfe28c233ab4c8f85002b14d9817ba73c0793440638`.
  Corrected source SHA256
  `454b30f80bb4707ff869d52a1cba252a55b7ea3436c93acf2855fb135a5ca0b8`.
- Patch dry-run with zero fuzz PASS against actual recovered V17 stage.
- Fresh NXDK actual recovered native headers, native i386 COFF C compile
  PASS with implicit declaration and incompatible pointer warnings
  promoted to errors. Independent isolated test object only; Xbox
  integrates the patch in the next actual V18 builder.
- Existing `verify_source_boot_context_manager.c` host fixture now
  explicitly checks source nonzero state4 performs old/real subtype
  Tick during reveal, then clear-edge transition returns as source.
  Successful switch retains the same pending ticket, old state0
  excludes subtype Tick before and on cover-completion, and the next
  real manager visit dispatches that unchanged actual request once.
  Music remains exactly initial+source switch, no duplicate.
- `verify_source_context_loading_gate_host.py` ran the complete exact
  patched manager C and extracted actual native FadeFX functions, plus
  patched host fixture, under compiler UBSan PASS. This fixture's
  shared production ContextState/identity callbacks fail closed if
  invoked; actual source worker, frame, audio, user input, selected
  Story or native playback are NOT proved by it.
- No source subtype skip and no live-stage mutation by this lane.
  V18 still requires actual clean native link and real natural
  Logo→Video worker/retirement/source playback receipts.
