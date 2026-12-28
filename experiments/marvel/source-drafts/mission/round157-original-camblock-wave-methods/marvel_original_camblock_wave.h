#ifndef MARVEL_ORIGINAL_CAMBLOCK_WAVE_H
#define MARVEL_ORIGINAL_CAMBLOCK_WAVE_H
#include <stdbool.h>
#include <stdint.h>
/* Actual retained source identity; NULL means real source null, never unavailable. */
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalWaveList MarvelOriginalWaveList;
typedef struct MarvelOriginalWaveInfo MarvelOriginalWaveInfo;
typedef struct MarvelOriginalCamBlockWaveOps {
    void *ctx;
    bool (*read_current_index)(void *,const MarvelOriginalCamBlock *,int32_t *);
    bool (*read_difficulty)(void *,const MarvelOriginalCamBlock *,int32_t *);
    bool (*get_waves)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaveList **);
    bool (*list_count)(void *,const MarvelOriginalWaveList *,int32_t *);
    bool (*list_item)(void *,const MarvelOriginalWaveList *,int32_t,const MarvelOriginalWaveInfo **);
    bool (*read_available_difficulty)(void *,const MarvelOriginalWaveInfo *,int32_t *);
    bool (*read_start_active)(void *,const MarvelOriginalWaveInfo *,bool *);
    bool (*read_disabled)(void *,const MarvelOriginalWaveInfo *,bool *);
    bool (*source_assert)(void *,bool,const char *);
    bool (*read_authority)(void *,const MarvelOriginalCamBlock *,bool *);
    bool (*get_intro_wave)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaveInfo **);
    bool (*read_intro_played)(void *,const MarvelOriginalCamBlock *,bool *);
    bool (*write_current_index)(void *,MarvelOriginalCamBlock *,int32_t);
    bool (*write_intro_played)(void *,MarvelOriginalCamBlock *,bool);
    /* Actual #755 reverse cleanup and force-delay=false. */
    bool (*cleanup_wave)(void *,MarvelOriginalCamBlock *);
    /* Actual #757 remainder from 0012, exact nonnull current WaveInfo. */
    bool (*start_wave_content_and_delay)(void *,MarvelOriginalCamBlock *,const MarvelOriginalWaveInfo *);
    /* Actual same source FSM.ChangeState, not a raw enum store. */
    bool (*change_source_state)(void *,MarvelOriginalCamBlock *,int32_t);
} MarvelOriginalCamBlockWaveOps;
/* Operational status is separate from source result. Caller retains genuine
 * source owner/context/frame/authority admission; no retry on partial side effects. */
bool marvel_original_camblock_get_next_wave_index(const MarvelOriginalCamBlockWaveOps *,const MarvelOriginalCamBlock *,int32_t *);
bool marvel_original_camblock_get_current_wave(const MarvelOriginalCamBlockWaveOps *,const MarvelOriginalCamBlock *,const MarvelOriginalWaveInfo **);
bool marvel_original_camblock_internal_start_wave(const MarvelOriginalCamBlockWaveOps *,MarvelOriginalCamBlock *,bool *);
bool marvel_original_camblock_start_wave(const MarvelOriginalCamBlockWaveOps *,MarvelOriginalCamBlock *,bool *);
bool marvel_original_camblock_complete_wave(const MarvelOriginalCamBlockWaveOps *,MarvelOriginalCamBlock *,const MarvelOriginalWaveInfo *);
bool marvel_original_camblock_has_next_wave(const MarvelOriginalCamBlockWaveOps *,const MarvelOriginalCamBlock *,bool *);
typedef struct MarvelOriginalGroupId MarvelOriginalGroupId;
typedef struct MarvelOriginalSourceString MarvelOriginalSourceString;
typedef struct MarvelOriginalCamBlockDuplicateOps {
    MarvelOriginalCamBlockWaveOps wave;
    bool (*get_group_id)(void *,const MarvelOriginalWaveInfo *,const MarvelOriginalGroupId **);
    bool (*get_id)(void *,const MarvelOriginalGroupId *,const MarvelOriginalSourceString **);
    bool (*source_string_equal)(void *,const MarvelOriginalSourceString *,const MarvelOriginalSourceString *,bool *);
} MarvelOriginalCamBlockDuplicateOps;
bool marvel_original_camblock_has_duplicate(const MarvelOriginalCamBlockDuplicateOps *,const MarvelOriginalCamBlock *,int32_t,bool,bool *);
#endif
