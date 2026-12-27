#include "marvel_stage01_source_gameplay_controller.h"
#include <math.h>
#include <string.h>
static const char*const names[15]={
 "PlayerJump","PlayerAttack","PlayerPowerAttack","PlayerSpecialAttack",
 "PlayerMoveAnalogUp","PlayerMoveAnalogDown","PlayerMoveAnalogLeft","PlayerMoveAnalogRight",
 "PlayerMoveDigitalUp","PlayerMoveDigitalDown","PlayerMoveDigitalLeft","PlayerMoveDigitalRight",
 "PlayerDodgeBlockParry","ShowPlayerID","PlayerTeamSwap"};
static bool fail(MarvelSourceGameplayController*o){if(o)o->failed=true;return false;}
static bool shape(const MarvelCookedPlayerInputCatalog*c)
{
    if(!c||!c->accepted_payload.data||!c->accepted_payload.size||!c->actions||!c->inputs||!c->directions||
        c->action_count!=15||c->input_count!=28||c->direction_count!=2)return false;
    static const unsigned count[15]={2,2,2,3,1,1,1,1,2,2,2,2,2,2,3};
    static const int32_t row_id[28]={0,90,2,88,3,65,7,83,-1,13,14,15,16,21,38,22,40,23,37,24,39,1,162,8,72,8,67,6};
    static const int32_t row_source[28]={0,2,0,2,0,2,0,2,4,1,1,1,1,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0};
    size_t ordinal=0;
    /* Match exact actual source storage and direction fields, not stock
     * action IDs. Authored source slot0..14 are independent from source
     * native runtime ActionID identity and from physical button bits. */
    for(size_t i=0;i<15;++i){
        const MarvelCookedPlayerInputAction*a=c->actions+i;
        if(!marvel_cooked_string_equals(a->name,names[i])||a->alternate_action_name.size||
            a->type_value!=(i>=4&&i<=7?1:0)||a->first_input>c->input_count||a->input_count>c->input_count-a->first_input||
            a->input_count!=count[i]||a->first_input!=ordinal)return false;
        for(size_t j=0;j<a->input_count;++j){
            const MarvelCookedPlayerInputData*r=c->inputs+a->first_input+j;
            if(!r->body.data||r->body.size!=34||r->combo_group_index!=-1||r->smooth||r->swap_a_and_b||
                r->input_id!=row_id[ordinal]||r->input_source!=row_source[ordinal]||
                r->deadzone!=(i>=4&&i<=11&&r->input_source!=2?.5f:.3f)||
                !isfinite(r->deadzone)||r->deadzone<0||r->deadzone>1||r->input_source<0||r->input_source>4)return false;
            if(r->input_source==0&&(r->input_id<0||r->input_id>24))return false;
            if(r->input_source==1&&(r->input_id<13||r->input_id>16))return false;
            if(r->input_source==4&&(i!=3||r->input_id!=-1))return false;
            ++ordinal;
        }
    }
    const MarvelCookedPlayerInputDirection*a=c->directions,*d=a+1;
    if(!marvel_cooked_string_equals(a->name,"PlayerMoveAnalog")||a->type_value!=1||a->alternate_action_name.size||
       !marvel_cooked_string_equals(d->name,"PlayerMoveDigital")||d->type_value!=0||d->alternate_action_name.size)return false;
    for(size_t i=0;i<4;++i)if(a->action[i]!=4+i||d->action[i]!=8+i)return false;
    return true;
}
/* Original ParisButtonToFNAButton #12073 mapped actual native physical
 * and virtual bits from the existing native Xbox adapter, no KEY_* cast. */
