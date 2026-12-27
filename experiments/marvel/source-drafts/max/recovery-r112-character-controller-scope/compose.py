from pathlib import Path
p=Path('marvel-drafts/max/recovery-r105-mission-controller-scope')
h=(p/'marvel_product_mission_controller_scope.h').read_text().replace('MISSION_CONTROLLER','CHARACTER_CONTROLLER').replace('MissionController','CharacterController').replace('mission_controller','character_controller').replace('#include "marvel_product_mission_idle_owner.h"','#include "marvel_product_character_panel_reset.h"\n#include "marvel_product_character_worker_rows_scope.h"').replace(' bool(*owns_actual_completed_launch)(void*,const MarvelProductCharacterControllerScope*);\n','').replace(' MarvelProductMissionIdleOwner*idle;',' MarvelProductCharacterPanelReset*reset;').replace('pending_launch,','').replace('MarvelProductMissionIdleOwner*','MarvelProductCharacterPanelReset*')
c=(p/'marvel_product_mission_controller_scope.c').read_text().replace('mission_controller','character_controller').replace('MissionController','CharacterController')
a=c.index('static bool stable(');b=c.index('static bool raw(',a)
c=c[:a]+'''static bool stable(const MarvelProductCharacterControllerScope*s)
{
 return s&&s->prepared&&!s->failed&&s->ops&&s->title&&s->reset&&s->reset->reset_complete&&
    marvel_product_character_reset_owns_completed(s->reset->reset)&&s->binding&&s->binding->bound&&!s->binding->main_only&&
    s->runtime&&s->runtime->app==s->binding->app&&s->runtime->outer&&s->runtime->outer->thread==SDL_ThreadID()&&
    s->binding->app->globals==s->title->canonical_globals&&s->title->postboot==s->binding&&
    s->title->character_worker_rows&&s->title->character_worker_rows->finished&&!s->title->mission_scope&&
    s->title->character_worker_rows->receipt==s->reset->reset->init->receipt&&
    marvel_product_native_title_input_owns_process_row(s->title,s->manager,s->player);
}
'''+c[b:]
a=c.index('static bool launch(');b=c.index('static bool context_phase(',a)
c=c[:a]+'''static bool current(const MarvelProductCharacterControllerScope*s)
{
 if(!stable(s))return false;
 const MarvelProductPostbootFrontend*f=s->reset->reset->init->frontend;
 const MarvelProductMissionCharacterReceipt*r=s->reset->reset->init->receipt;
 const MarvelProductPostbootLoader*l=&s->binding->loader;
 const MarvelNYNativeContextOwner*c=s->binding->app->contexts;MarvelProductPostbootRegistrySnapshot x={0};
 if(!f||!f->focused||!f->entered||f->phase||!c||c->pending||c->loader_worker||l->thread||l->worker||l->main_thread!=SDL_ThreadID()||
    !marvel_product_postboot_registry_read(&s->binding->registry,&x)||!x.loaded||x.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    x.source.context!=s->context||x.source.ticket!=s->ticket||x.source.actual_source_object!=f||x.source.worker||x.source.exiting||
    x.source.loading_state!=5||x.source.postboot_should_render_loading||r->ticket!=s->ticket||r->title!=s->title||
    r->manager!=s->manager||r->player!=s->player||f->info->context!=s->context||f->info->ticket!=s->ticket||
    s->context==r->old_context||r->controller!=s->player->controller||s->player->player_id>=4)return false;
 const MarvelProductCharacterPanelSource*p=s->reset->panels->panel+s->player->player_id;
 return p->player==s->player&&p->initialized&&p->group==s->reset->panels;
}
bool marvel_product_character_controller_prepare(MarvelProductCharacterControllerScope*s,MarvelProductNativeTitleInput*t,MarvelProductCharacterPanelReset*z,const MarvelProductParisRuntimeOwner*r,const MarvelProductCharacterControllerOps*h)
{
 if(!s||s->prepared||!t||!z||!z->reset_complete||!z->reset||!z->reset->init||!z->reset->init->frontend||!r||!h||!h->ctx||
    !h->owns_actual_persisted_player||!h->owns_actual_context_phase||!h->owns_actual_tail_complete||
    !t->canonical_globals||!t->canonical_globals->data||!t->character_worker_rows||!t->character_worker_rows->finished||
    t->character_worker_rows->receipt!=z->reset->init->receipt)return false;
 MarvelProductPostbootFrontend*f=z->reset->init->frontend;
 if(!f->info)return false;
 *s=(MarvelProductCharacterControllerScope){.ops=h,.title=t,.reset=z,.runtime=r,.binding=f->binding,
    .manager=&t->canonical_globals->data->players,.player=t->player,.context=f->info->context,.ticket=f->info->ticket,
    .last_visit=t->character_worker_rows->last_visit,.last_scan=t->character_worker_rows->last_scan,.prepared=true};
 return current(s)&&h->owns_actual_persisted_player(h->ctx,s)||fail(s);
}
'''+c[b:]
c=c.replace('current(s,false)','current(s)').replace('current(s,s->pending_launch)','current(s)').replace('s->pending_launch=false;','').replace(' bool pending=s->binding->app->contexts->pending;\n','').replace('current(s,pending)','current(s)').replace('s->opening?!pending:','s->opening?true:').replace(' s->pending_launch=s->binding->app->contexts->pending;\n','')
out=Path('marvel-drafts/max/recovery-r112-character-controller-scope')
(out/'marvel_product_character_controller_scope.h').write_text(h)
(out/'marvel_product_character_controller_scope.c').write_text(c)
p=Path('marvel-drafts/max/recovery-r107-character-worker-rows/title')
h=(p/'marvel_product_native_title_input.h').read_text();c=(p/'marvel_product_native_title_input.c').read_text()
def rep(s,a,b):
 assert s.count(a)==1,a
 return s.replace(a,b)
