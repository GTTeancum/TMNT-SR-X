# R96 native R95 source compile and actual STOPPED callback source

Exact R95 unchanged C compiled using recovered official pinned NXDK
compiler and SDK, -std=gnu11 -Wall -Wextra -Werror:
private object Intel i386 COFF, SHA256
d23e6448500928a6693d962dade5c6e5b56b363da72551335f4ac65716f6cb63.
Compile-only, no link or native guest. R95 source manifest
7c3bd5ddd3c60043f8bd18527e99696229a7beb807c21501b53b37a276ce391e.
R93 private metadata/audio qualification not restored or verified.
No soundtrack or other audio converted, reproduced, played or fetched.

Fresh exact original ParisEngine #20404 SoundEventInstance.EventCallback
source STOPPED:
- Construct actual FMOD EventInstance from callback handle (IL0x0f).
- Read actual userdata; original result failure returns 0; convert
  userdata to actual source global public event-list index.
- Actual AudioManager.Singleton.FMODSoundEvents, check index in range,
  actual existing instance or null, null returns 0.
- Callback type32 at0x52/55 leads to 0x64 source MessageSystem.Singleton,
  sender null, ID26, actual SoundMessageParam newly constructed, actual
  same source instance Name, false/false network at0x80.
- Callback type2048 at0x58 is original timeline marker path:
  typed callback marker struct, actual source marker name and position
  /1000, actual SoundName, then Msg27 false/false at0xe7.
- #20403 SoundEventInstance.Stop only native stop mode, no direct Msg26.
  #20394 Tick can call actual Stop but does not send Msg26 itself.
  #20395 Play emits source Msg25 before actual native Start; actual
  virtual OnPlay follows physical start, Game.exe #1389 actual Msg29
  only if valid retained source LocID (R94).

Consequently a physical native PCM DONE source buffer, generic elapsed
time, cutoff, guessed waveform end or caller-triggered menu hide is
NOT itself permission to dispatch Message26. Actual same source
event instance/index/generation and actual original equivalent
STOPPED callback occurrence must be authenticated by future native
source audio owner. Source typed Message26 transport and current
registered Prologue actual DialogBubble #19700 route remain missing.
The R95 exact matching source sound Hide is ready only as a source
leaf, not a native current source dispatch function. Source marker27
still unsupported. No enum-only or generic empty callback bypass.

Actual original Prologue Menu/Project/Cutscene must load actual
DialogBubbleHUD, DialogBubbleText, DialogBubblePortrait (#19835),
actual Reset #19836, actual menu/portrait/text/font renderer and
source parameter owners. Max current work does not provide Cutscene
UI; Mission actual Prologue Context root and original native source
registry/physical action provider are distinct ongoing dependencies.
Until these actual owners exist, R95 remains standalone optional
source-only and native compile verified; current MessageSystem root
and native runtime not modified. No guest, playback or user action.
