#include "marvel_stage01_native_hero_rocket_bridge.h"
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool live(const MarvelNativeHeroRocketBridge*o){return o&&o->runtime&&o->runtime->prepared&&!o->runtime->failed&&o->particles&&o->particles->prepared&&!o->particles->failed&&o->global&&o->particles->global==o->global&&o->global->prepared&&o->global->dictionary.source_generation==o->runtime->product->source_generation;}
static bool reached(MarvelNativeHeroRocketBridge*o,MarvelStage01DetachedBody*b,MarvelCookedBytes key)
{
 if(!live(o)||!b||b->phase!=MARVEL_NATIVE_BODY_INITIALIZING||!b->source_class||b->source_class->kind!=MARVEL_NATIVE_HERO_ROCKET||b->player.c.scene||!b->player.c.obj.pooled||!marvel_stage01_native_body_resource_scope_live(b))return false;
 MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(o->runtime,b);MarvelCommonContext cx;
 if(!e||e->subclass.body!=b||!e->subclass.rocket_add_active||e->subclass.rocket_add_visits>=2||!eq(key,e->subclass.reached_rocket_key)||
    !marvel_stage01_product_common_read_context(o->runtime->product,&cx)||!cx.collision_invalidation_disabled)return false;
 const MarvelStage01BodyInput*d=b->plan->lease->input;
 return eq(key,e->subclass.rocket_add_visits?d->rocket_detached_fx:d->rocket_attached_fx);
}
bool marvel_native_hero_rocket_bridge_reached(void*u,const MarvelStage01BodyInput*d,MarvelCookedBytes key)
{
 MarvelNativeHeroRocketBridge*o=u;if(!live(o)||!d)return false;size_t found=0;
 for(size_t i=0;i<o->runtime->capacity;i++){MarvelSourceHeroRuntimeEntry*e=o->runtime->entries+i;
  if(e->allocated&&e->body&&e->body->plan->lease->input==d&&reached(o,e->body,key))++found;}
 return found==1;
}
bool marvel_native_hero_rocket_bridge_add(void*u,MarvelStage01DetachedBody*b,MarvelCookedBytes key,int32_t count,bool persistent)
{
 MarvelNativeHeroRocketBridge*o=u;if(count!=8||!persistent||!reached(o,b,key)||!marvel_original_global_pool_runtime_begin(o->global))return false;
 bool ok=marvel_rocket_particle_owner_add(o->particles,b->plan->lease->input,key,count,persistent);
 bool ended=marvel_original_global_pool_runtime_end(o->global);return ok&&ended;
}
bool marvel_native_hero_rocket_bridge_owns(void*u,MarvelStage01DetachedBody*b,MarvelCookedBytes key,int32_t count,bool persistent)
{
 MarvelNativeHeroRocketBridge*o=u;return count==8&&persistent&&reached(o,b,key)&&marvel_rocket_particle_owner_owns(o->particles,b->plan->lease->input,key,count,persistent);
}
