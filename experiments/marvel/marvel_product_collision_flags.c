#include "marvel_product_collision_flags.h"
#include "marvel_product_preload_leaves.h"
static bool live(const MarvelProductCollisionFlagOwner*o)
{
 return o&&o->prepared&&o->globals&&o->globals->prepared&&o->globals->constructed&&!o->globals->failed&&
    o->pools&&o->pools->prepared&&o->pools->source_product_mode&&o->generation&&
    o->generation==o->globals->generation&&o->generation==o->pools->dictionary.source_generation;
}
bool marvel_product_collision_flags_prepare(MarvelProductCollisionFlagOwner*o,MarvelProductGlobalServices*g,MarvelOriginalGlobalPoolRuntime*p)
{
 if(!o||o->prepared||!g||!g->prepared||!g->constructed||g->failed||!p||!p->prepared||!p->source_product_mode||
    !g->generation||p->dictionary.source_generation!=g->generation||!p->dictionary.initialized||
    p->dictionary.count||p->dictionary.scope_depth||p->dictionary.failed||
    p->native_lock_enter!=marvel_product_pool_lock_begin||p->native_lock_leave!=marvel_product_pool_lock_end||
    !p->native_lock_ctx||!g->character_lock||((const MarvelProductPoolLock*)p->native_lock_ctx)->mutex!=g->character_lock)return false;
 *o=(MarvelProductCollisionFlagOwner){.globals=g,.pools=p,.generation=g->generation,.prepared=true};
 SDL_AtomicSet(&o->disabled,0);return true;
}
bool marvel_product_collision_flags_read(void*u,bool*out)
{
 MarvelProductCollisionFlagOwner*o=u;if(!live(o)||!out)return false;
 *out=SDL_AtomicGet(&o->disabled)!=0;return true;
}
static bool scope_locked(const MarvelOriginalGlobalPoolRuntime*p)
{
 const MarvelOriginalGlobalPoolOwner*d=&p->dictionary;uint64_t thread=0;
 return d->initialized&&d->scope_depth&&d->scope_thread&&d->ops&&d->ops->read_current_game_thread&&
    d->ops->read_current_game_thread(d->ops->ctx,&thread)&&thread==d->scope_thread;
}
bool marvel_product_collision_flags_owns_pool_scope(const MarvelProductCollisionFlagOwner*o)
{
 if(!live(o))return false;MarvelOriginalGlobalPoolRuntime*p=o->pools;
 if(!p->native_lock_enter(p->native_lock_ctx))return false;
 bool ok=scope_locked(p);return p->native_lock_leave(p->native_lock_ctx)&&ok;
}
bool marvel_product_collision_flags_set(void*u,bool value)
{
 MarvelProductCollisionFlagOwner*o=u;if(!live(o))return false;MarvelOriginalGlobalPoolRuntime*p=o->pools;
 /* Actual source AddPool scopes check source thread under its native
  * reentrant singleton lock. Each original call saves/restores the real
  * old flag independently; not an invented per-thread stack. */
 if(!p->native_lock_enter(p->native_lock_ctx))return false;
 const bool ok=scope_locked(p)&&(!p->source_lazy_reserved||p->source_ctor_published);
 if(ok)SDL_AtomicSet(&o->disabled,value?1:0);
 return p->native_lock_leave(p->native_lock_ctx)&&ok;
}
