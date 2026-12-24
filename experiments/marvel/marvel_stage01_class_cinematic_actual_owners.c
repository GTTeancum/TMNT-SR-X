#include "marvel_stage01_class_cinematic_actual_owners.h"
#include <string.h>
static bool scope_current(const MarvelStage01ClassLocalScope*s)
{
    return s&&s->prepared&&!s->failed&&s->proof&&s->proof->prepared&&!s->proof->failed&&
       s->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!s->proof->room.scene_id&&s->proof->room.scene&&
       !s->proof->room.scene->started&&s->common&&marvel_stage01_product_common_class_scene_live(s->common)&&
       s->common->class_scene_scope==s&&s->common->class_scene_token==s->token;
}
static bool owns_empty_scope(const void*ctx,uint64_t token)
{
    const MarvelStage01ClassEmptyPlayers*p=ctx;
    return p&&p->scope&&p->catalog&&p->source_ops&&scope_current(p->scope)&&p->scope->token==token&&
       p->catalog->sealed&&!p->catalog->failed&&p->source_ops->owns_catalog&&
       p->source_ops->owns_catalog(p->source_ops->ctx,p->catalog);
}
bool marvel_stage01_class_empty_players_prepare(MarvelStage01ClassEmptyPlayers*p,
    MarvelStage01ClassLocalScope*s,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial)
{
    if(!p||p->prepared||p->manager.id||!scope_current(s)||s->common->active||!c||!ops||!serial||
       *serial==UINT64_MAX||!c->sealed||c->failed||c->count!=15||!ops->owns_catalog||!ops->owns_catalog(ops->ctx,c))return false;
    p->scope=s;p->catalog=c;p->source_ops=ops;
    if(!marvel_source_players_init_class_empty(&p->manager,++*serial,serial,c,ops,s->token,p,owns_empty_scope))return false;
    p->prepared=true;return true;
}
static bool empty(void*ctx,const MarvelSourcePlayerManager*p)
{
    MarvelStage01ClassCinematicActualOwners*o=ctx;
    if(!o||!o->prepared||!scope_current(o->scope)||!p||p!=o->players||p->failed||!p->id||p->count||p->last_join||
       !p->catalog||!p->catalog->sealed||p->catalog->failed||!p->ops||!p->ops->owns_catalog||
       !p->ops->owns_catalog(p->ops->ctx,p->catalog))return false;
    for(size_t i=0;i<MARVEL_SOURCE_MAX_PLAYERS;++i)if(p->rows[i].live||p->rows[i].id||p->rows[i].controller||p->rows[i].save)return false;
    if(o->empty)return o->empty->prepared&&p==&o->empty->manager&&
       marvel_source_players_class_empty(p,o->scope->token,o->empty)&&
       (!o->body_assets||o->body_assets->players==p);
    /* Independent actual retained BodyOwner's already prepared source
     * PlayerManager and actual catalog, no synthetic empty replacement. */
    return o->body_assets&&o->body_assets->prepared&&o->body_assets->players==p&&
       o->body_assets->source&&o->body_assets->serial&&o->body_assets->generation;
}
static bool read_beetle(void*ctx,const SceneObject*m,MarvelStage01LiveCharacter**out)
{
    MarvelStage01ClassCinematicActualOwners*o=ctx;
    if(!o||!o->prepared||!scope_current(o->scope)||!out||!m||!o->eager||!o->eager->prepared||o->eager->failed||
       o->eager->common!=o->scope->common||o->eager->registry!=&o->scope->registry)return false;
    MarvelStage01ClassAdmissionProof*p=o->scope->proof;
    const MarvelStage01SourceRegistryRow*v=NULL;MarvelSceneIdentity member=0;size_t emitted=SIZE_MAX;
    if(!marvel_stage01_source_registry_find_body(&o->scope->registry,m,&v)||!v||v->source!=p->plan.catalog->objects+28||
       v->source->type!=MARVEL_COOKED_STAGE_BEETLE||!v->native_row||!v->member_id||v->pooled||v->external||v->pending)return false;
    for(size_t i=0;i<412;++i)if(p->joins[i].source_ordinal==28){
        if(emitted!=SIZE_MAX||p->receipts[i].actor_id!=v->member_id||p->receipts[i].admitted_row!=v->native_row)return false;
        emitted=i;member=v->member_id;
    }
    MarvelStage01LiveFactoryOwner*f=&o->eager->factory;
    if(emitted==SIZE_MAX||!member||!o->eager->included[emitted]||f->room!=&p->room||!f->configured||f->failed||
       !f->slots||emitted>=f->slot_count||f->slots[emitted].cls!=MARVEL_FACTORY_CHARACTER||
       f->slots[emitted].index>=f->character_count||!f->slots[emitted].source_init)return false;
    MarvelStage01LiveCharacter*c=f->characters+f->slots[emitted].index;
    if(!c->initialized||c->failed||c->source!=v->source||c->native_row!=v->native_row||
       &c->native.common.obj!=m||!marvel_stage01_live_factory_qualify(f,&p->room,p->joins+emitted,v->source,m)||
       !marvel_stage01_live_character_matches(c,m))return false;
    MarvelStage01CommonRuntimeActor*actual=marvel_stage01_common_runtime_actor(&o->scope->common->common,&c->native.common);
    if(!actual||actual->eager!=c||actual->hero||actual->common!=&c->base||!c->base.initialized||
       c->base.animated.animator!=&c->native.common.anim)return false;
    *out=c;return true;
}
static bool publish_rgba(void*ctx,MarvelStage01NativeCommonActor*actor,const uint8_t rgba[4])
{
    MarvelStage01ClassCinematicActualOwners*o=ctx;MarvelStage01LiveCharacter*c=NULL;
    if(!actor||!actor->character||!rgba||!read_beetle(o,&actor->character->obj,&c)||&c->base!=actor||
       memcmp(actor->animated.current_rgba,rgba,4))return false;
    /* Original Animator.AnimColor actually retained on its native common
     * owner. Class source native draw reads this exact array directly
     * (marvel_level01_class_hero_draw); no additional renderer-side
     * shadow color, fake frame or claim of Boss draw readiness. */
    return true;
}
bool marvel_stage01_class_cinematic_actual_owners_prepare(MarvelStage01ClassCinematicActualOwners*o,
    MarvelStage01ClassLocalScope*s,MarvelStage01EagerSession*e,MarvelStage01ClassEmptyPlayers*empty_owner,MarvelStage01BodyOwner*assets)
{
    if(!o||o->prepared||!scope_current(s)||s->common->active||!e||!e->prepared||e->failed||e->common!=s->common||
       e->registry!=&s->registry||(!empty_owner&&!assets))return false;
    if(empty_owner&&(!empty_owner->prepared||empty_owner->scope!=s))return false;
    if(assets&&(!assets->prepared||!assets->players||(empty_owner&&assets->players!=&empty_owner->manager)))return false;
    o->scope=s;o->eager=e;o->empty=empty_owner;o->body_assets=assets;
    o->players=empty_owner?&empty_owner->manager:assets->players;
    o->hooks=(MarvelStage01ClassCinematicRuntimeHooks){.ctx=o,.read_actual_beetle=read_beetle,
       .publish_actual_character_rgba=publish_rgba,.owns_actual_empty_players=empty};
    o->prepared=true;
    if(!empty(o,o->players)){o->prepared=false;return false;}
    return true;
}
