#include "marvel_product_context_state.h"
#include "marvel_original_product_message_system.h"
#include "marvel_product_initial_save_owner.h"
#include <string.h>
#include <math.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_prologue_tutorial01.h"
#endif
static bool fail(MarvelOriginalProductMessageSystem*m){if(m)m->failed=true;return false;}
static bool live(const MarvelOriginalProductMessageSystem*m)
{return m&&m->prepared&&!m->failed&&m->globals&&m->globals->prepared&&!m->globals->failed&&m->globals->generation==m->generation&&m->ops&&m->native_transport_lock&&
 m->ops->owns_application(m->ops->ctx,m->globals,m->generation);}
static bool same(const MarvelOriginalGlobalAudioLink*a,const MarvelOriginalGlobalAudioLink*b)
{return a&&b&&a->object&&a->object==b->object&&a->identity&&a->identity==b->identity&&a->id==b->id&&a->game_object==b->game_object;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool get_singleton(MarvelOriginalProductMessageSystem*m)
{
 if(!live(m))return false;
 if(m->constructed)return m->identity&&m->list_count<=MARVEL_PRODUCT_MESSAGE_ID_CAP&&m->link_count<=MARVEL_PRODUCT_MESSAGE_LINK_CAP;
 /* Original .ctor #13789 creates empty _links and _delayedMessages then
  * publishes _singleton. Actual caller proved source GetSingleton reached. */
 if(m->identity||m->list_count||m->link_count||m->delayed_count||!marvel_product_global_services_identity_begin(m->globals))return fail(m);
 bool ok=*m->globals->serial!=UINT64_MAX;
 if(ok)m->identity=++*m->globals->serial;
 if(!marvel_product_global_services_identity_end(m->globals))ok=false;
 if(!ok)return fail(m);m->constructed=true;return true;
}
bool marvel_original_product_messages_prepare(MarvelOriginalProductMessageSystem*m,MarvelProductGlobalServices*g,const MarvelOriginalProductMessageSystemOps*o)
{
 if(!m||m->prepared||!g||!g->prepared||g->constructed||g->constructor_live||!o||!o->owns_application||
 !o->owns_link_occurrence||!o->read_listener_state||!o->should_process_listener||!o->process_listener||
 !o->context_tail||!o->gameinfo_tail)return false;
 *m=(MarvelOriginalProductMessageSystem){.globals=g,.generation=g->generation,.ops=o,.prepared=true};
 m->native_transport_lock=SDL_CreateMutex();return live(m);
}
bool marvel_original_product_messages_bind_audio(MarvelOriginalProductMessageSystem*m,MarvelOriginalProductAudioApp*a,const MarvelStage01NativeBootRuntime*b)
{
 if(!live(m)||!m->globals->constructed||m->audio||m->boot||!a||!a->prepared||a->failed||a->globals!=m->globals||a->generation!=m->generation||
 !a->app||!b||a->app->boot!=b||!b->prepared||b->generation!=m->generation)return false;
 m->audio=a;m->boot=b;return true; /* no forced singleton construction */
}
static bool link_locked(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalAudioLink*l)
{
 if(!live(m)||!l||!l->object||!l->identity||l->id>=MARVEL_PRODUCT_MESSAGE_ID_CAP||m->link_count>=MARVEL_PRODUCT_MESSAGE_LINK_CAP||
 m->link_visits==UINT64_MAX||!get_singleton(m))return false;
 /* Original Link #13795 grows source list of lists to requested ID,
  * appends actual object including duplicates. Flat native storage
  * retains exact order per ID and exact logical list count. */
 if(m->list_count<=l->id)m->list_count=(size_t)l->id+1;
 m->links[m->link_count++]=*l;++m->link_visits;return true;
}
static bool link_authenticated(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalAudioLink*l)
{
 if(!live(m)||SDL_LockMutex(m->native_transport_lock))return false;
 bool ok=link_locked(m,l);if(SDL_UnlockMutex(m->native_transport_lock))ok=false;return ok;
}
bool marvel_original_product_messages_link(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalAudioLink*l)
{return live(m)&&l&&m->ops->owns_link_occurrence(m->ops->ctx,l,false)&&link_authenticated(m,l);}
bool marvel_original_product_messages_saving_hud0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*r)
{
 MarvelOriginalProductMessageSystem*m=u;
 if(!live(m)||!b||m->globals->overlays!=b||b->globals!=m->globals||!b->source_order||r!=b->rows+MARVEL_BOOT_OVERLAY_SAVE||
    !marvel_product_global_services_step_current(m->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||m->saves9!=2||
    m->saving_hud||m->players||m->link_count||!r->source_hud_identity||!r->source_hud_initialized||!r->source_hud_has_focus||
    r->source_hud_message0||r->initialized||!r->tree.live||r->tree.source_initialized)return false;
 MarvelOriginalGlobalAudioLink l={r,r->source_hud_identity,0,false};
 if(!link_authenticated(m,&l))return false;m->saving_hud=r;return true;
}
bool marvel_original_product_messages_owns_saving_hud0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*r)
{
 MarvelOriginalProductMessageSystem*m=u;if(!live(m)||!b||m->globals->overlays!=b||r!=b->rows+MARVEL_BOOT_OVERLAY_SAVE||
    r!=m->saving_hud||!r->source_hud_has_focus||!r->source_hud_initialized||!r->source_hud_message0)return false;
 MarvelOriginalGlobalAudioLink l={r,r->source_hud_identity,0,false};
 return marvel_original_product_messages_owns_link(m,&l,1);
}
bool marvel_original_product_messages_player_2_1(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourcePlayerManager*p,uint64_t id)
{
 MarvelOriginalProductMessageSystem*m=u;const MarvelStage01ProductGlobalData*d=m?m->globals->data:NULL;
 if(!live(m)||!d||!r||r!=d->player_saves||r->globals!=m->globals||p!=&d->players||id!=d->player_manager||
   !r->initializing||r->registered||!r->source_manager_base_initialized||!r->source_manager_has_focus||r->source_manager_messages||
   !d->players_constructed||!marvel_source_players_owns_constructor(p,id,true)||!m->saving_hud||m->players||m->link_count!=1)return false;
 MarvelOriginalGlobalAudioLink a={p,id,2,false},b={p,id,1,false};
 if(!link_authenticated(m,&a)||!link_authenticated(m,&b))return false;m->players=p;m->players_identity=id;return true;
}
bool marvel_original_product_messages_owns_player_2_1(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourcePlayerManager*p,uint64_t id)
{
 MarvelOriginalProductMessageSystem*m=u;const MarvelStage01ProductGlobalData*d=m?m->globals->data:NULL;
 if(!live(m)||!d||!r||r!=d->player_saves||p!=&d->players||p!=m->players||id!=m->players_identity||
    !r->source_manager_base_initialized||!r->source_manager_has_focus||!r->source_manager_messages)return false;
 MarvelOriginalGlobalAudioLink a={p,id,2,false},b={p,id,1,false};
 return marvel_original_product_messages_owns_link(m,&a,1)&&marvel_original_product_messages_owns_link(m,&b,1);
}
bool marvel_original_product_messages_unlink(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalAudioLink*l)
{
 if(!live(m)||!l||!l->object||!l->identity||l->id>=MARVEL_PRODUCT_MESSAGE_ID_CAP||m->unlink_visits==UINT64_MAX||
 !m->ops->owns_link_occurrence(m->ops->ctx,l,true)||SDL_LockMutex(m->native_transport_lock))return false;
 if(!get_singleton(m)){SDL_UnlockMutex(m->native_transport_lock);return false;}
 /* Original Unlink #13796 loops List.Remove until false: removes every
  * same actual recipient at this source ID, including duplicate Links. */
 for(size_t i=0;i<m->link_count;){if(same(m->links+i,l)){memmove(m->links+i,m->links+i+1,(m->link_count-i-1)*sizeof *m->links);--m->link_count;}else ++i;}
 ++m->unlink_visits;return !SDL_UnlockMutex(m->native_transport_lock);
}
bool marvel_original_product_messages_unlink_all(MarvelOriginalProductMessageSystem*m,const void*object,uint64_t identity,bool game_object,
 void*u,bool(*owns)(void*,const void*,uint64_t))
{
 if(!live(m)||!object||!identity||!owns||!owns(u,object,identity)||SDL_LockMutex(m->native_transport_lock))return false;
 bool ok=get_singleton(m)&&m->list_count<=MARVEL_PRODUCT_MESSAGE_ID_CAP&&UINT64_MAX-m->unlink_visits>=m->list_count;
 /* Source reference equality must not match a stale native incarnation.
  * Authenticate all existing rows for this exact physical object before
  * removing. Original channel iteration uses current list count. */
 for(size_t i=0;ok&&i<m->link_count;i++)if(m->links[i].object==object&&
    (m->links[i].identity!=identity||m->links[i].game_object!=game_object||m->links[i].id>=m->list_count))ok=false;
 for(size_t id=0;ok&&id<m->list_count;id++){
    MarvelOriginalGlobalAudioLink l={object,identity,(unsigned)id,game_object};
    for(size_t i=0;i<m->link_count;){
       if(same(m->links+i,&l)){memmove(m->links+i,m->links+i+1,(m->link_count-i-1)*sizeof *m->links);--m->link_count;}
       else ++i;
    }
    ++m->unlink_visits; /* one genuine source Unlink per existing channel */
 }
 return SDL_UnlockMutex(m->native_transport_lock)==0&&ok;
}
bool marvel_original_product_messages_owns_link(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalAudioLink*l,size_t n)
{
 if(!live(m)||!m->constructed||!l||!l->object||!l->identity||l->id>=MARVEL_PRODUCT_MESSAGE_ID_CAP)return false;
 if(SDL_LockMutex(m->native_transport_lock))return false;
 size_t found=0;for(size_t i=0;i<m->link_count;i++)if(same(m->links+i,l))++found;
 return !SDL_UnlockMutex(m->native_transport_lock)&&found==n;
}
static size_t count(const MarvelOriginalProductMessageSystem*m,unsigned id)
{size_t n=0;for(size_t i=0;i<m->link_count;i++)if(m->links[i].id==id)++n;return n;}
static bool nth(const MarvelOriginalProductMessageSystem*m,unsigned id,size_t index,MarvelOriginalGlobalAudioLink*out)
{for(size_t i=0;i<m->link_count;i++)if(m->links[i].id==id){if(!index){*out=m->links[i];return true;}--index;}return false;}
bool marvel_original_product_messages_achievement_ctor(const MarvelOriginalProductMessageSystem*m,uint64_t*id,SDL_mutex**lock)
{
 if(!live(m)||!id||!lock||!m->achievement_identity||!m->achievement_ctor_lock||!m->achievement_ctor_can_unlock)return false;
 *id=m->achievement_identity;*lock=m->achievement_ctor_lock;return true;
}
bool marvel_original_product_messages_owns_achievement_ctor(void*u,uint64_t id,SDL_mutex*lock)
{
 MarvelOriginalProductMessageSystem*m=u;uint64_t actual=0;SDL_mutex*l=NULL;
 return marvel_original_product_messages_achievement_ctor(m,&actual,&l)&&actual==id&&l==lock;
}
bool marvel_original_product_messages_bind_achievement(MarvelOriginalProductMessageSystem*m,MarvelProductAchievementOwner*a)
{
 if(!live(m)||!m->globals->constructed||m->achievement_owner||!a||!a->prepared||a->failed||a->globals!=m->globals||a->epoch!=m->generation||
    !marvel_original_product_messages_owns_achievement_ctor(m,a->manager,a->lock)||!a->can_unlock||a->count||a->ready)return false;
 m->achievement_owner=a;return true;
}
/* Reached original StartInit Loc setter before native BootRuntime prepare.
 * Same actual ContextManager.Init source owner, no registered/queued context;
 * the original source Message0 still reaches SavingHUD/derived MultiDash and
 * the already-constructed source AchievementManager literal no-effect path. */
