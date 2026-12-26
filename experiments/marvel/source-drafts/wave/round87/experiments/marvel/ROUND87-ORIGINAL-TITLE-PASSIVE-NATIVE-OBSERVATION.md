# R87 — passive retained original title native output/DONE observation

Optional exact V32 predecessor patch (six paths, zero-fuzz dry-run). Adds
only read-only App, producer, and pinned PCM stream observation helpers.
No source Play/Stop/Audio.Tick, no additional device callback/queue update,
no output reconstruction, no allocation, and no game time changes.
No renderer/root/runner changes; sole Xbox builder may bind the helper
to a separately qualified actual sustained Main diagnostic.

Call from foreground source root after genuine completed retained Main
outer, not already holding AudioApp.physical_source_lock:
`MarvelOriginalTitleSnapshot x={0};`
`marvel_original_product_audio_app_title_snapshot(&a->audio_app,&x)`.
Root independently authenticates same real current Main object/id/ticket,
actual outer/renderer completed target and source no-input scope. App
checks actual source App owner prepared/handed_off/main_only/postboot_bound,
same Audio manager initialized, stable lock/producer/frontend/generation;
reads under actual same lock. Native producer helper requires exact current
title slot and pin, running actual native thread, no stop/join/pending
replacement, source generation and original title event/variant/lease/
endpoint. Native PCM helper rechecks exact pinned file/hash/range/loop/
reserve/borrower/native physical endpoint; reads current actual submitted
and already-consumed DONE counters and uses native device-lock
tmnxAudioReadUnitPCMProgress for actual unit PCM output and IsPlaying.
No service/update of a newly DONE block; observed DONE may lag callback
physical output, bounded by four actual32768-frame buffers. Exact
completed length relation is checked against authored source interval
and completed loop wraps. A physical output crossing alone is not a
DONE wrap receipt. Zero wrap is legitimate before elapsed source time.

Fields:
- x.generation, status, services, refills, joined, stop
- x.pcm.physical_frames, completed_source_frames, completed_wraps,
  submitted, completed, completed_cursor, current_cursor, channel, playing.

For lifetime proof require actual monotonic physical frames and DONE
progress, exact same source generation/slot/current Main, actual RUNNING
status2/channel2/playing true, no stop/join. For actual wrap require
completed_wraps>=1 and independently observed real completed-source
frames beyond first source interval2236235, not producer queued position
or elapsed wall time alone. Qualify root actual memory/target separately.
Keep success retained endpoint and worker; no fabricated termination.
Explicit actual teardown remains R82 stop under actual source lock,
join outside lock, existing queue clear/file release afterward.

Validation: actual V32 six-path patch zero-fuzz dry-run; private coherent
header projection and NXDK i386 COFF compile of three modified C units PASS.
Host UBSan/no recover logical native mixer fixture with real SDL worker
and original authorized title PCM: original 2,436,235 bit-exact sample
frames incl authored wrap, no foreground refill. Actual readonly
observation succeeds before and after wrap with real completed/DONE
and independent physical output counts; under same source lock repeated
observation does not mutate counts/cursors. Wrong epoch/hash/slot,
null output and joined producer observations rejected; prior existing
worker startup/live-join/stale owner/drained native queue negative and
four actual joins pass. No actual native guest or physical-device claim
for the host logical fixture. Root/Xbox sole actual candidate.
