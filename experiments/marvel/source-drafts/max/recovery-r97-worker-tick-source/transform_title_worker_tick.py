#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_native_title_input.h').read_text()
c=(p/'marvel_product_native_title_input.c').read_text()
def R(s,a,z):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,z)
h=R(h,'struct MarvelProductEulaPopupOwner;','struct MarvelProductEulaPopupOwner;\nstruct MarvelProductProcessPlayerRowsScope;')
h=R(h,'} MarvelProductNativeTitleInput;',' struct MarvelProductProcessPlayerRowsScope *process_rows;\n bool process_worker_ticking;\n} MarvelProductNativeTitleInput;')
h=R(h,'bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*,uint64_t,float);','''bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*,uint64_t,float);
/* Actual process PlayerManager source authority, never a UI frame. */
bool marvel_product_native_title_input_bind_process_rows(MarvelProductNativeTitleInput*,struct MarvelProductProcessPlayerRowsScope*);
bool marvel_product_native_title_input_player_tick_worker(MarvelProductNativeTitleInput*,uint64_t outer,uint64_t visit,float dt);''')
c=R(c,'#include "marvel_product_postboot_root_binding.h"','#include "marvel_product_postboot_root_binding.h"\n#include "marvel_product_process_player_rows_scope.h"')
c=R(c,'static bool menu(void*u,const MarvelSourceMenuCatalog*c){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_owns_menu(&data(n)->input,c);}','''static bool process_frame(void*u,uint64_t manager,uint64_t controller,uint64_t visit){
 MarvelProductNativeTitleInput*n=u;
 return n&&!n->failed&&n->process_worker_ticking&&n->ticking&&n->frame_live&&n->process_rows&&
    n->source_frame==visit&&n->controller.id==controller&&n->process_rows->title==n&&
    marvel_product_process_player_rows_owns(n->process_rows,manager,controller,visit);
}
static bool process_game_frame(void*u,uint64_t controller,uint64_t manager,uint64_t visit)
{return process_frame(u,manager,controller,visit);}
static MarvelSourceInputRegistry *controller_input(MarvelProductNativeTitleInput*n){
 if(n&&n->process_worker_ticking){
    return n->canonical_globals&&n->canonical_globals->data&&
       process_frame(n,n->canonical_manager,n->controller.id,n->source_frame)?&n->canonical_globals->data->input:NULL;
 }
 return live(n)?&data(n)->input:NULL;
}
static bool menu(void*u,const MarvelSourceMenuCatalog*c){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_owns_menu(i,c);}''')
for fn,tail in [('marvel_source_input_menu_custom_count','id,a,out'),('marvel_source_input_menu_override_present','id,a,out'),('marvel_source_input_menu_priority_absent','id,a,out'),('marvel_source_input_owns_sets','id,m,p'),('marvel_source_input_player_priority','id,a,j,out'),('marvel_source_input_player_custom_count','id,a,out'),('marvel_source_input_player_override_present','id,a,out'),('marvel_source_input_game_pause_absent','id')]:
 c=R(c,'MarvelProductNativeTitleInput*n=u;return live(n)&&'+fn+'(&data(n)->input,'+tail+');','MarvelSourceInputRegistry*i=controller_input(u);return i&&'+fn+'(i,'+tail+');')
c=R(c,'static bool game_tick(void*u,uint64_t id,uint64_t v){MarvelProductNativeTitleInput*n=u;return n->ticking&&id==n->controller.id&&frame(n,n->context,v);}','''static bool game_tick(void*u,uint64_t id,uint64_t v){MarvelProductNativeTitleInput*n=u;
 if(n&&n->process_worker_ticking)return process_frame(n,n->canonical_manager,id,v);
 return n->ticking&&id==n->controller.id&&frame(n,n->context,v);
}''')
c=R(c,' return live(n)&&n->canonical_bound&&n->canonical_globals==globals(n)&&n->joined&&n->canonical_complete&&\n   c==n->controller.id&&n->frame_live&&data(n)->input.shared_reset_bound?&data(n)->input:NULL;',''' MarvelSourceInputRegistry*i=controller_input(n);
 return i&&n->canonical_bound&&n->joined&&n->canonical_complete&&c==n->controller.id&&n->frame_live&&i->shared_reset_bound?i:NULL;''')
c=R(c,'bool marvel_product_native_title_input_wait_menu_actions(MarvelProductNativeTitleInput*n,','''bool marvel_product_native_title_input_bind_process_rows(MarvelProductNativeTitleInput*n,MarvelProductProcessPlayerRowsScope*s){
 if(!n||!s||n->process_rows||n->process_worker_ticking||n->ticking||!s->prepared||s->failed||s->title!=n||
    !s->binding||s->binding->main_only||s->binding!=n->postboot||s->binding->loader.thread||s->binding->loader.worker||
    n->controller.ops!=&n->menu_ops||n->gameplay.ops!=&n->game_ops||n->menu_ops.owns_player_tick_visit||
    n->game_ops.owns_actual_player_tick_visit||!marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 n->process_rows=s;n->menu_ops.owns_player_tick_visit=process_frame;n->game_ops.owns_actual_player_tick_visit=process_game_frame;
 return true;
}
bool marvel_product_native_title_input_player_tick_worker(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t visit,float dt){
 if(!n||n->failed||!n->process_rows||n->process_worker_ticking||n->ticking||n->frame_live||
    n->controller.frame_active||n->controller.player_tick_manager||visit<=n->source_frame||visit<=n->source_tick)return false;
 MarvelProductProcessPlayerRowsScope*s=n->process_rows;
 if(!marvel_product_process_player_rows_begin(s,outer,visit,dt))return fail(n);
 MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 bool ok=false,connected=true;
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network)goto end;
 /* #10337 PlayerInfo.Tick #10279 reads actual NetInfo null.
    BaseController.Tick #19875 reads actual ActiveSet then genuine
    non-Steam FNA ActivateSet #12066 is literal ret. The physical
    MenuController.TestControllerDisconnection branch uses source
    InputManager.GameActive and the actual retained device sample. */
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 if(!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    n->controller.native_seat>=4||(s->runtime->core->input->game_active&&!s->raw.attached))goto end;
 n->process_worker_ticking=true;n->ticking=true;n->tick_dt=dt;n->source_frame=visit;n->frame_live=true;
 if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit)||
    !marvel_source_controller_source_tick(&n->controller,visit,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,visit,dt))goto end;
 /* Original independent NetInfo read then NetworkManager.IsConnected
    after Controller.Tick. No source remote assignment in this branch. */
 if(!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto end;
 ok=true;
end:
 if(n->controller.frame_active)marvel_source_controller_end(&n->controller);
 n->frame_live=false;n->process_worker_ticking=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 /* Original independent post-monitor NetworkManager.IsConnected,
    after empty removal list. No actual remote players in this scope. */
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=visit;
 return marvel_product_process_player_rows_finish(s)||fail(n);
}
bool marvel_product_native_title_input_wait_menu_actions(MarvelProductNativeTitleInput*n,''')
for n,s,expected in [('marvel_product_native_title_input.c',c,'174230f35b56b42f191aa6e31bbab77ee7938eef83f6130f4be90ee43bf687a3'),('marvel_product_native_title_input.h',h,'5085b523f236cd516f4518abf564d43858ca471b7581a5081ef5d662d152274f')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==expected;(out/n).write_bytes(b)
