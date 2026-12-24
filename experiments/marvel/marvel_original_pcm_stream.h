#ifndef MARVEL_ORIGINAL_PCM_STREAM_H
#define MARVEL_ORIGINAL_PCM_STREAM_H
#include <3ds.h>
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define MARVEL_PCM_BLOCK_FRAMES 4096u
#define MARVEL_PCM_QUEUE_COUNT 4u
typedef struct MarvelOriginalPcmProof {
    const char *key; /* exact original graph-selected canonical PCM key */
    uint32_t frames,sample_rate;
    unsigned channels;
    uint64_t source_generation;
    size_t extent;
    uint8_t sha256[32];
} MarvelOriginalPcmProof;
/* Immutable actual native loaded short source SFX waveform. Not a
 * replacement for bounded streaming music; source assets remain private. */
typedef struct MarvelOriginalPcmResident {
    MarvelOriginalPcmProof proof;
    char key[96];
    uint8_t *bytes;
    uint32_t offset;
    bool accepted;
} MarvelOriginalPcmResident;
bool marvel_original_pcm_resident_load(MarvelOriginalPcmResident*,const MarvelOriginalPcmProof*,size_t remaining_byte_budget);
bool marvel_original_pcm_resident_matches(const MarvelOriginalPcmResident*,const MarvelOriginalPcmProof*);
void marvel_original_pcm_resident_release(MarvelOriginalPcmResident*); /* only after actual stream owners retire */
/* Preverified same actual opened immutable native-disc music file.
 * Retain its handle across source transitions; no repeated full-file
 * integrity scan while old source audio still plays. Up to two actual
 * unit source streams may borrow the same handle on the source thread,
 * each independently seeks its actual source position. No PCM preload. */
struct MarvelOriginalPcmStream;
typedef struct MarvelOriginalPcmFileLease {
    MarvelOriginalPcmProof proof;
    char key[96];
    FILE *file;
    uint32_t offset;
    const struct MarvelOriginalPcmStream *borrower[2];
    bool accepted;
} MarvelOriginalPcmFileLease;
bool marvel_original_pcm_file_lease_load(MarvelOriginalPcmFileLease*,const MarvelOriginalPcmProof*);
bool marvel_original_pcm_file_lease_matches(const MarvelOriginalPcmFileLease*,const MarvelOriginalPcmProof*);
bool marvel_original_pcm_file_lease_release(MarvelOriginalPcmFileLease*);
typedef struct MarvelOriginalPcmOps {
    void*ctx;
    /* Actual retained original event->waveform->PCM source receipt AND
     * bounded integrity verification on this exact opened file. This is
     * separate from source event selection/timeline/loop authority. */
    bool (*verify_actual_file)(void*,const MarvelOriginalPcmProof*,FILE*);
    bool (*owns_channel)(void*,uint64_t,int);
    /* Optional exact source property controller; called only after raw
     * source file integrity/geometry verification and before queue. */
    bool (*transform_pcm)(void*,const MarvelOriginalPcmProof*,uint32_t,uint8_t*,uint32_t,unsigned); /* actual audio manager voice lease */
    volatile uint32_t *diagnostic_stage;
    /* Optional genuine retained, immutable same native source sample
     * owner. Both callbacks mandatory if supplied: no fallback to disk
     * during an already active source music/event frame. */
    const MarvelOriginalPcmResident* (*borrow_resident)(void*,const MarvelOriginalPcmProof*);
    bool (*owns_resident)(void*,const MarvelOriginalPcmResident*,const MarvelOriginalPcmProof*);
    MarvelOriginalPcmFileLease* (*borrow_file_lease)(void*,const MarvelOriginalPcmProof*);
    bool (*owns_file_lease)(void*,const MarvelOriginalPcmFileLease*,const MarvelOriginalPcmProof*);
} MarvelOriginalPcmOps;
typedef struct MarvelOriginalPcmBlock {
    ndspWaveBuf native;
    uint8_t pcm[MARVEL_PCM_BLOCK_FRAMES*4]; /* bounded stereo PCM16 */
    uint32_t source_first,source_frames,tail_frames;uint64_t submission;
} MarvelOriginalPcmBlock;
typedef struct MarvelOriginalPcmStream {
    FILE *file;
    const MarvelOriginalPcmResident *resident;
    MarvelOriginalPcmFileLease *file_lease;
    const MarvelOriginalPcmProof *proof;
    const MarvelOriginalPcmOps *ops;
    int channel;
    uint32_t data_offset,current,first,end,physical_end,loop_first;
    bool loop,started,failed,exhausted,submitted;
    uint64_t submitted_serial,completed_serial,completed_source_frames,completed_wraps,completed_tail_frames;
    uint32_t completed_cursor;
    MarvelOriginalPcmBlock blocks[MARVEL_PCM_QUEUE_COUNT];
} MarvelOriginalPcmStream;
/* Exact bounded read, not a stock audio bank. Source owner supplies exact
 * authored sample range; timeline duration/trigger pitch/gain and source
 * looping mode remain independent. Never substitute whole sample for a
 * source time-locked trim or infer loop from filename/metadata. */
