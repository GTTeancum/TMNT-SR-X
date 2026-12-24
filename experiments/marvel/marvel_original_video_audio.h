#ifndef MARVEL_ORIGINAL_VIDEO_AUDIO_H
#define MARVEL_ORIGINAL_VIDEO_AUDIO_H
#include "marvel_original_frontend_audio_owner.h"
/* Original user-supplied Content/Videos/MCI_IntroAnimation.ogv soundtrack,
 * separate from FMOD event identities. Actual source context owns the
 * video package/PTS, source volume/mute/fade state and original actions.
 * No generated samples or stock music channel. */
typedef struct MarvelOriginalVideoAudioOps {
    void *ctx;
    bool (*owns_video_context)(void*,uint64_t,const MarvelOriginalPcmProof*);
    bool (*verify_original_track)(void*,uint64_t,const MarvelOriginalPcmProof*,FILE*);
    bool (*owns_actual_gain)(void*,uint64_t,float); /* source finalMusic * .45 * AppVolume * actual fade */
    bool (*owns_actual_mute)(void*,uint64_t,bool);
    bool (*reached_actual_play)(void*,uint64_t);
    bool (*reached_actual_stop)(void*,uint64_t,bool natural_completion);
    bool (*reached_actual_dispose)(void*,uint64_t);
} MarvelOriginalVideoAudioOps;
typedef struct MarvelOriginalVideoAudio {
    MarvelOriginalFrontendAudio *endpoint;
    const MarvelOriginalVideoAudioOps *ops;
    MarvelOriginalPcmProof proof;
    MarvelOriginalPcmOps pcm_ops;
    MarvelOriginalPcmStream stream;
    uint64_t context,output_start,output_frames,completed_source_frames;
    int channel;
    float source_gain;
    bool gain_set,muted,prepared,claimed,started,natural_end,stopped,failed;
} MarvelOriginalVideoAudio;
typedef struct {
    uint64_t output_start,output_frames,completed_source_frames;
    double media_seconds;
    bool native_playing,natural_end;
} MarvelOriginalVideoAudioRecord;
bool marvel_original_video_audio_prepare(MarvelOriginalVideoAudio*,MarvelOriginalFrontendAudio*,uint64_t actual_context,
    const MarvelOriginalPcmProof*,const MarvelOriginalVideoAudioOps*);
bool marvel_original_video_audio_volume(MarvelOriginalVideoAudio*,float actual_source_gain);
bool marvel_original_video_audio_muted(MarvelOriginalVideoAudio*,bool actual_source_mute);
bool marvel_original_video_audio_play(MarvelOriginalVideoAudio*);
bool marvel_original_video_audio_tick(MarvelOriginalVideoAudio*,MarvelOriginalVideoAudioRecord*);
bool marvel_original_video_audio_stop(MarvelOriginalVideoAudio*);
bool marvel_original_video_audio_dispose(MarvelOriginalVideoAudio*);
#endif
