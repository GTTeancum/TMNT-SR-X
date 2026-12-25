#include "marvel_product_context_state.h"
#include "marvel_original_product_message_system.h"
#include "marvel_product_initial_save_owner.h"
#include <string.h>
#include <math.h>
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
 if(!live(m)||!q||(q->id!=0&&q->id!=9&&q->id!=14&&q->id!=25&&q->id!=29))return false;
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
  * Reached source 9/14/25/29 is the literal no-effect branch of same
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
    if(process){if(m->deliveries==UINT64_MAX||!m->ops->process_listener(m->ops->ctx,&l,q))goto end;++m->deliveries;}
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
