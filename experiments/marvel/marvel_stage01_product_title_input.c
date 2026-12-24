#include "marvel_stage01_product_title_input.h"
#include <math.h>
static bool fail(MarvelProductTitleInput*t){if(t)t->failed=true;return false;}
static bool live(MarvelProductTitleInput*t){
    return t&&t->prepared&&!t->failed&&t->ops&&marvel_stage01_product_global_ready(t->globals)&&
        t->join.ready&&!t->join.failed&&!t->globals->players.class_empty_only;
}
static bool visit(void*u,uint64_t context,uint64_t v,bool*disabled){
    MarvelProductTitleInput*t=u;return live(t)&&t->fixed_live&&t->fixed_context==context&&t->fixed_visit==v&&
        t->ops->owns_fixed_context_visit(t->ops->ctx,context,v)&&t->ops->owns_title_visit(t->ops->ctx,context,v,disabled);
}
static bool remove_all(void*u,MarvelSourcePlayerManager*p){
    MarvelProductTitleInput*t=u;
    /* First actual local title join only. Original RemoveAllPlayers on
     * genuinely empty source list has no removals; nonempty needs source
     * RemovePlayer callbacks, not clearing the array. */
    return live(t)&&p==&t->globals->players&&!p->count&&t->ops->owns_actual_empty_remove_all(t->ops->ctx,p);
}
static bool available(void*u,unsigned*id){MarvelProductTitleInput*t=u;return live(t)&&t->ops->read_available_local_id(t->ops->ctx,id);}
static bool register_controller(void*u,MarvelSourceControllerOwner*c,int32_t type,uint64_t uid)
{
    MarvelProductTitleInput*t=u;TmnxOriginalPadSample pad={0};
    if(!live(t)||c!=&t->join.controller||type!=(int32_t)c->native_seat||uid||!t->fixed_live||
       !tmnxOriginalPadRead(c->native_seat,&pad)||!pad.attached||pad.scan_epoch!=t->join.scan_epoch||
       pad.attachment_generation!=c->attachment_generation||
       !marvel_source_input_registry_bind_controller(&t->globals->input,c)||
       !marvel_source_gameplay_controller_bind(&t->gameplay,c,&t->globals->input.player,&t->game_ops,t->globals->serial)||
       !marvel_source_input_registry_bind_gameplay(&t->globals->input,&t->gameplay))return fail(t);
    return t->ops->register_actual_controller(t->ops->ctx,c,&t->gameplay,type,uid)||fail(t);
}
static bool owns_controller(void*u,const MarvelSourceControllerOwner*c){
    MarvelProductTitleInput*t=u;return live(t)&&c==&t->join.controller&&c==t->globals->input.controller&&
        t->globals->input.gameplay==&t->gameplay&&t->gameplay.controller==c->id&&t->gameplay.live&&
        !t->gameplay.failed&&t->ops->owns_actual_controller(t->ops->ctx,c,&t->gameplay);
}
static bool set_ready(void*u,MarvelSourcePlayer*p,uint64_t ctx){
    MarvelProductTitleInput*t=u;return live(t)&&p&&p->controller==t->join.controller.id&&
        ctx==t->fixed_context&&t->ops->set_player_ready_context(t->ops->ctx,p,ctx);
}
static bool set_controller(void*u,uint64_t ctx,const MarvelSourcePlayer*p,MarvelSourceControllerOwner*c){
    MarvelProductTitleInput*t=u;return owns_controller(t,c)&&p&&p==marvel_source_player(&t->globals->players,p->id)&&
        p->controller==c->id&&ctx==t->fixed_context&&t->ops->set_context_controller(t->ops->ctx,ctx,p,c);
}
static bool context_ready(void*u,uint64_t c,bool*b){MarvelProductTitleInput*t=u;return live(t)&&t->ops->context_ready(t->ops->ctx,c,b);}
static bool show(void*u,uint64_t x,uint64_t c,const char*a,const char*b,const char*d,const char*e,uint64_t*out){
    MarvelProductTitleInput*t=u;return live(t)&&t->ops->show_eula_popup(t->ops->ctx,x,c,a,b,d,e,out);
}
static bool cursor(void*u,uint64_t p,unsigned*i){MarvelProductTitleInput*t=u;return live(t)&&t->ops->popup_cursor(t->ops->ctx,p,i);}
static bool move(void*u,uint64_t p,float x,float y){MarvelProductTitleInput*t=u;return live(t)&&t->ops->popup_move(t->ops->ctx,p,x,y);}
bool marvel_product_title_input_prepare(MarvelProductTitleInput*t,const MarvelProductTitleInputOps*p,
    MarvelStage01ProductGlobalData*d,MarvelSourceFrontendTitle*title,uint64_t ctx)
{
    if(!t||t->prepared||t->failed||!p||!ctx||!d||!title||!title->ready||!marvel_stage01_product_global_ready(d)||
       !p->owns_title_visit||!p->owns_actual_empty_remove_all||!p->read_available_local_id||!p->register_actual_controller||
       !p->owns_actual_controller||!p->set_player_ready_context||!p->set_context_controller||!p->context_ready||
       !p->show_eula_popup||!p->popup_cursor||!p->popup_move||!p->owns_fixed_context_visit||
       !p->visit_player_info_tick||!p->visit_base_controller_tick||!p->owns_player_manager_tick)return false;
    t->ops=p;t->globals=d;
    t->menu_ops=(MarvelSourceControllerOwnerOps){&d->input,marvel_source_input_owns_menu,marvel_source_input_menu_custom_count,
       marvel_source_input_menu_override_present,marvel_source_input_menu_priority_absent,marvel_source_input_owns_visit,
       marvel_stage01_xbox_fna_virtual_buttons,marvel_stage01_xbox_fna_axis_just,marvel_stage01_xbox_menu_held_value};
    t->game_ops=(MarvelSourceGameplayControllerOps){&d->input,marvel_source_input_owns_sets,marvel_source_input_owns_player_visit,
       marvel_source_input_player_priority,marvel_source_input_player_custom_count,marvel_source_input_player_override_present,
       marvel_source_input_game_pause_absent,marvel_source_input_owns_player_tick};
    t->join_ops=(MarvelNativeTitleJoinOps){t,&t->menu_ops,visit,remove_all,available,register_controller,owns_controller,
       set_ready,set_controller,context_ready,show,cursor,move};
    if(!marvel_native_title_join_init(&t->join,&t->join_ops,d->serial,ctx,&d->players,&d->save,&d->input.menu,&d->engine,title))return fail(t);
    t->prepared=true;return true;
}
bool marvel_product_title_input_begin_context(MarvelProductTitleInput*t,uint64_t context,uint64_t visit_id)
{
    if(!live(t)||t->fixed_live||!context||!visit_id||visit_id<=t->fixed_visit||
       !t->ops->owns_fixed_context_visit(t->ops->ctx,context,visit_id))return fail(t);
    t->fixed_context=context;t->fixed_visit=visit_id;t->fixed_live=true;t->manager_ticked=false;
    return (!t->join.joined||marvel_native_title_controller_begin(&t->join,context,visit_id))||fail(t);
}
bool marvel_product_title_input_player_manager_tick(MarvelProductTitleInput*t,float dt)
{
    if(!live(t)||!t->fixed_live||t->manager_ticked||!isfinite(dt)||dt<0)return fail(t);
    t->manager_ticked=true;
    if(!t->join.joined)return !t->globals->players.count||fail(t);
    MarvelSourcePlayer*p=marvel_source_player(&t->globals->players,t->join.participant);
    if(!p||!owns_controller(t,&t->join.controller)||!t->ops->owns_player_manager_tick(t->ops->ctx,p,t->fixed_visit,dt))return fail(t);
    /* Source first title press joins during current Context.Tick. Its
     * actual newly constructed controller then receives the same fixed
     * PlayerManager.UpdatePlayers visit, after the current Context. */
    if(!t->join.controller.frame_active&&!marvel_native_title_controller_begin(&t->join,t->fixed_context,t->fixed_visit))return fail(t);
    if(!t->ops->visit_player_info_tick(t->ops->ctx,p,t->fixed_visit,dt)||
       !t->ops->visit_base_controller_tick(t->ops->ctx,&t->join.controller,t->fixed_visit,dt)||
       !marvel_source_controller_source_tick(&t->join.controller,t->fixed_visit,dt)||
       !marvel_source_gameplay_controller_tick(&t->gameplay,t->fixed_visit,dt))return fail(t);
    return true;
}
bool marvel_product_title_input_end_fixed(MarvelProductTitleInput*t)
{
    if(!live(t)||!t->fixed_live||!t->manager_ticked)return fail(t);
    if(t->join.joined)marvel_native_title_controller_end(&t->join);
    t->fixed_live=false;return true;
}