h=rep(h,'struct MarvelProductMissionControllerScope;','struct MarvelProductMissionControllerScope;\nstruct MarvelProductCharacterControllerScope;')
h=rep(h,' bool character_worker_ticking;\n',' bool character_worker_ticking;\n struct MarvelProductCharacterControllerScope *character_scope;\n')
h=rep(h,'bool marvel_product_native_title_input_bind_character_worker(','''bool marvel_product_native_title_input_bind_character_scope(MarvelProductNativeTitleInput*,struct MarvelProductCharacterControllerScope*);
bool marvel_product_native_title_input_begin_character(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_tick_character(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);
bool marvel_product_native_title_input_bind_character_worker(''')
c=rep(c,'#include "marvel_product_character_worker_rows_scope.h"','#include "marvel_product_character_worker_rows_scope.h"\n#include "marvel_product_character_controller_scope.h"')
a=c.index('bool marvel_product_native_title_input_bind_mission_scope(');b=c.index('bool marvel_product_native_title_input_bind_process_rows(',a)
call=c[a:b].replace('mission_scope','character_scope').replace('begin_mission','begin_character').replace('tick_mission','tick_character').replace('mission_controller','character_controller').replace('MissionController','CharacterController').replace('mission_end','character_end')
call=rep(call,' !s->prepared||s->failed||s->title!=n||s->binding!=n->postboot||s->opening||s->frame_live||',' !s->prepared||s->failed||s->title!=n||s->binding!=n->postboot||s->opening||s->frame_live||\n    n->mission_scope||n->character_worker_ticking||!n->character_worker_rows||!n->character_worker_rows->finished||')
call=call.replace('||n->process_worker_ticking||','||n->process_worker_ticking||n->character_worker_ticking||').replace('||n->process_worker_ticking||!','||n->process_worker_ticking||n->character_worker_ticking||!')
c=c[:b]+call+c[b:]
starts=[
('static MarvelSourceInputRegistry *controller_input(MarvelProductNativeTitleInput*n){\n',''' if(n&&n->character_scope&&n->character_scope->frame_live)
    return n->canonical_globals&&n->canonical_globals->data&&
       marvel_product_character_controller_owns_frame(n->character_scope,n->character_scope->context,n->source_frame)?&n->canonical_globals->data->input:NULL;
'''),
('static bool frame(void*u,uint64_t id,uint64_t v){\n MarvelProductNativeTitleInput*n=u;\n',''' if(n&&n->character_scope&&n->character_scope->frame_live)
    return !n->failed&&n->frame_live&&n->source_frame==v&&marvel_product_character_controller_owns_frame(n->character_scope,id,v);
'''),
('static bool game_tick(void*u,uint64_t id,uint64_t v){MarvelProductNativeTitleInput*n=u;\n',''' if(n&&n->character_scope&&n->character_scope->frame_live)
    return n->ticking&&n->character_scope->rows_live&&id==n->controller.id&&frame(n,n->character_scope->context,v);
'''),
('bool marvel_product_native_title_input_menu_direction(void*u,uint64_t c,uint64_t v,float*x,float*y){\n MarvelProductNativeTitleInput*n=u;\n',''' if(n&&n->character_scope&&n->character_scope->frame_live)
    return c==n->controller.id&&frame(n,n->character_scope->context,v)&&marvel_source_controller_menu_move(&n->controller,v,x,y);
''')]
for a,b in starts:c=rep(c,a,a+b)
c=c.replace('n->mission_scope||n->character_worker_ticking||!n->character_worker_rows','n->mission_scope||!n->character_worker_rows')
a='''new pad scan and no stale Main Context token. Actual PlayerInfo
    NetInfo null; BaseController and GameplayController source Tick. */
 n->ticking=true;n->tick_dt=dt;
 if(!frame(n,s->context,v)||!marvel_source_controller_source_tick(&n->controller,v,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,v,dt)||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto character_end;'''
c=rep(c,a,a.replace('stale Main Context','stale Mission Context'))
(out/'title'/'marvel_product_native_title_input.h').write_text(h)
(out/'title'/'marvel_product_native_title_input.c').write_text(c)
