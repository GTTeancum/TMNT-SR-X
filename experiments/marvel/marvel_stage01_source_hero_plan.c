#include "marvel_stage01_source_hero_plan.h"
#include <string.h>
bool marvel_stage01_original_initial_class_inputs(const MarvelCommonRuntimeSettings*s,uint64_t owner,bool player,bool stock_off,
    MarvelStage01NativeCharClassInputs*out)
{
    if(!s||!s->source_generation||!s->game.data||!owner||!stock_off||!out)return false;
    /* Source GameSettings original common gravity getters; original
     * Player ctor sets Character.CanGrab=true, initial Character/Enemy
     * ctor value false before actual Enemy.SetupCanGrab. Native-only
     * ellipse/juggle/target-height/vehicle/spark fields are never reached
     * by original first-live path; zero is inactive carrier padding. */
    *out=(MarvelStage01NativeCharClassInputs){.globals=&s->common,.game_settings_owner=s->source_generation,
        .extras={.original_class_owner=owner,.can_grab=player}};
    return true;
}
static bool stock_inaccessible(const MarvelSourceHeroRuntime*r)
{
    if(r&&(marvel_stage01_product_common_class_only_live(r->product)||marvel_stage01_product_common_class_scene_live(r->product)))return true;
    const MarvelStage01RoomOwner*room=r&&r->product?r->product->room:NULL;
    MarvelCommonContext c;
    /* Read-only actual retained pool authority survives original worker
     * completion; actual new Init still requires current worker/contexts.
     * This is genuine product global source, never class proof promotion. */
    if(r&&r->product&&r->product->pre_context&&!r->product->class_only&&!room&&!r->product->active&&
       marvel_stage01_product_common_owns_globals(r->product,r->product->pre_engine,r->product->pre_game,r->product->source_generation))return true;
    if(r&&r->product&&!r->product->class_only&&!room&&marvel_stage01_product_common_read_context(r->product,&c)&&!c.active_scene)return true;
    return room&&room->scene&&room->scene->nativeMembership&&
        room->scene->nativeMembership->originalFrameOps&&!room->scene->nativeMembership->fault;
}
static bool proof(void*u,const MarvelStage01BodyLease*l,const MarvelStage01NativeCharClassInputs*i)
{
    MarvelStage01SourceHeroPlan*p=u;
    if(!p||!p->configured||!p->slot||!p->assets||!p->assets->prepared||!p->slot->live||
       p->slot->owner!=p->assets||l!=&p->slot->lease||l->input!=&p->slot->input||i!=&p->inputs||
       !stock_inaccessible(p->runtime)||p->assets->players!=p->runtime->roster.players||p->assets->catalog!=p->runtime->canonical_catalog)return false;
    /* NativeCharClass.from_live_source independently checks the full
     * actual body lease immediately before and after this source
     * effective-class callback. Retain exact canonical slot identity
     * and actual original GameSettings owner here, not two nested full
     * copies of the identical BodyOwner resource graph. */
    bool owned=false;for(size_t j=0;j<MARVEL_BODY_OWNER_SLOTS;j++)if(p->assets->slots+j==p->slot)owned=true;
    const MarvelCommonRuntimeSettings*s=&p->runtime->product->common.settings;
    return owned&&l->template_lease==p->slot->lease_id&&
        i->globals==&s->common&&i->game_settings_owner==s->source_generation&&
        i->game_settings_owner==l->globals.game_settings_owner&&i->extras.original_class_owner==l->input->source.template_id&&
        marvel_stage01_product_common_owns_globals(p->runtime->product,s->engine,s->game,s->source_generation);
}
static bool active_menu(void*u,const Scene*s)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    return r&&marvel_stage01_product_common_read_context(r->product,&c)&&c.active_scene==s;
}
static bool read_disabled(void*u,const Scene*s,bool*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    if(!r||!s||!out||!marvel_stage01_product_common_read_context(r->product,&c)||c.active_scene!=s)return false;
    *out=c.collision_invalidation_disabled;return true;
}
static bool visibility(void*u,const Scene*s,MarvelCookedGuid id,bool*out)
{
    MarvelSourceHeroRuntime*r=u;
    if(!out||!active_menu(u,s)||!s)return false;
    const MarvelStage01TypedCatalog*c=r->product->room->plan->catalog;
    *out=false;
    for(size_t i=0;i<c->group_count;i++){
        const MarvelStage01TypedGroup*g=c->groups+i;
        if(g->type!=3)continue;
        if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member)return false;
        for(size_t j=0;j<g->member_count;j++)if(!memcmp(c->members[g->first_member+j].identity,id.identity,16)){*out=true;return true;}
    }
    return true;
}
bool marvel_stage01_source_hero_plan_prepare(MarvelStage01SourceHeroPlan*p,MarvelSourceHeroRuntime*r,
    MarvelStage01BodyOwner*a,uint64_t character,uint64_t id)
{
    if(p&&p->diagnostic_stage)*p->diagnostic_stage=103;
    if(!p||p->configured||!r||!r->prepared||!a||a->players!=r->roster.players||a->catalog!=r->canonical_catalog||
       a->animations!=r->product->common.animations||a->attack_fx!=r->product->common.fx||!stock_inaccessible(r))return false;
    if(p->diagnostic_stage)*p->diagnostic_stage=104;
    const MarvelStage01BodyOwnerSlot*slot=marvel_stage01_body_owner_find(a,character,id);
    if(!slot)return false;
    if(p->diagnostic_stage)*p->diagnostic_stage=105;
    /* body_owner_find already independently verifies the exact full
     * retained source lease. Recheck after the actual plan is bound. */
    if(p->diagnostic_stage)*p->diagnostic_stage=106;
    if(!marvel_stage01_original_initial_class_inputs(&r->product->common.settings,id,true,true,&p->inputs))return false;
    p->runtime=r;p->assets=a;p->slot=slot;
    p->proof=(MarvelStage01NativeCharClassProof){p,proof};
    p->menu_scene=(MarvelGrabMenuSceneOps){r,visibility,active_menu,read_disabled};
    p->initial=(MarvelStage01HeroInitialPlan){.settings=&r->product->common.settings,.grab_menu=a->grab_menu,
        .grab_scene_ops=&p->menu_scene,.ops=&r->initial_ops};
    p->body=(MarvelStage01NativeBodyPlan){.lease=&slot->lease,.assets=(MarvelStage01BodyNativeRegistry*)&slot->registry,
        .class_inputs=&p->inputs,.class_proof=&p->proof,.source=&r->body_ops,.first_live=&r->first_ops,
        .hero_initial=&p->initial,.common_runtime_ctx=&r->product->common,.attach_common_runtime=marvel_stage01_common_runtime_attach_hero};
    p->configured=true;if(p->diagnostic_stage)*p->diagnostic_stage=107;
    bool ok=proof(p,&slot->lease,&p->inputs)&&marvel_stage01_body_owner_owns(a,slot);
    if(ok&&p->diagnostic_stage)*p->diagnostic_stage=108;
    return ok;
}
