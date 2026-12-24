#ifndef MARVEL_STAGE01_PRODUCT_ACTOR_FRAME_ROUTER_H
#define MARVEL_STAGE01_PRODUCT_ACTOR_FRAME_ROUTER_H
#include "marvel_stage01_class_camblocks.h"
#include "marvel_stage01_original_starting_wave.h"
#include "marvel_stage01_product_cinematic_frame.h"
/* Actual product only. Reuses one retained source camera/block and one
 * actual all30 typed CP owner, not class-scoped native diagnostic proof.
 * All other source frames remain required from their concrete owners. */
typedef struct MarvelStage01ProductCollisionSession MarvelStage01ProductCollisionSession;
typedef struct MarvelStage01ProductActorFrameRouter {
    MarvelStage01RoomOwner *room;
    MarvelStage01ProductCollisionSession *collision;
    MarvelStage01OriginalFrameOwner *frame;
    MarvelStage01ClassCamBlocks *blocks;
    MarvelStage01ProductCinematicOwner *cinematics;
    MarvelStage01ProductCinematicFrame cinematic_frame;
    uint64_t cinematic_stamps[30];
    MarvelStage01OriginalStartingWave starting_wave;
    const MarvelStage01OriginalFrameOps *other;
    MarvelStage01OriginalFrameOps ops;
    uint64_t completed_first_block_ticks,completed_source_camera_ticks,completed_cinematic_ticks;
    bool prepared,ready,failed;
} MarvelStage01ProductActorFrameRouter;
/* Runs before the actual native frame owner is installed, no scene
 * mutation. All source visits except these exact concrete actor Tick
 * paths are forwarded to the actual supplied source owner. */
bool marvel_stage01_product_actor_frame_router_prepare(MarvelStage01ProductActorFrameRouter*,MarvelStage01RoomOwner*,
    MarvelStage01OriginalFrameOwner*,const MarvelStage01OriginalFrameOps *actual_other);
const MarvelStage01OriginalFrameOps*marvel_stage01_product_actor_frame_router_ops(const MarvelStage01ProductActorFrameRouter*);
/* After real original room lifecycle ends, while READY or PUBLISHED. No
 * frame or Start invoked here. */
bool marvel_stage01_product_actor_frame_router_ready(MarvelStage01ProductActorFrameRouter*,MarvelStage01ClassCamBlocks*,
    MarvelStage01ProductCinematicOwner*,MarvelStage01OriginalWaveOwner*,const MarvelStage01OriginalStartingWaveOps*);
bool marvel_stage01_product_actor_frame_should_count_cinematic(void*,Scene*,SceneObject*,bool*);
#endif