static const unsigned button_bits[25]={0,1,2,3,4,5,6,7,15,16,8,9,10,17,18,19,20,21,22,23,24,11,12,13,14};
static bool raw_masks(const TmnxOriginalPadSample*raw,uint32_t*now,uint32_t*before)
{
    MarvelXboxMenuVisit v={0};uint32_t a,b;
    if(!raw||!now||!before||!raw->scan_epoch||
        !marvel_stage01_xbox_fna_virtual_buttons(NULL,&v,&raw->current,raw->attached,&a)||
        !marvel_stage01_xbox_fna_virtual_buttons(NULL,&v,&raw->previous,raw->previous_attached,&b)||
        ((raw->current.buttons|raw->previous.buttons)&~0x7fffu))return false;
    *now=raw->attached?(raw->current.buttons|a):0;
    *before=raw->previous_attached?(raw->previous.buttons|b):0;return true;
}
static float axis_value(const TmnxOriginalPadSample*r,const MarvelCookedPlayerInputData*a,bool just)
{
    if(!r->attached)return 0;
    const MarvelFnaCircularLeftSample now=marvel_player_fna_sdl_circular_left_sample(r->current.axis[0],r->current.axis[1],r->current.axis[4]);
    const MarvelFnaCircularLeftSample prev=r->previous_attached?
      marvel_player_fna_sdl_circular_left_sample(r->previous.axis[0],r->previous.axis[1],r->previous.axis[4]):
      (MarvelFnaCircularLeftSample){0};
    float current=0,prior=0;
    switch(a->input_id){case 13:current=now.stick_y;prior=prev.stick_y;break;case 14:current=-now.stick_y;prior=-prev.stick_y;break;
        case 15:current=-now.stick_x;prior=-prev.stick_x;break;case 16:current=now.stick_x;prior=prev.stick_x;break;default:return 0;}
    /* #12054 strict component threshold; prior on the same edge at
     * equality is not new. GetValue #11791 requests real magnitude. */
    if(!(current>a->deadzone)||(just&&prior>=a->deadzone&&prior!=0.f))return 0;
    return current;
}
bool marvel_source_gameplay_default_action(const MarvelCookedPlayerInputCatalog*c,const MarvelCookedPlayerInputAction*a,
    const TmnxOriginalPadSample*raw,bool just,bool*triggered,float*value)
{
    if(!shape(c)||!a||!raw||!triggered||!value)return false;
    bool belongs=false;for(size_t i=0;i<c->action_count;++i)if(a==c->actions+i)belongs=true;
    if(!belongs)return false;
    uint32_t now,before;if(!raw_masks(raw,&now,&before))return false;
    bool hit=false;size_t button_rows=0;float axes=0;
    for(size_t i=0;i<a->input_count;++i){
        const MarvelCookedPlayerInputData*r=c->inputs+a->first_input+i;
        if(r->input_source==0){
            const uint32_t mask=1u<<button_bits[r->input_id];
            ++button_rows;
            hit|=(now&mask)!=0&&(!just||!(before&mask));
        }else if(r->input_source==1){
            const float f=axis_value(raw,r,just);hit|=f!=0;axes+=fabsf(f);
        }else if(r->input_source==2||r->input_source==3||r->input_source==4){
            /* #11786/#11788 normal controller excludes keyboard/mouse;
             * original source switch default for source4 gives false. */
        }else return false;
    }
    *triggered=hit;
    /* #11791 source0 rows contribute whole-action Triggered bool;
     * source1 rows actual magnitude; sum then abs+clamp. */
    *value=fminf(fabsf(axes+(hit?(float)button_rows:0.f)),1.f);
    return true;
}
bool marvel_source_gameplay_controller_bind(MarvelSourceGameplayController*o,MarvelSourceControllerOwner*m,
    const MarvelCookedPlayerInputCatalog*c,const MarvelSourceGameplayControllerOps*p,uint64_t*serial)
{
    if(!o||o->live||o->failed||!m||!m->live||m->failed||!m->id||!shape(c)||!p||!serial||*serial>UINT64_MAX-18||
        (!!p->read_actual_shared_reset!=!!p->tick_actual_shared_action)||
        (!!p->read_actual_shared_reset!=!!m->ops->read_actual_shared_reset)||!p->owns_original_action_sets||!p->owns_actual_controller_visit||!p->read_priority||!p->read_custom_count||
        !p->read_override_present||!p->source_game_pause_absent||!p->owns_player_controller_tick||
        !p->owns_original_action_sets(p->ctx,m->id,m->catalog,c)||!p->source_game_pause_absent(p->ctx,m->id))return fail(o);
    *o=(MarvelSourceGameplayController){.controller=m->id,.menu=m,.catalog=c,.ops=p};
    /* Source #3779 allocation order: movement descriptors then ordinary
     * ActionIDs Jump,Attack,Power,Special,Defense,Swap,Show,GamePause.
     * Direction refs own actual source component ActionIDs. */
    o->analog=(MarvelSourceGameplayDirectionRef){++*serial,c->directions};
    o->digital=(MarvelSourceGameplayDirectionRef){++*serial,c->directions+1};
    for(size_t i=4;i<12;++i)o->action[i]=(MarvelSourceGameplayAction){++*serial,c->actions+i,false};
    const unsigned ids[]={0,1,2,3,12,14,13};
    for(size_t i=0;i<sizeof ids/sizeof *ids;++i){unsigned j=ids[i];o->action[j]=(MarvelSourceGameplayAction){++*serial,c->actions+j,false};}
    o->game_pause_action_id=++*serial; /* actual missing PlayerPause ID, not MenuPause */
    o->live=true;return true;
}
static bool valid(MarvelSourceGameplayController*o,uint64_t c)
{
    if(o&&o->menu&&o->menu->logical_keyboard)return o->live&&!o->failed&&c==o->controller&&o->menu->frame_active&&!o->menu->failed&&o->menu->id==c&&o->menu->ops->owns_keyboard_without_backend(o->menu->ops->ctx)&&o->ops->owns_actual_controller_visit(o->ops->ctx,c,o->menu->context,o->menu->visit)&&o->ops->owns_original_action_sets(o->ops->ctx,c,o->menu->catalog,o->catalog);
    if(!o||!o->live||o->failed||c!=o->controller||!o->menu||!o->menu->frame_active||o->menu->failed||
        o->menu->id!=c||!o->menu->input.live||o->menu->input.active.controller!=c||
        o->menu->input.active.visit!=o->menu->visit||!o->menu->input.raw.scan_epoch||
        !(o->menu->player_tick_manager ? (!o->menu->context&&o->ops->owns_actual_player_tick_visit&&o->ops->owns_actual_player_tick_visit(o->ops->ctx,c,o->menu->player_tick_manager,o->menu->visit)) : o->ops->owns_actual_controller_visit(o->ops->ctx,c,o->menu->context,o->menu->visit))||
        !o->ops->owns_original_action_sets(o->ops->ctx,c,o->menu->catalog,o->catalog))return false;
    TmnxOriginalPadSample current={0};
    return tmnxOriginalPadRead(o->menu->native_seat,&current)&&current.scan_epoch==o->menu->input.raw.scan_epoch&&
        current.attachment_generation==o->menu->input.raw.attachment_generation&&
        current.attached==o->menu->input.raw.attached;
}
static MarvelSourceGameplayAction *rt(MarvelSourceGameplayController*o,const MarvelCookedPlayerInputAction*a)
{if(!o||!o->live||o->failed||!a)return NULL;for(size_t i=0;i<15;++i)if(o->action[i].source==a)return o->action+i;return NULL;}
bool marvel_source_gameplay_action_reset(MarvelSourceGameplayController*o,const MarvelCookedPlayerInputAction*a)
{MarvelSourceGameplayAction*r=rt(o,a);if(!r||o->ops->read_actual_shared_reset)return fail(o);r->was_just_reset=true;return true;}
static bool default_inputs(MarvelSourceGameplayController*o,const MarvelCookedPlayerInputAction*a)
{
    size_t custom=0;bool alternate=false;
    return o->ops->read_custom_count(o->ops->ctx,o->controller,a,&custom)&&!custom&&
        o->ops->read_override_present(o->ops->ctx,o->controller,a,&alternate)&&!alternate;
}
static bool query(MarvelSourceGameplayController*o,const MarvelCookedPlayerInputAction*a,bool just,bool get_value,bool*hit,float*value)
{
    MarvelSourceGameplayAction*r=rt(o,a);if(!r||!hit||!value)return false;
    *hit=false;*value=0;
    bool reset=false;
    if(o->ops->read_actual_shared_reset){
        if(o->shared_read_action)return false;
        o->shared_read_action=a;
        bool ok=o->ops->read_actual_shared_reset(o->ops->ctx,o->controller,a,&reset);
        o->shared_read_action=NULL;if(!ok)return false;
    }else reset=r->was_just_reset;
    if(reset)return true; /* source early branch before GetInputs */
    if(get_value&&!default_inputs(o,a))return false; /* #11791 initial list */
    bool prioritized;
    if(!o->ops->read_priority(o->ops->ctx,o->controller,a,just,&prioritized))return false;
    if(prioritized)return true;
    if(!default_inputs(o,a))return false;
    return marvel_source_gameplay_default_action(o->catalog,a,&o->menu->input.raw,just,hit,value);
}
bool marvel_source_gameplay_controller_tick(MarvelSourceGameplayController*o,uint64_t visit,float dt)
{
    if(!valid(o,o?o->controller:0)||visit!=o->menu->visit||visit<=o->last_tick||!isfinite(dt)||dt<0||
        !o->ops->owns_player_controller_tick(o->ops->ctx,o->controller,visit)||
        !o->ops->source_game_pause_absent(o->ops->ctx,o->controller))return fail(o);
    /* Source normal InputAction.Tick clears WasJustReset, no HeldInputAction
       source Player rows; actual source direction/action order visited once. */
    const unsigned order[]={4,5,6,7,8,9,10,11,0,1,2,3,12,14,13};
    for(size_t i=0;i<sizeof order/sizeof *order;++i){
        if(o->ops->tick_actual_shared_action){
            if(o->shared_tick_action)return fail(o);
            const MarvelCookedPlayerInputAction*a=o->catalog->actions+order[i];
            o->shared_tick_action=a;
            bool ok=o->ops->tick_actual_shared_action(o->ops->ctx,o->controller,a);
            o->shared_tick_action=NULL;if(!ok)return fail(o);
        }else o->action[order[i]].was_just_reset=false;
    }
    o->last_tick=visit;return true;
}
bool marvel_source_gameplay_controller_action(void*ctx,uint64_t c,MarvelSourceBufferAction a,bool just,bool*out)
{
    MarvelSourceGameplayController*o=ctx;if(!out||!valid(o,c)||o->menu->logical_keyboard||o->menu->player_tick_manager)return fail(o);
    if(a==MARVEL_SOURCE_BUFFER_MENU_PAUSE){
        /* Player.UpdateBackBuffers #9647 reaches MenuController.MenuPause,
         * distinct from GamePlayerController.GamePause (PlayerPause). */
        const MarvelSourceMenuAction*m=marvel_source_menu_action(o->menu->catalog,"MenuPause");
        if(!m||m->held)return fail(o);
        if(just){MarvelSourceMenuButtonSample s;return (marvel_source_menu_just_triggered(o->menu->catalog,&o->menu->input.menu,c,"MenuPause",&s,out)&&s.visit==o->menu->visit)||fail(o);}
        float f;if(!o->menu->ops->held_value(o->menu->ops->ctx,&o->menu->input,m,false,&f))return fail(o);*out=f!=0;return true;
    }
    unsigned i;
    switch(a){case MARVEL_SOURCE_BUFFER_ATTACK:i=1;break;case MARVEL_SOURCE_BUFFER_POWER:i=2;break;
    case MARVEL_SOURCE_BUFFER_SPECIAL:i=3;break;case MARVEL_SOURCE_BUFFER_JUMP:i=0;break;
    case MARVEL_SOURCE_BUFFER_DEFENSE:i=12;break;case MARVEL_SOURCE_BUFFER_SWAP:i=14;break;
    case MARVEL_SOURCE_BUFFER_SHOW_PLAYER_ID:i=13;break;default:return fail(o);}
    float f;return query(o,o->catalog->actions+i,just,false,out,&f)||fail(o);
}
static float discrete(float x){return x>0?ceilf(x):x<0?-ceilf(-x):0;}
bool marvel_source_gameplay_raw_direction(MarvelSourceGameplayController*o,uint64_t c,bool analog,bool first,float*x,float*y)
{
    if(!x||!y||!valid(o,c)||o->menu->logical_keyboard||o->menu->player_tick_manager)return fail(o);
    const MarvelCookedPlayerInputDirection*d=analog?o->analog.source:o->digital.source;
    if(!d)return fail(o);
    /* BaseController.GetDirection #19876 first reads Direction.IsSmooth
     * #11820 using actual Up.GetInputs before component WasJustReset
     * branches. All positively verified source default Up rows Smooth=false. */
    if(!default_inputs(o,o->catalog->actions+d->action[0]))return fail(o);
    float v[4];bool hit;const unsigned order[]={3,2,0,1};
    for(size_t i=0;i<4;++i){unsigned j=order[i];
        if(!query(o,o->catalog->actions+d->action[j],first,true,&hit,v+j))return fail(o);
    }
    *x=v[3]-v[2];*y=v[0]-v[1];
    if(d->type_value==0){*x=discrete(*x);*y=discrete(*y);}return true;
}
bool marvel_source_gameplay_world_direction(MarvelSourceGameplayController*o,uint64_t c,float*x,float*y)
{
    if(!x||!y)return fail(o);
    float ax,ay,dx,dy;
    if(!marvel_source_gameplay_raw_direction(o,c,true,false,&ax,&ay)||!marvel_source_gameplay_raw_direction(o,c,false,false,&dx,&dy))return fail(o);
    float sx=ax+dx,sy=-(ay+dy);if(sx==0&&sy==0){*x=*y=0;return true;}
    float n=sqrtf(sx*sx+sy*sy);if(!(n>0)||!isfinite(n))return fail(o);*x=sx/n;*y=sy/n;return true;
}
