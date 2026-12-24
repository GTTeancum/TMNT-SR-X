#ifndef MARVEL_ORIGINAL_AUDIO_SCOPED_MUSIC_H
#define MARVEL_ORIGINAL_AUDIO_SCOPED_MUSIC_H
#include "marvel_original_audio_scalar_mix.h"
#include "ndsp_xbox.h"
/* Native source event PCM/scalar evidence, NOT production FMOD engine
 * parity. Explicitly separate from MarvelOriginalAudioManager route gate.
 * Actual frontend context must have reached original PlayMusic, or a
 * separately declared source-loop boundary diagnostic must be selected. */
typedef struct {
    void*ctx;
    bool (*owns_exclusive_native_audio)(void*,uint64_t);
    bool (*observed_original_play_music)(void*,MarvelCookedBytes,bool loop,bool resume);
    bool (*read_actual_source_volumes)(void*,MarvelOriginalAudioVolumes*);
    /* Actual shared initialized source native backend + channel2 lease.
     * Mutually exclusive with isolated owns_exclusive_native_audio. Shared
     * close never tears down live source SFX or the physical endpoint. */
    bool (*owns_shared_native_audio)(void*,uint64_t,int channel);
    volatile uint32_t *diagnostic_stage,*pcm_diagnostic_stage;
    MarvelOriginalPcmFileLease* (*borrow_actual_music_file)(void*,const MarvelOriginalPcmProof*);
    bool (*owns_actual_music_file)(void*,const MarvelOriginalPcmFileLease*,const MarvelOriginalPcmProof*);
    /* Actual source ResetMusicMarker + Message25 before EventInstance.start,
     * and source OnPlay/CurrentMusicName/UpdateMusicVolume afterwards. */
    bool (*before_original_music_start)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes);
    bool (*after_original_music_start)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes,uint32_t);
} MarvelOriginalScopedMusicOps;
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    const MarvelOriginalAudioScalarMix *scalar;
    const MarvelOriginalScopedMusicOps *ops;
    MarvelOriginalAudioEvent event;
    MarvelOriginalAudioPlan plan;
    MarvelOriginalAudioVariant variant;
    MarvelOriginalPcmOps pcm_ops;
    MarvelOriginalPcmStream stream;
    MarvelOriginalAudioScalarProjection projection;
    TmnxAudioStats before;
    char requested_name[128];
    bool requested_loop; /* original _currentSongLoop, authored intrinsic timeline remains distinct */
    int channel;
    bool active,diagnostic_boundary,shared_backend,diagnostic_paused;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    bool source_release_pending,source_release_scheduled;
    TmnxSourcePCMRelease release;
#endif
} MarvelOriginalScopedMusic;
typedef struct {
    uint8_t event_guid[16];
    uint32_t physical_frames,source_loop_first,source_loop_end;
    uint32_t completed_source_cursor;
    uint64_t completed_source_frames,completed_wraps,completed_tail_frames,audible_frames,output_frames;
    uint32_t callbacks,physical_opens;
    float static_db,vca_db,actual_gain;
    bool actual_source_occurrence,actual_native_playing,diagnostic_boundary,scalar_only,shared_backend,requested_loop;
    bool source_release_scheduled,source_release_completed;
    uint64_t actual_release_output_frames;
    /* Audible/output counters aggregate shared mixer when shared_backend;
     * exact music cursor/frames/wraps remain per-channel native receipts. */
} MarvelOriginalScopedMusicRecord;
/* Original AudioManager.PlayMusic matches event name EndsWith(source
 * ID prefixed with slash unless it starts MUS); exact unique retained
 * source match only. Opaque native handle not source list index. */
bool marvel_original_scoped_music_resolve_name(const MarvelOriginalAudioCatalog*,MarvelCookedBytes,int32_t*);
bool marvel_original_scoped_music_same_request(const MarvelOriginalScopedMusic*,MarvelCookedBytes);
/* Exact actual source menu event occurrence; resume on same playing source
 * event retains actual native stream, not restart or dummy music timer.
 * This scoped diagnostic may render alongside title art but must not
 * qualify the production original mixer/room or accept the source EULA. */
bool marvel_original_scoped_music_start_channel(MarvelOriginalScopedMusic*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalScopedMusicOps*,MarvelCookedBytes,bool loop,bool resume,int actual_channel);
bool marvel_original_scoped_music_start(MarvelOriginalScopedMusic*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalScopedMusicOps*,
    MarvelCookedBytes exact_music,bool loop,bool resume);
/* Separate explicitly authorized loop-boundary diagnostic; starts just
 * before actual authored endpoint, proving real native wrap into marker.
 * Never report it as normal original frontend event start. */
bool marvel_original_scoped_music_boundary(MarvelOriginalScopedMusic*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalScopedMusicOps*,MarvelCookedBytes exact_music);
/* Guest diagnostic only: stage actual authored loop before expensive
 * blocking source file integrity checks, then publish native voice. */
bool marvel_original_scoped_music_boundary_paused(MarvelOriginalScopedMusic*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalScopedMusicOps*,MarvelCookedBytes exact_music);
bool marvel_original_scoped_music_resume_diagnostic(MarvelOriginalScopedMusic*);
bool marvel_original_scoped_music_tick(MarvelOriginalScopedMusic*);
bool marvel_original_scoped_music_query(MarvelOriginalScopedMusic*,MarvelOriginalScopedMusicRecord*);
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
/* Guarded finite source scalar release of an actual original looping
 * WAIS event when original StopMusic has cleared its logical song. */
bool marvel_original_scoped_music_release_request(MarvelOriginalScopedMusic*);
bool marvel_original_scoped_music_release_update(MarvelOriginalScopedMusic*,uint64_t actual_source_update_clock);
#endif
bool marvel_original_scoped_music_close(MarvelOriginalScopedMusic*);
#endif
