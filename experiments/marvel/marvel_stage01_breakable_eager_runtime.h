#ifndef MARVEL_STAGE01_BREAKABLE_EAGER_RUNTIME_H
#define MARVEL_STAGE01_BREAKABLE_EAGER_RUNTIME_H
#include "marvel_stage01_eager_session.h"
typedef struct {
    MarvelStage01SubtypeActor*source;MarvelSceneIdentity member;
    FlashAnim hurt_flash;uint8_t colors[20][4];
    SceneObject*post_death_fx;SceneObject*spawner;
    unsigned change_state_visits;
    uint64_t reset_visits,post_reset_visit;
    bool initialized,reset,post_reset;
} MarvelStage01BreakableEagerEntry;
typedef struct {
    MarvelStage01EagerSession*session;
    MarvelStage01BreakableEagerEntry rows[13];
    size_t count;
    bool failed;
} MarvelStage01BreakableEagerRuntime;
/* Actual original Breakable source early class lifecycle. This bounded
 * owner handles source no-spawner ordinary Breakable idle initial state;
 * real pickup/trigger native message recipients remain separate. */
bool marvel_stage01_breakable_eager_prepare(MarvelStage01BreakableEagerRuntime*,MarvelStage01EagerSession*);
bool marvel_stage01_breakable_eager_visit(void*,MarvelStage01SubtypeActor*,MarvelStage01SubtypeVisit,float);
bool marvel_stage01_breakable_eager_bool(void*,const MarvelStage01SubtypeActor*,MarvelStage01CommonBool,bool*);
bool marvel_stage01_breakable_eager_special(void*,MarvelStage01SubtypeActor*,MarvelStage01CommonVisit,float,bool);
#endif
