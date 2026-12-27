#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_boot_context_tail_owner.h').read_text()
c=(p/'marvel_product_boot_context_tail_owner.c').read_text()
def R(s,a,z):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,z)
h=R(h,'} MarvelProductBootContextTailOps;','    bool (*owns_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);\n} MarvelProductBootContextTailOps;')
h=R(h,'} MarvelProductBootContextTailOwner;','    uint64_t process_ready_online_fixed;\n    bool process_ready_online;\n} MarvelProductBootContextTailOwner;')
h=R(h,'bool marvel_product_boot_context_tail_owns_player_getter','bool marvel_product_boot_context_tail_player_tick_process(MarvelProductBootContextTailOwner*,uint64_t outer,uint64_t fixed,float);\nbool marvel_product_boot_context_tail_owns_player_getter')
a=c.index('static bool actual_players(');z=c.index('bool marvel_product_boot_context_tail_before_load',a)
new='''static bool actual_player_rows(MarvelProductBootContextTailOwner*t)
{
 MarvelStage01ProductGlobalData*g=t->app->globals->data;
 if(!g->players_constructed||!g->player_manager||
    !marvel_source_players_owns_constructor(&g->players,g->player_manager,false)||g->players.class_empty_only||g->players.count>MARVEL_SOURCE_MAX_PLAYERS)return false;
 for(size_t i=0;i<g->players.count;++i){const MarvelSourcePlayer*p=g->players.rows+i;
    if(!p->local||!p->live||!t->source->owns_actual_local_player||
       !t->source->owns_actual_local_player(t->source->ctx,&g->players,p))return false;}
 if(t->players&&t->players!=&g->players)return false;
 t->players=&g->players;return true;
}
static bool actual_players(MarvelProductBootContextTailOwner*t)
{
 MarvelStage01ProductGlobalData*g=t->app->globals->data;
 if(t->player_getter_live||!g->players_constructed||!g->player_manager)return false;
 t->player_getter_live=true;
 bool ok=marvel_product_global_services_player_singleton(t->app->globals);
 t->player_getter_live=false;
 return ok&&actual_player_rows(t);
}
'''
c=c[:a]+new+c[z:]
a=c.index('bool marvel_product_boot_context_tail_player_tick(');z=c.index('bool marvel_product_boot_context_tail_owns_player_getter',a)
old=c[a:z];start=old.index(' /* Exact source PlayerManager.Tick');pre=old[:start];body=old[start:]
body=R(body,' t->players->source_requested_save=false;','')
body=R(body,'    bool ok=true;\n    for(size_t i=0;i<t->players->count;++i){','''    /* #10335 IL002d: independent true PlayerManager.Singleton
       after the actual ContextNameStripped source getter. */
    bool ok=!process||actual_players(t);
    for(size_t i=0;ok&&i<t->players->count;++i){''')
body=R(body,' t->last_ready_fixed=fixed_visit;return true;\n}\n',' return true;\n}\n')
legacy=pre+''' t->players->source_requested_save=false;
 if(!source_ready_up(t,fixed_visit,false))return false;
 t->last_ready_fixed=fixed_visit;return true;
}
'''
process='''bool marvel_product_boot_context_tail_player_tick_process(MarvelProductBootContextTailOwner*t,uint64_t outer,uint64_t fixed_visit,float dt)
{
 if(!player_live(t)||!t->app->handed_off||!outer||!fixed_visit||fixed_visit<=t->last_ready_fixed||!isfinite(dt)||dt<0||
    !t->source->owns_actual_process_player_tail||
    !marvel_product_paris_tick_owns_source_visit(t->outer->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed_visit,dt)||
    !t->source->owns_actual_process_player_tail(t->source->ctx,&t->app->globals->data->players,outer,fixed_visit,dt)||
    !actual_player_rows(t)||t->players->count!=1)return false;
 /* Exact #10335 source instance uses its same Players after UpdatePlayers.
    No extra Singleton before actual requestedSave=false. */
 t->players->source_requested_save=false;
 if(!source_ready_up(t,fixed_visit,true))return false;
 /* Exact independent #10335 IL0076 Singleton then ReadyForOnline
    #10293 enumerates real Players and returns false upon first NetInfo null.
    Only this genuine one-local source branch is admitted. */
 if(!actual_players(t)||t->players->count!=1)return false;
 const MarvelSourcePlayer*p=t->players->rows;
 if(!p->source_net_info_assigned||p->source_net_info)return false;
 t->process_ready_online=false;t->process_ready_online_fixed=fixed_visit;t->last_ready_fixed=fixed_visit;return true;
}
'''
c=c[:a]+'static bool source_ready_up(MarvelProductBootContextTailOwner*t,uint64_t fixed_visit,bool process)\n{\n'+body+legacy+process+c[z:]
rh=(q/'transformed/marvel_product_paris_runtime_owner.h').read_text()
rc=(q/'transformed/marvel_product_paris_runtime_owner.c').read_text()
sh=(q/'marvel_product_process_player_rows_scope.h').read_text()
sc=(q/'marvel_product_process_player_rows_scope.c').read_text()
rh=R(rh,'} MarvelProductParisRuntimeSourceOps;',''' bool(*read_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float,bool*);
 bool(*finish_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
} MarvelProductParisRuntimeSourceOps;''')
rc=R(rc,' bool ok=marvel_product_boot_context_tail_player_tick(r->occurrence->tail,outer,fixed,dt);\n r->player_update_inflight=false;return ok;',''' bool process=false,ok=true;
 if(r->source->read_actual_process_player_tail||r->source->finish_actual_process_player_tail){
    ok=r->source->read_actual_process_player_tail&&r->source->finish_actual_process_player_tail&&
       r->source->read_actual_process_player_tail(r->source->ctx,p,outer,fixed,dt,&process);
 }
 if(ok)ok=process?marvel_product_boot_context_tail_player_tick_process(r->occurrence->tail,outer,fixed,dt):
    marvel_product_boot_context_tail_player_tick(r->occurrence->tail,outer,fixed,dt);
 if(ok&&process)ok=r->source->finish_actual_process_player_tail(r->source->ctx,p,outer,fixed,dt);
 r->player_update_inflight=false;return ok;''')
