from pathlib import Path
import hashlib
D=Path('marvel-drafts/max')
def rd(p,h):
 b=p.read_bytes();assert hashlib.sha256(b).hexdigest()==h;return b.decode()
def one(t,a,b):
 assert t.count(a)==1,(a,t.count(a));return t.replace(a,b,1)
H=rd(D/'recovery-r99-accepted-fixed-source/scope/marvel_product_process_player_rows_scope.h','0537a0df89adba5c983e588e5b757b9a369b0f121f5db3cd0d64ff74708911a1')
C=rd(D/'recovery-r100-postload-source/transformed/marvel_product_process_player_rows_scope.c','b9378e96b463506825201e88eab953c608b95f166d632fea5f623b2e15b08e1e')
H=H.replace('MARVEL_PRODUCT_PROCESS_PLAYER_ROWS_SCOPE_H','MARVEL_PRODUCT_CHARACTER_WORKER_ROWS_SCOPE_H').replace('MarvelProductProcessPlayerRowsScope','MarvelProductCharacterWorkerRowsScope').replace('marvel_product_process_player_rows_','marvel_product_character_worker_rows_')
H=one(H,'#include "marvel_product_postboot_root_binding.h"','#include "marvel_product_mission_character_receipt.h"')
H=one(H,'/* First actual Main-to-Mission process-only PlayerManager source visit.\n * This owner grants no context input, Save writes, legal action or roster. */','/* Later genuine Mission-to-CharacterSelect source PlayerManager visit.\n * No prior Main/Mission UI reuse, legal action, Save write or selection. */')
H=one(H,' bool(*owns_actual_accepted_request)(void*,const MarvelProductCharacterWorkerRowsScope*);\n bool(*owns_actual_persisted_player)(void*,const MarvelProductCharacterWorkerRowsScope*);\n','')
H=one(H,' const MarvelProductCharacterWorkerRowsScopeOps*ops;',' const MarvelProductCharacterWorkerRowsScopeOps*ops;\n const MarvelProductMissionCharacterReceipt*receipt;')
H=one(H,'TmnxOriginalPadSample raw,accepted_raw;','TmnxOriginalPadSample raw;')
H=one(H,'bool prepared,rows_live,rows_done,failed,accepted_from_popup;','bool prepared,rows_live,rows_done,failed,finished;')
H=one(H,' MarvelProductNativeTitleInput*,const MarvelProductParisRuntimeOwner*,const MarvelProductPostbootRootBinding*,uint64_t old_context,uint64_t ticket,uint64_t accepted_visit);',' MarvelProductNativeTitleInput*,const MarvelProductMissionCharacterReceipt*,const MarvelProductMissionControllerScope*,float);')
C=C.replace('MarvelProductProcessPlayerRowsScope','MarvelProductCharacterWorkerRowsScope').replace('marvel_product_process_player_rows_','marvel_product_character_worker_rows_').replace('"marvel_product_process_player_rows_scope.h"','"marvel_product_character_worker_rows_scope.h"')
C=one(C,'return s&&s->prepared&&!s->failed&&s->title','return s&&s->prepared&&!s->failed&&!s->finished&&s->receipt&&s->receipt->prepared&&!s->receipt->failed&&\n    s->receipt->binding==s->binding&&s->receipt->runtime==s->runtime&&s->receipt->title==s->title&&s->receipt->player==s->player&&\n    s->receipt->manager==s->manager&&s->receipt->old_context==s->old_context&&s->receipt->ticket==s->ticket&&s->receipt->visit==s->accepted_visit&&\n    s->binding&&s->binding->loader.character_receipt==s->receipt&&s->title')
a=C.index('static bool accepted_context_frame(');b=C.index('static bool raw(const MarvelProductCharacterWorkerRowsScope*s,TmnxOriginalPadSample*out)',a)
C=C[:a]+'''bool marvel_product_character_worker_rows_prepare(MarvelProductCharacterWorkerRowsScope*s,const MarvelProductCharacterWorkerRowsScopeOps*h,
 MarvelProductNativeTitleInput*t,const MarvelProductMissionCharacterReceipt*r,const MarvelProductMissionControllerScope*m,float dt)
{
 if(!s||s->prepared||!h||!h->ctx||!h->owns_actual_tail_complete||!t||!r||!m||!r->runtime||!r->runtime->occurrence||
    !r->runtime->occurrence->tail||!r->runtime->outer||!r->binding||r->binding->loader.character_receipt!=r||r->title!=t||t->mission_scope!=m||
    m->title!=t||m->runtime!=r->runtime||m->binding!=r->binding||m->manager!=r->manager||m->player!=r->player||
    !m->prepared||m->failed||m->opening||m->frame_live||m->rows_live||m->rows_done||!m->pending_launch||m->last_visit!=r->visit||m->last_scan!=r->scan||
    r->runtime->last_input_fixed!=r->visit||r->runtime->source_scan!=r->scan||
    !r->runtime->player_update_inflight||r->runtime->player_rows_inflight||r->runtime->last_player_rows!=r->visit||
    !marvel_product_paris_tick_owns_source_visit(r->runtime->paris,MARVEL_PARIS_PLAYER_TICK,r->runtime->outer->outer,r->visit,dt)||
    r->runtime->occurrence->tail->last_ready_fixed!=r->visit||r->runtime->occurrence->tail->process_ready_online_fixed!=r->visit||
    r->runtime->occurrence->tail->process_ready_online||r->manager->source_requested_save||
    t->source_frame!=r->visit||t->source_tick!=r->visit||t->frame_live||t->ticking||t->controller.frame_active||
    !marvel_product_mission_character_receipt_owns(r))return false;
 MarvelProductPostbootWorkerPlayerObservation o={0};
 if(!marvel_product_postboot_loader_read_character_accepted(&r->binding->loader,r->visit,dt,&o)||!o.accepted_fixed||!o.current_dispatched||
    o.old_context!=r->old_context||o.ticket!=r->ticket)return false;
 *s=(MarvelProductCharacterWorkerRowsScope){.ops=h,.receipt=r,.title=t,.runtime=r->runtime,.binding=r->binding,.manager=r->manager,.player=r->player,
    .old_context=r->old_context,.ticket=r->ticket,.accepted_visit=r->visit,.last_visit=r->visit,.last_scan=r->scan,.prepared=true};
 return stable(s)||fail(s);
}
static bool observation(const MarvelProductCharacterWorkerRowsScope*s,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 const MarvelProductPostbootLoader*l=&s->binding->loader;
 if(v<=s->accepted_visit)return false;
 if(l->character_postload.visit==v)return marvel_product_postboot_loader_read_character_postload(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->postload&&!out->worker&&!out->pending_fade&&!out->accepted_fixed&&
    !out->current_dispatched&&out->current_context&&out->current_context!=s->old_context&&out->completed_worker==s->receipt->worker&&out->completed_worker;
 bool ok=l->worker?marvel_product_postboot_loader_read_character_worker(l,v,dt,out):
    marvel_product_postboot_loader_read_character_pending(l,v,dt,out);
 return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&!out->accepted_fixed&&!out->current_dispatched&&!out->postload&&
    ((out->worker&&out->worker==s->receipt->worker&&s->receipt->reset_complete&&!out->pending_fade)||
     (!out->worker&&out->pending_fade&&!s->receipt->reset_complete));
}
'''+C[b:]
a=C.index(' if(visit==s->accepted_visit){');b=C.index(' s->rows_live=true',a)
C=C[:a]+''' if(s->runtime->source_scan<=s->last_scan)return fail(s);
 /* Independent actual durable accepted-save authority before original
    PlayerManager lock. A genuine Character.Reset write request neither
    implies persisted legal acceptance nor makes prior durable receipt fake. */
 s->outer=outer;s->visit=visit;s->dt=dt;s->scan=s->raw.scan_epoch;
 if(!marvel_product_mission_character_receipt_owns(s->receipt))return fail(s);
'''+C[b:]
C=one(C,' s->last_visit=s->visit;s->last_scan=s->scan;',' s->finished=s->observation.postload==MARVEL_POSTBOOT_PLAYER_FADED_IN;\n s->last_visit=s->visit;s->last_scan=s->scan;')
TH=rd(D/'recovery-r105-mission-controller-scope/title/marvel_product_native_title_input.h','753a2d48bb04b1e68eccd5a24a51e22ab03b4b92550efbfbbf580522c3cd742d')
TC=rd(D/'recovery-r105-mission-controller-scope/title/marvel_product_native_title_input.c','75e182ea5db5cd90d7ff04192b3f1c94b07c68270cec69e287a0ce04686d4500')
TH=one(TH,' struct MarvelProductMissionControllerScope *mission_scope;',' struct MarvelProductMissionControllerScope *mission_scope;\n struct MarvelProductCharacterWorkerRowsScope *character_worker_rows;\n bool character_worker_ticking;')
TH=one(TH,'bool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);','bool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);\nbool marvel_product_native_title_input_bind_character_worker(MarvelProductNativeTitleInput*,struct MarvelProductCharacterWorkerRowsScope*);\nbool marvel_product_native_title_input_tick_character_worker(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);')
TC=one(TC,'#include "marvel_product_mission_controller_scope.h"','#include "marvel_product_mission_controller_scope.h"\n#include "marvel_product_character_worker_rows_scope.h"')
TC=one(TC,' MarvelProductNativeTitleInput*n=u;\n return n&&!n->failed&&n->process_worker_ticking',''' MarvelProductNativeTitleInput*n=u;
 if(n&&n->character_worker_ticking)return !n->failed&&n->ticking&&n->frame_live&&n->character_worker_rows&&
    n->source_frame==visit&&n->controller.id==controller&&n->character_worker_rows->title==n&&
    marvel_product_character_worker_rows_owns(n->character_worker_rows,manager,controller,visit);
 return n&&!n->failed&&n->process_worker_ticking''')
