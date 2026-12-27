/* Original built-in AlphaTest source native CPU effect provider. Actual
   same retained device/resources preceding SpriteBatch and five named
   Shader.Load source fields; later OnApply/draw authorization stays strict. */
static bool alpha_prior_source_programs(NativeApp*a,bool constructing){
 MarvelProductProcessCtor*p=&a->process;MarvelProductBootRenderer*r=&a->render.renderer;size_t resources=0;
 if(!r->source_init||!r->source_resources||!r->source_sprite_batch_field||
    !r->owns_source_sprite_batch||!r->owns_source_sprite_batch(r)||p->shader_count!=5||p->shader_constructed!=5||
    p->shader_scope||p->shader_parameter_inflight||p->shader_global_write||
    !marvel_source_graphics_resources_count(r->source_resources,&resources)||resources<273||
    p->typed_global.loaded.count<274||p->typed_global.stack.count<274||p->fna_global.loaded_count<267)return false;
 if(constructing){
  MarvelProductContextSnapshot s={0};
  if(resources!=273||p->typed_global.loaded.count!=274||p->typed_global.stack.count!=274||p->fna_global.loaded_count!=267||
    !marvel_product_context_state_read(&p->source_context_state,&s)||s.context||s.worker||s.serializing||s.use_global_content)return false;
 }
 static const unsigned n[]={7,5,11,10,9};
 for(unsigned i=0;i<5;i++){
  MarvelSourceRendererShader*w=p->source_shader+i;MarvelSourceRendererEffect*v=p->source_effect+i;
  if(p->renderer_shader_field[i]!=w||!w->identity||!w->loaded||w->parameter_phase!=n[i]||w->effect!=v||
     v->device!=r||v->physical_owner!=&a->render.effects.effect||
     !marvel_source_graphics_resources_owns(r->source_resources,v,v->identity,&v->graphics_resource)||
     !marvel_original_effect_parameters_owns(&v->parameters,v,v->identity))return false;
 }
 return true;
}
static bool alpha_program_backend(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){
 NativeApp*a=u;MarvelProductBootRenderer*r=&a->render.renderer;
 if(!root(a)||!r->source_init||p!=&a->alpha_programs||e!=&a->alpha_effect||!id||id!=a->alpha_program_id||
    p->native_identity!=id||p->effect!=e||p->metadata!=&e->metadata||!e->metadata.complete||
    p->ops!=&a->alpha_program_ops||p->generation!=a->generation||p->source_identity!=e->source_identity||
    p->device_identity!=r->source_init->device_identity||!alpha_effect_owner(u,e,e->constructing)||
    !marvel_source_graphics_resources_owns(r->source_resources,e,e->source_identity,&a->alpha_link)||
    !alpha_prior_source_programs(a,e->constructing))return false;
 if(!e->constructing)return e->native_effect==p&&e->native_identity==id;
 return (!e->native_effect||e->native_effect==p)&&(!e->native_identity||e->native_identity==id);
}
static bool alpha_program_create_owns(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){
 NativeApp*a=u;return alpha_program_backend(u,p,e,id)&&p->preparing&&!p->prepared&&e->constructing&&!e->native_effect&&!p->selected&&!a->alpha_routine_count;
}
static const unsigned alpha_source_program_order[]={7,8,9,10,3,4,5,6,12,11};
static bool alpha_program_routine_shape(const MarvelOriginalAlphaPrograms*p,const MarvelAlphaRoutine*q,unsigned i){
 if(!p||!q||i>=10)return false;
 unsigned obj=alpha_source_program_order[i];const MarvelAlphaRawObject*raw=p->metadata->objects+obj;
 return q==p->routines+obj&&q->accepted&&q->object==obj&&raw->present&&raw->bytes.data&&
  q->bytes.data==raw->bytes.data&&q->bytes.size==raw->bytes.size&&q->preshader==raw->preshader&&
  q->preshader==(obj==11||obj==12)&&q->vertex==((obj>=3&&obj<=6)||obj==11);
}
static bool alpha_program_routine_owns(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelAlphaRoutine*q,uint64_t id){
 NativeApp*a=u;if(!q||!id||!alpha_program_backend(u,p,p->effect,p->native_identity)||q->identity!=id)return false;
 for(unsigned i=0;i<a->alpha_routine_count;i++)if(a->alpha_routines[i].routine==q&&a->alpha_routines[i].identity==id)
   return alpha_program_routine_shape(p,q,i);
 return false;
}
static bool alpha_program_routine_retain(void*u,MarvelOriginalAlphaPrograms*p,const MarvelAlphaRoutine*q,uint64_t*out){
 NativeApp*a=u;if(!out||*out||!p->preparing||p->prepared||!alpha_program_backend(u,p,p->effect,p->native_identity)||
   a->alpha_routine_count>=10||a->serial==UINT64_MAX||!alpha_program_routine_shape(p,q,a->alpha_routine_count)||q->identity)return false;
 size_t i=a->alpha_routine_count++;a->alpha_routines[i].routine=q;a->alpha_routines[i].identity=*out=++a->serial;return true;
}
static bool alpha_program_native_owns(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){
 NativeApp*a=u;if(!alpha_program_backend(u,p,e,id)||!p->prepared||p->preparing||p->failed||a->alpha_routine_count!=10)return false;
 for(unsigned i=0;i<10;i++){const MarvelAlphaRoutine*q=p->routines+alpha_source_program_order[i];if(!alpha_program_routine_owns(u,p,q,q->identity))return false;}
 return true;
}
static bool alpha_program_select_owns(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectTechnique*t){
 return alpha_program_native_owns(u,p,e,p->native_identity)&&e->constructing&&!e->current_technique&&!p->selected&&
  t==&e->technique&&t->identity&&t->pass.identity&&t->pass.index==0&&
  alpha_alloc_owns(u,e,MAE_TECHNIQUE,t,0,t->identity)&&alpha_alloc_owns(u,e,MAE_PASS,&t->pass,0,t->pass.identity);
}
/* Actual #3008 OnApply writes, native physical Apply/Draw and current
   raster route are separate source occurrences, deliberately unavailable. */
