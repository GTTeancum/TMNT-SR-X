#ifndef MARVEL_ORIGINAL_POOL_MANAGER_CONSTRUCTION_H
#define MARVEL_ORIGINAL_POOL_MANAGER_CONSTRUCTION_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalPoolManagerCtorRef {
    MarvelOriginalRepresentativeRef manager,occurrence;
} MarvelOriginalPoolManagerCtorRef;
typedef enum MarvelOriginalPoolManagerCtorField {
    MARVEL_ORIGINAL_POOL_LOCK_1EEA,
    MARVEL_ORIGINAL_POOL_MAXES_1EEB,
    MARVEL_ORIGINAL_POOL_POOLS_1EEC,
    MARVEL_ORIGINAL_POOL_OWNED_POOLS_1EED,
    MARVEL_ORIGINAL_POOL_STACK_1EEE
} MarvelOriginalPoolManagerCtorField;
typedef struct MarvelOriginalPoolManagerCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalPoolManagerCtorRef*);
    bool (*new_object_lock)(void *,MarvelOriginalRepresentativeRef*);
    bool (*new_pool_maxes_dictionary)(void *,MarvelOriginalRepresentativeRef*);
    bool (*new_pools_dictionary)(void *,MarvelOriginalRepresentativeRef*);
    bool (*new_owned_pools_dictionary)(void *,MarvelOriginalRepresentativeRef*);
    bool (*new_pool_stack_hashset)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalPoolManagerCtorField,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalPoolManagerCtorOps;
static inline bool mopmc_owned(const MarvelOriginalPoolManagerCtorRef*r,const MarvelOriginalPoolManagerCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->manager)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOPMC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopmc_owned(r,o))
/* #13009 original logical constructor. Actual typed empty collection
 * provider contracts only, no pool population or actor creation. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_construct(const MarvelOriginalPoolManagerCtorRef*r,const MarvelOriginalPoolManagerCtorOps*o)
{
    if(!mopmc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};
    return MOPMC(new_object_lock,&v)&&marvel_original_representative_valid(v)&&MOPMC(write_field,r->manager,MARVEL_ORIGINAL_POOL_LOCK_1EEA,v)&&
       MOPMC(new_pool_maxes_dictionary,&v)&&marvel_original_representative_valid(v)&&MOPMC(write_field,r->manager,MARVEL_ORIGINAL_POOL_MAXES_1EEB,v)&&
       MOPMC(new_pools_dictionary,&v)&&marvel_original_representative_valid(v)&&MOPMC(write_field,r->manager,MARVEL_ORIGINAL_POOL_POOLS_1EEC,v)&&
       MOPMC(new_owned_pools_dictionary,&v)&&marvel_original_representative_valid(v)&&MOPMC(write_field,r->manager,MARVEL_ORIGINAL_POOL_OWNED_POOLS_1EED,v)&&
       MOPMC(new_pool_stack_hashset,&v)&&marvel_original_representative_valid(v)&&MOPMC(write_field,r->manager,MARVEL_ORIGINAL_POOL_STACK_1EEE,v)&&
       MOPMC(object_ctor,r->manager)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOPMC
typedef struct MarvelOriginalPoolManagerStaticOps {
    void *ctx;
    bool (*owns_static)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_static_ctor)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_class_logger)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_logger)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*read_singleton)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*new_manager_receiver)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalPoolManagerCtorRef*,const MarvelOriginalPoolManagerCtorOps**);
    bool (*owns_new_receiver)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPoolManagerCtorRef*);
    bool (*write_singleton)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*read_pool_maxes)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
} MarvelOriginalPoolManagerStaticOps;
static inline bool mopms_owned(MarvelOriginalRepresentativeRef backing,const MarvelOriginalPoolManagerStaticOps*o)
{return o&&o->owns_static&&marvel_original_representative_valid(backing)&&o->owns_static(o->ctx,backing);}
#define MOPMS(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopms_owned(backing,o))
/* #13010 original static class logger backing only; no logging action. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_static_construct(MarvelOriginalRepresentativeRef backing,MarvelOriginalRepresentativeRef occurrence,const MarvelOriginalPoolManagerStaticOps*o)
{
    if(!mopms_owned(backing,o)||!marvel_original_representative_valid(occurrence)||!o->owns_static_ctor||
       !o->owns_static_ctor(o->ctx,backing,occurrence))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};
    return MOPMS(actual_class_logger,&v)&&marvel_original_representative_nullable(v)&&o->owns_static_ctor(o->ctx,backing,occurrence)&&
       MOPMS(write_logger,backing,v)&&o->owns_static_ctor(o->ctx,backing,occurrence)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #12978 actual singleton getter. Existing first read then fresh second.
 * Null first read invokes actual #13009, stores, returns captured newobj,
 * not a fresh field read or a synthesized manager. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_get_singleton(MarvelOriginalRepresentativeRef backing,const MarvelOriginalPoolManagerStaticOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!mopms_owned(backing,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};
    if(!MOPMS(read_singleton,backing,&v)||!marvel_original_representative_nullable(v))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(v.object){
        if(!MOPMS(read_singleton,backing,&v)||!marvel_original_representative_nullable(v))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else{
        MarvelOriginalPoolManagerCtorRef child={0};const MarvelOriginalPoolManagerCtorOps*p=NULL;
        if(!MOPMS(new_manager_receiver,backing,&child,&p)||!p||p->ctx!=o->ctx||
           !MOPMS(owns_new_receiver,backing,&child)||
           marvel_original_pool_manager_construct(&child,p)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mopms_owned(backing,o)||
           !MOPMS(owns_new_receiver,backing,&child)||!MOPMS(write_singleton,backing,child.manager))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        v=child.manager;
    }
    *out=v;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12979 original PreloadingStarted: first actual singleton getter
 * can return null; else another complete actual getter and direct
 * nullable _poolMaxes field. Does NOT start preloading. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_get_preloading_started(MarvelOriginalRepresentativeRef backing,const MarvelOriginalPoolManagerStaticOps*o,bool*out)
{
    if(!out||!mopms_owned(backing,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef manager={0},maxes={0};
    if(marvel_original_pool_manager_get_singleton(backing,o,&manager)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!manager.object){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(marvel_original_pool_manager_get_singleton(backing,o,&manager)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !marvel_original_representative_valid(manager)||!MOPMS(read_pool_maxes,manager,&maxes)||!marvel_original_representative_nullable(maxes))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=maxes.object!=NULL;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOPMS
typedef struct MarvelOriginalPoolManagerInitOps {
    void *ctx;
    bool (*owns_init)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalPoolManagerInitOps;
/* #12980 Init literal ret only, actual occurrence gate. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_init(MarvelOriginalRepresentativeRef manager,MarvelOriginalRepresentativeRef occurrence,const MarvelOriginalPoolManagerInitOps*o)
{
    return o&&o->owns_init&&marvel_original_representative_valid(manager)&&marvel_original_representative_valid(occurrence)&&o->owns_init(o->ctx,manager,occurrence)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
}
#endif
