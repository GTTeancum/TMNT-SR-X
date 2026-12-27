/* Actual same source ContextManager.Init RenderTarget2D static fields. */
static bool source_context_target_current(void*u,const MarvelSourceContextTargets*s,bool constructing){
 MarvelProductBootRenderer*r=u;const MarvelProductProcessCtor*p=r&&r->services?r->services->binary_process:NULL;
 if(!p||!live(r)||!r->tail_ready||!r->source_init||!r->source_resources||s!=&r->source_context||
    s->device!=r->source_init||s->resources!=r->source_resources||s->renderer!=r||s->manager!=p->context||
    s->generation!=r->generation||s->serial!=r->serial||
    SDL_ThreadID()!=r->owner_thread)return false;
 if(constructing)return !r->outer_live&&!r->worker_live&&!r->in_frame&&
  !r->original_context_targets&&!r->post&&!r->display&&
  r->ops->owns_actual_context_manager_init(r->ops->ctx,r->services)&&
  r->owns_source_alpha_test&&r->owns_source_alpha_test(r,r->sampler_alpha);
 /* Source ctor completion callback before native r aliases are stored;
    later durable target ownership independently verifies both same aliases. */
 return s->completed&&((!r->original_context_targets&&!r->post&&!r->display&&
   r->ops->owns_actual_context_manager_init(r->ops->ctx,r->services))||
   (r->original_context_targets&&s->post_field&&s->display_field&&r->post==s->post_field->native&&r->display==s->display_field->native));
}
static bool source_context_target_native(void*u,const MarvelSourceContextTargets*s,unsigned slot,const MarvelSourceContextTarget*t,bool complete){
 if(!source_context_target_current(u,s,s->constructing)||slot>=2||t!=s->objects+slot||
    !t->identity||!t->native||!t->color||!t->color_identity||
    !marvel_source_graphics_resources_owns(s->resources,t,t->identity,&t->graphics_resource))return false;
 return tmnxOriginalContextNativeTargetOwns(s->device->device_identity,t->identity,slot,t->native,t->color,t->depth,complete);
}
static bool source_context_color(void*u,const MarvelSourceContextTargets*s,unsigned slot,MarvelSourceContextTarget*t,const void**native,const void**color,uint64_t*id){
 if(!source_context_target_current(u,s,true)||slot>=2||s->phase!=1+6*slot||t!=s->objects+slot||
    !t->identity||!native||*native||!color||*color||!id||*id||*s->serial==UINT64_MAX||
    !marvel_source_graphics_resources_owns(s->resources,t,t->identity,&t->graphics_resource))return false;
 const C3D_RenderTarget*actual=NULL;
 if(!tmnxOriginalContextColorCreate(s->device->device_identity,t->identity,slot,t->width,t->height,t->format,t->level_count,t->is_render_target,&actual,color)||!actual||!*color)return false;
 *native=actual;*id=++*s->serial;return true;
}
static bool source_context_msaa(void*u,const MarvelSourceContextTargets*s,unsigned slot,const MarvelSourceContextTarget*t,int request,int*out){
 return source_context_target_current(u,s,true)&&s->phase==2+6*slot&&t->color_created&&t->depth_format==2&&
  source_context_target_native(u,s,slot,t,false)&&
  tmnxOriginalContextMSAAQuery(s->device->device_identity,t->identity,slot,t->native,t->color,t->format,request,out);
}
static bool source_context_depth(void*u,const MarvelSourceContextTargets*s,unsigned slot,MarvelSourceContextTarget*t,const void**depth,uint64_t*id){
 if(!source_context_target_current(u,s,true)||s->phase!=3+6*slot||!source_context_target_native(u,s,slot,t,false)||
    !depth||*depth||!id||*id||*s->serial==UINT64_MAX)return false;
 if(!tmnxOriginalContextDepthCreate(s->device->device_identity,t->identity,slot,t->native,t->color,t->depth_format,t->multisample,t->usage,depth)||!*depth)return false;
 *id=++*s->serial;return true;
}
static bool construct_source_context_targets(MarvelProductBootRenderer*r){
 const MarvelProductProcessCtor*p=r->services->binary_process;
 if(!p||!p->context||r->source_context.constructing||r->source_context.completed||r->source_context.failed||
    !r->source_init||!r->source_resources||!r->owns_source_alpha_test||!r->owns_source_alpha_test(r,r->sampler_alpha))return false;
 r->source_context_ops=(MarvelSourceContextTargetOps){r,source_context_target_current,source_context_color,source_context_msaa,source_context_depth,source_context_target_native};
 if(!marvel_source_context_targets_construct(&r->source_context,&r->source_context_ops,r->source_init,r->source_resources,r,p->context,
  r->generation,r->serial,r->settings.logical_resolution[0],r->settings.logical_resolution[1]))return false;
 /* Source static fields stored by constructor in source order, native
    aliases become available to existing native renderer after both. */
 r->post=(C3D_RenderTarget*)r->source_context.post_field->native;
 r->display=(C3D_RenderTarget*)r->source_context.display_field->native;
 return true;
}