TC=one(TC,' if(n&&n->process_worker_ticking){',' if(n&&(n->process_worker_ticking||n->character_worker_ticking)){')
TC=one(TC,' if(n&&n->process_worker_ticking)return process_frame',' if(n&&(n->process_worker_ticking||n->character_worker_ticking))return process_frame')
a=TC.index('bool marvel_product_native_title_input_player_tick_worker(');b=TC.index('bool marvel_product_native_title_input_wait_menu_actions(',a)
W=TC[a:b].replace('marvel_product_native_title_input_player_tick_worker','marvel_product_native_title_input_tick_character_worker').replace('MarvelProductProcessPlayerRowsScope','MarvelProductCharacterWorkerRowsScope').replace('marvel_product_process_player_rows_','marvel_product_character_worker_rows_').replace('n->process_rows','n->character_worker_rows').replace('n->process_worker_ticking','n->character_worker_ticking')
a=W.index(' bool same_fixed=');b=W.index(' MarvelSourcePlayerManager*m=',a)
W=W[:a]+''' if(n->frame_live||n->controller.frame_active||n->process_worker_ticking||visit<=n->source_frame||
    !marvel_product_character_worker_rows_begin(s,outer,visit,dt))return fail(n);
'''+W[b:]
a=W.index(' if(same_fixed){');b=W.index(' if(!marvel_source_controller_source_tick',a)
W=W[:a]+''' n->source_frame=visit;n->frame_live=true;
 if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit))goto end;
'''+W[b:]
W='''bool marvel_product_native_title_input_bind_character_worker(MarvelProductNativeTitleInput*n,MarvelProductCharacterWorkerRowsScope*s)
{
 if(!n||!s||n->character_worker_rows||n->character_worker_ticking||n->process_worker_ticking||n->ticking||n->frame_live||
    !s->prepared||s->failed||s->finished||s->title!=n||s->binding!=n->postboot||!n->process_rows||!n->mission_scope||
    n->source_tick!=s->accepted_visit||n->controller.ops!=&n->menu_ops||n->gameplay.ops!=&n->game_ops||
    n->menu_ops.owns_player_tick_visit!=process_frame||n->game_ops.owns_actual_player_tick_visit!=process_game_frame||
    !marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 /* After exact accepting fixed's rows/tail, detach prior Mission UI scope.
    Future pending/worker/postload ticks are process-only. */
 n->character_worker_rows=s;n->mission_scope=NULL;return true;
}
'''+W
TC=one(TC,'bool marvel_product_native_title_input_wait_menu_actions(',W+'bool marvel_product_native_title_input_wait_menu_actions(')
o=D/'recovery-r107-character-worker-rows'
files={
'marvel_product_character_worker_rows_scope.h':(H,'139c3e84742eb1e18fc38f85b9b6fdb3b0e335ec7203d0d51424505b42bfe8ae'),
'marvel_product_character_worker_rows_scope.c':(C,'7f5bf65cfad3101164963777d0f88c1155b40d6f90128c05edcf3e781e48e37e'),
'title/marvel_product_native_title_input.h':(TH,'5cabefc9ca18b94b769c2d35127b1b5c7c56c337b98ca01bb477e05dccf565f9'),
'title/marvel_product_native_title_input.c':(TC,'80c67e845b6f9ddcf90b55bd88c8dc87afa12434d6a02961315fd254dc7ad75b')}
for name,(s,digest) in files.items():
 got=hashlib.sha256(s.encode()).hexdigest()
 assert got==digest,(name,got,digest)
 p=o/name;p.parent.mkdir(exist_ok=True,parents=True);p.write_text(s)
 print(name,got)
