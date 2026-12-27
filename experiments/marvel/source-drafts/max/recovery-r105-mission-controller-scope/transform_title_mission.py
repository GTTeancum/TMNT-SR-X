from pathlib import Path
import hashlib
q=Path('marvel-drafts/max')
h0=(q/'recovery-r97-worker-tick-source/title/marvel_product_native_title_input.h').read_text()
c0=(q/'recovery-r99-accepted-fixed-source/title/marvel_product_native_title_input.c').read_text()
assert hashlib.sha256(h0.encode()).hexdigest()=='5085b523f236cd516f4518abf564d43858ca471b7581a5081ef5d662d152274f'
assert hashlib.sha256(c0.encode()).hexdigest()=='59c887115deaca8fc062e9328904ff54277177f832f98e2cd588d686387de92a'
def rep(s,a,b):
 assert s.count(a)==1,a
 return s.replace(a,b)
h=rep(h0,'struct MarvelProductProcessPlayerRowsScope;','struct MarvelProductProcessPlayerRowsScope;\nstruct MarvelProductMissionControllerScope;')
h=rep(h,' bool process_worker_ticking;\n}', ' bool process_worker_ticking;\n struct MarvelProductMissionControllerScope *mission_scope;\n}')
a='bool marvel_product_native_title_input_player_tick_worker(MarvelProductNativeTitleInput*,uint64_t outer,uint64_t visit,float dt);'
h=rep(h,a,a+'\nbool marvel_product_native_title_input_bind_mission_scope(MarvelProductNativeTitleInput*,struct MarvelProductMissionControllerScope*);\nbool marvel_product_native_title_input_begin_mission(MarvelProductNativeTitleInput*,uint64_t,float);\nbool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);')
c=rep(c0,'#include "marvel_product_process_player_rows_scope.h"','#include "marvel_product_process_player_rows_scope.h"\n#include "marvel_product_mission_controller_scope.h"')
c=rep(c,'static MarvelSourceInputRegistry *controller_input(MarvelProductNativeTitleInput*n){','''static MarvelSourceInputRegistry *controller_input(MarvelProductNativeTitleInput*n){
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return n->canonical_globals&&n->canonical_globals->data&&
       marvel_product_mission_controller_owns_frame(n->mission_scope,n->mission_scope->context,n->source_frame)?&n->canonical_globals->data->input:NULL;''')
c=rep(c,'static bool frame(void*u,uint64_t id,uint64_t v){\n MarvelProductNativeTitleInput*n=u;','''static bool frame(void*u,uint64_t id,uint64_t v){
 MarvelProductNativeTitleInput*n=u;
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return !n->failed&&n->frame_live&&n->source_frame==v&&marvel_product_mission_controller_owns_frame(n->mission_scope,id,v);''')
c=rep(c,' if(n&&n->process_worker_ticking)return process_frame(n,n->canonical_manager,id,v);',''' if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return n->ticking&&n->mission_scope->rows_live&&id==n->controller.id&&frame(n,n->mission_scope->context,v);
 if(n&&n->process_worker_ticking)return process_frame(n,n->canonical_manager,id,v);''')
a='bool marvel_product_native_title_input_bind_process_rows(MarvelProductNativeTitleInput*n,MarvelProductProcessPlayerRowsScope*s){'
b='''bool marvel_product_native_title_input_bind_mission_scope(MarvelProductNativeTitleInput*n,MarvelProductMissionControllerScope*s)
{
 if(!n||!s||n->mission_scope||n->failed||n->frame_live||n->ticking||n->process_worker_ticking||
    !s->prepared||s->failed||s->title!=n||s->binding!=n->postboot||s->opening||s->frame_live||
    !marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 n->mission_scope=s;return true;
}
bool marvel_product_native_title_input_begin_mission(MarvelProductNativeTitleInput*n,uint64_t v,float dt)
{
 if(!n||n->failed||!n->mission_scope||n->frame_live||n->controller.frame_active||n->ticking||n->process_worker_ticking||v<=n->source_frame||
    !marvel_product_mission_controller_begin(n->mission_scope,v,dt))return false;
 MarvelProductMissionControllerScope*s=n->mission_scope;
 n->source_frame=v;n->frame_live=true;
 bool ok=marvel_source_controller_begin(&n->controller,s->context,v);
 s->opening=false;
 return (ok&&marvel_product_mission_controller_owns_frame(s,s->context,v))||fail(n);
}
bool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t v,float dt)
{
 if(!n||n->failed||!n->mission_scope||n->ticking||n->process_worker_ticking||!n->frame_live||!n->controller.frame_active||
    n->source_frame!=v||v<=n->source_tick||!marvel_product_mission_controller_begin_rows(n->mission_scope,outer,v,dt))return false;
 MarvelProductMissionControllerScope*s=n->mission_scope;MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 bool ok=false,connected=true;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network||!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    (s->runtime->core->input->game_active&&!s->raw.attached))goto mission_end;
 /* Exact #10337 existing physical source frame, no second begin, no
    new pad scan and no stale Main Context token. Actual PlayerInfo
    NetInfo null; BaseController and GameplayController source Tick. */
 n->ticking=true;n->tick_dt=dt;
 if(!frame(n,s->context,v)||!marvel_source_controller_source_tick(&n->controller,v,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,v,dt)||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto mission_end;
 ok=true;
mission_end:
 marvel_source_controller_end(&n->controller);n->frame_live=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=v;return marvel_product_mission_controller_finish_rows(s)||fail(n);
}
'''
c=rep(c,a,b+a)
a=' MarvelProductNativeTitleInput*n=u;return live(n)&&n->joined&&c==n->controller.id&&n->frame_live&&n->source_frame==v&&marvel_source_controller_menu_move(&n->controller,v,x,y);'
c=rep(c,a,''' MarvelProductNativeTitleInput*n=u;
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return c==n->controller.id&&frame(n,n->mission_scope->context,v)&&marvel_source_controller_menu_move(&n->controller,v,x,y);
 return live(n)&&n->joined&&c==n->controller.id&&n->frame_live&&n->source_frame==v&&marvel_source_controller_menu_move(&n->controller,v,x,y);''')
assert hashlib.sha256(h.encode()).hexdigest()=='753a2d48bb04b1e68eccd5a24a51e22ab03b4b92550efbfbbf580522c3cd742d'
assert hashlib.sha256(c.encode()).hexdigest()=='17b7d2057872b5a088fa87cdc7ca9999d2e2e17be60e038e06281d3660129108'
c=rep(c,'bool ok=marvel_source_controller_begin(&n->controller,s->context,v);\n s->opening=false;','bool ok=marvel_source_controller_begin(&n->controller,s->context,v);\n if(ok){s->sample=n->controller.input.sample;s->sample_bound=true;}\n s->opening=false;')
assert hashlib.sha256(c.encode()).hexdigest()=='75e182ea5db5cd90d7ff04192b3f1c94b07c68270cec69e287a0ce04686d4500'
out=q/'recovery-r105-mission-controller-scope'/'title'
out.mkdir(exist_ok=True)
(out/'marvel_product_native_title_input.h').write_text(h)
(out/'marvel_product_native_title_input.c').write_text(c)
