# Original native Audio.Tick physical queue receipt

V14 actually completed the first normal source Logo Context and drew the
first authored logo; source-reached Play and Stop on Tribute source index5
both dispatched, actual 158391/158391 unit PCM frames (30 observations).
Second authored Dotemu source index2 Play dispatched once, native last
observed 101376/248000 actual source frames (13 observations), no Stop yet.
Both are existing original authorized source PCM waves, not generated
sound. V14 terminal exact Paris phase14 Audio.Tick, source AudioApp failed,
prior Context/loader/derived operations all100. First natural EOF before
Stop can legitimately have release_completed=false; failure leaf unknown.
Queue capacity is four 4096-frame blocks (341.33ms at source48k), so
producer timing starvation is plausible, not yet established. Do not
claim native source underrun from an earlier successful cue observation.

This optional patch adds only native main-thread observation globals in four
original source C units. The actual source gate order and fail behavior
remain unchanged, including the actual single ndspChnIsPlaying predicate.
No different rendering, source cue, queue size, clock, worker, asset,
playback, synthesis, or SDK change. Link and expose as extern volatile
unsigned; native root requested record words560..574 (575 optional outer
actual timestep):

- 560 `marvel_audio_outer_diagnostic_phase`: 1 source owner/visit,2 active
  write,3 actual instances,4 endpoint read,5 frontend servicing,6 root
  bus,7 source reread,8 Studio visit,9 pending logo,10 release,11 pending
  music,12 music release,100 actual outer completed.
- 561 `marvel_audio_frontend_diagnostic_phase`: 1 owner,2 current music,
  3 retiring music,4 actual slot index query,5 retire,100 success.
- 562 `marvel_audio_frontend_diagnostic_slot`: actual slot index+1.
- 563 `marvel_audio_sfx_diagnostic_phase`: 1 owner,2 voice/gain,3 PCM
  update,4 PCM IsPlaying,5 actual progress,6 final native completion
  reconcile,20 genuine source release query,100 success.
- 564 `marvel_audio_pcm_diagnostic_phase`: 1 source/channel,2 actual DONE
  receipts,3 pre-refill native IsPlaying,4 producer loop,5 read/transform,
  6 actual queue submission,100 success.
- 565 `marvel_audio_pcm_diagnostic_is_playing`: 1 ownership,2 actual native
  playing result before source exhaustion validation,100 success.
- 566..572 `marvel_audio_pcm_diagnostic_{current,cursor,submitted,completed,
  exhausted,playing,channel}`: actual producer cursor, observed fully
  consumed cursor, submitted/completed serials, exhausted flag, actual
  playing flag (2 = not queried at start of update), actual native channel.
- 573 `marvel_audio_sfx_diagnostic_handle`: exact opaque source event handle.
- 574 `marvel_audio_sfx_diagnostic_release`: actual pending bit0, scheduled
  bit1, no guessed release completion.

When outer5/frontend4/SFX3/PCM3 and actual playing=0/exhausted=0, the
actual pre-refill native queue stopped before source range exhausted;
when outer5/frontend4/SFX4/native-isplaying2/playing0/exhausted0, actual
queue ran out at later native status read. If other stage, do not assume
underrun. A stale previous success receipt is not current source progress.

All four actual native C units applied no fuzz and passed native NXDK
header syntax against the same coherent V14 normal source. No standalone
native audio probe, visual detour, or protected asset committed. Actual
V15 normal root must provide independent reached failure/progress.
