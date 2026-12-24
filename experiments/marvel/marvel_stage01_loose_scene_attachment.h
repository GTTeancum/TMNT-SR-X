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
    unsigned source_scene_sets;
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
/* Historical collision witness for initial all-active source proof. The
 * new member lifetime does not depend on the old colliding body
 * remaining attached during later genuine gameplay. */
bool marvel_stage01_loose_scene_collision_witness(const MarvelStage01LooseSceneAttachment*);
typedef struct {
    void *ctx;
    bool (*set_inactive)(void*,SceneObject*);
    bool (*unlink_messages)(void*,SceneObject*);
    bool (*clear_creator)(void*,SceneObject*);
    bool (*record_disposed_time)(void*,SceneObject*);
} MarvelStage01LooseSceneUnspawnOps;
/* Reached original GameObject2d.Unspawn for an actual unlinked pooled
 * body and subsequent native layer removal. Distinct original virtual
 * Active(false), Disposed(true), source Scene null twice, no fake
 * allocation/GUID change or early global pool free. */
bool marvel_stage01_loose_scene_unspawn(MarvelStage01LooseSceneAttachment*,const MarvelStage01LooseSceneUnspawnOps*);
#endif