static bool actual_start_prefix_language(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q){
 if(!live(m)||!q||q->id!=0||q->origin!=MARVEL_SOURCE_MSG_LANGUAGE||m->boot||m->audio||
    !m->globals->initialize_context_prefix_complete||m->globals->start_prefix_complete||
    !marvel_product_global_services_step_current(m->globals,MARVEL_GLOBAL_LOC_INIT)||!m->globals->overlays||!m->globals->overlays->context_initialized||!m->globals->overlays->dlc_initialized)return false;
 const MarvelProductContextState*c=m->globals->overlays->source_context_state;MarvelProductContextSnapshot s={0};
 const MarvelStage01NativeBootRuntime*b=c?c->boot:NULL;
 return c&&b&&c->globals==m->globals&&c->manager==m->globals->overlays->manager&&marvel_product_context_state_read(c,&s)&&s.generation==m->generation&&s.loading_state==0&&!s.context&&!s.worker_alive&&!s.handed_off&&
    !b->prepared&&!b->manager.current&&!b->manager.worker&&!b->manager.request_pending&&!b->registry.current&&b->global.initializing&&!b->global.start_returned&&!b->global.initial_request_reached;
}
static bool achievement_tail(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 if(!live(m)||!q)return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(q->id==15||q->id==16){if(!marvel_original_product_messages_owns_room_cinematic(m,q))return false;}
 else
#endif
 if(q->id!=0&&q->id!=3&&q->id!=5&&q->id!=9&&q->id!=14&&q->id!=25&&q->id!=29&&q->id!=39)return false;
 if(!m->achievement_identity){
    /* Original getter #12766 actually constructs AchievementManager
     * #12760 -> base #12795: empty achievementList, threadLock,
     * CanUnlockAchievements=true, before publishing the singleton. */
    if(m->globals->constructed||q->origin!=MARVEL_SOURCE_MSG_INITIAL_SAVE||m->achievement_ctor_lock||
       !marvel_product_global_services_identity_begin(m->globals))return false;
    bool ok=*m->globals->serial!=UINT64_MAX;
    if(ok)m->achievement_ctor_lock=SDL_CreateMutex();
    if(ok&&m->achievement_ctor_lock){m->achievement_identity=++*m->globals->serial;m->achievement_ctor_can_unlock=true;}else ok=false;
    if(!marvel_product_global_services_identity_end(m->globals))ok=false;
    if(!ok)return false;
 }
 if(m->globals->constructed&&!actual_start_prefix_language(m,q)){
    const MarvelProductAchievementOwner*a=m->achievement_owner;
    if(!a||!a->prepared||a->failed||a->manager!=m->achievement_identity||a->lock!=m->achievement_ctor_lock||a->globals!=m->globals)return false;
 }
 /* Actual source ProcessMessage #12783 handles only stat-update 19.
  * Reached source 3/9/14/25/29 is the literal no-effect branch of same
  * real retained initially-empty/later initialized AchievementManager. */
 return m->achievement_identity&&m->achievement_ctor_lock&&(!actual_start_prefix_language(m,q)||(m->achievement_ctor_can_unlock&&!m->achievement_owner));
}
static bool send_locked(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 if(!live(m)||!q||q->id>=MARVEL_PRODUCT_MESSAGE_ID_CAP||m->send_depth>=16||m->sends==UINT64_MAX||!get_singleton(m))return false;
 ++m->send_depth;++m->sends;bool ok=false;
 /* Exact original MessageSystem.SendMessage #13792 reverse current
  * per-ID list. Source may unlink during callback, re-read current list
  * per iteration, fail closed if an invalid managed index would occur. */
 for(size_t i=count(m,q->id);i-->0;){
    MarvelOriginalGlobalAudioLink l;bool focus=false,disposed=false,process=false;
    if(!nth(m,q->id,i,&l))goto end;
    if(q->id==0&&q->origin==MARVEL_SOURCE_MSG_LANGUAGE&&m->language0==0&&
       marvel_product_global_services_step_current(m->globals,MARVEL_GLOBAL_LOC_INIT)&&l.object==m->saving_hud){
        /* Authored original GameHUD #13283 -> OnLanguageChanged #13297.
         * Actual fresh SavingHUD is plain GameHUD; source ctor/Init and
         * Reset do not create ButtonDisplay. No frame rendered yet.
         * That original virtual observes its CLR null ButtonDisplay and
         * returns. Do not suppress nonnull or later source layout actions. */
        const MarvelBootOverlayTree*r=m->saving_hud;
        if(l.game_object||l.identity!=r->source_hud_identity||!r->source_hud_initialized||!r->source_hud_message0||
           !r->source_hud_menu_reset||!r->initialized||r->reset_visits!=1||
           !r->tree.source_initialized||(m->boot?(m->boot->registry.current||m->boot->manager.current):!actual_start_prefix_language(m,q)))goto end;
        if(r->source_hud_has_focus){++m->saving_hud_language_visits;++m->deliveries;}
        continue;
    }
    if(!m->ops->read_listener_state(m->ops->ctx,&l,&focus,&disposed))goto end;
    if(!focus||(l.game_object&&disposed))continue;
    if(!m->ops->should_process_listener(m->ops->ctx,&l,q,&process))goto end;
    if(process){
       if(m->deliveries==UINT64_MAX)goto end;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
       if(q->origin==MARVEL_SOURCE_MSG_ROOM_CINEMATIC){
          if(m->room_cinematic_receiver||!marvel_original_product_messages_owns_room_cinematic(m,q))goto end;
          m->room_cinematic_receiver=&l;
          const bool delivered=m->ops->process_listener(m->ops->ctx,&l,q);
          m->room_cinematic_receiver=NULL;
          if(!delivered)goto end;
       }else
#endif
       if(!m->ops->process_listener(m->ops->ctx,&l,q))goto end;
       ++m->deliveries;
    }
 }
 bool present=false;
 if(!m->ops->context_tail(m->ops->ctx,q,&present))goto end;
 if(present)++m->context_tail_visits;
 present=false;if(!m->ops->gameinfo_tail(m->ops->ctx,q,&present))goto end;
 if(present)++m->gameinfo_tail_visits;
 if(!achievement_tail(m,q))goto end;
 ++m->achievement_tail_visits;
 ok=true; /* these exact source Sends have both network flags false */
end:
 --m->send_depth;return ok||fail(m);
}
static bool send(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 if(!live(m)||SDL_LockMutex(m->native_transport_lock))return false;
 bool ok=send_locked(m,q);if(SDL_UnlockMutex(m->native_transport_lock))ok=false;return ok;
}
bool marvel_original_product_messages_initial_save_done9(void*u,const MarvelProductInitialSaveOwner*o,uint64_t id)
{
 MarvelOriginalProductMessageSystem*m=u;
 if(!live(m)||!o||!id||!marvel_product_global_services_ctor_current(m->globals,MARVEL_CTOR_BLOCK_SAVE_LOAD)||
    o->globals!=m->globals||!marvel_product_initial_save_owns_done9(o,id)||m->saves9>=2)return false;
 MarvelOriginalGlobalMessage q={9,MARVEL_SOURCE_MSG_INITIAL_SAVE,o,id,NULL};
 if(!send(m,&q))return false;++m->saves9;return true;
}
bool marvel_original_product_messages_player_save_done9(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourceSaveGame*s)
{
 MarvelOriginalProductMessageSystem*m=u;
 if(!live(m)||!r||r->globals!=m->globals||!s||!s->id||m->player_saves9>=4||!marvel_product_player_saves_owns_load(r,s))return false;
 MarvelOriginalGlobalMessage q={9,MARVEL_SOURCE_MSG_PLAYER_SAVE,r,s->id,NULL};
 if(!send(m,&q))return false;++m->player_saves9;return true;
}
bool marvel_original_product_messages_boot_done14(void*u)
{
 MarvelOriginalProductMessageSystem*m=u;const MarvelStage01NativeBootRuntime*b=m?m->boot:NULL;
 if(!live(m)||!b||!b->prepared||b->handed_off||!b->manager.ticking||!b->manager.just_done_loading||
    b->manager.loading_state!=4||b->manager.worker||b->manager.request_pending||!b->manager.current||m->done14>=3||
    !marvel_stage01_native_boot_registry_owns_loaded((void*)&b->registry,b->manager.current_kind,b->manager.current,b->manager.entered_ticket))return false;
 MarvelOriginalGlobalMessage q={14,MARVEL_SOURCE_MSG_BOOT_DONE,b,b->manager.current,NULL};
 if(!send(m,&q))return false;++m->done14;return true;
}
bool marvel_original_product_messages_language_changed0(void*u)
{
 MarvelOriginalProductMessageSystem*m=u;MarvelProductFrontendContentOwner*f=m&&m->globals?m->globals->frontend:NULL;
 int selected=-1;uint64_t serial=0;
 if(!live(m)||!f||!f->prepared||f->failed||f->generation!=m->generation||
    !marvel_original_loc_notification_current(&f->loc,&f->loc_ops,&selected,&serial)||serial!=m->last_language_selection+1)return false;
 if(!f->loc_ready){
    if(!marvel_product_global_services_step_current(m->globals,MARVEL_GLOBAL_LOC_INIT)||m->language0||serial!=1||
       !m->saving_hud||!m->players||m->link_count!=3)return false;
 }else if(!f->ops->owns_actual_language_change(f->ops->ctx,selected))return false;
 /* Source setter publishes selected language and actual Japanese mode
  * before original SendMessage(null,0,null,false,false). */
 MarvelOriginalGlobalMessage q={0,MARVEL_SOURCE_MSG_LANGUAGE,&f->loc,serial,NULL};
 if(!send(m,&q))return false;
 m->last_language_selection=serial;++m->language0;return true;
}
bool marvel_original_title_notice_history_valid(uint64_t added,uint64_t removed,uint64_t title_added,uint64_t last_added,uint64_t last_removed,bool last_initial){
 /* Scope is actual one local title PlayerInfo; initial platform fallback
  * may occur once or not at all. Every later Add must follow real Remove
  * of the immediately preceding live row (not same frozen identity). */
 if(title_added>added||added-title_added>1||removed>added||added-removed>1)return false;
 if(!added)return !removed&&!title_added&&!last_added&&!last_removed&&!last_initial;
 if(!last_added||last_initial!=(title_added==0))return false;
 if(!removed){if(last_removed)return false;}
 else if(!last_removed)return false;
 return added==removed?last_added==last_removed:last_added>last_removed;
}
static bool history(const MarvelOriginalProductMessageSystem*m){
 if(!m||!marvel_original_title_notice_history_valid(m->player_added3,m->player_removed5,m->title_player_added3,m->last_added_visit,m->last_removed_visit,m->last_added_initial))return false;
 if(!m->player_added3)return !m->last_added_player&&!m->last_added_controller&&!m->last_added_save;
 return m->last_added_player&&m->last_added_controller&&m->last_added_save;
}
static bool prior_player(const MarvelOriginalProductMessageSystem*m,const MarvelSourcePlayer*p){
 return history(m)&&p&&m->player_added3-m->player_removed5==1&&p->join_visit==m->last_added_visit&&
 p->id==m->last_added_player&&p->controller==m->last_added_controller&&p->save==m->last_added_save&&p->initial_platform_player==m->last_added_initial;
}
static bool successor(const MarvelOriginalProductMessageSystem*m,const MarvelSourcePlayer*p){
 return history(m)&&p&&!p->initial_platform_player&&m->player_added3==m->player_removed5&&m->player_added3<UINT64_MAX&&
 m->title_player_added3<UINT64_MAX&&p->join_visit>m->last_added_visit&&p->id!=m->last_added_player&&p->controller!=m->last_added_controller;
}
static void added(MarvelOriginalProductMessageSystem*m,const MarvelSourcePlayer*p,bool title){
 m->last_added_visit=p->join_visit;m->last_added_player=p->id;m->last_added_controller=p->controller;m->last_added_save=p->save;m->last_added_initial=p->initial_platform_player;
 ++m->player_added3;if(title)++m->title_player_added3;
}
/* This is the original current MainMenu title source, not merely an
 * actual native pad or a visible title screenshot. The real title leaf
 * separately proves its precise in-flight RemovePlayer/AddPlayer and
 * actual unselected PlayerInfo, under original list mutation authority. */
