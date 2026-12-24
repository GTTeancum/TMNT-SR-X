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
    return room&&room->scene&&room->scene->nativeMembership&&
        room->scene->nativeMembership->originalFrameOps&&!room->scene->nativeMembership->fault;
}
static bool proof(void*u,const MarvelStage01BodyLease*l,const MarvelStage01NativeCharClassInputs*i)
{
    MarvelStage01SourceHeroPlan*p=u;
    return p&&p->configured&&l==&p->slot->lease&&i==&p->inputs&&stock_inaccessible(p->runtime)&&
        marvel_stage01_body_owner_owns(p->assets,p->slot)&&
        i->globals==&p->runtime->product->common.settings.common&&
        i->game_settings_owner==l->globals.game_settings_owner&&i->extras.original_class_owner==l->input->source.template_id;
}
static bool active_menu(void*u,const Scene*s)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    return r&&marvel_stage01_product_common_read_context(r->product,&c)&&c.active_scene==s;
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
    if(!p||p->configured||!r||!r->prepared||!a||a->players!=r->roster.players||
       a->animations!=r->product->common.animations||a->attack_fx!=r->product->common.fx||!stock_inaccessible(r))return false;
    if(p->diagnostic_stage)*p->diagnostic_stage=104;
    const MarvelStage01BodyOwnerSlot*slot=marvel_stage01_body_owner_find(a,character,id);
    if(!slot)return false;
    if(p->diagnostic_stage)*p->diagnostic_stage=105;
    if(!marvel_stage01_body_owner_owns(a,slot))return false;
    if(p->diagnostic_stage)*p->diagnostic_stage=106;
    if(!marvel_stage01_original_initial_class_inputs(&r->product->common.settings,id,true,true,&p->inputs))return false;
    p->runtime=r;p->assets=a;p->slot=slot;
    p->proof=(MarvelStage01NativeCharClassProof){p,proof};
    p->menu_scene=(MarvelGrabMenuSceneOps){r,visibility,active_menu};
    p->initial=(MarvelStage01HeroInitialPlan){.settings=&r->product->common.settings,.grab_menu=a->grab_menu,
        .grab_scene_ops=&p->menu_scene,.ops=&r->initial_ops};
    p->body=(MarvelStage01NativeBodyPlan){.lease=&slot->lease,.assets=(MarvelStage01BodyNativeRegistry*)&slot->registry,
        .class_inputs=&p->inputs,.class_proof=&p->proof,.source=&r->body_ops,.first_live=&r->first_ops,
        .hero_initial=&p->initial,.common_runtime_ctx=&r->product->common,.attach_common_runtime=marvel_stage01_common_runtime_attach_hero};
    p->configured=true;if(p->diagnostic_stage)*p->diagnostic_stage=107;
    bool ok=proof(p,&slot->lease,&p->inputs);
    if(ok&&p->diagnostic_stage)*p->diagnostic_stage=108;
    return ok;
}
