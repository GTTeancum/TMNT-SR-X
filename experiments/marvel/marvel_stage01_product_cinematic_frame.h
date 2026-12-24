#ifndef MARVEL_STAGE01_PRODUCT_CINEMATIC_FRAME_H
#define MARVEL_STAGE01_PRODUCT_CINEMATIC_FRAME_H
#include "marvel_stage01_product_cinematic_owner.h"
#include "marvel_stage01_original_frame_owner.h"
/* Actual published original room's CutscenePlayer frame dispatch. The
 * class-reset-only scope can never enter this provider. */
typedef struct MarvelStage01ProductCinematicFrame {
    MarvelStage01ProductCinematicOwner *cinematics;
    MarvelStage01OriginalFrameOwner *frame;
    uint64_t *last_tick;
    size_t capacity;
    bool ready,failed;
} MarvelStage01ProductCinematicFrame;
bool marvel_stage01_product_cinematic_frame_prepare(MarvelStage01ProductCinematicFrame*,
    MarvelStage01ProductCinematicOwner*,MarvelStage01OriginalFrameOwner*,uint64_t*,size_t);
/* Original CutscenePlayer.ShouldCountWaveObject: Active AND typed
 * BlockWaveCompletion AND live FSM != Finished. No stock proxy fallback. */
bool marvel_stage01_product_cinematic_should_count(MarvelStage01ProductCinematicFrame*,Scene*,SceneObject*,bool*);
/* Actual reached source GameObjectLayer Tick only. Visits existing native
 * vtable with bound typed original driver; never invokes explicit Start
 * instead of the source StateIdle audio/authority gate. */
bool marvel_stage01_product_cinematic_actor_tick(MarvelStage01ProductCinematicFrame*,Scene*,SceneObject*,
    MarvelStage01ActorFrameVisit,float dt);
#endif
