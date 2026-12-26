# R68 — original Video source producer order and bounded native reserve

Source-only candidate after actual V18 natural boot. Original user-provided
media bytes unchanged. No new format, reconstruction, whole-video/audio
preload, fake timing, fake EOF, or independent emulator run.

## Actual reached native gate

V18 terminal record SHA
76d528c353b5c416f8ae91610135d9afe40dd09be49154e2ff9d99e0755e7390:
all preload bits63, both original Logo cues complete physical
158391/158391 and 248000/248000, source registered Video2735 kind1,
loader100, old Logo retired, true direct custom source output frame2749
checksum1760705989/230400 native pixels. Actual Video image read/upload/
render counters 2/2/2; retained source expected5755 decoded images and
4787200 source PCM stereo frames. Previous successful source Video clock
17408 rendered /16384 completed. Actual failure at next original
Video.Tick, Paris context105, manager11, not original AudioManager.Tick.
Native PCM diagnostics phase3, current32768, completed_cursor32768,
8 submitted and 8 DONE, exhausted=false, physical playing=false.
This is exact bounded native Video queue starvation, not original
media EOF, missing video content, or the prior finite Logo failure.
V18 terminal physical available5606 pages (~21.9MiB), no texture OOM.
No full natural Video EOF/MainMenu reached. Strict root Video milestone
481 remained zero because prior evidence reader accepted only ordinary
logical target; Mission R53 separate actual custom receipt correction.

## Actual original managed producer boundary

Fresh same original FNA.dll source IL, MethodDef rows:
- VideoPlayer.InitializeTheoraStream #2457 constructs real dynamic audio
  source and subscribes BufferNeeded=OnBufferRequest, up to four initial
  reads; OnBufferRequest #2455 invokes tf_readaudio with8192 floats,
  stereo4096 source frames, submits positive actual count and unsubscribes
  only actual tf_eos on nonpositive read.
- DynamicSoundEffectInstance.Play #4563 calls actual Update then adds
  itself to FrameworkDispatcher.Streams under lock. Update #4571
  processes actual consumed buffers, then invokes BufferNeeded up to
  3-PendingBufferCount. FrameworkDispatcher.Update #1550 iterates actual
  Streams under lock and invokes each actual Update.
- Actual FNA Game.Update #1601 invokes FrameworkDispatcher.Update at0xa2.
  ParisEngine.Update #9619 calls base FNA Game.Update at0x0e before
  Paris.Tick. The existing native adapter services PCM only at fixed
  Video.Tick, leaving native callback queue under sustained CPU source
  decoder/hash/render load. No invented managed callback or callback count:
  this patch restores the actual outer source producer occurrence and adds
  bounded native platform jitter reserve/cooperative servicing.

## Candidate

Apply original-video-bounded-native-producer.opt-in.patch to exact V18
predecessor R62/R63/R64/R66/R67 and Mission original manager gate R52.
Nine paths, full native ABI rebuild needed (PCM stream pointer/extent;
dedicated custom Video draw producer callback). Mission independent R53
actual completed custom frame receipt can be applied without overlap.

Only exact original approved retained Video PCM source key/extent/
stereo48k/4787200 frames/SHA accepts the new dynamic reserve. Same
actual opened file independently SHA256/RIFF/EOF qualified as before.
Native four queue slots now group eight original 4096-frame source
reads per native physical immutable-until-DONE buffer (maximum32768
frames each, actual observed failed frontier). Preserve exact source
read granularity/order and real short final read; no padding or
resampling. New reserve exactly four*32768*4=524288 bytes maximum,
2.73 seconds physical lead; existing other SFX/music/loops retain
original 4096-frame native path. No whole 19,148,844-byte audio
preload. Native callback receives only actual source bytes and observes
its usual owned buffer DONE; no status forcing, queue restart or
artificially advancing source clock. Physical queue still fails closed
if exhausted before source EOF. Actual locked clear before reserve free
on true source Stop or R64 actual final GetTexture natural retirement.

Actual outer main thread authenticates current registered loaded Video
context, same source session/object/audio owner and physical claimed
channel, no source worker/handoff. FrameworkDispatcher producer service
before begin_draw_owner/ParisTick (original source order). No service
before actual Play, after actual media stream disposal, or while other
source context owns current. Native platform service during actual
Video read/hash before and after each source frame read; synchronous
dedicated R67 custom Video draw service before ETC decode, after decode,
and each16 actual raster rows. No separate producer worker or shared
state race. These are native physical refill opportunities only, not
new original source Tick/BufferNeeded/Play events; no wall-time or
media position alteration. Same actual source proof and channel claim
revalidated; renderer holds no native audio lock during service.
Actual source Video.Tick alone observes/publishes native physical cursor
and source EOF remains actual file hash/DONE/final GetTexture/Stop.
Unrelated native renderer/SFX paths unchanged.

## Verification

- Exact V18 nine-path patch --fuzz=0 private replay and byte comparison
  PASS, all5 changed C modules fresh pinned NXDK native i386 COFF PASS.
- Source-only verify_original_video_bounded_native_pcm.c host fixture:
  actual user-authorized private original Video WAV (no audio is emitted
  or written), actual recovered native ndsp_xbox.c queue/mixer test
  entry, actual PCM stream, SHA and RIFF reads. UBSan host all4,787,200
  stereo frames bit-exact against independently read real source bytes,
  147 ordered native DONE receipts, exactly512KiB reserve, fixture
  producer gaps65536 actual mixer frames (>V18 failed frontier),
  wrong owner/SHA rejected, deliberate actual queue drained before EOF
  still fails closed, released reserve and native channel. Physical
  host mixer fixture only, not original source game or Xemu success.
- Source-only verify_original_native_video_raster_service.c host fixture:
  actual recovered native renderer/textures with synthetic non-game
  ETC1 unit-test blocks. UBSan actual 230400 visible-clamp pixels,
  exactly25 bounded producer service visits on 640x360 custom frame
  (before/after ETC decode and every16 rows), wrong owner/malformed/
  duplicate/minification/null callback rejected; ordinary logical
  480x270 target unchanged; generic unsupported sampler still sticky.
  The fixture callback is explicitly a test receipt, not actual audio.
- Host PCM compile: gcc-compatible cc -std=gnu11 -O1 -g
  -ffp-contract=off -fsanitize=undefined -fno-sanitize-recover=all
  -ffunction-sections -fdata-sections, private projected experiments/
  marvel, source experiments/marvel, Xbox include/sound and actual
  stage include/source. Fixture includes actual recovered ndsp_xbox.c;
  link changed stream C, actual marvel_native_artifact_manifest.c,
  marvel_product_sha256.c, -Wl,--gc-sections -lm; pass private authorized
  Video WAV root as argument. No source audio data in Git.
- Host raster compile same flags as R67 with R68 patched render.c and
  scanline.inl, actual textures.c/lz11.c, include pinned SDK/lib debug
  glyph header and -DTMNX_MARVEL_ORIGINAL_FORCED_SAMPLER.

Actual V19 remains sole Xbox builder's test. No actual full Video
playback, natural EOF, MainMenu, legal consent or controllable gameplay
claim until native record.
