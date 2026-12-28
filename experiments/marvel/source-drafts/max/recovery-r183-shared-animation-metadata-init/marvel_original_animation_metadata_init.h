#ifndef MARVEL_ORIGINAL_ANIMATION_METADATA_INIT_H
#define MARVEL_ORIGINAL_ANIMATION_METADATA_INIT_H
#include "marvel_original_animator_data_lifecycle.h"

/* Generic genuine metadata receiver, not a selected Animator/actor. */
typedef struct MarvelOriginalAnimationMetadataCall {
    MarvelOriginalAnimatorRef object;
    uint64_t source_visit;
} MarvelOriginalAnimationMetadataCall;
typedef enum MarvelOriginalFrameMetadataKind {
    MARVEL_FRAME_ATTACK_BOX, MARVEL_FRAME_VULNERABILITY_BOX, MARVEL_FRAME_ANCHOR_POINT
} MarvelOriginalFrameMetadataKind;
typedef struct MarvelOriginalAnimationMetadataInitOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalAnimationMetadataCall *,unsigned);
    /* Read/write actual _initialized field on actual source class. */
    bool (*initialized)(void *,const MarvelOriginalAnimationMetadataCall *,bool *);
    bool (*set_initialized)(void *,const MarvelOriginalAnimationMetadataCall *,bool);
    bool (*animations)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*animation_count)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*animation_at)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
    bool (*animation_indexes_by_name)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*clear_index_dictionary)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef);
    bool (*animation_name)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*set_animation_index)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t);
    bool (*frames)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*frame_metadata_list)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalFrameMetadataKind,MarvelOriginalAnimatorRef *);
    bool (*frame_metadata_dictionary)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalFrameMetadataKind,MarvelOriginalAnimatorRef *);
    /* Actual list foreach cursor (Frame list or specific typed box/anchor
     * list). Callback provider owns original source typed cursor. */
    bool (*enumerator)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*move_next)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*current)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*dispose)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef);
    bool (*child_visit)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimationMetadataCall *);
    /* Genuine original HitBox.Setup and typed name/index callbacks.
     * Never compute new hit shape, collision or physics here. */
    bool (*hitbox_setup)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef);
    bool (*metadata_name)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalFrameMetadataKind,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*set_metadata_by_name)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalFrameMetadataKind,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
} MarvelOriginalAnimationMetadataInitOps;
bool marvel_original_animator_data_init(const MarvelOriginalAnimationMetadataInitOps *,const MarvelOriginalAnimationMetadataCall *);
bool marvel_original_animation_init(const MarvelOriginalAnimationMetadataInitOps *,const MarvelOriginalAnimationMetadataCall *);
bool marvel_original_frame_init(const MarvelOriginalAnimationMetadataInitOps *,const MarvelOriginalAnimationMetadataCall *);
bool marvel_original_animator_data_uninit(const MarvelOriginalAnimationMetadataInitOps *,const MarvelOriginalAnimationMetadataCall *);

typedef struct MarvelOriginalAnimatorInitOps {
    void *ctx;
    const MarvelOriginalAnimatorDataLifecycleOps *lifecycle;
    const MarvelOriginalAnimationMetadataInitOps *metadata;
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    /* Logical flag only; no audio playback/loader. */
    bool (*set_audio_message_enabled)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*animation_set_path)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*warn_unloaded_animation_data)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*data_visit)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimationMetadataCall *);
} MarvelOriginalAnimatorInitOps;
bool marvel_original_animator_init(const MarvelOriginalAnimatorInitOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_uninit(const MarvelOriginalAnimatorInitOps *,const MarvelOriginalAnimatorCall *);
#endif
