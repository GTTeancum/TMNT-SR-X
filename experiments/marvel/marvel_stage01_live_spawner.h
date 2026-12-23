#ifndef MARVEL_STAGE01_LIVE_SPAWNER_H
#define MARVEL_STAGE01_LIVE_SPAWNER_H
#include "marvel_stage01_live_factory.h"
#include "marvel_stage01_native_enemy_spawner.h"
typedef struct MarvelStage01LiveSpawner MarvelStage01LiveSpawner;
typedef struct MarvelStage01LiveSpawnerOps {
    void *ctx;
    /* Actual retained source generation/allocation/animation view and
     * source message ownership, not a stock LvlSpawner resource. */
    bool (*prepare_actual)(void *,MarvelStage01LiveSpawner *);
    bool (*owns_actual)(void *,const MarvelStage01LiveSpawner *);
    bool (*add_states)(void *,MarvelStage01LiveSpawner *);
    bool (*fsm_init)(void *,MarvelStage01LiveSpawner *);
    bool (*overlay_init)(void *,MarvelStage01LiveSpawner *);
    bool (*set_overlay_owner_palette)(void *,MarvelStage01LiveSpawner *,const MarvelStage01LiveCharacter *);
    bool (*owner_position)(void *,MarvelStage01LiveCharacter *,Vec3 *);
    bool (*owner_active)(void *,MarvelStage01LiveCharacter *,bool);
    bool (*owner_anchor_teleport)(void *,MarvelStage01LiveCharacter *,const char *);
    bool (*owner_stop)(void *,MarvelStage01LiveCharacter *);
    bool (*owner_resume)(void *,MarvelStage01LiveCharacter *);
    bool (*authority)(void *,MarvelStage01LiveSpawner *,bool *);
    bool (*shake)(void *,MarvelStage01LiveSpawner *,float,float,float);
    bool (*start_freeze)(void *,MarvelStage01LiveCharacter *,float);
    bool (*sync)(void *,MarvelStage01LiveSpawner *,bool);
    bool (*message)(void *,MarvelStage01LiveSpawner *,SceneObject *,int,const void *);
    void (*fault)(void *,MarvelStage01LiveSpawner *);
} MarvelStage01LiveSpawnerOps;
struct MarvelStage01LiveSpawner {
    SceneObject obj; /* dedicated OBJ_MARVEL_ENEMY_SPAWNER; no stock cast */
    Animator animator,overlay_animator;
    MarvelStage01NativeAnimatedBase base;
    MarvelStage01NativeAnimatedInput animated;
    const MarvelStage01NativeAnimatedOps *animated_ops;
    const AnimMarvelMessageOps *overlay_messages;
    MarvelStage01EnemySpawnerSource source;
    const MarvelStage01LiveSpawnerOps *ops;
    MarvelStage01RoomOwner *room;
    const MarvelStage01ActorJoin *join;
    const LvlObject *native_row;
    MarvelStage01LiveCharacter *enemy;
    const MarvelStage01ActorReceipt *enemy_data;
    MarvelSceneIdentity enemy_id;
    float timer;
    int clip[4],state;
    bool admitted,initialized,reset_done,spawned,failed;
};
bool marvel_stage01_live_spawner_construct(MarvelStage01LiveSpawner *,MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const LvlObject *,const MarvelStage01LiveSpawnerOps *,SceneObject **);
bool marvel_stage01_live_spawner_init(MarvelStage01LiveSpawner *);
bool marvel_stage01_live_spawner_matches(const MarvelStage01LiveSpawner *,const SceneObject *);
/* Called only from original Enemy.Reset.SetupSpawner with the actual retained
 * source GameObjectData receipt; position is owner's current source + offset. */
bool marvel_stage01_live_spawner_setup(MarvelStage01LiveSpawner *,MarvelStage01LiveCharacter *);
bool marvel_stage01_live_spawner_initialize_spawning(MarvelStage01LiveSpawner *);
bool marvel_stage01_live_spawner_start_spawning(MarvelStage01LiveSpawner *);
bool marvel_stage01_live_spawner_do_spawn(MarvelStage01LiveSpawner *,const char *anchor);
bool marvel_stage01_live_spawner_blocking(const MarvelStage01LiveSpawner *,bool *);
#endif