static bool alpha_program_apply(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectPass*pass,uint64_t v){(void)u;(void)p;(void)e;(void)pass;(void)v;return false;}
static bool alpha_program_activate(void*u,MarvelOriginalAlphaPrograms*p,const MarvelAlphaRoutine*v,const MarvelAlphaRoutine*f,const MarvelAlphaConstants*c,uint64_t n){(void)u;(void)p;(void)v;(void)f;(void)c;(void)n;return false;}
static bool alpha_program_active(void*u,const MarvelOriginalAlphaPrograms*p,uint64_t v){(void)u;(void)p;(void)v;return false;}
static bool alpha_program_draw(void*u,const MarvelOriginalAlphaPrograms*p,const void*d,uint64_t v){(void)u;(void)p;(void)d;(void)v;return false;}
static bool alpha_program_vertex(void*u,const MarvelOriginalAlphaPrograms*p,const void*d,const uint8_t*b,size_t n){(void)u;(void)p;(void)d;(void)b;(void)n;return false;}
static bool alpha_program_fragment(void*u,const MarvelOriginalAlphaPrograms*p,const void*d,const MarvelAlphaFragment*f){(void)u;(void)p;(void)d;(void)f;return false;}
static bool alpha_program_sample(void*u,const MarvelOriginalAlphaPrograms*p,const void*d,float x,float y,float out[4]){(void)u;(void)p;(void)d;(void)x;(void)y;(void)out;return false;}
static bool alpha_create_native(void*u,MarvelOriginalAlphaTestEffect*e,const MarvelAlphaMetadata*m,const void**native,uint64_t*id){
 NativeApp*a=u;
 if(!alpha_effect_owner(u,e,true)||m!=&e->metadata||!m->complete||!native||*native||!id||*id||a->alpha_program_id||
   a->serial==UINT64_MAX||!marvel_source_graphics_resources_owns(a->render.renderer.source_resources,e,e->source_identity,&a->alpha_link)||
   !alpha_prior_source_programs(a,true))return false;
 a->alpha_native_gate_reached=true;a->alpha_program_id=++a->serial;
 a->alpha_program_ops=(MarvelOriginalAlphaProgramOps){.ctx=a,.owns_create=alpha_program_create_owns,.retain_program=alpha_program_routine_retain,
  .owns_program=alpha_program_routine_owns,.owns_native=alpha_program_native_owns,.owns_select=alpha_program_select_owns,
  .owns_apply=alpha_program_apply,.activate=alpha_program_activate,.owns_active=alpha_program_active,.owns_draw=alpha_program_draw,
  .owns_vertex=alpha_program_vertex,.owns_fragment=alpha_program_fragment,.sample=alpha_program_sample};
 if(!marvel_original_alpha_programs_prepare(&a->alpha_programs,&a->alpha_program_ops,e,a->alpha_program_id))return false;
 *native=&a->alpha_programs;*id=a->alpha_program_id;return true;
}
static bool alpha_native_owns(void*u,const MarvelOriginalAlphaTestEffect*e,const void*n,uint64_t id){
 NativeApp*a=u;return n==&a->alpha_programs&&id==a->alpha_program_id&&marvel_original_alpha_programs_owns(&a->alpha_programs,e,id);
}
static bool alpha_read_native_values(void*u,const MarvelOriginalAlphaTestEffect*e,unsigned row,uint32_t**v,size_t*n){
 NativeApp*a=u;return alpha_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_alpha_programs_read_values(&a->alpha_programs,e,row,v,n);
}
static bool alpha_owns_native_values(void*u,const MarvelOriginalAlphaTestEffect*e,unsigned row,const uint32_t*v,size_t n){
 NativeApp*a=u;return alpha_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_alpha_programs_owns_values(&a->alpha_programs,e,row,v,n);
}
static bool alpha_select_technique(void*u,MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectTechnique*t){
 NativeApp*a=u;return alpha_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_alpha_programs_select(&a->alpha_programs,e,t);
}
