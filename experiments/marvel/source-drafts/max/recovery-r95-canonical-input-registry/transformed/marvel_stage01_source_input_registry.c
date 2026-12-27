#include "marvel_stage01_source_input_registry.h"
#include <string.h>
static bool fail(MarvelSourceInputRegistry*o){if(o)o->failed=true;return false;}
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static uint8_t fold(uint8_t c){return c>='A'&&c<='Z'?(uint8_t)(c+32):c;}
static bool ascii_equal(MarvelCookedBytes a,MarvelCookedBytes b)
{if(a.size!=b.size)return false;for(size_t i=0;i<a.size;++i)if(fold(a.data[i])!=fold(b.data[i]))return false;return true;}
static bool tag(MarvelCookedReader*r,const char*s)
{MarvelCookedBytes b;return marvel_cooked_string(r,&b)&&marvel_cooked_string_equals(b,s);}
static bool owns(const MarvelSourceInputRegistry*o)
{
    return o&&o->ready&&!o->failed&&o->ops&&
        o->ops->owns_original_content(o->ops->ctx,o->generation,key("Global\\InputActionSets"),o->root)&&
        o->ops->owns_original_content(o->ops->ctx,o->generation,o->menu_key,o->menu.source)&&
        o->ops->owns_original_content(o->ops->ctx,o->generation,o->player_key,o->player.accepted_payload);
}
static bool settings(const MarvelSourceInputRegistry*o)
{return owns(o)&&o->settings_ready&&o->ops->owns_settings_input_defaults(o->ops->ctx,o->settings_id,o->generation);}
static MarvelSourceInputRecord *record(MarvelSourceInputRegistry*o,const MarvelCookedPlayerInputAction*a)
{
    if(!o||!a||!o->ready||o->failed)return NULL;
    for(size_t i=0;i<o->record_count;++i)if(o->record[i].action==a)return o->record+i;
    return NULL;
}
static bool add(MarvelSourceInputRegistry*o,const MarvelCookedPlayerInputAction*a,const MarvelSourceMenuAction*m,uint64_t*serial)
{
    if(!a||!a->name.data||!a->name.size||o->record_count>=32)return false;
    for(size_t j=0;j<o->record_count;++j)if(ascii_equal(o->record[j].action->name,a->name))return false;
    MarvelSourceInputRecord*row=o->record+o->record_count++;
    *row=(MarvelSourceInputRecord){.identity=++*serial,.action=a,.menu_action=m};
    atomic_init(&row->was_just_reset,false);return true;
}
bool marvel_source_input_registry_product_ctor(MarvelSourceInputRegistry*o,uint64_t gen,uint64_t*serial)
{if(!o||o->ready||o->failed||o->id||o->source_product_ctor||!gen||!serial||*serial==UINT64_MAX)return false;
 *o=(MarvelSourceInputRegistry){.id=++*serial,.generation=gen,.source_product_ctor=true};return true;}
