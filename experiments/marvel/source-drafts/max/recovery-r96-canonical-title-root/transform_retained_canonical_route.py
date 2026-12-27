#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert p.resolve()!=out.resolve();out.mkdir(parents=True,exist_ok=False)
h=(p/'marvel_product_retained_main_title_route.h').read_text()
c=(p/'marvel_product_retained_main_title_route.c').read_text()
key='bool marvel_product_retained_main_title_route_owns_save_visit';assert h.count(key)==1 and c.count(key)==1
h=h.replace(key,'''bool marvel_product_retained_main_title_route_owns_canonical(const MarvelProductRetainedMainTitleRoute*,
 const MarvelProductNativeTitleInput*,const MarvelSourceInputRegistry*,MarvelCanonicalTitleJoinPhase);
'''+key)
c=c.replace(key,'''bool marvel_product_retained_main_title_route_owns_canonical(const MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductNativeTitleInput*n,const MarvelSourceInputRegistry*i,MarvelCanonicalTitleJoinPhase phase)
{
 if(!same_root(r)||n!=r->title||!n->preparing_join||n->joined||n->joining||n->canonical_bound||
    n->canonical_globals!=r->binding->app->globals||n->canonical_visit!=n->visit||!n->canonical_visit||
    !n->canonical_old_id||!n->canonical_old_join||!n->canonical_save||r->save->first_title!=&r->save_first_ops)return false;
 const MarvelStage01ProductGlobalData*d=r->binding->app->globals->data;
 const MarvelProductNativeOuterFrame*f=r->runtime->outer;
 const MarvelProductMainBootOwner*m=r->binding->main;
 const MarvelSourceSaveGame*row=&d->save.save;
 if(i!=&d->input||i->shared_reset_bound||n->canonical_manager!=d->player_manager||n->canonical_save!=row->id||
    r->save->worker->system->player_rows[0]!=row||!r->save->worker->system->lock||
    !marvel_product_retained_main_input_owns_context_tick(r->binding,f,m,n->visit,f->fixed_dt)||
    m->flow->main_state!=MARVEL_MAIN_TITLE||m->menu.state!=MARVEL_MAIN_TITLE||m->menu.disable_input||
    m->flow->visit!=n->visit||n->main->last_tick!=n->visit||n->main->raw_scan!=n->scan||
    r->runtime->source_scan!=n->scan||r->runtime->last_input_fixed!=n->visit)return false;
 TmnxOriginalPadSample pad[4];MarvelFrontendTitlePress actual={0};
 for(unsigned k=0;k<4;k++)if(!tmnxOriginalPadRead(k,pad+k)||pad[k].scan_epoch!=n->scan||
     r->runtime->pads[k].scan_epoch!=n->scan)return false;
 if(!marvel_source_title_press_from_scan(pad,n->visit,&actual)||!same_press(&actual,&n->press)||
    r->messages->player_added3!=1||r->messages->title_player_added3||
    r->messages->last_added_visit!=n->canonical_old_join||!r->messages->last_added_initial)return false;
 bool before=phase==MARVEL_CANONICAL_TITLE_PRE_REMOVE;
 if(before){
    const MarvelSourcePlayer*old=n->starter->player;
    if(n->player_getter_visits||n->canonical_netinfo_pending||n->canonical_network||!old||
       d->players.count!=1||old!=d->players.rows||old->id!=n->canonical_old_id||
       old->join_visit!=n->canonical_old_join||!old->initial_platform_player||
       r->messages->player_removed5||!marvel_original_product_messages_can_remove_title_player(r->messages,old))return false;
 }else if(phase==MARVEL_CANONICAL_TITLE_BIND_ACTIONS){
    if(n->player_getter_visits!=2||n->player_getter_phase||!n->canonical_netinfo_pending||
       n->canonical_network!=n->main->router->network->manager||!n->starter->retired||n->starter->player||
       n->starter->retired_player_identity!=n->canonical_old_id||n->starter->remove_visit!=n->visit||
       d->players.count||i->controller||i->gameplay||r->messages->player_removed5!=1||
       r->messages->last_removed_visit!=n->canonical_old_join)return false;
 }else return false;
 if(SDL_LockMutex(r->save->worker->system->lock))return false;
 const bool ok=!row->accepted_eula&&!row->loaded&&!row->request_load&&!row->request_merge&&!row->request_delete&&
    (before?(row->used&&row->owner==n->canonical_old_id&&!row->save_disabled&&!row->request_save):
        (!row->used&&!row->owner&&row->save_disabled&&row->request_save));
 return SDL_UnlockMutex(r->save->worker->system->lock)==0&&ok;
}
'''+key)
for n,s,e in [('marvel_product_retained_main_title_route.c',c,'a1fb49fb18563aa8913a40c759cc2ba6d66bcf4ddac790990bb38b9e0625a14d'),('marvel_product_retained_main_title_route.h',h,'9ecfcaa39455da3c9db6158eefe87f4d59db037fbb3894437e70ba31dc7e1d59')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
