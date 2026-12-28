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
typedef struct MarvelOriginalContextManager MarvelOriginalContextManager;
typedef struct MarvelOriginalDuplicateIndexList MarvelOriginalDuplicateIndexList;
typedef struct MarvelOriginalDuplicateClosure MarvelOriginalDuplicateClosure;
typedef struct MarvelOriginalDuplicatePredicate MarvelOriginalDuplicatePredicate;
typedef struct MarvelOriginalWaveToDuplicate MarvelOriginalWaveToDuplicate;
typedef struct MarvelOriginalWaveDuplicateList MarvelOriginalWaveDuplicateList;
typedef struct MarvelOriginalWaveDuplicateEnumerator MarvelOriginalWaveDuplicateEnumerator;
typedef struct MarvelOriginalGameObjectPoolManager MarvelOriginalGameObjectPoolManager;
typedef struct MarvelOriginalWaveDuplicateGroupOps MarvelOriginalWaveDuplicateGroupOps;
typedef bool (*MarvelOriginalDuplicatePredicateFn)(const MarvelOriginalWaveDuplicateGroupOps *,void *,const MarvelOriginalDuplicateClosure *,const MarvelOriginalWaveToDuplicate *,bool *);
struct MarvelOriginalWaveDuplicateGroupOps {
    MarvelOriginalCamBlockDuplicateOps duplicate;
    bool (*new_closure)(void *,MarvelOriginalDuplicateClosure **);
    bool (*closure_write_self)(void *,MarvelOriginalDuplicateClosure *,MarvelOriginalCamBlock *);
    bool (*closure_read_self)(void *,const MarvelOriginalDuplicateClosure *,MarvelOriginalCamBlock **);
    bool (*closure_write_i)(void *,MarvelOriginalDuplicateClosure *,int32_t);
    bool (*closure_read_i)(void *,const MarvelOriginalDuplicateClosure *,int32_t *);
    bool (*closure_read_predicate)(void *,const MarvelOriginalDuplicateClosure *,const MarvelOriginalDuplicatePredicate **);
    bool (*new_predicate)(void *,const MarvelOriginalWaveDuplicateGroupOps *,const MarvelOriginalDuplicateClosure *,MarvelOriginalDuplicatePredicateFn,const MarvelOriginalDuplicatePredicate **);
    bool (*closure_write_predicate)(void *,MarvelOriginalDuplicateClosure *,const MarvelOriginalDuplicatePredicate *);
    bool (*get_context_manager)(void *,const MarvelOriginalContextManager **);
    bool (*get_editor_mode)(void *,const MarvelOriginalContextManager *,bool *);
    bool (*new_needs_list)(void *,MarvelOriginalWaveDuplicateList **);
    bool (*get_duplicate_indexes)(void *,MarvelOriginalCamBlock *,MarvelOriginalDuplicateIndexList **);
    bool (*indexes_contains)(void *,MarvelOriginalDuplicateIndexList *,int32_t,bool *);
    bool (*indexes_add)(void *,MarvelOriginalDuplicateIndexList *,int32_t);
    bool (*needs_find)(void *,MarvelOriginalWaveDuplicateList *,const MarvelOriginalDuplicatePredicate *,MarvelOriginalWaveToDuplicate **);
    bool (*new_need)(void *,MarvelOriginalWaveToDuplicate **);
    bool (*need_read_group)(void *,const MarvelOriginalWaveToDuplicate *,const MarvelOriginalGroupId **);
    bool (*need_write_group)(void *,MarvelOriginalWaveToDuplicate *,const MarvelOriginalGroupId *);
    bool (*need_read_size)(void *,const MarvelOriginalWaveToDuplicate *,int32_t *);
    bool (*need_write_size)(void *,MarvelOriginalWaveToDuplicate *,int32_t);
    bool (*needs_add)(void *,MarvelOriginalWaveDuplicateList *,MarvelOriginalWaveToDuplicate *);
    bool (*open_needs)(void *,MarvelOriginalWaveDuplicateList *,MarvelOriginalWaveDuplicateEnumerator **);
    bool (*move_need)(void *,MarvelOriginalWaveDuplicateEnumerator *,bool *);
    bool (*current_need)(void *,MarvelOriginalWaveDuplicateEnumerator *,const MarvelOriginalWaveToDuplicate **);
    bool (*dispose_needs)(void *,MarvelOriginalWaveDuplicateEnumerator *);
    bool (*get_pool_manager)(void *,const MarvelOriginalGameObjectPoolManager **);
    bool (*add_instanced_group_pool)(void *,const MarvelOriginalGameObjectPoolManager *,const MarvelOriginalGroupId *,int32_t,bool,int32_t);
};
bool marvel_original_camblock_handle_multiple_instance_groups(const MarvelOriginalWaveDuplicateGroupOps *,MarvelOriginalCamBlock *);
bool marvel_original_camblock_should_ignore_wave_threshold(const MarvelOriginalCamBlockWaveOps *,const MarvelOriginalCamBlock *,bool *);
#endif
