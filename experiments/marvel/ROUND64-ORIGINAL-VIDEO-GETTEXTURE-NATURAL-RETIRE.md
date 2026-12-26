# Exact original GetTexture natural media ownership retirement

Fresh actual original FNA.dll VideoPlayer.GetTexture MethodDef2450
natural completion tail, after true decoder EOS and actual audio pending
buffer count zero: source timer Stop/Reset, media-owned audioStream.Stop
at0x14d, Dispose at0x158, field null at0x15f, Theorafile.tf_reset at0x16f,
then nonlooped MediaState.Stopped at0x1a4. Original GetTexture returns the
final existing texture to the already-entered source Video.Render.
Original VideoPlayer.Stop MethodDef2452 checks current State, returns
immediately if already Stopped (0x1a); VideoContext.StateDone still calls
that original public Stop on the next actual fixed source Tick, before
Main context request. Thus true internal physical retirement differs from
later public source Stop occurrence.

R63 previously corrected original source state publication to genuine
final current render. This optional subsequent patch adds exact media
native physical retirement to that source boundary: after successful
actual final texture submission, and only with actual original context,
complete source verified PCM/video EOF, same physical channel/owner,
nonplaying actual native progress exactly full original frame count,
actual producer-DONE cursor full and no loop, clear the exact native
queue under the existing native lock and close its actual stream/file.
Release only the media-owned actual native voice and verify the shared
AudioManager endpoint still healthy and the channel no longer owned by
this actual source. No synthesized/replayed source audio.

Only then publish source MediaState.Stopped via existing R63 actual
GetTexture render. The `marvel_original_video_audio` owner retains the
original context and exact full source completed/output proof; do not
mark its later public Stop occurrence fulfilled. Following real original
StateDone.Stop still calls actual `reached_actual_stop` authority and
marks source stopped; native voice is already gone, no second native
retirement. Any started unclaimed source must prove genuine full natural
EOF and disposed native transport; otherwise fails closed. Original
native source Dispose later remains required. No fake source Stop, new
media playback, fabricated decoder reset/replay or frame/clock. Native
predecoded video frame file/hash retained until existing source Uninit
rather than claiming actual Theorafile codec internals.

No struct ABI change; one explicit internal source media function. Actual
source scope is qualified by existing live media/context owner and exact
current source render, not generic owner fallback. Actual no-fuzz applied
to the current Xbox co-builder R63 source; both native changed source C
modules fresh Intel i386 COFF PASS. No new native guest playback/result.
Parent specifically requested do not delay or mutate current V17 solely
for this pre-reached source correction; next candidate may select it as
appropriate after actual source progress. No media conversion or new
formats, no extra screenshot or native fixture.