static bool title_source(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q){
 MarvelStage01ProductGlobalData*d=m&&m->globals?m->globals->data:NULL;
 const MarvelSourcePlayer*p=q?q->player_info:NULL;
 const MarvelStage01ProductApplicationOwner*app=m&&m->audio?m->audio->app:NULL;
 const MarvelFrontendFlow*f=app&&app->source?app->source->actual_main_flow:NULL;
 if(!live(m)||!q||!d||!p||!app||!app->boot_prepared||!m->boot||!m->boot->prepared||
    app->boot!=m->boot||!f||f->failed||f->main_state!=MARVEL_MAIN_TITLE||!f->current.actual_context||
    !d->players_ready||m->players!=&d->players||m->players_identity!=d->player_manager||
    !marvel_source_players_owns_constructor(&d->players,d->player_manager,false)||d->players.count!=1||
    p!=d->players.rows||p!=marvel_source_player(&d->players,p->id)||q->actual_origin!=m->players||
    q->origin_identity!=p->join_visit||!p->join_visit||!p->local||!p->live||p->started||p->player_id||
    !p->controller||!p->save||p->hero_limit!=MARVEL_SOURCE_HERO_LIMIT)return false;
 for(unsigned i=0;i<p->hero_limit;i++)if(!p->heroes[i].id||p->heroes[i].owner!=p->id||p->heroes[i].character_index!=-1)return false;
 if(!app->handed_off){
    const MarvelStage01NativeBootContextInfo*c=m->boot->registry.current;
    if(!c||c->kind!=MARVEL_BOOT_MAIN||c->id!=f->current.actual_context||
       c->id!=m->boot->manager.current||m->boot->manager.worker||m->boot->manager.request_pending||
       !marvel_stage01_native_boot_registry_owns_loaded((void*)&m->boot->registry,c->kind,c->id,c->ticket))return false;
 }else{
    const MarvelNYNativeContextOwner*c=app->contexts;MarvelNYNativeCurrentContext actual={0};
    if(!c||!c->live||!c->ops||!c->ops->read_active||!c->ops->read_active(c->ops->ctx,&actual)||
       actual.kind!=MARVEL_NY_NATIVE_MAIN_MENU||actual.actual_context!=f->current.actual_context||
       c->current.kind!=actual.kind||c->current.actual_context!=actual.actual_context)return false;
 }
 return true;
}
bool marvel_original_product_messages_owns_title_player_notice(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q){
 if(!title_source(m,q)||!history(m)||(m->title_notice_inflight&&m->title_notice_inflight!=q))return false;
 const MarvelSourcePlayer*p=q->player_info;const MarvelStage01ProductGlobalData*d=m->globals->data;
 if(q->id==5&&q->origin==MARVEL_SOURCE_MSG_PLAYER_REMOVED)
    return prior_player(m,p)&&m->player_removed5<UINT64_MAX&&
       m->ops->owns_actual_title_player_removed5&&m->ops->owns_actual_title_player_removed5(m->ops->ctx,p);
 if(q->id==3&&q->origin==MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED)
    return successor(m,p)&&p->join_visit==d->players.last_join&&
       m->ops->owns_actual_title_player_added3&&m->ops->owns_actual_title_player_added3(m->ops->ctx,p);
 return false;
}
bool marvel_original_product_messages_can_remove_title_player(MarvelOriginalProductMessageSystem*m,const MarvelSourcePlayer*p){
 /* Read capability at actual TitleInput repeat precursor, before its
  * reached RemovePlayer begins. Separate callback still strictly authenticates
  * the in-flight source raw press and real source list for each dispatch. */
 if(!live(m)||!p||SDL_LockMutex(m->native_transport_lock))return false;
 MarvelOriginalGlobalMessage q={.id=5,.origin=MARVEL_SOURCE_MSG_PLAYER_REMOVED,.actual_origin=m->players,.origin_identity=p->join_visit,.player_info=p};
 bool ok=!m->title_notice_inflight&&title_source(m,&q)&&prior_player(m,p)&&
    m->ops->owns_actual_title_player_removed5&&m->ops->owns_actual_title_player_added3;
 return SDL_UnlockMutex(m->native_transport_lock)==0&&ok;
}
static bool title_send(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q,bool add){
 if(!live(m)||!q||SDL_LockMutex(m->native_transport_lock))return false;
 bool ok=false;
 if(!m->title_notice_inflight&&marvel_original_product_messages_owns_title_player_notice(m,q)){
  /* Prevent same-row recursive resend while real source listeners/tails
   * run. Actual tails requalify the exact SAME pending typed message. */
  m->title_notice_inflight=q;
  ok=send_locked(m,q);
  m->title_notice_inflight=NULL;
  if(ok){if(add)added(m,q->player_info,true);else{m->last_removed_visit=q->player_info->join_visit;++m->player_removed5;}}
 }
 return SDL_UnlockMutex(m->native_transport_lock)==0&&ok;
}
bool marvel_original_product_messages_player_removed5(void*u,const MarvelSourcePlayer*p){
 MarvelOriginalProductMessageSystem*m=u;
 MarvelOriginalGlobalMessage q={.id=5,.origin=MARVEL_SOURCE_MSG_PLAYER_REMOVED,.actual_origin=m?m->players:NULL,
    .origin_identity=p?p->join_visit:0,.player_info=p};
 return title_send(m,&q,false);
}
bool marvel_original_product_messages_player_added3(void*u,const MarvelSourcePlayer*p)
{
 MarvelOriginalProductMessageSystem*m=u;MarvelStage01ProductGlobalData*d=m&&m->globals?m->globals->data:NULL;
 if(m&&p&&m->ops&&m->ops->owns_actual_title_player_added3&&m->ops->owns_actual_title_player_added3(m->ops->ctx,p)){
    MarvelOriginalGlobalMessage q={.id=3,.origin=MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED,.actual_origin=m->players,
      .origin_identity=p->join_visit,.player_info=p};
    return title_send(m,&q,true);
 }
 /* Original PlayerManager.AddPlayer #10310: real controller Reset and
  * input-type setter, actual ready/MarkSaveUsed, PlayerInfo.Reset, then
  * list append at IL020b; IL0239 SendMessage(null,3,
  * new PlayerMessageExtraInfo(actual PlayerInfo),false,false). The
  * native initial fallback owner proves that in-flight source occurrence,
  * not a fake title press/roster or arbitrary existing participant. */
 if(!live(m)||!d||!p||!m->boot||!m->boot->prepared||m->boot->handed_off||
    !m->boot->global.start_returned||!m->boot->global.initial_request_reached||
    !d->players_ready||m->players!=&d->players||m->players_identity!=d->player_manager||
    !marvel_source_players_owns_constructor(&d->players,d->player_manager,false)||
    d->players.count!=1||p!=d->players.rows||p!=marvel_source_player(&d->players,p->id)||
    !p->local||!p->live||p->started||p->player_id||!p->controller||!p->save||
    p->join_visit!=d->players.last_join||!p->join_visit||p->join_visit<=m->last_added_visit||m->player_added3||!p->initial_platform_player||!history(m)||
    p->hero_limit!=MARVEL_SOURCE_HERO_LIMIT||!m->ops->owns_actual_player_added3||
    !m->ops->owns_actual_player_added3(m->ops->ctx,p))return false;
 for(unsigned i=0;i<p->hero_limit;++i)if(!p->heroes[i].id||p->heroes[i].owner!=p->id||p->heroes[i].character_index!=-1)return false;
 MarvelOriginalGlobalMessage q={.id=3,.origin=MARVEL_SOURCE_MSG_PLAYER_ADDED,.actual_origin=m->players,
    .origin_identity=p->join_visit,.player_info=p};
 if(SDL_LockMutex(m->native_transport_lock))return false;
 bool ok=!m->title_notice_inflight&&history(m)&&!m->player_added3;
 if(ok){m->title_notice_inflight=&q;ok=send_locked(m,&q);m->title_notice_inflight=NULL;if(ok)added(m,p,false);}
 return SDL_UnlockMutex(m->native_transport_lock)==0&&ok;
}
bool marvel_original_product_messages_audio(void*u,const MarvelOriginalAudioSourceMessage*a)
{
 MarvelOriginalProductMessageSystem*m=u;MarvelOriginalProductAudio*p=m&&m->audio?m->audio->audio:NULL;
 if(!live(m)||!m->boot||!p||!p->activated||p->failed||p->generation!=m->generation||
    !p->frontend.pending_live||!a||a->source_event_ordinal>=atomic_load_explicit(&p->manager.published_events,memory_order_acquire))return false;
 const MarvelOriginalAudioSourceInstance*x=p->instances+a->source_event_ordinal;
 if(x->ordinal!=a->source_event_ordinal||!x->game_sound_instance||!x->parse_info_complete||!eq(x->source_name,a->sound)||!eq(p->frontend.pending,a->sound))return false;
 if(a->id==25){if(p->message_pending||x->onplay_pending)return false;}
 else if(a->id==29){if(!p->message_pending||p->pending_source_ordinal!=x->ordinal||!x->onplay_pending||
    !a->loc.size||!eq(x->source_bubble_loc,a->loc)||!eq(x->source_character_name,a->character)||a->original_duration!=x->duration)return false;}
 else return false;
 MarvelOriginalGlobalMessage q={a->id,MARVEL_SOURCE_MSG_AUDIO,p,p->identity,a};
 if(!send(m,&q))return false;
 if(a->id==25)++m->source_audio25;else ++m->source_audio29;
 return true;
}


