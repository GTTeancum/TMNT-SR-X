#ifndef MARVEL_LEVEL01_ANIMATED_ACTOR_DRAW_H
#define MARVEL_LEVEL01_ANIMATED_ACTOR_DRAW_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_stage01_live_spawner.h"
#include "marvel_stage01_live_pickup.h"

typedef enum MarvelLevel01AnimatedDrawRole {
    MARVEL_DRAW_PRIMARY, MARVEL_DRAW_SPAWNER_OVERLAY
} MarvelLevel01AnimatedDrawRole;
typedef struct {
    GameRunProductOriginalAnimationView live;
    uint8_t rgba[4]; /* actual Animator2d.AnimColor, independently retained */
    unsigned variant;
    int palette;
} MarvelLevel01AnimatedDrawLease;
typedef struct {
    void*ctx;
    /* Exact mutable original cached GameObject2d.GetGamePriorityInfo
     * (including source override/pit decision where reached). No inferred
     * legacy layer. Must return the actual adopted Stage priority name. */
    bool (*read_priority)(void*,const MarvelStage01RoomOwner*,const SceneObject*,const char**,bool*);
    /* Exact actual current native Animator resource lease, original
     * canonical path, effective palette + variant and current AnimColor.
     * Overlay has its OWN palette/color set by original Init/Reset. */
    bool (*read_lease)(void*,const MarvelStage01RoomOwner*,const SceneObject*,const Animator*,
        MarvelCookedBytes,MarvelLevel01AnimatedDrawRole,MarvelLevel01AnimatedDrawLease*);
    bool (*owns_lease)(void*,const MarvelStage01RoomOwner*,const SceneObject*,const Animator*,
        MarvelCookedBytes,MarvelLevel01AnimatedDrawRole,const MarvelLevel01AnimatedDrawLease*);
} MarvelLevel01AnimatedDrawServices;

/* Actual source AnimatedEnemySpawner.Render and AnimatedGameObject.Render
 * / RenderFlat. Direct native physical object and exact current two native
 * Animators, including independent overlay palette/priority. No stock
 * AnimatedSpawner/SpawnCoordinator cast and no invented visibility. */
bool marvel_level01_collect_animated_spawner(const MarvelLevel01AnimatedDrawServices*,
    const MarvelStage01RoomOwner*,const MarvelStage01LiveSpawner*,StageActor*,size_t,size_t*);
bool marvel_level01_verify_animated_spawner(const MarvelLevel01AnimatedDrawServices*,
    const MarvelStage01RoomOwner*,const MarvelStage01LiveSpawner*,const StageActor*);
#endif
