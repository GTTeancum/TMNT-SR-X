#include "marvel_stage01_source_controller_owner.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelSourceControllerOwner *o){if(o)o->failed=true;return false;}
static MarvelSourceControllerAction *runtime(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a)
{
    if(!o||!o->live||o->failed||!a)return NULL;
    for(size_t i=0;i<o->catalog->action_count;++i)if(o->actions[i].source==a)return o->actions+i;
    return NULL;
}
static bool owns_frame(MarvelSourceControllerOwner*o)
{return o->player_tick_manager ? (!o->context&&!o->logical_keyboard&&o->ops->owns_player_tick_visit&&o->ops->owns_player_tick_visit(o->ops->ctx,o->player_tick_manager,o->id,o->visit)):o->ops->owns_context_visit(o->ops->ctx,o->context,o->visit);}
static bool read_visit(void *ctx,uint64_t controller,MarvelXboxMenuVisit *v)
{
    MarvelSourceControllerOwner *o=ctx;
    if(!o||!o->live||o->failed||!o->frame_active||controller!=o->id||!owns_frame(o))return false;
    /* Original #12075 family0 Xbox always false, independent of Japanese. */
    *v=(MarvelXboxMenuVisit){.visit=o->visit,.controller=o->id,.source_context=o->context,
        .attachment_generation=o->attachment_generation,.native_seat=o->native_seat,.swap_accept_cancel=false,.source_player_manager=o->player_tick_manager};return true;
}
static bool player_visit(void*ctx,const MarvelXboxMenuVisit*v)
{MarvelSourceControllerOwner*o=ctx;return o&&v&&o->live&&!o->failed&&o->frame_active&&o->player_tick_manager&&v->source_player_manager==o->player_tick_manager&&v->controller==o->id&&v->visit==o->visit&&!v->source_context&&owns_frame(o);}
static bool owns(void *ctx,const MarvelXboxMenuVisit *v,const MarvelSourceMenuCatalog *c,const MarvelSourceMenuAction *a)
{
    MarvelSourceControllerOwner *o=ctx;return v&&v->controller==o->id&&v->visit==o->visit&&
        c==o->catalog&&runtime(o,a)&&o->ops->owns_menu_catalog(o->ops->ctx,c);
}
static bool gate(void *ctx,const MarvelXboxMenuVisit *v,const MarvelSourceMenuAction *a,bool *reset,bool *priority,
    const MarvelCookedPlayerInputData **inputs,size_t *n)
{
    MarvelSourceControllerOwner *o=ctx;MarvelSourceControllerAction *r=runtime(o,a);
    if(!r||!owns(ctx,v,o->catalog,a)||!reset||!priority||!inputs||!n)return false;
    if(o->ops->read_actual_shared_reset){
        if(o->shared_read_action||!owns_frame(o))return false;
        o->shared_read_action=a;
        bool ok=o->ops->read_actual_shared_reset(o->ops->ctx,o->id,a,reset);
        o->shared_read_action=NULL;if(!ok)return false;
    }else *reset=r->just_reset;
    *priority=false;*inputs=NULL;*n=0;
    if(*reset)return true;
    /* Source default authored Menu action registry has no prioritized
     * action unless explicitly assigned by source owner. Never silently
     * neglect a nonnull prioritized action. */
    bool priority_absent=false,override_present=false;
    if(r->prioritized||!o->ops->read_priority_absent(o->ops->ctx,o->id,a,&priority_absent)||!priority_absent)return false;
    size_t custom;
    if(!o->ops->read_custom_input_count(o->ops->ctx,o->id,a,&custom)||custom||
        !o->ops->read_override_present(o->ops->ctx,o->id,a,&override_present)||override_present)return false;
    *inputs=o->catalog->inputs+a->base.first_input;*n=a->base.input_count;return true;
}
static bool virtual_buttons(void *ctx,const MarvelXboxMenuVisit *v,const TmnxOriginalPadRaw *r,bool connected,uint32_t *mask)
{MarvelSourceControllerOwner*o=ctx;return o->ops->virtual_buttons(o->ops->ctx,v,r,connected,mask);}
static bool axis_just(void *ctx,const MarvelXboxMenuVisit *v,const TmnxOriginalPadSample *r,int32_t id,float deadzone,bool *hit)
{MarvelSourceControllerOwner*o=ctx;return o->ops->axis_just(o->ops->ctx,v,r,id,deadzone,hit);}
static bool create(MarvelSourceControllerOwner *o,uint64_t *serial,unsigned seat,uint64_t gen,bool keyboard,
    const MarvelSourceMenuCatalog *c,const MarvelSourceControllerOwnerOps *ops)
{
    if(!o||o->id||!serial||(!keyboard&&(!gen||seat>=4))||!c||!c->source.data||!c->action_count||c->action_count>MARVEL_SOURCE_MENU_ACTIONS||
        *serial>UINT64_MAX-c->action_count-1||!ops||!ops->owns_menu_catalog||!ops->read_custom_input_count||
        (!!ops->read_actual_shared_reset!=!!ops->tick_actual_shared_action)||!ops->read_override_present||!ops->read_priority_absent||!ops->owns_context_visit||!ops->virtual_buttons||!ops->axis_just||!ops->held_value||!ops->owns_menu_catalog(ops->ctx,c)||(keyboard&&(!ops->owns_keyboard_without_backend||!ops->owns_keyboard_without_backend(ops->ctx))))return false;
    *o=(MarvelSourceControllerOwner){.id=++*serial,.attachment_generation=gen,.native_seat=seat,.catalog=c,.ops=ops,.live=true,.logical_keyboard=keyboard};
    for(size_t i=0;i<c->action_count;++i)o->actions[i]=(MarvelSourceControllerAction){.id=++*serial,.source=c->actions+i};
    o->source=(MarvelXboxMenuSourceOps){.ctx=o,.read_live_visit=read_visit,.owns_action=owns,.read_gate=gate,
        .virtual_buttons=virtual_buttons,.axis_just=axis_just,.owns_player_tick_visit=player_visit};
    return true;
}
bool marvel_source_controller_create(MarvelSourceControllerOwner*o,uint64_t*s,unsigned seat,uint64_t gen,const MarvelSourceMenuCatalog*c,const MarvelSourceControllerOwnerOps*p){return create(o,s,seat,gen,false,c,p);}
bool marvel_source_controller_create_keyboard(MarvelSourceControllerOwner*o,uint64_t*s,const MarvelSourceMenuCatalog*c,const MarvelSourceControllerOwnerOps*p){return create(o,s,UINT32_MAX,0,true,c,p);}
bool marvel_source_controller_begin(MarvelSourceControllerOwner *o,uint64_t context,uint64_t visit)
{
    if(!o||!o->live||o->failed||o->frame_active||o->player_tick_manager||(!context&&!o->logical_keyboard)||!visit||visit<=o->visit||
        !o->ops->owns_context_visit(o->ops->ctx,context,visit))return fail(o);
    o->context=context;o->visit=visit;o->frame_active=true;
    if(o->logical_keyboard)return o->ops->owns_keyboard_without_backend(o->ops->ctx)||fail(o);
    if(!marvel_stage01_xbox_menu_input_begin(&o->input,&o->source,o->catalog,o->id))return fail(o);
    return true;
}
bool marvel_source_controller_begin_player_tick(MarvelSourceControllerOwner*o,uint64_t manager,uint64_t visit)
{
    if(!o||!o->live||o->failed||!o->id||!manager||o->logical_keyboard||o->frame_active||o->player_tick_manager||!visit||visit<=o->visit||
       !o->ops->owns_player_tick_visit||!o->ops->owns_player_tick_visit(o->ops->ctx,manager,o->id,visit))return fail(o);
    o->context=0;o->player_tick_manager=manager;o->visit=visit;o->frame_active=true;
    return marvel_stage01_xbox_menu_input_begin(&o->input,&o->source,o->catalog,o->id)||fail(o);
}
void marvel_source_controller_end(MarvelSourceControllerOwner *o)
{if(o){o->frame_active=false;o->player_tick_manager=0;marvel_stage01_xbox_menu_input_retire(&o->input);}}
bool marvel_source_controller_action_reset(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a)
{
    MarvelSourceControllerAction *r=runtime(o,a);if(!r||o->ops->read_actual_shared_reset)return fail(o);
    r->just_reset=true;r->repeat=(MarvelSourceMenuRepeat){0};return true;
}
static bool shared_tick(MarvelSourceControllerOwner*o,const MarvelSourceMenuAction*a)
{
    if(!o->shared_tick_source_live||o->shared_tick_action||!owns_frame(o)||!o->ops->tick_actual_shared_action)return false;
    o->shared_tick_action=a;
    bool ok=o->ops->tick_actual_shared_action(o->ops->ctx,o->id,a);
    o->shared_tick_action=NULL;return ok;
}
bool marvel_source_controller_action_tick(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a,float dt)
{
    MarvelSourceControllerAction *r=runtime(o,a);if(!r||!o->frame_active||!isfinite(dt)||dt<0)return fail(o);
    /* InputAction.Tick #11784 clears reset flag; InputActionIDBase.Tick
     * #11834 existing timer only, held source IsTriggered then subtract
     * dt; otherwise clear timer. */
    if(o->ops->tick_actual_shared_action){if(!shared_tick(o,a))return fail(o);}else r->just_reset=false;
    if(r->repeat.active){
        float held;
        if(!o->ops->held_value(o->ops->ctx,&o->input,a,false,&held)||!isfinite(held))return fail(o);
        if(held!=0)r->repeat.timer-=dt;else r->repeat=(MarvelSourceMenuRepeat){0};
    }
    return true;
}
static bool direction_component(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a,MarvelSourceMenuRepeat *repeat,float *out)
{
    MarvelSourceControllerAction *r=runtime(o,a);if(!r)return false;
    /* Original InputActionIDBase.GetValue #11837 just=true: expired active
     * timer first adds repeat delay and gets regular held value; otherwise
     * call source IsJustTriggered (which starts held timer), then GetValue
     * just=true. Native actual FNA source held_value provider handles exact
     * GetValue, including source digital or analog and effective bindings. */
    if(repeat->active&&repeat->timer<=0){
        if(!a->held)return false;
        repeat->timer+=a->repeat_delay;
        return o->ops->held_value(o->ops->ctx,&o->input,a,false,out);
    }
    bool just;MarvelSourceMenuButtonSample s;
    char key[64];
    if(!a->base.name.size||a->base.name.size>=sizeof key)return false;
    memcpy(key,a->base.name.data,a->base.name.size);key[a->base.name.size]=0;
    if(!marvel_source_menu_just_triggered(o->catalog,&o->input.menu,o->id,key,&s,&just)||s.visit!=o->visit)return false;
    if(just&&a->held){repeat->active=true;repeat->timer=a->initial_delay;}
    return o->ops->held_value(o->ops->ctx,&o->input,a,true,out);
}
bool marvel_source_controller_source_tick(MarvelSourceControllerOwner*o,uint64_t visit,float dt)
{
    if(!o||!o->frame_active||o->failed||visit!=o->visit||visit<=o->last_source_tick||o->shared_tick_source_live||(o->player_tick_manager&&!owns_frame(o))||!isfinite(dt)||dt<0)return fail(o);
    const MarvelCookedPlayerInputDirection*d=NULL;
    for(size_t i=0;i<o->catalog->direction_count;++i)
        if(marvel_cooked_string_equals(o->catalog->directions[i].name,"MenuMove"))d=o->catalog->directions+i;
    if(!d||d->type_value!=0)return fail(o);
    o->shared_tick_source_live=o->ops->tick_actual_shared_action!=NULL;
    /* InputDirectionAction.Tick Up/Down/Left/Right. Distinct owned ID
     * timers, never decrement ordinary MenuUp/Down/etc twice. */
    for(unsigned i=0;i<4;++i){
        if(d->action[i]>=o->catalog->action_count)goto bad;
        const MarvelSourceMenuAction*a=o->catalog->actions+d->action[i];
        if(o->ops->tick_actual_shared_action&&!shared_tick(o,a))goto bad;
        MarvelSourceMenuRepeat*r=o->direction_repeat+i;
        if(r->active){
            float held;if(!o->ops->held_value(o->ops->ctx,&o->input,a,false,&held)||!isfinite(held))goto bad;
            if(held!=0)r->timer-=dt;else *r=(MarvelSourceMenuRepeat){0};
        }
    }
    /* Original #199xx order. Source MenuController.Reset string
     * "MenuMOveLeft" is an intentional casing variation; original
     * InputActionSet.GetAction String.Compare(ignoreCase=true). */
    static const char*const names[]={"MenuAccept","MenuCancel","MenuMoveUp","MenuMoveDown","MenuMoveLeft",
      "MenuMoveRight","MenuPause","MenuStart","MenuBack","MenuActionX","MenuActionY","MenuActionLB","MenuActionRB"};
    for(size_t i=0;i<sizeof names/sizeof*names;++i){
        const MarvelSourceMenuAction*a=marvel_source_menu_action(o->catalog,names[i]);
        if(!a||!marvel_source_controller_action_tick(o,a,dt))goto bad;
    }
    o->shared_tick_source_live=false;o->last_source_tick=visit;return true;
bad:o->shared_tick_source_live=false;return fail(o);
}
bool marvel_source_controller_menu_move(MarvelSourceControllerOwner *o,uint64_t visit,float *x,float *y)
{
    if(!o||!o->frame_active||o->failed||o->player_tick_manager||visit!=o->visit||!x||!y)return fail(o);
    const MarvelCookedPlayerInputDirection *d=NULL;
    for(size_t i=0;i<o->catalog->direction_count;++i)
        if(marvel_cooked_string_equals(o->catalog->directions[i].name,"MenuMove"))d=o->catalog->directions+i;
    if(!d||d->type_value!=0)return fail(o);
    const unsigned order[]={3,2,0,1};float v[4];
    for(unsigned i=0;i<4;++i){unsigned k=order[i];
        if(d->action[k]>=o->catalog->action_count||!direction_component(o,o->catalog->actions+d->action[k],o->direction_repeat+k,v+k)||!isfinite(v[k]))return fail(o);
    }
    const float dx=v[3]-v[2],dy=v[0]-v[1];
    *x=dx>0?ceilf(dx):dx<0?-ceilf(-dx):0;*y=dy>0?ceilf(dy):dy<0?-ceilf(-dy):0;return true;
}

bool marvel_source_controller_menu_move_held(MarvelSourceControllerOwner*o,uint64_t visit,float*x,float*y)
{
 if(!o||!o->frame_active||o->failed||o->player_tick_manager||visit!=o->visit||!x||!y)return fail(o);
 const MarvelCookedPlayerInputDirection*d=NULL;
 for(size_t i=0;i<o->catalog->direction_count;i++)
  if(marvel_cooked_string_equals(o->catalog->directions[i].name,"MenuMove"))d=o->catalog->directions+i;
 if(!d||d->type_value!=0)return fail(o);
 const unsigned order[]={3,2,0,1};float v[4];
 for(unsigned i=0;i<4;i++){unsigned k=order[i];
  if(d->action[k]>=o->catalog->action_count||!o->ops->held_value(o->ops->ctx,&o->input,o->catalog->actions+d->action[k],false,v+k)||!isfinite(v[k]))return fail(o);
 }
 const float dx=v[3]-v[2],dy=v[0]-v[1];
 *x=dx>0?ceilf(dx):dx<0?-ceilf(-dx):0;*y=dy>0?ceilf(dy):dy<0?-ceilf(-dy):0;return true;
}