bool marvel_original_pcm_open(MarvelOriginalPcmStream*,const MarvelOriginalPcmProof*,
    const MarvelOriginalPcmOps*,int channel,uint32_t first,uint32_t end,bool loop,uint32_t loop_first,
    float actual_playback_rate,float actual_left_gain,float actual_right_gain);
/* For a proved time-locked source loop only: exact event timeline can
 * outlive its physical waveform by one 48k frame. That single empty
 * interval is queued separately and reported as timeline tail, not actual
 * source PCM read. Existing PCM-only callers use the unchanged wrapper. */
bool marvel_original_pcm_open_timeline(MarvelOriginalPcmStream*,const MarvelOriginalPcmProof*,
    const MarvelOriginalPcmOps*,int channel,uint32_t first,uint32_t physical_end,uint32_t event_end,
    bool loop,uint32_t loop_first,float actual_playback_rate,float actual_left_gain,float actual_right_gain);
/* Stage genuine authored timeline loop in a paused native channel. This
 * only defers actual mixer publication while other source files verify. */
bool marvel_original_pcm_open_timeline_paused(MarvelOriginalPcmStream*,const MarvelOriginalPcmProof*,
    const MarvelOriginalPcmOps*,int channel,uint32_t first,uint32_t physical_end,uint32_t event_end,
    bool loop,uint32_t loop_first,float actual_playback_rate,float actual_left_gain,float actual_right_gain);
/* Stage real finite PCM voice paused. Atomic product group publication
 * is separately performed by tmnxAudioStartPCMGroup. */
bool marvel_original_pcm_open_paused(MarvelOriginalPcmStream*,const MarvelOriginalPcmProof*,const MarvelOriginalPcmOps*,
    int channel,uint32_t first,uint32_t end,float rate,float left,float right);
/* Sole separate original loose user-owned video soundtrack route.
 * Source event FSB APIs keep their strict canonical namespace. */
bool marvel_original_pcm_open_video_paused(MarvelOriginalPcmStream*,const MarvelOriginalPcmProof*,const MarvelOriginalPcmOps*,
    int channel,float left,float right);
bool marvel_original_pcm_update(MarvelOriginalPcmStream*);
bool marvel_original_pcm_is_playing(const MarvelOriginalPcmStream*,bool*);
/* Native callback DONE receipts: actual fully read source buffers and
 * observed completed loop crossings, not producer-queued position.
 * Call after update to consume newly DONE receipts. */
bool marvel_original_pcm_progress(const MarvelOriginalPcmStream*,uint64_t*frames,
    uint64_t*wraps,uint32_t*source_cursor);
bool marvel_original_pcm_source_live(const MarvelOriginalPcmStream*);
void marvel_original_pcm_close(MarvelOriginalPcmStream*);
#endif
