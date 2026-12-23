#ifndef MARVEL_LEVEL01_BASIC_SPAWN_RECEIVER_H
#define MARVEL_LEVEL01_BASIC_SPAWN_RECEIVER_H
#include "marvel_level01_basic_typed_message_owner.h"

/* Exact source AnimationMessageSystem.HandleCustomMessage(Spawn) call.
 * Creator is the actual current Basic object even when inactive; source
 * string/custom delivery is NOT gated by visibility or Context Loading. */
typedef struct {
    Scene *scene;
    BasicAnim *creator;
    const AnimSet *origin;
    uint32_t current_frame;
    MarvelAnimationText path,animation,requested_anchor;
    Vec3 offset,position;
    MarvelSpawnFlip flip_setting;
    bool linked,flipped,used_anchor;
    bool send_network,reliable,persistent;
    int32_t player_partition; /* actual source call -1 */
} MarvelLevel01BasicSpawnRequest;
typedef struct {
    void*ctx;
    /* Actual original Scene2d.Active identity and current source
     * Basic/Animator membership. Never use caller's nullable owner guess. */
    bool (*current_source_actor)(void*,const Scene*,const BasicAnim*,const AnimSet*);
    bool (*qualify_source_pool)(void*,const Scene*,const BasicAnim*,MarvelAnimationText original_path);
    /* Exact original GameObjectPoolManager.SpawnObject path, durable
     * source GUID/Creator cleared before actual Init/Reset/PostReset/
     * Load/JustSpawned. Return genuine current native pooled object. */
    bool (*spawn_actual)(void*,const MarvelLevel01BasicSpawnRequest*,SceneObject**);
    bool (*owns_spawned)(void*,const MarvelLevel01BasicSpawnRequest*,const SceneObject*);
    /* Actual source virtual setters on current native dynamic object
     * plus source durable Creator/link receipt. */
    bool (*set_creator)(void*,const MarvelLevel01BasicSpawnRequest*,SceneObject*);
    bool (*is_animated)(void*,const SceneObject*,bool*);
    bool (*set_animation)(void*,SceneObject*,MarvelAnimationText);
    bool (*set_link_type)(void*,SceneObject*,int);
    bool (*set_link_offset)(void*,SceneObject*,Vec3);
    bool (*set_link)(void*,SceneObject*,SceneObject*);
    bool (*set_flip)(void*,SceneObject*,bool);
    bool (*on_spawned)(void*,const MarvelLevel01BasicSpawnRequest*,SceneObject*);
} MarvelLevel01BasicSpawnOps;
/* Request projection from current actual origin/frame and source actor.
 * Source anchor lookup: raw current frame AnchorPoint, optional named
 * lookup then fallback "FX", ParisMath.To3D=(x,0,-y), InvertFacing(!flip),
 * then offset.Y+=0.1. Raw source object Position, NOT AnimationOffset. */
bool marvel_level01_basic_spawn_project(const MarvelLevel01BasicSpawnOps*,Scene*,BasicAnim*,const AnimSet*,
    const MarvelTypedAnimationValue*,MarvelLevel01BasicSpawnRequest*);
bool marvel_level01_basic_spawn_qualify(const MarvelLevel01BasicSpawnOps*,Scene*,const BasicAnim*,const AnimSet*,
    const MarvelTypedAnimationValue*);
bool marvel_level01_basic_spawn_deliver(const MarvelLevel01BasicSpawnOps*,Scene*,BasicAnim*,const AnimSet*,
    const MarvelTypedAnimationValue*,SceneObject**);
#endif
