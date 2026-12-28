#include "marvel_original_logo_source_retirement.h"
#if defined(TMNX_MARVEL_FNA_RETIRE_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE)
#include "marvel_logo_retirement_frame_scope.h"
static bool fail(MarvelOriginalLogoSourceRetirement*s){if(s)s->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool fence(const MarvelOriginalLogoSourceRetirement*s){
 uint64_t actual=0;MarvelProductBootRenderer*r=s?s->renderer:NULL;
 return s&&r&&r->boot==s->boot&&r==s->disc->process->source_pixel_renderer&&
  marvel_product_boot_renderer_read_completed_frame(r,&actual)&&actual==s->frame&&
  marvel_logo_retirement_frame_scope(s->context,s->frame,r->completed_frame,r->completed_context,r->last_rendered_current_frame,r->last_rendered_current_context,
    r->worker_live&&r->worker_thread==SDL_ThreadID(),r->in_frame,r->outer_lock)&&r->last_rendered_current_frame==s->last_current_frame;
}
static bool worker(const MarvelOriginalLogoSourceRetirement*s){
 const MarvelStage01NativeBootRuntime*b=s?s->boot:NULL;const MarvelStage01NativeBootContextInfo*c=s?s->old:NULL;
 return s&&s->entered&&!s->failed&&!s->complete&&b&&c&&s->request&&s->thread==SDL_ThreadID()&&s->disc&&s->disc->boot==b&&
   b->registry.current==c&&c->registered&&c->loaded&&!c->retired&&c->kind==MARVEL_BOOT_LOGO&&c->id==s->context&&c->ticket==s->ticket&&
   c->source_content_manager==s->manager&&c->source_content_manager_identity==s->consumer.manager&&c->content_assigned&&
   b->manager.worker==s->worker&&b->manager.request_pending&&s->request->from==MARVEL_BOOT_LOGO&&s->request->target==MARVEL_BOOT_VIDEO&&
   !s->request->initial&&s->request->source_context==s->context&&s->request->ticket==b->manager.next.ticket&&
   marvel_stage01_native_boot_load_on_worker((void*)&b->worker,s->worker,s->request)&&fence(s);
}
static bool visit(MarvelOriginalLogoSourceRetirement*s,MarvelOriginalLogoRetirePhase p){
 if(!worker(s))return fail(s);s->phase=p;return s->ops->owns_actual_phase(s->ops->ctx,s,p)||fail(s);
}
static bool no_views(const MarvelOriginalLogoSourceRetirement*s){
 const MarvelProductFrontendContentOwner*f=s->disc->frontend;
 const MarvelStage01NativeLogoVisual*v=s->boot->session.logo_visual;
 if(!f||!f->prepared||f->failed||!v||v->prepared||v->animated_owned||v->static_visible||v->animation.view||v->animation.lease||v->animator.set)return false;
 for(size_t i=0;i<f->lease_count;i++)if(f->leases[i].live&&same(f->leases[i].consumer,s->consumer))return false;
 return s->ops->owns_actual_detached(s->ops->ctx,s);
}
bool marvel_original_logo_source_retirement_run(MarvelOriginalLogoSourceRetirement*s,const MarvelOriginalLogoSourceRetireOps*o,const MarvelSourceFnaRetireOps*fo,MarvelStage01NativeBootRuntime*b,MarvelProductFrontendDiscProvider*d,MarvelProductBootRenderer*r,const MarvelBootContextRequest*q,uint64_t worker_id,uint64_t id){
 if(!s||s->entered||s->failed||!o||!o->owns_actual_phase||!o->withdraw_actual_views||!o->retire_actual_native_metadata||!o->owns_actual_detached||
    !fo||!fo->owns_phase||!fo->owns_complete_history||!fo->read_actual_value||!fo->read_actual_paris_class||
    !fo->read_actual_initialized||!fo->actual_uninit||!fo->owns_actual_uninit||!fo->owns_stack_item||
    !fo->dispose_actual_fna||!fo->owns_actual_fna_disposed||!fo->owns_detached_item_release||!b||!d||!d->process||!r||!q||!worker_id||!id||!b->registry.current||!b->session.logo_visual)return false;
 const MarvelStage01NativeBootContextInfo*c=b->registry.current;MarvelStage01NativeLogoVisual*v=b->session.logo_visual;
 if(c->actual_source_object!=&b->session.logo||c->base_uninit||c->source_context_disposed||!c->source_content_manager||
    !b->session.logo.live||!b->session.logo.transition_requested||b->session.logo_retired||b->session.logo.logo!=2||
    !v->prepared||!v->animated_owned||v->loads!=3||!v->animation.lease)return false;
 /* Full prior original sequence, not bound first-only path or arbitrary
    request. Source completed frame is read from same actual renderer. */
 uint64_t frame=0;if(!marvel_product_boot_renderer_read_completed_frame(r,&frame)||!frame)return false;
 *s=(MarvelOriginalLogoSourceRetirement){.ops=o,.fna_ops=fo,.boot=b,.disc=d,.renderer=r,.request=q,.old=c,.object=c->actual_source_object,
 .manager=(MarvelSourceFnaManager*)c->source_content_manager,.consumer=d->logo_source.consumer,.final_view=v->animation,
 .context=id,.ticket=c->ticket,.worker=worker_id,.frame=frame,.last_current_frame=r->last_rendered_current_frame,.thread=SDL_ThreadID(),.entered=true};
 if(s->consumer.global||s->consumer.context!=id||s->consumer.manager!=c->source_content_manager_identity||!visit(s,MLSR_PRE))return fail(s);
 /* Original LogoScreen.Uninit #1831 invokes base then shader true.
    No native consumer release before this genuine visit. */
 if(!visit(s,MLSR_UNINIT)||!marvel_source_logo_retire(&b->session.logo)||c->base_uninit!=1||b->session.logo.live)return fail(s);
 s->uninitialized=true;
 if(!visit(s,MLSR_WITHDRAW)||!o->withdraw_actual_views(o->ctx,s)||!no_views(s))return fail(s);
 s->views_detached=true;b->session.logo_retired=true;
 /* R112 actual inherited Context.Dispose, then Context=null. */
 if(!visit(s,MLSR_DISPOSE)||!marvel_stage01_native_boot_registry_begin_source_retire(&b->registry,id,worker_id,s->object)||
    c->actual_source_object||c->source_retiring_object!=s->object)return fail(s);
 s->context_cleared=true;
 MarvelSourceObjectCache*typed=s->manager->typed;MarvelSourceFnaCache*fna=s->manager->cache;
 if(!typed||!fna||s->manager->disposed||s->manager->unload_visits||s->manager->dispose_visits)return fail(s);
 size_t stack=typed->stack.count,loaded=typed->loaded.count,disposables=fna->disposable_count,objects=fna->loaded_count;
 if(!visit(s,MLSR_CONTENT)||!o->retire_actual_native_metadata(o->ctx,s)||!no_views(s)||
    s->manager->typed!=typed||s->manager->cache!=fna||typed->stack.count!=stack||typed->loaded.count!=loaded||
    fna->disposable_count!=disposables||fna->loaded_count!=objects||s->manager->disposed||s->manager->unload_visits||s->manager->dispose_visits)return fail(s);
 s->metadata_retired=true;
 /* Both original source Unloads, actual typed values classification,
    real source FNA IDisposable list, manager weak removal. */
 if(!marvel_source_fna_retirement_prepare(&s->content,&d->process->fna_managers,s->manager,d->process->paris_content_monitor,fo,s->object,id,s->ticket,worker_id,frame)||
   !marvel_source_fna_retirement_run(&s->content)||!visit(s,MLSR_FINISH)||
   !marvel_stage01_native_boot_registry_finish_source_retire(&b->registry,id,worker_id,&s->content))return fail(s);
 if(b->registry.current||!c->retired||c->source_content_manager||c->actual_source_object)return fail(s);
 s->complete=true;return true;
}
#endif