/* Game.exe #110: source null sender, message ID39, distinct actual
   PlayerMessageExtraInfo ctor #211 with PlayerInfo owner, both flags false.
   No direct HUD callback shortcut: actual linked reverse visitation and
   Context/GameInfo/Achievement original tails use send_locked. */
bool marvel_original_product_messages_owns_hero_energy39(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 const MarvelSourcePlayer*p=q?q->player_info:NULL;
 return live(m)&&q&&m->energy39_inflight==q&&q->id==39&&q->origin==MARVEL_SOURCE_MSG_HERO_ENERGY39&&
    p&&q->actual_origin==p&&q->origin_identity==p->id&&!q->audio&&p->live&&p->local&&
    m->players&&m->players==&m->globals->data->players&&m->players_identity==m->players->id&&
    marvel_source_player((MarvelSourcePlayerManager*)m->players,p->id)==p&&
    m->ops->owns_actual_hero_energy39&&m->ops->owns_actual_hero_energy39(m->ops->ctx,p);
}
bool marvel_original_product_messages_hero_energy39(void*u,const MarvelSourcePlayer*p)
{
 MarvelOriginalProductMessageSystem*m=u;
 if(!live(m)||!p||!m->ops->owns_actual_hero_energy39||
    !m->ops->owns_actual_hero_energy39(m->ops->ctx,p)||SDL_LockMutex(m->native_transport_lock))return false;
 const MarvelOriginalGlobalMessage q={.id=39,.origin=MARVEL_SOURCE_MSG_HERO_ENERGY39,.actual_origin=p,.origin_identity=p->id,.player_info=p};
 bool ok=!m->energy39_inflight&&m->energy39_visits!=UINT64_MAX;
 if(ok){m->energy39_inflight=&q;ok=marvel_original_product_messages_owns_hero_energy39(m,&q)&&send_locked(m,&q);
    m->energy39_inflight=NULL;if(ok)++m->energy39_visits;}
 return !SDL_UnlockMutex(m->native_transport_lock)&&ok;
}

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Original #18804/#18806 actual MessageSystem.SendMessage source
   receiver order and tails, no scene-local stock aliases. */
