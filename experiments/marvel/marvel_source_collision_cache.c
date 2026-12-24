#include "marvel_source_collision_cache.h"
#include <stdlib.h>
#include <string.h>
static bool equal(MarvelSourceCollisionBodyRef a,MarvelSourceCollisionBodyRef b)
{return a.actual_body==b.actual_body&&a.object==b.object&&a.allocation==b.allocation;}
static size_t index_of(const MarvelSourceCollisionList*l,MarvelSourceCollisionBodyRef ref)
{for(size_t i=0;i<l->count;i++)if(equal(l->rows[i],ref))return i;return l->count;}
static void remove_ref(MarvelSourceCollisionList*l,MarvelSourceCollisionBodyRef ref)
{
    size_t i=index_of(l,ref);if(i==l->count)return;
    memmove(l->rows+i,l->rows+i+1,(l->count-i-1)*sizeof *l->rows);--l->count;
}
static bool add_ref(MarvelSourceCollisionList*l,MarvelSourceCollisionBodyRef ref,bool push_front)
{
    /* Original ListOfUnique.Add ignores existing; PushFront removes
     * existing then inserts at zero, not append/sort. */
    size_t i=index_of(l,ref);
    if(!push_front&&i!=l->count)return true;
    if(push_front&&i!=l->count)remove_ref(l,ref);
    if(l->count>=l->capacity)return false;
    if(push_front){memmove(l->rows+1,l->rows,l->count*sizeof *l->rows);l->rows[0]=ref;}
    else l->rows[l->count]=ref;
    ++l->count;return true;
}
static bool fail(MarvelSourceCollisionCache*c){if(c)c->failed=true;return false;}
bool marvel_source_collision_cache_prepare(MarvelSourceCollisionCache*c,const Scene*s,uint64_t gen,const MarvelSourceCollisionCacheOps*ops,size_t cap)
{
    size_t lists=3u+MARVEL_SOURCE_COLLISION_TYPE_BITS;
    if(!c||c->prepared||!s||!gen||!ops||!ops->read||!ops->cleanup_linked_children||!cap||
       cap>SIZE_MAX/lists/sizeof(MarvelSourceCollisionBodyRef))return false;
    MarvelSourceCollisionBodyRef*storage=calloc(cap*lists,sizeof *storage);if(!storage)return false;
    *c=(MarvelSourceCollisionCache){.active_scene=s,.scene_generation=gen,.ops=ops,.storage=storage,.capacity=cap,.prepared=true};
    c->invalidated=(MarvelSourceCollisionList){storage,0,cap};c->active=(MarvelSourceCollisionList){storage+cap,0,cap};
    c->need_test=(MarvelSourceCollisionList){storage+2*cap,0,cap};
    for(unsigned i=0;i<MARVEL_SOURCE_COLLISION_TYPE_BITS;i++)c->type[i]=(MarvelSourceCollisionList){storage+(3+i)*cap,0,cap};
    return true;
}
bool marvel_source_collision_cache_read(MarvelSourceCollisionCache*c,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out)
{return c&&c->prepared&&!c->failed&&r&&r->actual_body&&r->object&&r->allocation&&out&&c->ops->read(c->ops->ctx,r,out);}
bool marvel_source_collision_cache_invalidate(MarvelSourceCollisionCache*c,MarvelSourceCollisionBodyRef r,bool disable)
{
    if(!c||!c->prepared||c->failed)return false;
    if(disable)return true; /* original CollisionManager.DisableInvalidate early return */
    MarvelSourceCollisionBodyState state;
    if(!marvel_source_collision_cache_read(c,&r,&state))return fail(c);
    /* Source HashSet invalidated bodies only Add until Clear. Its CLR
     * insertion slot enumeration preserves first actual invalidation
     * order here, repeated invalidation doesn't move the entry. */
    return add_ref(&c->invalidated,r,false)||fail(c);
}
static bool reset_current(const MarvelSourceCollisionCache*c,const Scene*s,uint64_t gen)
{return c&&c->prepared&&!c->failed&&!c->updating&&s==c->active_scene&&gen==c->scene_generation;}
bool marvel_source_collision_cache_reset_body_lists(MarvelSourceCollisionCache*c,const Scene*s,uint64_t gen)
{
    if(!reset_current(c,s,gen))return false;
    c->active.count=0;
    for(unsigned k=0;k<MARVEL_SOURCE_COLLISION_TYPE_BITS;k++)c->type[k].count=0;
    /* Original Reset clears precisely _activeRigidBodies and Values of
     * _cacheCollisionType. It does not clear _cacheNeedTest or either
     * pending invalidated queue. */
    return true;
}
bool marvel_source_collision_cache_reset_timing(MarvelSourceCollisionCache*c,const Scene*s,uint64_t gen)
{
    if(!reset_current(c,s,gen)||c->reset_visits==UINT64_MAX)return false;
    c->collision_peak_time=0.0;c->total_collision_time=0.0;c->total_collision_count=0;
    ++c->reset_visits;return true;
}
bool marvel_source_collision_cache_update(MarvelSourceCollisionCache*c,const Scene*s,uint64_t gen)
{
    if(!c||!c->prepared||c->failed||c->updating||s!=c->active_scene||gen!=c->scene_generation||
       c->update_visits==UINT64_MAX)return false;
    c->updating=true;
    for(size_t i=0;i<c->invalidated.count;i++){
        const MarvelSourceCollisionBodyRef ref=c->invalidated.rows[i];MarvelSourceCollisionBodyState cur;
        if(!marvel_source_collision_cache_read(c,&ref,&cur))return fail(c);
        if(cur.enabled&&cur.owner_scene==s){
            if(!add_ref(&c->active,ref,cur.link_with_collided_objects)||
               (cur.mask&&!add_ref(&c->need_test,ref,cur.link_with_collided_objects)))return fail(c);
            /* Original actual CollisionFlag powers 1..1024. All current
             * supported source classes use those flags. */
            if(cur.type&~(uint16_t)2047u)return fail(c);
            for(unsigned k=0;k<MARVEL_SOURCE_COLLISION_TYPE_BITS;k++)if(cur.type&(1u<<k))
                if(!add_ref(c->type+k,ref,false))return fail(c);
        }else{
            if(!c->ops->cleanup_linked_children(c->ops->ctx,&ref))return fail(c);
            remove_ref(&c->active,ref);
            for(unsigned k=0;k<MARVEL_SOURCE_COLLISION_TYPE_BITS;k++)remove_ref(c->type+k,ref);
            /* Original UpdateBodiesCache does NOT remove from need_test:
             * later TestBodyCollisions tests actual Enabled/Mask/owner.
             * Native source owner must retain the real allocation until
             * source cache reset (not dereference freed body). */
        }
    }
    c->invalidated.count=0;c->updating=false;++c->update_visits;return true;
}
void marvel_source_collision_cache_release(MarvelSourceCollisionCache*c)
{if(c){free(c->storage);memset(c,0,sizeof *c);}}