static bool load(MarvelSourceInputRegistry*o,const MarvelSourceInputRegistryOps*p,
    uint64_t*serial,uint64_t gen,const MarvelCookedBootEngineSettings*engine,MarvelCookedBytes root,MarvelCookedBytes menu,MarvelCookedBytes player,bool visual)
{
    if(!o||o->ready||o->failed||(o->source_product_ctor&&(visual||o->generation!=gen||!o->id))||(!o->source_product_ctor&&o->id)||!p||!p->owns_original_content||!p->owns_missing_settings||!p->owns_settings_input_defaults||
        (!visual&&(!p->owns_controller_visit||!p->owns_controller_tick))||!serial||*serial>UINT64_MAX-37||!gen||!engine||
        !marvel_cooked_string_equals(engine->action_sets,"Global\\InputActionSets")||
        !p->owns_original_content(p->ctx,gen,engine->action_sets,root))return fail(o);
    MarvelCookedReader r={.bytes=root};int32_t count;MarvelCookedBytes mk,pk;
    if(!tag(&r,"ParisSerializer.InputActionSetListReadWriter")||!marvel_cooked_i32(&r,&count)||count!=2||
        !tag(&r,"ParisSerializer.InputActionSetListItemReadWriter")||!marvel_cooked_string(&r,&mk)||
        !marvel_cooked_string_equals(mk,"InputActions\\Menu")||
        !tag(&r,"ParisSerializer.InputActionSetListItemReadWriter")||!marvel_cooked_string(&r,&pk)||
        !marvel_cooked_string_equals(pk,"InputActions\\Player")||r.at!=root.size||
        !p->owns_original_content(p->ctx,gen,mk,menu)||!p->owns_original_content(p->ctx,gen,pk,player))return fail(o);
    bool product_ctor=o->source_product_ctor;uint64_t id=product_ctor?o->id:++*serial;
    *o=(MarvelSourceInputRegistry){.ops=p,.generation=gen,.id=id,.root=root,.menu_key=mk,.player_key=pk,.visual_readonly=visual,.source_product_ctor=product_ctor};
    o->player=(MarvelCookedPlayerInputCatalog){.actions=o->player_actions,.inputs=o->player_inputs,.directions=o->player_directions,
        .action_capacity=15,.input_capacity=28,.direction_capacity=2};
    if(!marvel_source_menu_catalog_read(menu,&o->menu,NULL)||o->menu.action_count!=17||o->menu.direction_count!=2||
        !marvel_cooked_player_input_catalog_read(player,&o->player,NULL)||o->player.action_count!=15||o->player.direction_count!=2)return fail(o);
    /* Source InputActionManager.LoadActionSets in actual source order.
     * Each typed InputAction ctor #11760 ten custom lists empty/null
     * priority/override; source Init directions uses exact actual refs. */
    for(size_t i=0;i<o->menu.action_count;++i)if(!add(o,&o->menu.actions[i].base,o->menu.actions+i,serial))return fail(o);
    for(size_t i=0;i<o->player.action_count;++i)if(!add(o,o->player.actions+i,NULL,serial))return fail(o);
    for(size_t i=0;i<4;++i)o->direction_identity[i]=++*serial;
    o->ready=true;return true;
}
bool marvel_source_input_registry_load(MarvelSourceInputRegistry*o,const MarvelSourceInputRegistryOps*p,
 uint64_t*serial,uint64_t gen,const MarvelCookedBootEngineSettings*engine,MarvelCookedBytes root,MarvelCookedBytes menu,MarvelCookedBytes player)
{return load(o,p,serial,gen,engine,root,menu,player,false);}
bool marvel_source_input_registry_load_visual(MarvelSourceInputRegistry*o,const MarvelSourceInputRegistryOps*p,
 uint64_t*serial,uint64_t gen,const MarvelCookedBootEngineSettings*engine,MarvelCookedBytes root,MarvelCookedBytes menu,MarvelCookedBytes player)
{return load(o,p,serial,gen,engine,root,menu,player,true);}
bool marvel_source_input_registry_fresh_settings(MarvelSourceInputRegistry*o,uint64_t id,uint64_t storage)
{
    if(!owns(o)||o->settings_ready||!id||!storage||
        !o->ops->owns_missing_settings(o->ops->ctx,storage,o->generation,key("Settings.cfg"))||
        !o->ops->owns_settings_input_defaults(o->ops->ctx,id,o->generation))return fail(o);
    o->settings_id=id;o->storage=storage;o->settings_ready=true;return true;
}
bool marvel_source_input_registry_sprint_analog_flick(void*ctx,bool*out)
{MarvelSourceInputRegistry*o=ctx;if(!settings(o)||!out)return false;*out=false;return true;}
bool marvel_source_input_registry_bind_shared_resets(MarvelSourceInputRegistry*o,void*ctx,
    bool(*owns_actual_binding)(void*,const MarvelSourceInputRegistry*))
{
    if(!settings(o)||o->visual_readonly||!o->source_product_ctor||o->shared_reset_bound||
       o->controller||o->gameplay||o->record_count!=32||!ctx||!owns_actual_binding||!owns_actual_binding(ctx,o))return false;
    o->shared_reset_bound=true;return true;
}
bool marvel_source_input_registry_bind_controller(MarvelSourceInputRegistry*o,MarvelSourceControllerOwner*c)
{
    if(!settings(o)||o->visual_readonly||o->controller||!c||!c->live||c->failed||c->catalog!=&o->menu||!c->id||!c->ops||
       (!!c->ops->read_actual_shared_reset!=o->shared_reset_bound)||
       (!!c->ops->tick_actual_shared_action!=o->shared_reset_bound))return fail(o);
    o->controller=c;
    if(!o->shared_reset_bound)for(size_t i=0;i<17;++i)c->actions[i].just_reset=o->record[i].was_just_reset;
    return true;
}
bool marvel_source_input_registry_bind_gameplay(MarvelSourceInputRegistry*o,MarvelSourceGameplayController*g)
{
    if(!settings(o)||o->visual_readonly||!o->controller||o->gameplay||!g||!g->live||g->controller!=o->controller->id||g->catalog!=&o->player||!g->ops||
       (!!g->ops->read_actual_shared_reset!=o->shared_reset_bound)||
       (!!g->ops->tick_actual_shared_action!=o->shared_reset_bound))return fail(o);
    o->gameplay=g;if(!o->shared_reset_bound)for(size_t i=0;i<15;++i)g->action[i].was_just_reset=o->record[17+i].was_just_reset;return true;
}
static bool global(MarvelSourceInputRegistry*o,bool reset)
{
    if(!owns(o)||o->visual_readonly)return fail(o);
    if(o->shared_reset_bound){
        for(size_t i=0;i<32;++i){
            if(reset)marvel_source_input_reset_source(&o->record[i].was_just_reset);
            else marvel_source_input_tick_source(&o->record[i].was_just_reset);
        }
        return true;
    }
    for(size_t i=0;i<32;++i)o->record[i].was_just_reset=reset;
    if(o->controller)for(size_t i=0;i<17;++i)o->controller->actions[i].just_reset=reset;
    if(o->gameplay)for(size_t i=0;i<15;++i)o->gameplay->action[i].was_just_reset=reset;
    return true;
}
bool marvel_source_input_registry_menu_set_reset(MarvelSourceInputRegistry*o){
 if(!owns(o)||o->visual_readonly)return fail(o);
 if(o->shared_reset_bound){
  for(size_t i=0;i<17;++i)marvel_source_input_reset_source(&o->record[i].was_just_reset);
  return true;
 }
 for(size_t i=0;i<17;++i)o->record[i].was_just_reset=true;
 if(o->controller)for(size_t i=0;i<17;++i)o->controller->actions[i].just_reset=true;
 return true;
}
bool marvel_source_input_registry_global_reset(MarvelSourceInputRegistry*o){return global(o,true);}
bool marvel_source_input_registry_global_tick(MarvelSourceInputRegistry*o){return global(o,false);}
bool marvel_source_input_registry_invalidate_default(MarvelSourceInputRegistry*o,const MarvelCookedPlayerInputAction*a,
    bool override,bool priority,size_t custom)
{
    if(!owns(o)||o->visual_readonly)return fail(o);
    MarvelSourceInputRecord*r=record(o,a);if(!r)return fail(o);
    /* Current scope never reconstructs an unavailable custom/priority value
     * and never clears an already invalidated source branch by guessing. */
    r->override_present|=override;r->priority_present|=priority;if(custom)r->custom_count[0]=custom;return true;
}
bool marvel_source_input_owns_menu(void*ctx,const MarvelSourceMenuCatalog*m)
{MarvelSourceInputRegistry*o=ctx;return settings(o)&&m==&o->menu;}
static bool registered(MarvelSourceInputRegistry*o,uint64_t c)
{return settings(o)&&!o->visual_readonly&&o->controller&&o->controller->live&&!o->controller->failed&&o->controller->id==c;}
static MarvelSourceInputRecord *menu_record(MarvelSourceInputRegistry*o,uint64_t c,const MarvelSourceMenuAction*a)
{
    if(!registered(o,c)||!a)return NULL;
    MarvelSourceInputRecord*r=record(o,&a->base);return r&&r->menu_action==a?r:NULL;
}
bool marvel_source_input_menu_custom_count(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,size_t*out)
{MarvelSourceInputRecord*r=menu_record(ctx,c,a);if(!r||!out)return false;*out=r->custom_count[0];return true;}
bool marvel_source_input_menu_override_present(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,bool*out)
{MarvelSourceInputRecord*r=menu_record(ctx,c,a);if(!r||!out)return false;*out=r->override_present;return true;}
bool marvel_source_input_menu_priority_absent(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,bool*out)
{MarvelSourceInputRecord*r=menu_record(ctx,c,a);if(!r||!out)return false;*out=!r->priority_present;return true;}
bool marvel_source_input_owns_visit(void*ctx,uint64_t c,uint64_t v)
{MarvelSourceInputRegistry*o=ctx;return o&&o->controller&&registered(o,o->controller->id)&&o->ops->owns_controller_visit(o->ops->ctx,o->controller->id,c,v);}
bool marvel_source_input_owns_sets(void*ctx,uint64_t c,const MarvelSourceMenuCatalog*m,const MarvelCookedPlayerInputCatalog*p)
{MarvelSourceInputRegistry*o=ctx;return registered(o,c)&&m==&o->menu&&p==&o->player;}
bool marvel_source_input_owns_player_visit(void*ctx,uint64_t c,uint64_t context,uint64_t v)
{MarvelSourceInputRegistry*o=ctx;return registered(o,c)&&o->ops->owns_controller_visit(o->ops->ctx,c,context,v);}
static MarvelSourceInputRecord *player_record(MarvelSourceInputRegistry*o,uint64_t c,const MarvelCookedPlayerInputAction*a)
{if(!registered(o,c))return NULL;MarvelSourceInputRecord*r=record(o,a);return r&&!r->menu_action?r:NULL;}
bool marvel_source_input_player_priority(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a,bool just,bool*out)
{(void)just;MarvelSourceInputRecord*r=player_record(ctx,c,a);if(!r||r->priority_present||!out)return false;*out=false;return true;}
bool marvel_source_input_player_custom_count(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a,size_t*out)
{MarvelSourceInputRecord*r=player_record(ctx,c,a);if(!r||!out)return false;*out=r->custom_count[0];return true;}
bool marvel_source_input_player_override_present(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a,bool*out)
{MarvelSourceInputRecord*r=player_record(ctx,c,a);if(!r||!out)return false;*out=r->override_present;return true;}
bool marvel_source_input_game_pause_absent(void*ctx,uint64_t c)
{
    MarvelSourceInputRegistry*o=ctx;if(!registered(o,c)||o->record_count!=32)return false;
    for(size_t i=0;i<o->record_count;++i)if(ascii_equal(o->record[i].action->name,key("PlayerPause")))return false;
    return true; /* actual complete global source registry missing ID */
}
bool marvel_source_input_owns_player_tick(void*ctx,uint64_t c,uint64_t v)
{MarvelSourceInputRegistry*o=ctx;return registered(o,c)&&o->ops->owns_controller_tick(o->ops->ctx,c,v);}

bool marvel_source_input_shared_menu_reset_read(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,bool*out)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=menu_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!out||!o->controller->frame_active||o->controller->shared_read_action!=a)return false;
    *out=marvel_source_input_reset_read(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_menu_reset_tick(void*ctx,uint64_t c,const MarvelSourceMenuAction*a)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=menu_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!o->controller->frame_active||!o->controller->shared_tick_source_live||o->controller->shared_tick_action!=a)return false;
    marvel_source_input_tick_source(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_player_reset_read(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a,bool*out)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=player_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!out||!o->gameplay||o->gameplay->controller!=c||
       !o->controller->frame_active||o->gameplay->shared_read_action!=a)return false;
    *out=marvel_source_input_reset_read(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_player_reset_tick(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=player_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!o->gameplay||o->gameplay->controller!=c||
       !o->controller->frame_active||o->gameplay->shared_tick_action!=a)return false;
    marvel_source_input_tick_source(&r->was_just_reset);return true;
}