bool marvel_original_product_messages_owns_room_cinematic(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 const MarvelPrologueTutorial01*t=q?q->actual_origin:NULL;
 return live(m)&&q&&m->room_cinematic_inflight==q&&t&&q->origin==MARVEL_SOURCE_MSG_ROOM_CINEMATIC&&
    !q->audio&&!q->player_info&&m->ops->owns_actual_room_cinematic&&
    m->ops->owns_actual_room_cinematic(m->ops->ctx,t,q->id,q->origin_identity)&&
    marvel_prologue_tutorial01_owns_message(t,q->id,(SceneObject*)q->room_cinematic_sender,q->room_cinematic_has_int,q->room_cinematic_int,q->origin_identity);
}
bool marvel_original_product_messages_owns_room_delivery(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q,const MarvelOriginalGlobalAudioLink*l)
{
 return q&&l&&l->object&&l->identity&&l->id==q->id&&m&&m->room_cinematic_receiver==l&&
   marvel_original_product_messages_owns_room_cinematic(m,q);
}
bool marvel_original_product_messages_room_cinematic(MarvelOriginalProductMessageSystem*m,const MarvelPrologueTutorial01*t,unsigned id,SceneObject*sender,bool has,int32_t value)
{
 if(!live(m)||!t||!m->ops->owns_actual_room_cinematic||!m->ops->owns_actual_room_cinematic(m->ops->ctx,t,id,t->message_occurrence)||
    !marvel_prologue_tutorial01_owns_message(t,id,sender,has,value,t->message_occurrence)||SDL_LockMutex(m->native_transport_lock))return false;
 const MarvelOriginalGlobalMessage q={.id=id,.origin=MARVEL_SOURCE_MSG_ROOM_CINEMATIC,.actual_origin=t,.origin_identity=t->message_occurrence,
   .room_cinematic_sender=sender,.room_cinematic_has_int=has,.room_cinematic_int=value};
 bool ok=!m->room_cinematic_inflight&&m->room_cinematic_visits!=UINT64_MAX;
 if(ok){m->room_cinematic_inflight=&q;ok=marvel_original_product_messages_owns_room_cinematic(m,&q)&&send_locked(m,&q);
    m->room_cinematic_inflight=NULL;if(ok)++m->room_cinematic_visits;}
 return !SDL_UnlockMutex(m->native_transport_lock)&&ok;
}
#endif