sh=R(sh,'bool marvel_product_process_player_rows_consume_tail','''bool marvel_product_process_player_rows_set_ready(const MarvelProductProcessPlayerRowsScope*,const MarvelProductBootContextTailOwner*,MarvelSourcePlayer*,uint64_t context,MarvelCookedBytes name);
bool marvel_product_process_player_rows_tail_complete(const MarvelProductProcessPlayerRowsScope*,const MarvelProductBootContextTailOwner*);
bool marvel_product_process_player_rows_consume_tail''')
sc=R(sc,'bool marvel_product_process_player_rows_consume_tail(MarvelProductProcessPlayerRowsScope*s)','''bool marvel_product_process_player_rows_set_ready(const MarvelProductProcessPlayerRowsScope*s,const MarvelProductBootContextTailOwner*t,
 MarvelSourcePlayer*p,uint64_t context,MarvelCookedBytes name)
{
 if(!s||!t||p!=s->player||!marvel_product_process_player_rows_owns_tail(s,s->outer,s->visit,s->dt)||
    !s->runtime->occurrence||t!=s->runtime->occurrence->tail||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_boot_context_tail_owns_ready_capture(t,p,s->visit,context,name))return false;
 /* Actual original SetReady #10276 writes current captured source
    ContextNameStripped; local NetInfo null skips its packet2 branch. */
 p->source_ready_context=name;return true;
}
bool marvel_product_process_player_rows_tail_complete(const MarvelProductProcessPlayerRowsScope*s,const MarvelProductBootContextTailOwner*t)
{
 return s&&t&&s->runtime&&s->runtime->occurrence&&t==s->runtime->occurrence->tail&&
    marvel_product_process_player_rows_owns_tail(s,s->outer,s->visit,s->dt)&&
    t->players==s->manager&&t->last_ready_fixed==s->visit&&t->process_ready_online_fixed==s->visit&&
    !t->process_ready_online&&!s->manager->source_requested_save;
}
bool marvel_product_process_player_rows_consume_tail(MarvelProductProcessPlayerRowsScope*s)''')
for n,s,expected in [('marvel_product_boot_context_tail_owner.c',c,'ccbf43bd2007b4a6250d128016f4ec48c4dbae188ae10e6dd6d3f545f797af48'),('marvel_product_boot_context_tail_owner.h',h,'95597b1c1fc4c29958cf75cc3a279a0f3c0774aa473405af0be145586b264552'),('marvel_product_paris_runtime_owner.c',rc,'bf237e424117364b4d951e33b4bec56ff9a4638d4bd0a2d6688a30550eebf77e'),('marvel_product_paris_runtime_owner.h',rh,'c07f50b744212a0b42bde9d2bcd867e2102bd90b39e6df588e91566906b27119'),('marvel_product_process_player_rows_scope.c',sc,'41e291d1643dce05d4bcd101f0f26baa4e8dc9a1e8ca7a3ed4b79bdf6518c3c2'),('marvel_product_process_player_rows_scope.h',sh,'edfbc95bda7470f23c47d5d58270bb15a168da90394cee30ee2306a93fceb805')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==expected,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
