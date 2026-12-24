#include "marvel_product_character_pool_bridge.h"
static bool fail(MarvelProductCharacterPoolBridge*b){if(b)b->failed=true;return false;}
static bool live(const MarvelProductCharacterPoolBridge*b){
 return b&&b->ready&&!b->failed&&b->setup&&b->setup->prepared&&!b->setup->failed&&b->assets&&b->assets->prepared&&b->assets->source_metadata&&
    b->pools&&b->pools->prepared&&!b->pools->failed&&b->pools->assets==b->assets&&b->pools->global==b->setup->global&&
    b->assets->players&&b->assets->players->catalog==b->setup->catalog&&!b->assets->players->class_empty_only;
}
bool marvel_product_character_pool_bridge_prepare(MarvelProductCharacterPoolBridge*b,const MarvelProductCharacterPoolBridgeOps*o,
 MarvelProductCharacterSetup*s,MarvelStage01BodyOwner*a,MarvelSourceHeroPoolOwner*p){
 if(!b||b->ready||b->failed||!o||!o->read_actual_template||!o->owns_actual_template||!s||!a||!p)return false;
 *b=(MarvelProductCharacterPoolBridge){.ops=o,.setup=s,.assets=a,.pools=p,.ready=true};
 return live(b)||fail(b);
}
static bool reached(void*u,uint64_t character,uint64_t id,int32_t n,bool persistent){
 MarvelProductCharacterPoolBridge*b=u;const MarvelProductCharacterRow*r=b?b->active:0;
 return live(b)&&b->setup->started&&!b->setup->complete&&b->setup->initialized==15&&b->completed==b->setup->pools&&b->completed<15&&
    r==b->setup->rows+b->completed&&r->initialized&&!r->pool_added&&r->character->character_info==character&&b->templates[b->completed]==id&&
    n==4&&persistent&&b->setup->ops->owns_original_worker(b->setup->ops->ctx,b->setup->catalog->manager);
}
bool marvel_product_character_pool_bridge_add(void*u,const MarvelProductCharacterRow*r,int32_t n,bool persistent){
 MarvelProductCharacterPoolBridge*b=u;
 if(!live(b)||b->active||b->completed>=15||r!=b->setup->rows+b->completed||!r->initialized||!r->character||n!=4||!persistent||
    !b->setup->started||b->setup->complete||b->setup->initialized!=15||
    !b->setup->ops->owns_original_worker(b->setup->ops->ctx,b->setup->catalog->manager))return fail(b);
 uint64_t id=0;MarvelCookedBytes raw={0};b->active=r;
 if(!b->ops->read_actual_template(b->ops->ctx,r->character,&id,&raw)||!id||!raw.data||!raw.size||
    !b->ops->owns_actual_template(b->ops->ctx,r->character,id,raw)||!marvel_original_global_pool_runtime_begin(b->setup->global))return fail(b);
 b->templates[b->completed]=id;
 bool ok=marvel_stage01_body_owner_load(b->assets,r->character,id,raw);
 if(!marvel_original_global_pool_runtime_end(b->setup->global))ok=false;
 if(ok)ok=marvel_source_hero_pool_preload_character(b->pools,r->character->character_info,id,n,persistent,b,reached);
 b->active=0;if(!ok)return fail(b);++b->completed;return true;
}
bool marvel_product_character_pool_bridge_owns(void*u,const MarvelProductCharacterRow*r,int32_t n,bool persistent){
 MarvelProductCharacterPoolBridge*b=u;if(!live(b)||!r||!r->character||n!=4||!persistent)return false;
 size_t i=0;while(i<b->completed&&r!=b->setup->rows+i)++i;if(i>=b->completed||!b->templates[i])return false;
 const MarvelStage01BodyOwnerSlot*asset=marvel_stage01_body_owner_find(b->assets,r->character->character_info,b->templates[i]);
 if(!asset||asset->character!=r->character||!marvel_stage01_body_owner_owns(b->assets,asset))return false;
 if(!marvel_original_global_pool_runtime_begin(b->setup->global))return false;
 const MarvelOriginalGlobalPoolEntry*e=marvel_original_global_pool_find(&b->setup->global->dictionary,r->character->actor_template);
 bool ok=e&&e->actual_pool&&e->persistent&&e->actual_pool->count==4&&marvel_source_hero_pool_owns_global(b->pools,e->actual_pool,e->generation);
 return marvel_original_global_pool_runtime_end(b->setup->global)&&ok;
}
