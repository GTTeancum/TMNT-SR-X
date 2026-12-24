#ifndef MARVEL_LEVEL01_FULL_VISIBILITY_H
#define MARVEL_LEVEL01_FULL_VISIBILITY_H
#include "marvel_level01_class_basic_owner.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_stage01_class_local_scope.h"
#include "marvel_particle_fx_native.h"
/* Original GameObjectLayer.Reset final forward NeedsVisibilityCheck /
 * UpdateScreenVisibility phase. Only full 412 authored physical rows,
 * five actual static Texture carriers and actual appended dynamics.
 * This does not run or pretend original PostReset itself. */
typedef struct {
    size_t source_ordinal,stage_sprite;
    Rect source_zone;
    bool visible,audible,computed;
} MarvelLevel01SourceTextureVisibility;
typedef struct {
    size_t authored_physical,authored_textures,dynamic,visited,updated,
        skipped_inactive,skipped_source_virtual,visible,audible;
    size_t last_source_ordinal,last_physical_index;
    MarvelLevel01SourceTextureVisibility textures[5];
    bool completed;
} MarvelLevel01FullVisibilityRecord;
typedef struct {
    void *ctx;
    bool (*owns_original_full_post_reset)(void*,const MarvelStage01ClassLocalScope*);
    /* Real typed direct/external current ParticleFX owner, no container
     * guess from native object pointer. */
    bool (*read_actual_particle)(void*,const SceneObject*,const MarvelParticleFXNative**);
} MarvelLevel01FullVisibilityOps;
bool marvel_level01_full_visibility(MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01NativeClassBatch*,MarvelLevel01ClassBasicOwner*,const MarvelLevel01FullVisibilityOps*,MarvelLevel01FullVisibilityRecord*);
#endif
