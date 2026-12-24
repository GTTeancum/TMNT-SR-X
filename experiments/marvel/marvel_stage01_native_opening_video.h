#ifndef MARVEL_STAGE01_NATIVE_OPENING_VIDEO_H
#define MARVEL_STAGE01_NATIVE_OPENING_VIDEO_H
#include "marvel_stage01_source_boot_frontend.h"
#include "marvel_source_sha256.h"
#include "marvel_original_video_audio.h"
#include "video_format.h"
#include <citro2d.h>
#include <stdio.h>
/* Private user-original OGV → native bounded ETC1 display artifact.
 * The independently approved converter receipt owns all source frames,
 * exact authored presentation timestamps and exact original decoded PCM.
 * Never generated replacement imagery, missing-frame reconstruction or
 * guessed duration. Hash each actual source-native frame before exposure. */
typedef struct MarvelStage01OriginalVideoProof {
    const char *source_key,*native_key;
    uint64_t source_generation,source_extent,native_extent;
    uint8_t source_sha[32],native_sha[32];
    uint32_t source_width,source_height,frame_count,fps;
    /* Exact independently verified original decoded image PTS in source
     * 1/fps units. Authored explicit repeats may be represented by
     * source-proved holds between actual images, never missing reconstruction. */
    const uint32_t *source_pts;
    size_t source_pts_count;
    uint32_t source_duration_ticks;
    uint16_t visible_width,visible_height,padded_width,padded_height;
    uint32_t frame_bytes;
    const uint8_t (*frame_sha)[32];
    size_t frame_sha_count;
    bool exact_complete_source_pts;
    MarvelOriginalPcmProof audio;
} MarvelStage01OriginalVideoProof;
typedef struct MarvelStage01OriginalVideoSourceLease {
    const MarvelStage01OriginalVideoProof *proof;
    void *content_owner;
    bool (*owns_source_conversion)(void*,const MarvelStage01OriginalVideoProof*);
    uint64_t generation;
    bool verified,failed;
} MarvelStage01OriginalVideoSourceLease;
/* Actual original loose read-only DVD source OGV SHA streaming (bounded
 * memory), independent approved source/native conversion receipt; this
 * verifies source bytes without trying to decode a protected asset. */
bool marvel_stage01_original_video_source_verify(MarvelStage01OriginalVideoSourceLease *,
    const MarvelStage01OriginalVideoProof *,void *content_owner,bool(*owns_source_conversion)(void*,const MarvelStage01OriginalVideoProof*));
typedef struct MarvelStage01NativeOpeningVideoOps {
    void *ctx;
    bool (*owns_actual_video_context)(void*,uint64_t,const MarvelStage01OriginalVideoSourceLease*);
    /* Genuine source render lifetime: upload only outside native GPU frame
     * after actual completed frame, draw only inside actual current frame. */
    bool (*owns_texture_update)(void*,uint64_t);
    bool (*owns_current_render)(void*,uint64_t,float *screen_width,float *screen_height);
    bool (*owns_texture_retirement)(void*,uint64_t);
} MarvelStage01NativeOpeningVideoOps;
typedef struct MarvelStage01NativeOpeningVideo {
    const MarvelStage01OriginalVideoSourceLease *source;
    const MarvelStage01NativeOpeningVideoOps *ops;
    MarvelOriginalVideoAudio audio;
    MarvelOriginalVideoAudioRecord clock;
    MarvelSourceSHA256 native_hash;
    VideoHeader hdr;
    FILE *frame_file;
    C3D_Tex texture;
    Tex3DS_SubTexture sub;
    uint8_t *frame_buffer;
    uint64_t context;
    uint32_t frames_read,frames_uploaded,displayed_frame,render_visits,source_stop_visits;
    bool texture_live,prepared,playing,has_frame,file_verified,natural_end,failed,stopped;
} MarvelStage01NativeOpeningVideo;
/* Invoked at genuine actual source VideoContext.Init decoder resource
 * create; no global endpoint allocation here. Original shared frontend
 * audio owner remains stable and audio ops authenticate actual source. */
bool marvel_stage01_native_opening_video_create(MarvelStage01NativeOpeningVideo *,
    const MarvelStage01OriginalVideoSourceLease *,const MarvelStage01NativeOpeningVideoOps *,
    MarvelOriginalFrontendAudio *,const MarvelOriginalVideoAudioOps *,uint64_t actual_context);
bool marvel_stage01_native_opening_video_volume(MarvelStage01NativeOpeningVideo *,float);
bool marvel_stage01_native_opening_video_muted(MarvelStage01NativeOpeningVideo *,bool);
bool marvel_stage01_native_opening_video_play(MarvelStage01NativeOpeningVideo *);
bool marvel_stage01_native_opening_video_tick(MarvelStage01NativeOpeningVideo *);
bool marvel_stage01_native_opening_video_state(MarvelStage01NativeOpeningVideo *,unsigned *);
bool marvel_stage01_native_opening_video_draw(MarvelStage01NativeOpeningVideo *);
bool marvel_stage01_native_opening_video_stop(MarvelStage01NativeOpeningVideo *);
bool marvel_stage01_native_opening_video_dispose(MarvelStage01NativeOpeningVideo *);
#endif
