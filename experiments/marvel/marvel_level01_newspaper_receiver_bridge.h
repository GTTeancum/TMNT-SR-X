#ifndef MARVEL_LEVEL01_NEWSPAPER_RECEIVER_BRIDGE_H
#define MARVEL_LEVEL01_NEWSPAPER_RECEIVER_BRIDGE_H
#include "marvel_stage01_newspaper_spawn_owner.h"
#include "marvel_stage01_product_common_owner.h"
/* Concrete external source receiver on the real common MessageSystem and
 * actual Movie/Newspaper dynamic pool owner. The caller owns source
 * allocation generation and Role/RemoteRole/IsDespawning; a native
 * SceneObject active/disposed flag cannot stand in for these properties. */
typedef struct MarvelLevel01NewspaperReceiverOps {
    void *ctx;
    bool (*read_actual_member_allocation)(void*,const MarvelStage01NewspaperMember*,uint64_t*);
    bool (*read_actual_remote_role)(void*,const MarvelStage01NewspaperMember*,int32_t*role,bool*despawning);
    bool (*despawn_actual)(void*,MarvelStage01NewspaperMember*);
    void *camera_owner;
    bool (*actual_scene_visible_rect)(void*,const Scene*,Rect,bool*);
} MarvelLevel01NewspaperReceiverOps;
typedef struct MarvelLevel01NewspaperReceiverBridge {
    MarvelStage01NewspaperSpawnOwner *spawn;
    MarvelStage01ProductCommonOwner *common;
    const MarvelLevel01NewspaperReceiverOps *ops;
    MarvelProductExternalReceiver linked[MARVEL_NEWSPAPER_POOL_SIZE];
    bool linked_valid[MARVEL_NEWSPAPER_POOL_SIZE],audible[MARVEL_NEWSPAPER_POOL_SIZE],visibility_valid[MARVEL_NEWSPAPER_POOL_SIZE];
    bool prepared,failed;
} MarvelLevel01NewspaperReceiverBridge;
bool marvel_level01_newspaper_receiver_prepare(MarvelLevel01NewspaperReceiverBridge*,MarvelStage01NewspaperSpawnOwner*,
    MarvelStage01ProductCommonOwner*,const MarvelLevel01NewspaperReceiverOps*);
/* Direct source SceneOps adapters. Actual Message18 link happens during
 * ParisObject.Reset after final SetScene and before ParticleFX.Reset.
 * JustSpawned only recomputes current visibility/audibility, not group
 * activation or a synthetic particle emission. */
bool marvel_level01_newspaper_link_message18(void*,Scene*,SceneObject*);
bool marvel_level01_newspaper_just_spawned(void*,Scene*,MarvelParticleFXNative*);
bool marvel_level01_newspaper_source_visibility(MarvelLevel01NewspaperReceiverBridge*,const SceneObject*,bool*visible,bool*audible);
/* Source lifetime cleanup prior to actual physical scene identity removal. */
bool marvel_level01_newspaper_unlink(MarvelLevel01NewspaperReceiverBridge*,SceneObject*);
#endif
