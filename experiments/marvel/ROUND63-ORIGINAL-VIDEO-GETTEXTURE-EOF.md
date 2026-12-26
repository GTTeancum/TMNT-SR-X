# Original VideoPlayer natural EOF source publication order

Fresh actual original managed source inspection after VM recovery:

- User's original FNA.dll `Microsoft.Xna.Framework.Media.VideoPlayer`
  `GetTexture` MethodDef2450, RVA109656. At entry actual State and video
  availability are tested. Actual current elapsed media frame and
  Theorafile.tf_readvideo feed `UpdateTexture` (0xb5–0xce); tf_eos at
  0xde, and if actual audioStream exists `DynamicSoundEffectInstance`
  PendingBufferCount==0 at0xf6 is ANDed with actual video EOS. Only
  when both are complete does the non-looped branch publish Stopped
  at0x1a4, then return the actual current texture. No elapsed-only
  inferred media completion.
- Original ParisEngine VideoContext.Render MethodDef19861 tests actual
  player State==Playing before GetTexture, then DrawTexture centered
  with min axis source scale and actual full source texture. The same
  entered branch still executes its ColorFadeFX.Render after GetTexture
  even if that GetTexture publishes Stopped. VideoContext.StatePlaying
  MethodDef19865 sees Stopped only on the next actual source fixed Tick,
  enters Done (MethodDef19867), calls Stop then typed Main context request.
- Current native decoder previously published `playing=false` in its
  source fixed Tick when physical PCM and genuine image file EOF were
  proved, before actual source GetTexture-equivalent render. That would
  skip the actual final render branch and let Done occur early. The user
  has not yet reached this original source Video path in normal native
  guest; this is independent source method-order correctness, not a
  fabricated reached guest failure.

This narrow optional C-only patch keeps actual native PCM/image completion
as pending source state. `clock.natural_end` is physical proof, while
`video.natural_end`/`video.playing` reflect source MediaState publication.
Each original decoder Tick still services the exact existing native PCM
and source image cursor, no synthetic clock, no skipped reads. At actual
current render with verified genuine final image, independently re-read
same native claimed physical voice current unit PCM progress, actual
playing=false, completed exact source frames, full native frame read/hash
and actual final displayed image. Only after successful actual final image
submission publish original source natural end/Stopped. BootSession now
uses actual pre-GetTexture source State for original same-call FadeFX
branch. Next original fixed Tick sees Stopped and runs existing Done/Stop
and Main request. No synthetic frame, clock, input, playback, source
consent, or earlier source EOF. Conservative if native backend EOF occurs
between fixed Tick and render: don't publish before exact native final
image/PCM proof obtained; do not assert original wall-clock/GPU parity.

No new ABI field or source asset format. Existing natural continuation
receipt remains compatible: `natural_end` now proves actual current
source render publication, not physical queue alone. Source Stage/context
owners unchanged. Source skip path remains genuine source input only.
Original user video WAV/frames remain independently owned and authorized.
No extra native guest fixture or screenshot detour.

Verification: exact no-fuzz after R56 original verified-source FILE
buffer; fresh native i386 COFF compile of both changed modules against
restored source SHA streaming, actual pinned native PCM/unit-clock/
release headers and R62 stream ABI. Actual Xbox co-builder staged same
opening Video C byte-identical to independent private projection and
BootSession draw hunk exact, with documented earlier direct deferred
Video source/Logo retire ordering retained. Not yet native link/guest.

## Related exact recovery integration

Original R62 finite Logo PCM stream/SFX native C modules freshly compiled
i386 COFF from exact restored patch chain. R45 source logo bridge C/H
reconstructed against actual co-builder source by applying only bridge
hunks of `original-boot-deferred-audio-source-prefix.opt-in.patch` then
only bridge hunks of `original-native-logo-audio-occurrence-receipt.opt-in.patch`,
no fuzz. Same current runtime header exact deferred config.audio_init and
signature hunks applied (direct runtime C already present; do not reapply).
Bridge fresh native COFF and actual direct Runtime C syntax PASS with
revised headers. Private source projection handed to Xbox; no source
behavior new beyond exact previously committed source patches.

Current normal-stage audit confirms byte-exact finite PCM C/H, scoped SFX
C, outer Tick C, opening Video C vs independent projection; FE C has
only prior actual menu-prefix and exclusive endpoint source changes,
BootSession C only prior actual deferred Video initialization and Logo
Uninit/content-retire owner changes. Mission separate exact Video
RegainFocus native same-owner forced-sampler API and source FadeState
ordinal mapping own their source changes; no duplicate patch.

Fresh original Game.exe MainMenu.StateTitleScreen MethodDef1869 entry
conditional CurrentMusicName != actual PressAnyButtonMusic.ID then
PlayMusic(ID,true,true,1.0f) at0x160. Real source raw input edge first
at0x25f and DisableInput, RemoveAllPlayers/AddPlayer, source menu sound
at0x326. No input or legal acceptance simulated. Original normal Main
music remains actual source request after natural Video transition only.

Additional fresh original FNA media producer RE: VideoPlayer.InitializeTheoraStream
MethodDef2457 discovers actual source audio channels/rate, constructs
DynamicSoundEffectInstance, adds actual BufferNeeded callback, then requests
up to four initial source buffers (stops if no new PendingBufferCount).
OnBufferRequest MethodDef2455 calls Theorafile.tf_readaudio with 8192 float
samples (4096 stereo frames for this user original soundtrack); submits only
positive actual source reads and removes callback only on nonpositive read
and actual tf_eos. DynamicSoundEffectInstance.Update MethodDef4571 is called
by actual FNA FrameworkDispatcher.Update MethodDef1550. This is not evidence
of a separate original custom producer thread. Current four×4096 native
video initial buffering is consistent with the original source-shaped
buffer extent. Do not preemptively retain the full 19MiB video soundtrack or
increase queue length based on unrelated Logo SFX starvation; actual next
source failure and physical memory budget would be required. R63 does not
change streaming buffer policy or sample progression.
