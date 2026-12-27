#include "marvel_product_worker_menu_controller_scope.h"
static bool stable(const MarvelProductWorkerMenuControllerScope*s,bool worker)
{
 if(!s||!s->prepared||!s->ops||!s->binding||!s->frontend||!s->globals||!s->globals->data||!s->manager||!s->player||!s->controller||!s->gameplay||!s->active_set)return false;
 if(!s->ops->owns_actual_process_binding||!s->ops->owns_actual_process_binding(s->ops->ctx,s,worker))return false;
 const MarvelStage01ProductGlobalData*d=s->globals->data;
 return s->binding->prepared&&s->binding->bound&&!s->binding->main_only&&s->binding->app&&s->binding->app->handed_off&&s->binding->app->postboot_bound&&
    s->binding->app->globals==s->globals&&s->frontend->prepared&&s->frontend->binding==s->binding&&s->frontend->kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    s->generation&&s->globals->generation==s->generation&&s->manager==&d->players&&s->manager_id&&s->manager_id==d->player_manager&&s->manager->id==s->manager_id&&
    s->manager->count==1&&s->player==s->manager->rows&&s->player->live&&s->player->local&&!s->player->initial_platform_player&&!s->player->started&&
    s->player->id==s->player_id&&s->player->controller==s->controller_id&&s->player->save==s->save_id&&s->player->join_visit==s->join_id&&
    s->player->hero_limit==2&&s->player->heroes[0].character_index==-1&&s->player->heroes[1].character_index==-1&&
    d->input.controller==s->controller&&d->input.gameplay==s->gameplay&&s->controller->id==s->controller_id&&!s->controller->logical_keyboard&&
    s->controller->native_seat==s->seat&&s->controller->attachment_generation==s->attachment&&
    s->gameplay->controller==s->controller_id&&s->gameplay->menu==s->controller;
}
bool marvel_product_worker_menu_controller_prepare(MarvelProductWorkerMenuControllerScope*s,const MarvelProductWorkerMenuControllerScopeOps*h,
 MarvelProductPostbootRootBinding*b,MarvelProductPostbootFrontend*f,uint64_t request_ticket,const MarvelSourcePlayer*p,const MarvelSourceControllerOwner*c,
 const MarvelSourceGameplayController*g,_Atomic(const char*)*active)
{
 if(!s||s->prepared||!h||!h->ctx||!h->owns_actual_process_binding||!b||!b->app||!b->app->globals||!b->app->globals->data||
    !f||!request_ticket||!p||!c||!g||!active||b->loader.main_thread!=SDL_ThreadID()||b->loader.thread||b->loader.worker||
    !c->id||!c->attachment_generation||c->native_seat>=4||!p->id||!p->save||!p->join_visit)return false;
 MarvelProductGlobalServices*gs=b->app->globals;
 *s=(MarvelProductWorkerMenuControllerScope){.ops=h,.binding=b,.frontend=f,.globals=gs,.manager=&gs->data->players,.player=p,.controller=c,.gameplay=g,
    .active_set=active,.generation=gs->generation,.manager_id=gs->data->player_manager,.player_id=p->id,.controller_id=c->id,
    .save_id=p->save,.join_id=p->join_visit,.attachment=c->attachment_generation,.request_ticket=request_ticket,.seat=c->native_seat,.prepared=true};
 if(!stable(s,false)){s->prepared=false;return false;}return true;
}
static bool source(const MarvelProductWorkerMenuControllerScope*s)
{
 if(!stable(s,true)||s->binding->loader.main_thread==SDL_ThreadID())return false;
 const MarvelProductPostbootLoader*l=&s->binding->loader;
 return l->ticket==s->request_ticket&&l->target==MARVEL_NY_NATIVE_MISSION_SELECT&&
    marvel_product_postboot_loader_owns_worker(l,l->ticket,l->worker)&&
    s->frontend->menu.reset_controller_live&&
    marvel_product_postboot_frontend_owns_menu_init(s->frontend,&s->frontend->menu);
}
bool marvel_product_worker_menu_controller_owns_getter(const MarvelProductWorkerMenuControllerScope*s)
{
 if(!source(s))return false;
 const MarvelProductMenuContext*m=&s->frontend->menu;
 if(m->reset_controller_player)return false;
 switch(m->reset_controller_phase){
 case MARVEL_MENU_RESET_GET_COUNT:return m->reset_controller_getters==0;
 case MARVEL_MENU_RESET_GET_CONTROLLER:return m->reset_controller_getters==1;
 case MARVEL_MENU_RESET_GET_ENUM:return m->reset_controller_getters==2;
 default:return false;
 }
}
bool marvel_product_worker_menu_controller_set_active(void*u,const MarvelSourcePlayer*p)
{
 MarvelProductWorkerMenuControllerScope*s=u;
 if(!source(s)||p!=s->player)return false;
 const MarvelProductMenuContext*m=&s->frontend->menu;
 if(m->reset_controller_phase!=MARVEL_MENU_RESET_SET_ACTIVE||m->reset_controller_getters!=3||
    m->reset_controller_player!=p||m->controller!=s->controller_id||m->button.controller!=s->controller_id)return false;
 /* Actual BaseController.set_ActiveSet #19883 literal source backing write.
    Same stable Controller; actual #13931 passes Menu. No input query. */
 atomic_store_explicit(s->active_set,"Menu",memory_order_relaxed);return true;
}
