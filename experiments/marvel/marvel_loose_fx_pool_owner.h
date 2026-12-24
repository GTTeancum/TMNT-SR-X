#ifndef MARVEL_LOOSE_FX_POOL_OWNER_H
#define MARVEL_LOOSE_FX_POOL_OWNER_H
#include "marvel_stage01_attack_fx_input.h"
#include "marvel_stage01_native_animated_base.h"
#include "marvel_retained_anim_owner.h"
#include "fx.h"
enum {MARVEL_LOOSE_FX_POOL_SIZE=5};
typedef struct MarvelLooseFXPoolOwner MarvelLooseFXPoolOwner;
typedef struct MarvelLooseFXBody {
 FX native;
 MarvelStage01NativeAnimatedBase base;
 MarvelStage01NativeAnimatedInput input;
 MarvelRetainedAnimView view;
 LvlObject carrier;
 int32_t start_clip,end_clip;
 float render_priority_override;
 bool has_die_override;
} MarvelLooseFXBody;
typedef struct MarvelLooseFXSourceOps {
 void *ctx;
 bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 bool (*prepare_member_identity)(void*,MarvelLooseFXPoolOwner*,MarvelLooseFXBody*,size_t);
 bool (*record_disposed_transition)(void*,MarvelLooseFXPoolOwner*,SceneObject*);
 bool (*register_pool)(void*,MarvelLooseFXPoolOwner*,ScenePool*,uint64_t,bool);
 bool (*owns_pool)(void*,const MarvelLooseFXPoolOwner*,const ScenePool*,uint64_t,bool);
 bool (*read_disposed_time)(void*,const MarvelLooseFXPoolOwner*,const SceneObject*,uint64_t*);
 bool (*owns_admitted)(void*,const MarvelLooseFXPoolOwner*,const MarvelLooseFXBody*,const Scene*);
 /* Actual original ParisMath.GetRandom(min,max) including original RNG,
  * not libc random or a predetermined duration. */
 bool (*random_range)(void*,float,float,float*);
} MarvelLooseFXSourceOps;
struct MarvelLooseFXPoolOwner {
 MarvelRetainedAnimOwner *animations;
 const MarvelRetainedAnimAsset *asset;
 const MarvelLooseFXSourceOps *source_ops;
 const MarvelStage01NativeAnimatedOps *animated_ops;
 MarvelStage01AttackFXInput source;
 LvlFX carrier;
 MarvelLooseFXBody body[MARVEL_LOOSE_FX_POOL_SIZE];
 SceneObject *members[MARVEL_LOOSE_FX_POOL_SIZE];
 ScenePool native_pool;
 char key[128];
 uint64_t generation,pool_generation,*serial;
 size_t add_visits;
 bool prepared,registered,failed;
};
bool marvel_loose_fx_pool_prepare(MarvelLooseFXPoolOwner*,MarvelRetainedAnimOwner*,
 const MarvelLooseFXSourceOps*,const MarvelStage01NativeAnimatedOps*,MarvelCookedBytes,MarvelCookedBytes,uint64_t,uint64_t*);
bool marvel_loose_fx_pool_add(MarvelLooseFXPoolOwner*,MarvelCookedBytes,int32_t,bool);
bool marvel_loose_fx_pool_owns(const MarvelLooseFXPoolOwner*);
/* Nonrecursive actual resource/physical subject proof during source Init;
 * caller also proves original Scene/GUID identity. No registration assumed. */
bool marvel_loose_fx_pool_owns_subject(const MarvelLooseFXPoolOwner*,const MarvelStage01NativeAnimatedBase*);
bool marvel_loose_fx_pool_owns_member(const MarvelLooseFXPoolOwner*,const MarvelLooseFXBody*);
MarvelLooseFXBody *marvel_loose_fx_pool_pick_disposed(MarvelLooseFXPoolOwner*);
bool marvel_loose_fx_pool_reset_admitted(MarvelLooseFXPoolOwner*,MarvelLooseFXBody*,Scene*);
bool marvel_loose_fx_pool_retire(MarvelLooseFXPoolOwner*,void*,bool (*)(void*,const MarvelLooseFXPoolOwner*));
#endif
