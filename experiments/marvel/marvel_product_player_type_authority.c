#include "marvel_product_player_type_authority.h"
static bool live(const MarvelProductPlayerTypeAuthority*a)
{
    return a&&a->prepared&&a->globals&&a->globals->constructed&&!a->globals->failed&&a->globals->data&&
       a->types&&a->types->globals==a->globals&&a->types->generation==a->globals->generation&&
       a->singletons&&a->singletons->prepared&&!a->singletons->failed&&a->singletons->globals==a->globals&&
       a->saves&&a->saves->globals==a->globals&&a->saves->prepared&&!a->saves->failed&&
       a->saves->ops==&a->save_ops&&a->initial&&a->initial->globals==a->globals&&
       a->initial->prepared&&!a->initial->failed&&a->initial->initialized&&a->initial->loaded;
}
static bool types(const MarvelProductPlayerTypeAuthority*a)
{
    if(!a||!a->types||a->types->globals!=a->globals)return false;
    for(unsigned i=0;i<4;++i){
        const MarvelProductOriginalType*t=NULL;
        if(!marvel_product_original_types_lookup(a->types,(MarvelProductOriginalTypeSlot)i,&t)||
           !t||t->slot!=(MarvelProductOriginalTypeSlot)i)return false;
    }
    return true;
}
bool marvel_product_player_type_authority_owns_manager(void*u)
{
    /* Source singleton getter occurs before PlayerManager itself exists;
       type stores already happened in actual Paris ctor. */
    MarvelProductPlayerTypeAuthority*a=u;
    return live(a)&&types(a);
}
static const MarvelSourceSaveOwner*row(const MarvelProductPlayerTypeAuthority*a,unsigned i)
{return i>=4?NULL:i?&a->saves->additional[i-1]:&a->globals->data->save;}
static bool actual_manager(void*u,uint64_t id,const MarvelSourcePlayerManager*p)
{
    MarvelProductPlayerTypeAuthority*a=u;const MarvelStage01ProductGlobalData*g=a?a->globals->data:NULL;
    return live(a)&&types(a)&&g&&id&&id==a->singletons->player&&id==g->player_manager&&p==&g->players&&
       g->players_constructed&&marvel_source_players_owns_constructor(p,id,true)&&
       !a->saves->initializing&&!a->saves->initialized&&!a->saves->registered&&
       a->singletons->ops->owns_player_manager_getter(a->singletons->ops->ctx);
}
static bool actual_save_ctor(void*u,uint64_t id,unsigned i,const MarvelSourceSaveGame*s)
{
    MarvelProductPlayerTypeAuthority*a=u;const MarvelSourceSaveOwner*o=NULL;
    const MarvelStage01ProductGlobalData*g=a?a->globals->data:NULL;
    if(!live(a)||!types(a)||!g||id!=a->singletons->player||id!=g->player_manager||
       !a->saves->initializing||a->saves->constructing!=i||a->saves->registered!=i||
       !(o=row(a,i))||s!=&o->save||!marvel_source_players_owns_constructor(&g->players,id,true))return false;
    /* Original SaveGame ctor begin already reached, before its virtual
       ResetHeroProgression enters real CharacterManager getter. */
    const MarvelProductOriginalType*t=NULL;
    return marvel_product_original_types_lookup(a->types,MARVEL_TYPE_SAVE_GAME,&t)&&t&&o->source_product_ctor&&
       !o->source_ctor_complete&&!o->live&&!o->failed&&o->source_version==7&&s->id&&s->player_index==i&&
       s->generation==g->generation&&s->storage==g->storage&&!s->save_slot;
}
static bool add_save(void*u,unsigned i,MarvelSourceSaveGame*s,uint64_t*out)
{
    MarvelProductPlayerTypeAuthority*a=u;const MarvelSourceSaveOwner*o=NULL;
    if(!live(a)||!types(a)||!a->saves->initializing||a->saves->constructing!=i||
       a->saves->registered!=i||!(o=row(a,i))||s!=&o->save||!o->source_ctor_complete||o->failed)return false;
    return marvel_product_initial_save_register_player(a->initial,i,s,out);
}
static bool owns_save(void*u,unsigned i,const MarvelSourceSaveGame*s,uint64_t id)
{
    MarvelProductPlayerTypeAuthority*a=u;const MarvelSourceSaveOwner*o=NULL;
    return live(a)&&types(a)&&(o=row(a,i))&&s==&o->save&&o->source_ctor_complete&&
       marvel_product_initial_save_owns_player(a->initial,i,s,id);
}
static bool request(void*u,unsigned i,const MarvelSourceSaveGame*s)
{
    MarvelProductPlayerTypeAuthority*a=u;
    return live(a)&&i<4&&a->saves->request_started&&i==a->saves->requested&&
       marvel_product_global_services_step_current(a->globals,MARVEL_GLOBAL_LOAD_ALL_SAVES)&&
       owns_save(a,i,s,a->saves->receipts[i]);
}
static bool missing(void*u,unsigned i,const MarvelSourceSaveGame*s)
{
    MarvelProductPlayerTypeAuthority*a=u;
    return live(a)&&i<4&&a->saves->load_started&&i==a->saves->completed&&a->saves->current_loading==s&&
       owns_save(a,i,s,a->saves->receipts[i])&&a->source->owns_actual_missing_load(a->source->ctx,a->saves,i,s);
}
bool marvel_product_player_type_authority_prepare(MarvelProductPlayerTypeAuthority*a,MarvelProductGlobalServices*g,
    MarvelProductOriginalTypeRegistry*t,MarvelProductSourceSingletons*singletons,MarvelProductPlayerSaveRegistry*saves,MarvelProductInitialSaveOwner*initial,
    const MarvelProductPlayerTypeAuthoritySource*source)
{
    if(!a||a->prepared||!g||!g->constructed||!t||t->globals!=g||!singletons||!singletons->prepared||
       singletons->globals!=g||!saves||saves->prepared||!initial||initial->globals!=g||!initial->loaded||
       !source||!source->ctx||!source->owns_actual_missing_load)return false;
    *a=(MarvelProductPlayerTypeAuthority){.globals=g,.types=t,.singletons=singletons,.saves=saves,.initial=initial,.source=source,.prepared=true};
    a->save_ops=(MarvelProductPlayerSaveRegistryOps){a,actual_manager,actual_save_ctor,add_save,owns_save,request,missing};
    return types(a)&&marvel_product_player_saves_prepare(saves,&a->save_ops,g)&&live(a);
}
bool marvel_product_player_type_authority_owns_local_types(const MarvelProductPlayerTypeAuthority*a,uint64_t actual_save)
{
    if(!live(a)||!types(a)||!actual_save||!a->saves->initialized)return false;
    MarvelSourceSaveOwner*s=marvel_product_player_saves_find(a->saves,actual_save);
    return s&&s->save.id==actual_save&&s->source_product_ctor&&s->source_load_complete&&s->save.ready;
}
