#include "marvel_stage01_hero_initial_components.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
static bool difficulty(MarvelCookedDifficultyI32 d,int32_t i,int32_t*out)
{
    switch(i){case 0:*out=d.easy;return true;case 1:*out=d.normal;return true;case 2:*out=d.hard;return true;default:return false;}
}
static bool reallocate(MarvelSourceCombatRing*r,const MarvelCookedStage01Globals*g,int32_t d)
{
    int32_t count;if(!difficulty(g->combat_ring_tokens,d,&count)||count<0)return false;
    Character**holders=count?calloc((size_t)count,sizeof *holders):NULL;
    float*cooldowns=count?calloc((size_t)count,sizeof *cooldowns):NULL;
    if(count&&(!holders||!cooldowns)){free(holders);free(cooldowns);return false;}
    free(r->token_holders);free(r->cooldowns);
    r->token_holders=holders;r->cooldowns=cooldowns;r->token_count=count;
    r->token_holder_count=r->cooldown_count=0;return true;
}
bool marvel_source_combat_ring_init(MarvelSourceCombatRing*r,Player*p,const MarvelCookedStage01Globals*g,int32_t d)
{
    if(!r||r->initialized||!p||!g)return false;
    const float dist[]={g->slot_close_offset,g->slot_medium_offset,g->slot_far_offset};
    static const int32_t priorities[]={1,2,4};
    if(!difficulty(g->combat_ring_attack_slots,d,&r->attack_slot_count)||!reallocate(r,g,d))return false;
    r->owner=p;
    for(int i=0;i<6;i++)r->slots[i]=(MarvelSourceCombatRingSlot){.id=i,.attack_slot=true,.priority=0,.layer=priorities[i/2],.dir_x=i%2?1.f:-1.f,.distance=dist[i/2]};
    /* Source AddSlot visit order TL,TR,BL,BR and serialized source ids
     * 6,8,7,9. AddSlot indexes by id (separate proof from ctor operands). */
    for(int i=6;i<10;i++)r->slots[i]=(MarvelSourceCombatRingSlot){.id=i,.attack_slot=false,.priority=2,.layer=1,
        .offset={(i>=8?1.f:-1.f)*g->wait_slot_offset[0],(i%2?1.f:-1.f)*g->wait_slot_offset[1],0}};
    r->initialized=true;return true;
}
bool marvel_source_combat_ring_reset(MarvelSourceCombatRing*r,const MarvelCookedStage01Globals*g,int32_t d)
{
    if(!r||!r->initialized||!g||!reallocate(r,g,d))return false;
    for(int i=0;i<10;i++){r->slots[i].occupant=NULL;r->slots[i].action=1;r->slots[i].target_offset=(Vec3){0,0,0};}
    return true;
}
bool marvel_source_combat_ring_tick(MarvelSourceCombatRing*r,float dt,bool actual_camera,Rect zone)
{
    if(!r||!r->initialized||!r->owner||!isfinite(dt)||dt<0||r->token_count<0||
       r->cooldown_count>(size_t)r->token_count||(r->cooldown_count&&!r->cooldowns))return false;
    for(size_t i=r->cooldown_count;i-->0;){
        r->cooldowns[i]-=dt;
        if(r->cooldowns[i]<=0){
            memmove(r->cooldowns+i,r->cooldowns+i+1,(r->cooldown_count-i-1)*sizeof *r->cooldowns);
            --r->cooldown_count;}
    }
    if(actual_camera){
        if(zone.x>INT_MAX-16||zone.y>INT_MAX-4||zone.w<INT_MIN+32||zone.h<INT_MIN+8)return false;
        r->combat_bounds=(Rect){zone.x+16,zone.y+4,zone.w-32,zone.h-8};
    }
    return true;
}
void marvel_source_combat_ring_release(MarvelSourceCombatRing*r)
{if(!r)return;free(r->token_holders);free(r->cooldowns);memset(r,0,sizeof *r);}
static const MarvelCookedRoleField*field(const MarvelStage01BodyInput*i,const char*name,MarvelCookedRoleValueKind type)
{
    const MarvelCookedRoleField*f=NULL;
    for(size_t k=0;k<i->field_count;k++){const MarvelCookedRoleField*v=i->fields+k;
        if(!v->depth&&!strcmp(v->owner,"Player")&&!strcmp(v->name,name)){
            if(f||v->kind!=type)return NULL;
            f=v;
        }}
    return f;
}
bool marvel_stage01_hero_initial_components_init(MarvelStage01HeroInitialComponents*h,MarvelStage01DetachedBody*b,
    const MarvelCommonRuntimeSettings*s,MarvelGrabMenuRuntime*menu,const MarvelGrabMenuSceneOps*scene_ops,const MarvelHeroInitialOps*ops)
{
    MarvelStage01DetachedBody*actual=NULL;int32_t d;bool editor;Scene*scene=NULL;
#define COMPONENT_TRACE(n) do{if(b&&b->owner&&b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=(n);}while(0)
    COMPONENT_TRACE(901);
    if(!h||h->initialized||!b||!s||!ops||!ops->read_difficulty||!ops->read_editor||!ops->read_active_scene||
       !marvel_stage01_native_materialized_body(b->owner,&b->player,&actual)||actual!=b||
       b->phase!=MARVEL_NATIVE_BODY_INITIALIZING||!b->common.initialized)return false;
    COMPONENT_TRACE(902);if(!ops->read_difficulty(ops->ctx,&d))return false;
    COMPONENT_TRACE(903);if(!ops->read_editor(ops->ctx,&editor))return false;
    COMPONENT_TRACE(904);if(!ops->read_active_scene(ops->ctx,&scene))return false;
    const MarvelStage01BodyInput*i=b->plan->lease->input;
    const MarvelCookedRoleField*rgba=field(i,"PassiveAbilityCustomFlashColor",MARVEL_ROLE_RGBA),
       *in=field(i,"PassiveAbilityCustomFlashFadeInDuration",MARVEL_ROLE_F32),
       *off=field(i,"PassiveAbilityCustomFlashFadeOutDuration",MARVEL_ROLE_F32),
       *steps=field(i,"PassiveAbilityCustomFlashOpacityStepCount",MARVEL_ROLE_I32);
    COMPONENT_TRACE(905);if(!rgba||!in||!off||!steps)return false;
    h->body=b;h->allocation_generation=b->allocation_generation;
    const uint8_t original[4][4]={{255,255,255,255},{255,238,136,192},{255,204,85,128},{255,136,102,64}};
    memcpy(h->spawn_colors,original,sizeof original);
    h->spawn_flash=(FlashAnim){.delay=.03333333507180214f,.mode=FLASH_MODE_ALPHA_BLEND,.count=4,.colors=h->spawn_colors};
    MarvelCommonPulseSpec p=s->pulse[3];
    if(in->value.floatv[0]>0)p.fade_in=in->value.floatv[0];
    if(off->value.floatv[0]>0)p.fade_out=off->value.floatv[0];
    if(steps->value.intv[0])p.steps=steps->value.intv[0];
    COMPONENT_TRACE(906);if(!marvel_common_runtime_pulse_native(&p,rgba->value.rgba,&h->passive_flash))return false;
    h->update_network_frequency=.1f;
    COMPONENT_TRACE(907);if(!marvel_source_combat_ring_init(&h->ring,&b->player,&s->common,d))return false;
    if(!editor){
        COMPONENT_TRACE(908);
        if(!ops->init_original_swap_trail||!ops->init_original_swap_trail(ops->ctx,b,b->common_input.source_has_indexed_shader))return false;
        COMPONENT_TRACE(909);if(!menu||!marvel_grab_menu_runtime_bind(menu,&h->grab))return false;
        COMPONENT_TRACE(910);if(b->grab_menu_view.native_object!=&menu->menu||b->grab_button_view.native_object!=&menu->button)return false;
        COMPONENT_TRACE(911);if(!marvel_grab_menu_runtime_init_reset(menu,scene,scene_ops))return false;
        h->grab_owner=menu;
    }
    h->initialized=true;COMPONENT_TRACE(912);return true;
#undef COMPONENT_TRACE
}
bool marvel_stage01_hero_initial_components_reset_ring(MarvelStage01HeroInitialComponents*h,const MarvelCommonRuntimeSettings*s,const MarvelHeroInitialOps*ops)
{
    int32_t d;return h&&h->initialized&&h->body&&h->body->allocation_generation==h->allocation_generation&&
       s&&ops&&ops->read_difficulty&&ops->read_difficulty(ops->ctx,&d)&&marvel_source_combat_ring_reset(&h->ring,&s->common,d);
}
void marvel_stage01_hero_initial_components_release(MarvelStage01HeroInitialComponents*h)
{if(!h)return;free(h->passive_flash.colors);marvel_source_combat_ring_release(&h->ring);memset(h,0,sizeof *h);}
