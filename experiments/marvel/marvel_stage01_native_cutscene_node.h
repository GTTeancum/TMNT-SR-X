#ifndef MARVEL_STAGE01_NATIVE_CUTSCENE_NODE_H
#define MARVEL_STAGE01_NATIVE_CUTSCENE_NODE_H

#include "marvel_stage01_plain_role_base.h"
#include "scene.h"
#include "cooked_stage01_catalog.h"
#include "level_format.h"
#include "marvel_scene_identity.h"

/* Genuine native CutsceneNode for the independently matched typed cooked
 * occurrence. Its accepted narrow typed row has exactly the common
 * GameObject2d prefix and no subclass payload. It is not an Actor2d,
 * PlayerSpawnPoint, camera, rendered object, pool or wave member proxy.
 * Keep its retained source and exact native factory row alive until
 * native Scene teardown. */
typedef struct MarvelStage01NativeCutsceneNode {
    SceneObject obj;
    MarvelStage01PlainRoleBase original_base;
    Scene *scene;
    const MarvelStage01TypedCatalog *catalog;
    const LvlObject *native_row;
    size_t source_ordinal;
    MarvelCookedGuid source_id;
    bool admitted,original_init_done,failed;
} MarvelStage01NativeCutsceneNode;

/* Call only at this actual nonpooled source row's native construction
 * visit, in native emitted order, after the independent writer receipt
 * establishes what LvlObject this occurrence emitted. The zeroed storage
 * is the real factory object's backing, owned by the Level for its
 * lifetime (its allocation is not an extra room append). Return false
 * after sceneAdd may mean a partial native admission; do not retry. */
bool marvel_stage01_native_cutscene_node_admit(
    MarvelStage01NativeCutsceneNode *,Scene *,
    const MarvelStage01TypedCatalog *,size_t source_ordinal,const LvlObject *native_row);

/* Exact class, original source receipt and same live incarnation at a
 * reached cast position or owner binding. The identity owner retains
 * the actual member and the source row through use. */
bool marvel_stage01_native_cutscene_node_init(MarvelStage01NativeCutsceneNode *);

bool marvel_stage01_native_cutscene_node_member(
    const MarvelStage01NativeCutsceneNode *,const Scene *,
    const MarvelSceneIdentityOwner *,MarvelSceneIdentity);

#endif
