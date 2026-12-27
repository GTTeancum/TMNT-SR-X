#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
/* Exact single source-thread diagnostic before any source worker or active
   registered scene. No memoization persists beyond one alpha ownership call. */
static bool alpha_scope_eligible(const NativeApp*a){
 return root(a)&&a->saving_prefix_scope&&marvel_smoke_record[3]==15&&
  a->globals.initialize_renderer_prefix_complete&&!a->globals.initialize_context_prefix_complete&&
  !a->boot.prepared&&!a->boot.manager.worker&&!a->preload.prepared&&
  a->process.globals==&a->globals&&a->process.thread==SDL_ThreadID()&&
  !a->process.source_context_state.worker&&!a->process.source_context_state.worker_alive&&
  !a->process.source_context_state.context&&!a->alpha_constructing&&!a->alpha_effect.constructing;
}
static bool alpha_scope_capture(void*u,MarvelPriorProofKey*k){
 NativeApp*a=u;if(!k||!alpha_scope_eligible(a))return false;
 MarvelProductBootRenderer*r=&a->render.renderer;
 const MarvelOriginalAlphaTestEffect*e=&a->alpha_effect;const MarvelOriginalAlphaPrograms*p=&a->alpha_programs;
 const MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 const MarvelSourceGraphicsResources*g=r->source_resources;const MarvelProductProcessCtor*c=&a->process;
 if(!g||!r->source_init||r->source_alpha_field!=e||r->source_sprite_batch_field!=b||
   e->source_effect!=e||e->native_effect!=p||!e->constructed||e->source_setters!=7||
   !p->prepared||p->preparing||p->failed||p->effect!=e||p->metadata!=&e->metadata||
   e->native_identity!=a->alpha_program_id||p->native_identity!=e->native_identity||
   e->source_identity!=a->alpha_identity||p->source_identity!=e->source_identity||
   e->graphics_device!=r->source_init||p->device_identity!=r->source_init->device_identity||
   g->actual_device!=r->source_init||g->owner_thread!=c->thread||g->generation!=a->generation||
   !b->constructed||b->constructing||b->failed||b->device!=r->source_init||b->resources!=g||
   !b->statics||!b->statics->index_data||!b->index_buffer_field||!b->index_buffer.native||
   !a->alpha_link.self_reference||c->shader_scope||c->shader_parameter_inflight||c->shader_global_write||
   c->shader_count!=5||c->shader_constructed!=5)return false;
 *k=(MarvelPriorProofKey){0};
 const void*const ptr[]={a,r,e,p,&e->metadata,e->native_effect,r->source_init,g,b,b->device,b->resources,b->statics,
   b->index_buffer_field,b->index_buffer.native,b->statics->index_data,r->source_alpha_field,
   g->rows,g->actual_device,g->lock,c->typed_global.loaded.rows,c->typed_global.stack.rows,&c->fna_global,
   a->alpha_link.self_reference,e->current_technique,p->current_technique,&c->source_context_state,
   b->sprite_effect,b->sprite_matrix_transform,b->sprite_effect_pass,c->source_pixel_renderer};
 const uint64_t ids[]={a->generation,a->storage,a->serial,(uint64_t)c->thread,g->device_identity,g->generation,
   g->list_identity,g->lock_identity,g->count,g->capacity,a->globals.current,a->globals.step_live,
   c->source_context_state.manager,c->source_context_state.generation,c->source_context_state.loading_state,
   c->typed_global.manager,c->typed_global.generation,c->typed_global.loaded.count,c->typed_global.stack.count,
   c->fna_global.loaded_count,c->fna_global.disposable_count,e->source_identity,e->native_identity,p->source_identity,p->device_identity,
   b->identity,b->generation,b->index_buffer.identity,b->index_buffer.native_identity,b->statics->index_data_identity,
   a->alpha_routine_count,a->alpha_allocation_count,c->shader_count};
 for(unsigned i=0;i<sizeof ptr/sizeof *ptr;i++)k->pointers[i]=ptr[i];
 for(unsigned i=0;i<sizeof ids/sizeof *ids;i++)k->words[i]=ids[i];
 for(unsigned i=0;i<5;i++){
  const MarvelSourceRendererShader*w=c->source_shader+i;const MarvelSourceRendererEffect*v=c->source_effect+i;
  if(c->renderer_shader_field[i]!=w||w->effect!=v||!w->loaded||v->device!=r)return false;
  k->pointers[30+i]=w;k->pointers[35+i]=v;k->pointers[40+i]=v->graphics_resource.self_reference;
  k->words[33+i]=w->identity;k->words[38+i]=v->identity;k->words[43+i]=v->native_effect;
 }
 return true;
}
static bool alpha_scope_full(void*u){return alpha_prior_source_programs(u,false);}
static bool alpha_scope_nested(void*u){NativeApp*a=u;return marvel_original_alpha_effect_owns(&a->alpha_effect,&a->alpha_effect,a->alpha_identity);}
#endif
static bool alpha_prior_or_scope(NativeApp*a,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(a->saving_prefix_scope&&a->process.thread!=SDL_ThreadID())return false;
 if(a->alpha_prior_scope.running){
  MarvelPriorProofKey k={0};
  if(p!=&a->alpha_programs||e!=&a->alpha_effect||id!=a->alpha_program_id||e->constructing||
     !alpha_scope_capture(a,&k)){a->alpha_prior_scope.invalid=true;return false;}
  bool ok=marvel_prior_proof_reuse(&a->alpha_prior_scope,&k);
  if(ok){++a->alpha_prior_scope_hits;if(a->alpha_prior_scope_hits==1||!(a->alpha_prior_scope_hits&31))SVTRACE(751,a->alpha_prior_scope_hits);}
  return ok;
 }
#endif
 return alpha_prior_source_programs(a,e->constructing);
}
