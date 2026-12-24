#ifndef MARVEL_STAGE01_NATIVE_SCENE_ROLES_H
#define MARVEL_STAGE01_NATIVE_SCENE_ROLES_H

#include "marvel_stage01_plain_role_base.h"
#include "marvel_stage01_camera_group_writer.h"
#include "marvel_stage01_native_membership.h"

/* Actual native product classes with the original ordinary local source
 * roles; they are not WaveProxy, a stock spawn-index row, or a camera
 * duplicate. Source GameObject2d constructor/Init/Reset scope only. */
typedef enum MarvelStage01SceneRoleType {
    MARVEL_STAGE01_ROLE_SPAWN, MARVEL_STAGE01_ROLE_ENTRANCE, MARVEL_STAGE01_ROLE_WAYPOINT
} MarvelStage01SceneRoleType;

typedef struct MarvelStage01NativeSceneRole {
    SceneObject obj;
    MarvelStage01PlainRoleBase original_base;
    Scene *scene;
    const MarvelStage01TypedCatalog *catalog;
    const LvlObject *native_row;
    size_t source_ordinal;
    MarvelCookedGuid source_guid;
    MarvelStage01SceneRoleType role;
    bool admitted,original_init_done,failed;
    /* Original PlayerSpawnPoint constructor writes -1. Actual Init scans
     * all current real SpawnPoint actors to choose first unused index. */
    int player_index;
    /* Exact source WaypointContainer fields and original Init-derived
     * segments; physical StageCamera path is an independent owner. */
    MarvelStage01AuthoredWaypoint waypoints[CAMERA_MAX_WAYPOINTS];
    CameraSegment segments[CAMERA_MAX_WAYPOINTS-1];
    size_t waypoint_count;
    float length;
    bool allow_go_indicator;
} MarvelStage01NativeSceneRole;

/* Exact authored role source -> actual packed payload-free Level row
 * carrier. PlayerSpawnPoint data=-1 is its original unassigned
 * PlayerIndex, not a guessed controller/local seat index. */
bool marvel_stage01_project_native_scene_role(const MarvelStage01TypedCatalog *,size_t,
    MarvelStage01PlacedRoleEmission *);
bool marvel_stage01_emit_native_scene_role(MarvelStage01PlacedWriter *,size_t);

/* Actual reached placed factory construction; immutable source row and
 * exact emitted writer receipt must already be qualified by Mode owner.
 * Actual physical shell is uninitialized; source virtual Init is later. */
bool marvel_stage01_native_scene_role_admit(MarvelStage01NativeSceneRole *,
    Scene *,const MarvelStage01TypedCatalog *,size_t,const LvlObject *);
bool marvel_stage01_native_scene_role_member(const MarvelStage01NativeSceneRole *,
    const Scene *,const MarvelSceneIdentityOwner *,MarvelSceneIdentity);

/* Actual original GameObject2d.Init base work (ParisObject.Init,
 * InitDefaultPropertyValues(false), set_Disposed(false)) occurs at
 * this same visit before derived class work. The provider cannot be
 * omitted or used as fake proof. The remainder is concrete source
 * PlayerSpawnPoint/WaypointContainer logic. Source layer calls in
 * genuine forward order, never extra Init during native construction. */
/* Concrete original base implementation for these source-proven classes.
 * ctx is exact active source native Scene; caller proves source Active. */
bool marvel_stage01_native_scene_role_base_init(void *,MarvelStage01NativeSceneRole *);
bool marvel_stage01_native_scene_role_init(MarvelStage01NativeSceneRole *,
    Scene *,bool (*original_base_init)(void *,MarvelStage01NativeSceneRole *),void *);

/* Independently verify actual StageCamera path programmed from the one
 * accepted original waypoint route, against this real initialized actor.
 * No new StageCamera, no transform by container origin, no physical pose. */
bool marvel_stage01_native_waypoint_matches_camera(const MarvelStage01NativeSceneRole *,
                                                     const StageCamera *);

/* Stage.Init's source StageRoom scan visits actual retained Scene
 * members backwards before Scene.Init. The real original owner receives
 * exact actor ID and source class; default=true only for the first
 * permitted visitor. No second room list or name->guess fallback. */
bool marvel_stage01_visit_native_room_entrances(Scene *,MarvelSceneIdentityOwner *,
    bool (*accept)(void *,MarvelStage01SceneRoleType,MarvelSceneIdentity,
                   const char *actual_name,bool first),void *);

/* Original fresh camera Reset consumes all four current actual source
 * PlayerSpawnPoint Position2D, after class Init. Separate from selected
 * hero, cutscene marker, legacy spawn array and actor controller seat. */
bool marvel_stage01_average_native_spawn_points(Scene *,const MarvelSceneIdentityOwner *,
                                                  float out_xy[2]);

#endif
