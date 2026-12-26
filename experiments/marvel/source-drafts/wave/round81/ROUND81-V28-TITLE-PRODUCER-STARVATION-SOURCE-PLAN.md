# R81 – actual V28 title native queue exhausted, original async source plan

Actual V28 terminal record SHA256
013fdbdb9a7c431a03fb5aefc072e478bab04b355f5c93356c4ec209e4ee3b1d.
Actual normal original startup/Popup storage bind205/StageList and all
preload63, Audio.Init2790/100, H60 local all15/60/FSM2560/Rocket16.
Original visible Logo frame1460/2147160773/129600, full original Video
source5755 image reads/hash, 23 uploads/10 renders (not original full
presentation speed), exact physical original PCM4,787,200 source frames,
natural EOF/Stop and retirement all verified. Actual first physical Video
completed frame2967 checksum1760705989 230400 pixels.
Actual Main source registered current3016, kind2, source state4, no worker,
actual Main all source lifecycle markers100/100/100/120/102/388/6/100.
No qualifying completed Main frame, no Main-only handoff reached.
New actual failure outer Paris phase14 Audio.Tick/front-end stage2 current
music, PCM phase3. Actual record w560..575
[5,2,0,100,3,100,131072,131072,4,4,0,0,2,282,0,50].
Current source producer and completed cursor131072; all four submitted
32768-frame native blocks physically DONE, source unexhausted and native
IsPlaying false. No remaining queued PCM despite exact looping source;
actual physical 131072/48000 = 2.7307s of bounded lead drained. Source
diagnostic handle282 is stale scoped SFX marker and not cue attribution;
actual frontend stage2/channel2 and source R70 start prove title music.
The current actual failure is not bad original file, EOF, source volume,
overlay or postboot renderer. No successful title handoff claim.

## Original source occurrence and independently verified async semantics

R70 exact title cue source Game.exe MainMenu.StateTitleScreen #1869,
conditional CurrentMusicName vs actual typed PressAnyButtonMusic.ID,
PlayMusic(name,true,true,1.0f) IL0x160. Actual original
MUS/Menus/MainMenu, same stored event GUID/loop/PCM proof as R70.
Current native Play is genuinely called within real Main initialization
worker. Existing product source updates physical queue only at outer
Audio.Tick (after all fixed steps), apart from initial queue priming.
This leaves a real loader/CPU period without a physical producer.
V24/R70 previously passed; V28 proves reserve alone is not robust
under actual reached runtime scheduling. No inference that any one
particular new modal/provider callback itself consumed the lead.

Fresh original ParisEngine.dll AudioManager.InternalInitalize #20324:
IL0x68 ldc.i4.0, 0x69 stloc.1; 0x70 ldc.i4 512 (max channels),
0x75 ldloc.1 (zero Studio init flags), 0x76 ldc.i4.0 (zero core flags),
0x7c call #21777 FMOD.Studio.System.initialize with original pointer zero.
Original managed Field constant rows independently read:
FMOD.Studio.INITFLAGS.NORMAL=0, SYNCHRONOUS_UPDATE=4, LOAD_FROM_UPDATE=16;
FMOD.INITFLAGS.NORMAL=0, STREAM_FROM_UPDATE=1, MIX_FROM_UPDATE=2.
Thus actual original selects native independent stream/mix/Studio
thread processing, **not** source update-only stream processing.
Paris.Tick logical Audio.Tick remains original one per outer tick after
fixed steps. Original FNA FrameworkDispatcher.Update is dynamic
VideoPlayer buffer producer (R68 source evidence), not this FMOD title
stream; adding an outer prefix alone is not equivalent to asynchronous
source title producer when actual Main loader starts it during CPU work.

## Approved next source-only correction plan (not implemented)

Title-only native physical producer worker after actual same R70
PressAnyButtonMusic physical Play publication, exact same immutable
approved retained source file/epoch/catalog/event/current music slot,
actual channel2 and exact R70 4x32768 bounded reserve. No new preload
size, no whole-wave retention, no other music/SFX/video generic
behavior. Use existing actual AudioApp.physical_source_lock to serialize
all physical PCM source lease/read/buffer/status updates with actual
existing Play/Stop/outer Audio.Tick. Worker owns only physical service:
no logical Audio.Tick, PlayMusic/StopMusic, Message25/29, source volume
write, source clock or fade mutation. Actual hardware DONE/PLAYING/
QUEUED statuses and same exact PCM read order/refill only; never restart
underrun or report produced bytes as rendered. Real bounded producer
service cadence is an explicit platform scheduling adaptation, not an
invented original source management tick. Keep exact original loop wrap,
source request and actual source native release/teardown order.

Need careful worker lifetime and source authority: start while actual
source Play holds existing lock without waiting for worker to acquire
that lock; worker guarantees actual stable owner, epoch, exact title slot
and source lease, no retiring or source-stop state. Do not acquire native
renderer lock or hold it while waiting for physical source lock. On
actual source stop/replacement/retire signal cancellation under actual
source lock, prevent stale slot access; release lock before real SDL
thread join to avoid circular deadlock. A stop that no longer owns the
current original title stream cannot be serviced. Fail on real
unexpected underflow, wrong epoch/lease, stale channel, actual read or
worker creation failure. Owner lifetime must explicitly join producer
before source audio/endpoint teardown; production terminal/exit
has no inferred implicit teardown. No unbounded CPU spin. Actual native
physical audio callback still sole consumed-buffer completion.

Native/host source verification needed before build selection:
strict R70 source PCM loop wrap fixture exact hashes/frames; physical
buffer DONE producer/consumer fixture under real locks; delayed caller
 (>initial reserve) but ongoing explicit real worker physical queue
service; negative wrong event/epoch/current stream, duplicate producer,
stale stop, shutdown during active PCM and source worker failure; verify
start/stop/join/no reentry and bounded memory/thread stack and no source
clock writes. All native ABI consumers compile, source-only selected
candidate through Xbox sole normal guest only. No new test guest solely
to establish a screenshot or audio output, no new media conversion.
