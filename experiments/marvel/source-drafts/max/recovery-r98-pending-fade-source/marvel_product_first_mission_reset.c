#include "marvel_product_first_mission_reset.h"
static bool fail(MarvelProductFirstMissionReset*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductFirstMissionReset*r)
{
 return r&&r->prepared&&!r->failed&&r->process&&r->process->prepared&&
    r->process->rows.prepared&&!r->process->rows.failed&&r->process->rows.binding&&
    r->process->rows.runtime&&r->process->rows.runtime->outer&&r->process->rows.manager&&r->process->rows.player&&
    r->process->rows.runtime->outer->thread==SDL_ThreadID()&&
    marvel_product_native_title_input_owns_process_row(r->process->rows.title,r->process->rows.manager,r->process->rows.player);
}
static bool source_visit(const MarvelProductFirstMissionReset*r)
{
 if(!live(r)||!r->ticket||!r->visit||r->ticket==r->last_ticket)return false;
 const MarvelProductProcessPlayerRowsScope*s=&r->process->rows;
 const MarvelProductNativeOuterFrame*f=s->runtime->outer;
 return s->ticket==r->ticket&&r->visit>s->accepted_visit&&
    marvel_product_native_outer_owns_fixed((void*)f,r->visit,f->fixed_dt)&&
    marvel_product_postboot_loader_owns_first_mission_reset(&s->binding->loader,s->old_context,r->ticket,r->visit);
}
bool marvel_product_first_mission_reset_prepare(MarvelProductFirstMissionReset*r,MarvelProductProcessPlayerRoot*p)
{
 if(!r||r->prepared||!p||!p->prepared||!marvel_product_process_player_root_owns_accepted_persisted(p)||
    !p->rows.binding||p->rows.binding->loader.thread||p->rows.binding->loader.worker)return false;
 *r=(MarvelProductFirstMissionReset){.process=p,.prepared=true};return live(r)||fail(r);
}
bool marvel_product_first_mission_reset_owns_player_getter(const MarvelProductFirstMissionReset*r)
{return source_visit(r)&&(r->phase==1||r->phase==2);}
bool marvel_product_first_mission_reset_owns_packet(const MarvelProductFirstMissionReset*r,uint64_t manager,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient)
{
 if(!source_visit(r)||r->phase!=3||r->visit!=visit||packet!=2||payload||!reliable||recipient)return false;
 const MarvelProductGlobalServices*g=r->process->rows.title->canonical_globals;
 return g&&g->local&&g->local->network&&g->local->network->manager==manager;
}
bool marvel_product_first_mission_reset_visit(MarvelProductFirstMissionReset*r,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket)
{
 if(!live(r)||!old||r->phase||r->ticket||r->visit||r->last_ticket||target!=MARVEL_NY_NATIVE_MISSION_SELECT||
    old->kind!=MARVEL_NY_NATIVE_MAIN_MENU||old->actual_context!=r->process->rows.old_context||ticket!=r->process->rows.ticket)return false;
 MarvelProductProcessPlayerRowsScope*s=&r->process->rows;
 r->ticket=ticket;r->visit=s->runtime->outer->fixed;
 if(!source_visit(r)||!marvel_product_process_player_root_owns_accepted_persisted(r->process))return fail(r);
 MarvelProductGlobalServices*g=s->title->canonical_globals;
 MarvelProductLocalNetwork*n=g&&g->local?g->local->network:NULL;
 if(!g||!g->data||!n||!marvel_product_local_network_boot_ready(n)||s->manager!=&g->data->players||
    n->engine.data!=g->data->engine_source.data||n->engine.size!=g->data->engine_source.size)return fail(r);
 /* #20091 0x5c PlayerManager.Singleton, then #10327 0x0c
    independent Singleton getter before the existing Players enumeration.
    Original ResetReady does not enter _playermutex; same main source
    phase before a loader exists, no mutable row access from worker. */
 r->phase=1;if(!marvel_product_global_services_player_singleton(g))goto bad;
 r->phase=2;if(!marvel_product_global_services_player_singleton(g))goto bad;
 r->phase=0;
 if(s->manager->count!=1||s->manager->rows!=s->player||!s->player->source_net_info_assigned||s->player->source_net_info)goto bad;
 s->manager->rows[0].source_ready_context=(MarvelCookedBytes){0}; /* #10275 empty source string */
 /* #10327 0x43 EngineSettings.Singleton.HasOnlineMultiplayer; same
    retained typed source getter value read by native network ctor. */
 if(n->source_online){
    r->phase=3;
    if(!marvel_product_local_network_write(n,r->visit,2,NULL,true,NULL))goto bad;
    r->phase=0;
 }
 if(!source_visit(r))goto bad;
 r->last_ticket=ticket;r->ticket=r->visit=0;return true;
bad:r->phase=0;return fail(r);
}
