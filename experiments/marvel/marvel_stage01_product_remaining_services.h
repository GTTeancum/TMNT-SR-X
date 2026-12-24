#ifndef MARVEL_STAGE01_PRODUCT_REMAINING_SERVICES_H
#define MARVEL_STAGE01_PRODUCT_REMAINING_SERVICES_H
#include "marvel_stage01_breakable_eager_runtime.h"
#include "marvel_stage01_boss_eager_runtime.h"
#include "marvel_stage01_pickup_eager_runtime.h"
#include "marvel_stage01_spawner_eager_runtime.h"
#include "marvel_stage01_noncharacter_animated_owner.h"
#include "marvel_stage01_source_players.h"
/* Concrete physical non-character and Breakable source owners. Product
 * save, source animation and registry services are independent real owners. */
typedef struct MarvelStage01ProductRemainingHooks {
    void*ctx;
    bool(*owns_selected_players)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
    bool(*owns_actual_source_rng)(void*,const Scene*);
    bool(*read_original_authority)(void*,const MarvelStage01LiveCharacter*,bool*);
    bool(*set_original_audio_parameter)(void*,const MarvelStage01BossEagerRuntime*,const char*,float);
    bool(*read_saved_cube_unlock)(void*,const MarvelSourcePlayer*,const MarvelStage01LivePickup*,bool*);
    bool(*clear_original_link)(void*,MarvelStage01NonCharacterAnimatedEntry*,SceneObject*);
    bool(*message_can)(void*,const MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool(*message_deliver)(void*,MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool(*sound_qualify)(void*,const MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,const char*);
    void(*fault)(void*,const SceneObject*,const char*);
} MarvelStage01ProductRemainingHooks;
typedef struct MarvelStage01ProductRemainingServices {
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelSourcePlayerManager*players;
    const MarvelStage01ProductRemainingHooks*hooks;
    uint64_t*serial;
    MarvelStage01BreakableEagerRuntime breakable;
    MarvelStage01BossEagerRuntime boss;
    MarvelStage01BossEagerOps boss_ops;
    MarvelStage01PickupEagerRuntime pickup;
    MarvelStage01SpawnerEagerRuntime spawner;
    MarvelStage01NonCharacterAnimatedOwner animation;
    MarvelStage01NonCharacterAnimatedEntry animation_rows[20];
    MarvelStage01NonCharacterAnimatedHooks animation_hooks;
    MarvelStage01PickupEagerHooks pickup_hooks;
    MarvelStage01SpawnerEagerHooks spawner_hooks;
    MarvelStage01EagerRemainingServices remaining;
    bool prepared,bound,failed;
} MarvelStage01ProductRemainingServices;
bool marvel_stage01_product_remaining_prepare(MarvelStage01ProductRemainingServices*,MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,
    MarvelSourcePlayerManager*,const MarvelStage01ProductRemainingHooks*,uint64_t*);
bool marvel_stage01_product_remaining_bind(MarvelStage01ProductRemainingServices*,MarvelStage01EagerSession*);
#endif
