#include "marvel_stage01_product_hero_input.h"
#include <math.h>
static bool bound(const MarvelStage01ProductHeroInput*o)
{
    const MarvelSourceHeroRuntime*r=o?o->runtime:NULL;const MarvelProductTitleInput*t=o?o->title:NULL;
    const MarvelStage01ProductGlobalData*g=t?t->globals:NULL;
    return r&&r->prepared&&!r->failed&&r->product&&!r->product->failed&&!r->product->class_only&&!r->product->class_local_scene&&
        r->registry&&r->registry->room&&t&&t->prepared&&!t->failed&&g&&g->prepared&&!g->failed&&g->players_ready&&g->save_ready&&
        r->roster.players==&g->players&&!g->players.failed&&!g->players.class_empty_only&&g->players.catalog==&g->catalog;
}
bool marvel_stage01_product_hero_input_prepare(MarvelStage01ProductHeroInput*o,MarvelSourceHeroRuntime*r,MarvelProductTitleInput*t,void*ctx,
    bool(*exit_direction)(void*,MarvelStage01DetachedBody*,MarvelSourceDirection*))
{
    if(!o||o->runtime||!ctx||!exit_direction)return false;
    *o=(MarvelStage01ProductHeroInput){r,t,ctx,exit_direction};
    if(!bound(o)){*o=(MarvelStage01ProductHeroInput){0};return false;}return true;
}
static bool current(MarvelStage01ProductHeroInput*o)
{
    if(!bound(o))return false;
    MarvelProductTitleInput*t=o->title;MarvelSourceHeroRuntime*r=o->runtime;MarvelCommonContext c;
    const MarvelStage01RoomOwner*room=r->registry->room;
    return t->fixed_live&&!t->manager_ticked&&t->fixed_context&&t->fixed_visit&&t->ops&&t->ops->owns_fixed_context_visit&&
        t->ops->owns_fixed_context_visit(t->ops->ctx,t->fixed_context,t->fixed_visit)&&t->gameplay.live&&!t->gameplay.failed&&
        t->ops->owns_actual_controller&&t->ops->owns_actual_controller(t->ops->ctx,t->gameplay.menu,&t->gameplay)&&
        room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&room->scene&&
        marvel_stage01_product_common_read_context(r->product,&c)&&!c.editor&&!c.network_connected&&c.active_scene==room->scene&&
        c.room_generation==room->room_generation&&marvel_stage01_source_registry_active_scene(r->registry,room->scene);
}
static MarvelSourcePlayer*player_for_controller(MarvelStage01ProductHeroInput*o,uint64_t ctrl)
{
    if(!current(o)||!ctrl||ctrl!=o->title->gameplay.controller)return NULL;
    MarvelSourcePlayerManager*m=o->runtime->roster.players;MarvelSourcePlayer*found=NULL;
    if(m->count>MARVEL_SOURCE_MAX_PLAYERS)return NULL;
    for(size_t i=0;i<m->count;i++){
        MarvelSourcePlayer*p=m->rows+i;
        if(p->controller!=ctrl)continue;
        if(found||!p->id||!p->local||!p->live||!p->started||marvel_source_player(m,p->id)!=p)return NULL;
        found=p;
    }
    bool ready=false,accepted=false;
    if(!found||!marvel_source_save_read_ready(&o->title->globals->save,found->save,&ready,&accepted)||!ready||!accepted)return NULL;
    return found;
}
static MarvelSourcePlayer*player_for_body(MarvelStage01ProductHeroInput*o,MarvelStage01DetachedBody*b)
{
    if(!b||!b->player_info||!b->fixed_hero||!current(o))return NULL;
    MarvelSourceHeroRuntime*r=o->runtime;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);const MarvelStage01SourceRegistryRow*row=NULL;
    if(!e||!e->registered||!e->member||e->body!=b||e->allocation!=b->allocation_generation||b->owner!=r->bodies||
       !p||player_for_controller(o,p->controller)!=p||p->current_hero>=p->hero_limit||p->current_hero>=MARVEL_SOURCE_HERO_LIMIT||
       p->heroes[p->current_hero].id!=b->fixed_hero||marvel_source_player_character(r->roster.players,p,p->current_hero)!=b->source_character_info||
       b->player.c.scene!=r->registry->room->scene||!marvel_stage01_source_registry_find_body(r->registry,&b->player.c.obj,&row)||
       !row||!row->external||row->member_id!=e->member)return NULL;
    return p;
}
bool marvel_stage01_product_hero_input_direction(void*u,MarvelStage01DetachedBody*b,MarvelSourceDirection*out)
{
    MarvelStage01ProductHeroInput*o=u;MarvelSourcePlayer*p=player_for_body(o,b);
    if(!p||!out)return false;
    /* Original Player.GetDirection room-exit branch precedes controller logic. */
    if(b->player.roomExit)return o->read_original_room_exit_direction(o->ctx,b,out)&&isfinite(out->x)&&isfinite(out->y);
    return marvel_source_gameplay_world_direction(&o->title->gameplay,p->controller,&out->x,&out->y);
}
bool marvel_stage01_product_hero_controller_action(void*u,uint64_t c,MarvelSourceBufferAction a,bool just,bool*out)
{MarvelStage01ProductHeroInput*o=u;return out&&player_for_controller(o,c)&&marvel_source_gameplay_controller_action(&o->title->gameplay,c,a,just,out);}
bool marvel_stage01_product_hero_sprint_raw_direction(void*u,MarvelStage01DetachedBody*b,bool analog,bool first,MarvelSourceDirection*out)
{
    MarvelStage01ProductHeroInput*o=u;MarvelSourcePlayer*p=player_for_body(o,b);
    return p&&out&&marvel_source_gameplay_raw_direction(&o->title->gameplay,p->controller,analog,first,&out->x,&out->y);
}
bool marvel_stage01_product_hero_sprint_analog_flick(void*u,bool*out)
{MarvelStage01ProductHeroInput*o=u;return out&&current(o)&&marvel_source_input_registry_sprint_analog_flick(&o->title->globals->input,out);}
