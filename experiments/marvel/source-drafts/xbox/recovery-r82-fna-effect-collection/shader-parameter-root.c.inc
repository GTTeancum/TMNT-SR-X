/* Actual source-owned FNA constructor/retained parameter operations.
   The physical native program owner is the same already selected source
   disc owner; it is not the complete FNA collection by itself. */
static int shader_collection_index(const MarvelProductProcessCtor*p,const MarvelOriginalEffectParameterCollection*c){
 if(!p||!c)return -1;for(int i=0;i<5;i++)if(c==&p->source_effect[i].parameters)return i;return -1;
}
static bool shader_effect_physical(const MarvelProductProcessCtor*p,unsigned i){
 if(!same_thread(p)||i>=5||!p->source_pixel_renderer)return false;
 const MarvelSourceRendererEffect*v=p->source_effect+i;
 const MarvelOriginalEffectOwner*o=v->physical_owner;
 const MarvelOriginalEffectEntry*x=o?o->entries+i:NULL;
 return o&&o->generation==p->generation&&o->serial==p->serial&&o->installed>i&&
  x&&v->physical==x&&x->identity==v->native_effect&&v->native_effect&&
  v->device==p->source_pixel_renderer&&v->generation==p->generation&&v->identity&&v->sampler_map_identity&&
  v->identity!=v->sampler_map_identity&&!v->sampler_map_count&&v->original.data&&
  v->original.data==x->program.raw.data&&v->original.size==x->program.raw.size&&
  marvel_original_effect_owns((void*)o,shader_path(i),v->native_effect);
}
static bool shader_effect_cache(const MarvelProductProcessCtor*p,unsigned i){
 const MarvelSourceRendererEffect*v=p->source_effect+i;const MarvelSourceObjectCacheItem*it=NULL;
 return v->name&&!strcmp(v->name,shader_path(i))&&
  marvel_source_object_cache_lookup(&p->typed_global,shader_key(i),&it)&&it==p->shader_item[i]&&it&&it->object==v&&it->object_identity==v->identity&&
  marvel_source_fna_owns(&p->fna_global,shader_path(i),v,v->identity,MFNA_EFFECT);
}
static bool shader_effect_collection_owner(void*u,const MarvelOriginalEffectParameterCollection*c,bool constructing){
 MarvelProductProcessCtor*p=u;int j=shader_collection_index(p,c);
 if(j<0||!shader_effect_physical(p,(unsigned)j))return false;unsigned i=(unsigned)j;
 const MarvelSourceRendererEffect*v=p->source_effect+i;
 if(c->source_effect!=v||c->source_identity!=v->identity||c->sampler_map_identity!=v->sampler_map_identity||
  c->physical_owner!=v->physical_owner||c->entry!=v->physical||c->generation!=v->generation||c->ops!=&v->parameter_ops)return false;
 bool pending=p->shader_count==i&&p->shader_scope==i+1&&
   marvel_product_process_shader_owns_effect_read(p,p->source_pixel_renderer,shader_path(i));
 if(constructing)return pending&&c->constructing&&!p->source_effect[i].name;
 return pending||shader_effect_cache(p,i);
}
static bool shader_collection_register(void*u,MarvelOriginalEffectParameterCollection*c,MarvelOriginalEffectAllocationKind kind,const void*obj,unsigned ordinal,uint64_t*out){
 MarvelProductProcessCtor*p=u;int j=shader_collection_index(p,c);
 if(j<0||!out||*out||!obj||!kind||!shader_effect_collection_owner(u,c,true)||*p->serial==UINT64_MAX)return false;
 MarvelSourceRendererEffect*v=p->source_effect+j;
 if(v->allocation_count>=sizeof v->allocations/sizeof v->allocations[0])return false;
 for(size_t i=0;i<v->allocation_count;i++){
  if(v->allocations[i].object==obj||(v->allocations[i].kind==kind&&v->allocations[i].ordinal==ordinal))return false;
 }
 size_t i=v->allocation_count++;v->allocations[i].object=obj;v->allocations[i].kind=kind;
 v->allocations[i].ordinal=ordinal;v->allocations[i].identity=*out=++*p->serial;return true;
}
static bool shader_collection_alloc_owns(void*u,const MarvelOriginalEffectParameterCollection*c,MarvelOriginalEffectAllocationKind kind,const void*obj,unsigned ordinal,uint64_t id){
 MarvelProductProcessCtor*p=u;int j=shader_collection_index(p,c);
 if(j<0||!obj||!id||!shader_effect_collection_owner(u,c,false))return false;
 const MarvelSourceRendererEffect*v=p->source_effect+j;
 for(size_t i=0;i<v->allocation_count;i++){
  if(v->allocations[i].object==obj&&v->allocations[i].kind==kind&&v->allocations[i].ordinal==ordinal&&v->allocations[i].identity==id)return true;
 }return false;
}
static const char* shader_lookup_name(unsigned shader,unsigned phase){
 if(phase<3){static const char*base[]={"WorldViewProj","DiffuseColor","Timer"};return base[phase];}
 if(phase<5)return NULL; /* actual two base SetValue calls */
 if(shader==0){static const char*indexed[]={"PaletteTex","PaletteID"};return phase<7?indexed[phase-5]:NULL;}
 if(shader==1)return NULL;
 if(phase<8){static const char*font[]={"TextColor","TextOutline","TextureSize"};return font[phase-5];}
 if(shader==2){static const char*gradient[]={"TextColor2","GradientY","Smooth"};return phase<11?gradient[phase-8]:NULL;}
 if(shader==3){static const char*outline[]={"TextColor2","Is8Way"};return phase<10?outline[phase-8]:NULL;}
 return shader==4&&phase==8?"TextColor2":NULL;
}
static MarvelOriginalEffectParameter**shader_destination(MarvelSourceRendererShader*w,unsigned i,unsigned phase){
 if(phase==0)return &w->world_view_projection_param;if(phase==1)return &w->diffuse_color_param;if(phase==2)return &w->timer_param;
 if(i==0)return phase==5?&w->palette_texture_param:phase==6?&w->palette_id_param:NULL;
 if(i<2)return NULL;
 if(phase==5)return &w->text_color_param;if(phase==6)return &w->text_outline_param;if(phase==7)return &w->texture_size_param;
 if(phase==8)return &w->text_color2_param;
 if(i==2)return phase==9?&w->gradient_y_param:phase==10?&w->smooth_param:NULL;
 if(i==3&&phase==9)return &w->is8way_param;return NULL;
}
static unsigned shader_parameter_count(unsigned i){static const unsigned n[]={7,5,11,10,9};return i<5?n[i]:0;}
static bool shader_parameter_current(MarvelProductProcessCtor*p,const MarvelOriginalEffectParameterCollection*c,const void*s,uint64_t visit){
 int j=shader_collection_index(p,c);
 if(j<0||p->shader_scope||!p->shader_parameter_inflight||!visit||p->shader_parameter_visit!=visit||p->shader_count!=(unsigned)j)return false;
 const MarvelSourceRendererShader*w=p->source_shader+j;
 return s==w&&p->renderer_shader_field[j]==w&&w->effect==p->source_effect+j&&!w->loaded&&w->identity&&
  w->parameter_phase<shader_parameter_count((unsigned)j)&&shader_effect_collection_owner(p,c,false)&&
  marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT);
}
static bool shader_collection_find_owns(void*u,const MarvelOriginalEffectParameterCollection*c,const void*s,uint64_t visit,const char*key){
 MarvelProductProcessCtor*p=u;const MarvelSourceRendererShader*w=s;
 if(!shader_parameter_current(p,c,s,visit)||!key)return false;
 const char*expected=shader_lookup_name(p->shader_count,w->parameter_phase);
 return expected&&!strcmp(expected,key);
}
static bool shader_collection_set_owns(void*u,const MarvelOriginalEffectParameterCollection*c,const void*s,uint64_t visit,const MarvelOriginalEffectParameter*q,MarvelOriginalEffectSetKind kind,const float*value,size_t count){
 MarvelProductProcessCtor*p=u;const MarvelSourceRendererShader*w=s;
 if(!shader_parameter_current(p,c,s,visit)||!q)return false;
 if(!value)return false;
 if(w->parameter_phase==3&&q==w->world_view_projection_param&&kind==MOE_SET_MATRIX&&count==16){
  for(unsigned i=0;i<16;i++)if(value[i]!=(i%5==0?1.f:0.f))return false;return true;
 }
 if(w->parameter_phase==4&&q==w->diffuse_color_param&&kind==MOE_SET_VECTOR4&&count==4){
  for(unsigned i=0;i<4;i++)if(value[i]!=1.f)return false;return true;
 }return false;
}
static bool shader_effect_collection_construct(MarvelProductProcessCtor*p,unsigned i){
 MarvelSourceRendererEffect*v=p->source_effect+i;
 v->parameter_ops=(MarvelOriginalEffectParameterOps){.ctx=p,.owns_effect=shader_effect_collection_owner,
  .retain=shader_collection_register,.owns_allocation=shader_collection_alloc_owns,
  .owns_find=shader_collection_find_owns,.owns_set=shader_collection_set_owns};
 return shader_effect_physical(p,i)&&marvel_original_effect_parameters_construct(&v->parameters,&v->parameter_ops,
   v->physical_owner,v->physical,v,v->identity,v->sampler_map_identity);
}
bool marvel_product_process_shader_finish_parameters(MarvelProductProcessCtor*p,MarvelSourceRendererShader*w,unsigned i){
 if(!same_thread(p)||i>=5||p->shader_count!=i||w!=p->source_shader+i||w->effect!=p->source_effect+i||
    p->renderer_shader_field[i]!=w||w->sync_world_view||p->shader_parameter_inflight||w->parameter_phase||w->loaded||!shader_effect_cache(p,i))return false;
 MarvelOriginalEffectParameterCollection*c=&w->effect->parameters;
 if(!marvel_original_effect_parameters_owns(c,w->effect,w->effect->identity))return false;
 static const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},white[4]={1,1,1,1};
 for(unsigned phase=0;phase<shader_parameter_count(i);phase++){
  if(w->parameter_phase!=phase||*p->serial==UINT64_MAX)return false;
  p->shader_parameter_visit=++*p->serial;p->shader_parameter_inflight=true;
  bool ok=false;const char*key=shader_lookup_name(i,phase);
  MarvelOriginalEffectParameter**field=shader_destination(w,i,phase);
  if(key&&field)ok=marvel_original_effect_parameters_find(c,w,p->shader_parameter_visit,key,field);
  else if(phase==3&&w->world_view_projection_param)ok=marvel_original_effect_parameters_set_matrix(c,w,p->shader_parameter_visit,w->world_view_projection_param,identity);
  else if(phase==4&&w->diffuse_color_param)ok=marvel_original_effect_parameters_set_vector4(c,w,p->shader_parameter_visit,w->diffuse_color_param,white);
  p->shader_parameter_inflight=false;p->shader_parameter_visit=0;if(!ok)return false;w->parameter_phase++;
 }
 if(!marvel_original_effect_parameters_owns(c,w->effect,w->effect->identity)||!w->world_view_projection_param||!w->diffuse_color_param||
    w->world_view_projection_param->writes!=1||w->diffuse_color_param->writes!=1)return false;
 for(unsigned n=0;n<16;n++)if(w->world_view_projection_param->values[n]!=identity[n])return false;
 for(unsigned n=0;n<4;n++)if(w->diffuse_color_param->values[n]!=white[n])return false;
 return true;
}
