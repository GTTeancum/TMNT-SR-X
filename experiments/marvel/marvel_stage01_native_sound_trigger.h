#ifndef MARVEL_STAGE01_NATIVE_SOUND_TRIGGER_H
#define MARVEL_STAGE01_NATIVE_SOUND_TRIGGER_H
#include "marvel_stage01_plain_role_base.h"
#include "marvel_stage01_native_level_writer.h"

/* Actual source SoundTrigger, not stock Trigger3D. These three Level01
 * instances have no target links/TriggeredBy and repeat. Their native
 * non-solid body is separate from Character-backed bodies. */
typedef struct MarvelStage01SoundTriggerSource {
    size_t source_ordinal;
    MarvelCookedGuid guid;
    Rect zone;
    MarvelCookedBytes sound;
} MarvelStage01SoundTriggerSource;
struct MarvelStage01NativeSoundTrigger;
typedef struct MarvelStage01SoundBodyLifecycleOps {
    void *ctx;
    bool (*construct_actual)(void*,struct MarvelStage01NativeSoundTrigger*);
    bool (*invalidate_actual)(void*,struct MarvelStage01NativeSoundTrigger*);
    bool (*cleanup_actual_links)(void*,struct MarvelStage01NativeSoundTrigger*);
} MarvelStage01SoundBodyLifecycleOps;
typedef struct MarvelStage01SoundRigidState {
    Vec3 position,previous,intermediate,correction,link_displacement,camera_correction,speed,accel,passive;
    float floor_height,floor_ignoring_pits;
    int32_t quadrant_x,quadrant_y;
    uint64_t allocation;
    bool constructed,invalid_quadrant,dirty,can_go_up,linked_parent,link_with_collided_objects,fall_thru,fell_thru,inside_pit,was_inside_pit;
    size_t linked_children;
} MarvelStage01SoundRigidState;
typedef struct MarvelStage01SoundOps {
    void *ctx;
    /* Real original audio context owns exact typed SoundID routing. */
    bool (*play_original_sound)(void *,const MarvelStage01SoundTriggerSource *,int source_channel);
    const MarvelStage01SoundBodyLifecycleOps *body_lifecycle; /* actual source collision domain, optional scoped class proof */
} MarvelStage01SoundOps;
typedef struct MarvelStage01NativeSoundTrigger {
    SceneObject obj;
    MarvelStage01PlainRoleBase original_base;
    Scene *scene;
    const MarvelStage01TypedCatalog *catalog;
    const LvlObject *native_row;
    MarvelStage01SoundTriggerSource source;
    const MarvelStage01SoundOps *ops;
    bool admitted,original_init_done,body_enabled,failed;
    uint16_t body_type,body_mask,collide_with_tiles;
    float cooldown;
    MarvelStage01SoundRigidState rigid;
} MarvelStage01NativeSoundTrigger;
bool marvel_stage01_sound_trigger_source(const MarvelStage01TypedCatalog *,size_t,
    MarvelStage01SoundTriggerSource *);
bool marvel_stage01_emit_native_sound_trigger(MarvelStage01PlacedWriter *,size_t);
bool marvel_stage01_native_sound_trigger_admit(MarvelStage01NativeSoundTrigger *,Scene *,
    const MarvelStage01TypedCatalog *,size_t,const LvlObject *,const MarvelStage01SoundOps *);
bool marvel_stage01_native_sound_trigger_set_position(MarvelStage01NativeSoundTrigger*,Vec3);
bool marvel_stage01_native_sound_trigger_member(const MarvelStage01NativeSoundTrigger *,
    const Scene *,const MarvelSceneIdentityOwner *,MarvelSceneIdentity);
/* Exact source layer Init visit, after real context adoption. Base
 * provider is original GameObject2d.Init, not an unconditional proof. */
bool marvel_stage01_native_sound_trigger_base_init(void *,SceneObject *);
bool marvel_stage01_native_sound_trigger_init(MarvelStage01NativeSoundTrigger *,
    bool (*base_init)(void *,SceneObject *),void *);
bool marvel_stage01_sound_trigger_overlap(const MarvelStage01NativeSoundTrigger *,
                                           const SceneObject *other,Rect other_box);
/* Product Scene collision-phase hook, installed after actual original
 * actor registration and before first Reset. */
typedef struct MarvelStage01SoundScene {
    Scene *scene;
    const MarvelSceneIdentityOwner *ids;
    const MarvelStage01SoundOps *ops;
    bool failed;
} MarvelStage01SoundScene;
bool marvel_stage01_bind_sound_scene(MarvelStage01SoundScene *,Scene *,
    const MarvelSceneIdentityOwner *,const MarvelStage01SoundOps *);
#endif
