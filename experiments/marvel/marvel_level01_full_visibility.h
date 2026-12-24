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
/* Actual source static carrier mutable Reset state. The native static
 * sprite is its rendering representation, not a synthetic SceneObject. */
typedef struct {
    const MarvelStage01TypedActor *source;
    size_t source_ordinal,stage_sprite;
    uint64_t registry_generation;
    Vec3 position;
    uint8_t color[4];
    float fade_duration,handoff_timer;
    int fade_state,handoff_reason,link_type;
    bool active,has_focus,activate_by_screen_visibility,visibility_group,
        horizontal_flipped,force_network_sync,linked,override_priority,
        hits_processed,override_texture_color,collision_invalidated,reset;
} MarvelLevel01TextureResetRow;
typedef struct {
    const MarvelStage01TypedActor *source;
    size_t source_ordinal,stage_sprite;
    uint64_t init_registry_generation;
    size_t resident_pieces;
    bool has_focus,initialized,disposed,pool_object,links21_or22,link18,default_property_call,complete;
} MarvelLevel01TextureInitRow;
typedef struct {
    MarvelLevel01TextureInitRow initialized_rows[5];
    size_t init_count,next_init_ordinal,physical_inits;
    bool init_begun,init_completed;
    MarvelLevel01TextureResetRow rows[5];
    /* Source CollisionManager._invalidatedGameObjects membership for
     * actual logical Texture identities, distinct from native physical
     * actor invalidation cache. Pending until actual source cache pass. */
    const MarvelStage01TypedActor *invalidated_textures[5];
    size_t count,remaining_original_rows,physical_refreshes,invalidated_count;
    void *collision_owner;
    bool (*record_actual_texture_invalidation)(void*,const MarvelStage01ClassLocalScope*,size_t);
    bool begun,completed,unified_collision_cache,repeating;
    uint64_t repeat_generation;
    void *repeat_ctx;
    bool (*owns_actual_repeat)(void*,const MarvelStage01ClassLocalScope*,uint64_t);
} MarvelLevel01TextureResetOwner;
/* Original TextureGameObject has no Init override. Base GameObject2d.Init
 * -> ParisObject.Init -> source virtual AddMessageLinks -> exact literal
 * empty InitDefaultPropertyValues(false) -> Disposed=false. */
bool marvel_level01_texture_init_begin(MarvelLevel01TextureResetOwner*,const MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*);
bool marvel_level01_texture_init_before_physical(MarvelLevel01TextureResetOwner*,MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_level01_texture_init_finish(MarvelLevel01TextureResetOwner*,MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,const MarvelStage01ClassAdmissionProof*);
/* Exact original reverse source list including actual native static
 * Texture carriers between physical source actor virtual Reset calls. */
bool marvel_level01_texture_reset_begin(MarvelLevel01TextureResetOwner*,const MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,void*,bool(*)(void*,const MarvelStage01ClassLocalScope*,size_t));
bool marvel_level01_texture_reset_before_physical(MarvelLevel01TextureResetOwner*,MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_level01_texture_reset_finish(MarvelLevel01TextureResetOwner*,MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,const MarvelStage01ClassAdmissionProof*);
/* The genuine repeated source layer driver already refreshes each
 * actual Texture source registry row. This consumes the exact same five
 * logical/native carrier leases, no second SetScene or Init. */
bool marvel_level01_texture_repeat_begin(MarvelLevel01TextureResetOwner*,const MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,void*,bool(*)(void*,const MarvelStage01ClassLocalScope*,uint64_t));
bool marvel_level01_texture_repeat_one(MarvelLevel01TextureResetOwner*,MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,size_t);
bool marvel_level01_texture_repeat_finish(MarvelLevel01TextureResetOwner*,const MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,size_t actual_physical_repeats);
bool marvel_level01_texture_reset_owns(const MarvelLevel01TextureResetOwner*,const MarvelStage01ClassLocalScope*,const MarvelLevel01VisualPackage*,size_t);
typedef struct {
    size_t source_ordinal,stage_sprite;
    Rect source_zone;
    bool visible,audible,computed;
} MarvelLevel01SourceTextureVisibility;
typedef struct MarvelLevel01FullVisibilityRecord {
    size_t authored_physical,authored_textures,dynamic,visited,updated,
        skipped_inactive,skipped_source_virtual,visible,audible;
    size_t last_source_ordinal,last_physical_index;
    MarvelLevel01SourceTextureVisibility textures[5];
    const Scene *actual_scene;
    const MarvelStage01ClassAdmissionProof *actual_proof;
    const void *actual_camera_runtime;
    uint64_t registry_generation;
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
    const MarvelStage01NativeClassBatch*,const MarvelLevel01TextureResetOwner*,MarvelLevel01ClassBasicOwner*,const MarvelLevel01FullVisibilityOps*,MarvelLevel01FullVisibilityRecord*);
#endif
