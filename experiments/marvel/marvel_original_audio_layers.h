#ifndef MARVEL_ORIGINAL_AUDIO_LAYERS_H
#define MARVEL_ORIGINAL_AUDIO_LAYERS_H
#include "marvel_original_audio_scalar_mix.h"
#include "marvel_original_audio_curve.h"
#include "ndsp_xbox.h"
enum {MARVEL_LAYER_MAX_EVENTS=16,MARVEL_LAYER_MAX_VOICES=4,MARVEL_LAYER_MAX_ROWS=7};
typedef struct {
    MarvelOriginalAudioEvent event;
    uint32_t flags,timeline_end;
    unsigned direct,alternatives;
    uint8_t playlist[16],curve[16],mapping[16];
    MarvelOriginalLayerCurvePoint points[2];
    size_t rows;
} MarvelOriginalLayerPlan;
typedef struct {
    uint8_t waveform[16],instrument[16],route_digest[32];
    uint32_t subsound,first,end,mask;
    float weight,pitch,volume_db,route_db;
    MarvelOriginalPcmProof pcm;
    char key[96];
} MarvelOriginalLayerRow;
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    MarvelCookedBytes manifest;
    size_t count,offsets[MARVEL_LAYER_MAX_EVENTS];
    bool accepted;
} MarvelOriginalLayerCatalog;
bool marvel_original_layer_catalog_admit(MarvelOriginalLayerCatalog*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes,
    bool(*verify_exact_source_layer_package)(void*,uint64_t,MarvelCookedBytes),void*);
bool marvel_original_layer_plan_at(const MarvelOriginalLayerCatalog*,size_t,MarvelOriginalLayerPlan*);
bool marvel_original_layer_find(const MarvelOriginalLayerCatalog*,MarvelCookedBytes,MarvelOriginalLayerPlan*);
bool marvel_original_layer_read_row(const MarvelOriginalLayerCatalog*,const MarvelOriginalLayerPlan*,size_t,MarvelOriginalLayerRow*);
/* Actual source event occurrence and native group voice owner. This is
 * scalar-only implementation; do NOT qualify complete source FMOD DSP.
 * PressAnyButton uses the proved original CURV mode0 source evaluator.
 * Optional external property owner can independently cross-check it, but
 * no guessing shape, silent substitute or partial publication. */
typedef struct {
    void*ctx;
    bool (*observed_actual_source_play)(void*,const MarvelOriginalAudioEvent*);
    /* Separate native source playback diagnostic authority only. Must be
     * NULL for normal actual source event occurrence, and cannot qualify
     * frontend/gameplay state. */
    bool (*owns_scoped_diagnostic)(void*,const MarvelOriginalLayerPlan*);
    bool (*read_actual_source_volumes)(void*,MarvelOriginalAudioVolumes*);
    bool (*choose_actual_smart_random)(void*,const MarvelOriginalLayerPlan*,unsigned*);
    bool (*owns_actual_curve)(void*,const MarvelOriginalLayerPlan*);
    bool (*eval_actual_curve)(void*,const MarvelOriginalLayerPlan*,uint32_t,float*);
    bool (*claim_voice)(void*,uint64_t,int*);
    bool (*owns_voice)(void*,uint64_t,int);
    void (*release_voice)(void*,uint64_t,int);
    volatile uint32_t *diagnostic_stage,*diagnostic_pcm_stage,*diagnostic_row,*diagnostic_channel;
    const MarvelOriginalPcmResident* (*borrow_source_sample)(void*,const MarvelOriginalLayerPlan*,const MarvelOriginalLayerRow*);
    bool (*owns_source_sample)(void*,const MarvelOriginalLayerPlan*,const MarvelOriginalLayerRow*,const MarvelOriginalPcmResident*);
} MarvelOriginalLayerOps;
struct MarvelOriginalLayeredScope;
typedef struct {
    struct MarvelOriginalLayeredScope *scope;
    MarvelOriginalLayerRow row;
    MarvelOriginalPcmOps ops;
    MarvelOriginalPcmStream stream;
    int channel;
    bool curved,claimed,finished;
} MarvelOriginalLayerVoice;
typedef struct MarvelOriginalLayeredScope {
    const MarvelOriginalLayerCatalog *catalog;
    const MarvelOriginalAudioScalarMix *scalar;
    const MarvelOriginalLayerOps *ops;
    MarvelOriginalLayerPlan plan;
    MarvelOriginalAudioCurve source_curve;
    MarvelOriginalLayerVoice voices[MARVEL_LAYER_MAX_VOICES];
    size_t count;
    uint64_t start_output_frame;
    bool active,failed,diagnostic_only;
} MarvelOriginalLayeredScope;
typedef struct {
    uint8_t event_guid[16];
    uint64_t source_complete[MARVEL_LAYER_MAX_VOICES],actual_output_frames;
    size_t voices,finished;
    bool playing,scalar_only,diagnostic_only;
} MarvelOriginalLayeredRecord;
/* Actual caller owns initialized shared native DSP backend; no ndspInit/Exit
 * here (music may be playing). Group voice publication atomic to mixer. */
bool marvel_original_layered_start(MarvelOriginalLayeredScope*,const MarvelOriginalLayerCatalog*,const MarvelOriginalAudioScalarMix*,
    const MarvelOriginalLayerOps*,MarvelCookedBytes exact_source_name);
/* Isolated explicitly selected source event PCM group diagnostic; no
 * source gameplay/PlaySound occurrence or source notification claimed. */
bool marvel_original_layered_start_diagnostic(MarvelOriginalLayeredScope*,const MarvelOriginalLayerCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalLayerOps*,MarvelCookedBytes exact_source_name);
bool marvel_original_layered_tick(MarvelOriginalLayeredScope*,MarvelOriginalLayeredRecord*);
bool marvel_original_layered_close(MarvelOriginalLayeredScope*);
#endif
