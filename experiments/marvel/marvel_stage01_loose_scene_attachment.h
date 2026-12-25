#ifndef MARVEL_STAGE01_LOOSE_SCENE_ATTACHMENT_H
#define MARVEL_STAGE01_LOOSE_SCENE_ATTACHMENT_H
#include "marvel_stage01_source_registry.h"
#include "marvel_source_identity_time.h"

/* Actual original loose pooled body Scene assignment. Source GUID is a
 * property separate from native membership/physical allocation. The
 * first source Register can return a replacement ID without having
 * inserted a registry entry: preserve that real original interval. */
typedef struct {
    void *owner;
    SceneObject *body;
    MarvelCookedGuid *source_id;
    MarvelSceneIdentity *member_id;
    bool *pending;
    uint64_t allocation;
    bool (*owns_detached)(const void*,const SceneObject*,MarvelCookedGuid,uint64_t);
    bool (*owns_pending)(const void*,const SceneObject*,MarvelCookedGuid);
    bool (*owns_member)(const void*,const SceneObject*,MarvelCookedGuid,MarvelSceneIdentity);
    bool (*set_scene)(void*,SceneObject*,Scene*);
    bool (*read_scene)(const void*,const SceneObject*,const Scene**);
} MarvelStage01LooseSceneBody;
typedef struct {
    MarvelStage01SourceRegistry *registry;
    const MarvelStage01LooseSceneBody *body;
    MarvelCookedGuid serialized_id,registered_id;
    SceneObject *collision_body;
    MarvelSceneIdentity collision_member;
    uint64_t allocation;
    unsigned source_scene_sets,repeat_scene_sets;
    bool first_pending,rebased_active_collision,appended,refreshed,failed;
} MarvelStage01LooseSceneAttachment;

/* Original GameObject2d.set_Scene before AddGameObject, then actual native
 * transient append + source set_Scene inside AddGameObject. Support actual
 * no collision and actual non-disposed-other collision. Disposed-other
 * branch would re-register old object via virtual Register; remains
 * unsupported and fails before modifying either actor. */
bool marvel_stage01_loose_scene_attach(MarvelStage01LooseSceneAttachment*,MarvelStage01SourceRegistry*,
    MarvelSourceNewGuidOwner*,const MarvelStage01LooseSceneBody*);
bool marvel_stage01_loose_scene_refresh(MarvelStage01LooseSceneAttachment*);
bool marvel_stage01_loose_scene_live(const MarvelStage01LooseSceneAttachment*);
/* Actual Scene.Reset ClearAll source forward same-scene SetScene; the
 * combined repeat registry owner will insert the exact current row after this setter. */
bool marvel_stage01_loose_scene_rebind_current(MarvelStage01LooseSceneAttachment*);
/* Exact original pooled ordinary GameObject2d.Unspawn virtual order:
 * Active=false, Disposed true, unlink all messages, SetScene null,
 * Creator=null, actual DisposedTime, explicit base SetScene null,
 * then actual layer RemoveAt. ParticleFX adds its separate instance
 * disposal and uses its own concrete path. */
typedef struct MarvelStage01LooseSceneUnspawnOps {
    void*ctx;
    bool(*set_inactive)(void*,SceneObject*);
    bool(*unlink_messages)(void*,SceneObject*);
    bool(*clear_creator)(void*,SceneObject*);
    bool(*record_disposed_time)(void*,SceneObject*);
} MarvelStage01LooseSceneUnspawnOps;
bool marvel_stage01_loose_scene_unspawn(MarvelStage01LooseSceneAttachment*,const MarvelStage01LooseSceneUnspawnOps*);
#endif
