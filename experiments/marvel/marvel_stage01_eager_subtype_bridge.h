#ifndef MARVEL_STAGE01_EAGER_SUBTYPE_BRIDGE_H
#define MARVEL_STAGE01_EAGER_SUBTYPE_BRIDGE_H
#include "marvel_stage01_eager_class_effectivity.h"
#include "marvel_stage01_enemy_post_reset_owner.h"
#include "marvel_stage01_source_context_flags.h"
#include "marvel_stage01_instanced_group_pool.h"
/* Concrete source services composed at the actual native factory boundary.
 * Remaining source subclass/late-state operations go to explicitly real
 * downstream source owner. NULL/unimplemented reached operation fails. */
typedef struct {
    void*ctx;
    bool (*visit)(void*,MarvelStage01SubtypeActor*,MarvelStage01SubtypeVisit,float);
    bool (*state)(void*,MarvelStage01SubtypeActor*,unsigned,const char*,int,float);
    bool (*read_class_bool)(void*,const MarvelStage01SubtypeActor*,MarvelStage01CommonBool,bool*);
    bool (*component)(void*,MarvelStage01SubtypeActor*,const void*,MarvelStage01CommonComponentPhase,float);
    bool (*special)(void*,MarvelStage01SubtypeActor*,MarvelStage01CommonVisit,float,bool);
    bool (*message)(void*,MarvelStage01SubtypeActor*,SceneObject*,int,const void*);
    const char*(*idle_anim)(void*,const MarvelStage01SubtypeActor*);
    void (*fault)(void*,MarvelStage01SubtypeActor*);
    bool (*send_registry_message)(void*,MarvelStage01SubtypeActor*,SceneObject*,int32_t);
} MarvelStage01EagerRemainingServices;
typedef struct {
    MarvelStage01EagerClassEffectivity *effectivity;
    MarvelStage01EagerEnemyRuntime *enemy;
    MarvelStage01EnemySequenceRuntime *sequences;
    MarvelStage01EnemyResetOwner *reset;
    MarvelStage01EnemyPostResetOwner *post_reset;
    MarvelSourceClassContext *context;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01InstancedPoolOwner *instances;
    const MarvelStage01EagerRemainingServices *remaining;
    MarvelStage01SubtypeOps subtype_ops;
    MarvelStage01SourceClassServices class_services;
    bool prepared,failed;
} MarvelStage01EagerSubtypeBridge;
bool marvel_stage01_eager_subtype_bridge_prepare(MarvelStage01EagerSubtypeBridge*,MarvelStage01EagerClassEffectivity*,
    MarvelStage01EagerEnemyRuntime*,MarvelStage01EnemySequenceRuntime*,MarvelStage01EnemyResetOwner*,MarvelStage01EnemyPostResetOwner*,
    MarvelSourceClassContext*,MarvelStage01SourceRegistry*,MarvelStage01InstancedPoolOwner*,const MarvelStage01EagerRemainingServices*);
#endif
