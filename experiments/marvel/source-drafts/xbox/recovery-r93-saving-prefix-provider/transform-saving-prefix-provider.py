from pathlib import Path
import sys
q=Path(sys.argv[1]);s=q/'egr-stage/experiments/marvel'
def edit(p,pairs):
 v=p.read_text()
 for a,b in pairs:
  assert v.count(a)==1,(str(p),a[:80],v.count(a))
  v=v.replace(a,b)
 p.write_text(v)
edit(s/'marvel_product_frontend_disc_provider.h',[
(' MarvelRetainedAnimOwner master;',''' MarvelRetainedAnimOwner master;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* Explicit exact named Saving source-prefix content authority only,
    never advertises or accepts the historical fixed product master100. */
 MarvelCookedBytes saving_prefix_manifest;
 bool saving_prefix;
#endif'''),
(' MarvelProductProcessCtor*,MarvelStage01NativeBootRuntime*,MarvelProductGlobalServices*,MarvelProductFrontendContentOwner*,size_t view_capacity);',''' MarvelProductProcessCtor*,MarvelStage01NativeBootRuntime*,MarvelProductGlobalServices*,MarvelProductFrontendContentOwner*,size_t view_capacity);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_frontend_disc_prepare_saving_prefix(MarvelProductFrontendDiscProvider*,const MarvelProductFrontendDiscSourceOps*,
 MarvelProductProcessCtor*,MarvelStage01NativeBootRuntime*,MarvelProductGlobalServices*,MarvelProductFrontendContentOwner*,size_t view_capacity);
#endif''')])
edit(s/'marvel_product_frontend_disc_provider.c',[
(' MarvelProductFrontendDiscProvider*p=u;return epoch(p,g)&&m==&p->master&&m->accepted_manifest&&m->count==100;',''' MarvelProductFrontendDiscProvider*p=u;
 if(!epoch(p,g)||m!=&p->master||!m->accepted_manifest)return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(p->saving_prefix)return p->saving_prefix_manifest.data&&p->saving_prefix_manifest.size==267&&
  m->count==1&&m->assets&&m->assets[0].source_key&&!strcmp(m->assets[0].source_key,"Animations/Menu/Saving/Saving")&&
  m->assets[0].native_key&&!strcmp(m->assets[0].native_key,"anim/Animations/Menu/Saving/Saving.anm");
#endif
 return m->count==100;'''),
('bool marvel_product_frontend_disc_prepare(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscSourceOps*s,\n MarvelProductProcessCtor*c,MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*g,MarvelProductFrontendContentOwner*f,size_t cap){','''static bool prepare_disc_scope(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscSourceOps*s,
 MarvelProductProcessCtor*c,MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*g,MarvelProductFrontendContentOwner*f,size_t cap,bool saving_prefix){'''),
(' MarvelCookedBytes m={0};\n if(!epoch(p,p->generation)||!digest(master_digest,p->master_sha)||!digest(controller_digest,p->controller_sha)||\n    !read_manifest(master_key,p->master_sha,&m)||!marvel_retained_anim_manifest_read(&p->master,m)||p->master.count!=100||\n    !read_manifest("manifest/ScopeController.mcbt",p->controller_sha,&p->controller_manifest))goto fail;\n free((void*)m.data);m=(MarvelCookedBytes){0};',''' MarvelCookedBytes m={0};
 const char*path=master_key,*expected=master_digest;size_t count=100;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(saving_prefix){path="manifest/ScopeSaving.manb";expected="61fffc636a991324598764ba3712e2813fe16543ffe1b2fd52ab3471a0d9428c";count=1;}
#else
 if(saving_prefix)goto fail;
#endif
 if(!epoch(p,p->generation)||!digest(expected,p->master_sha)||!digest(controller_digest,p->controller_sha)||
    !read_manifest(path,p->master_sha,&m)||!marvel_retained_anim_manifest_read(&p->master,m)||p->master.count!=count||
    !read_manifest("manifest/ScopeController.mcbt",p->controller_sha,&p->controller_manifest))goto fail;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(saving_prefix){
  if(m.size!=267||strcmp(p->master.assets[0].source_key,"Animations/Menu/Saving/Saving")||
    strcmp(p->master.assets[0].native_key,"anim/Animations/Menu/Saving/Saving.anm"))goto fail;
  p->saving_prefix=true;p->saving_prefix_manifest=m;m=(MarvelCookedBytes){0};
 }
#endif
 free((void*)m.data);m=(MarvelCookedBytes){0};'''),
('fail:free((void*)m.data);free((void*)p->controller_manifest.data);marvel_retained_anim_owner_release(&p->master);p->failed=true;return false;\n}','''fail:free((void*)m.data);free((void*)p->controller_manifest.data);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 free((void*)p->saving_prefix_manifest.data);p->saving_prefix_manifest=(MarvelCookedBytes){0};
#endif
 marvel_retained_anim_owner_release(&p->master);p->failed=true;return false;
}
bool marvel_product_frontend_disc_prepare(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscSourceOps*s,
 MarvelProductProcessCtor*c,MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*g,MarvelProductFrontendContentOwner*f,size_t cap){
 return prepare_disc_scope(p,s,c,b,g,f,cap,false);
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_frontend_disc_prepare_saving_prefix(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscSourceOps*s,
 MarvelProductProcessCtor*c,MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*g,MarvelProductFrontendContentOwner*f,size_t cap){
 return prepare_disc_scope(p,s,c,b,g,f,cap,true);
}
#endif''')])
edit(s/'marvel_saving_source_owner.h',[
(' MarvelRetainedAnimOwner master;',' MarvelRetainedAnimOwner master;\n MarvelRetainedAnimOwner *master_ref;')])
edit(s/'marvel_saving_source_owner.c',[
(' if(!marvel_retained_anim_manifest_read(&s->master,manifest)||!marvel_retained_anim_bind_shared_lock(&s->master,lock)||s->master.count!=1||\n !same_key((MarvelCookedBytes){(const uint8_t*)s->master.assets[0].source_key,strlen(s->master.assets[0].source_key)})||\n !marvel_frontend_retained_anim_prepare(&s->views,&s->master,s,original_asset,1))return false;',''' if(b->disc->saving_prefix){
  /* Same exact prefix file and retained process native owner.
     No second MANB parse, physical import, or fabricated product master. */
  if(manifest.data!=b->disc->saving_prefix_manifest.data||manifest.size!=b->disc->saving_prefix_manifest.size||
     b->disc->master.shared_lock!=lock||!b->disc->master.accepted_manifest)return false;
  s->master_ref=&b->disc->master;
 }else{
  if(!marvel_retained_anim_manifest_read(&s->master,manifest)||!marvel_retained_anim_bind_shared_lock(&s->master,lock))return false;
  s->master_ref=&s->master;
 }
 MarvelRetainedAnimOwner*m=s->master_ref;
 if(!m||m->count!=1||!same_key((MarvelCookedBytes){(const uint8_t*)m->assets[0].source_key,strlen(m->assets[0].source_key)})||
 !marvel_frontend_retained_anim_prepare(&s->views,m,s,original_asset,1))return false;'''),
('marvel_retained_anim_load_paged(&s->master,k,a->decoded,s->process->generation)','marvel_retained_anim_load_paged(s->master_ref,k,a->decoded,s->process->generation)')])
edit(s/'marvel_product_native_context_main.c',[
(' unsigned saving_guid_visits;',' unsigned saving_guid_visits;\n bool saving_prefix_scope;'),
(' size_t n=0;void*manifest=dataReadFile("manifest/ScopeSaving.manb",&n);\n if(!manifest||n!=267){free(manifest);return false;}a->saving_manifest=(MarvelCookedBytes){manifest,n};',''' if(a->saving_prefix_scope){
  if(!a->disc.saving_prefix||a->disc.saving_prefix_manifest.size!=267)return false;
  a->saving_manifest=a->disc.saving_prefix_manifest;
 }else{
  size_t n=0;void*manifest=dataReadFile("manifest/ScopeSaving.manb",&n);
  if(!manifest||n!=267){free(manifest);return false;}a->saving_manifest=(MarvelCookedBytes){manifest,n};
 }'''),
(' if(!marvel_product_frontend_disc_prepare(&a->disc,&a->disc_ops,&a->process,&a->boot,&a->globals,&a->frontend,512))return false;','''#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(a->saving_prefix_scope){
  if(!marvel_product_frontend_disc_prepare_saving_prefix(&a->disc,&a->disc_ops,&a->process,&a->boot,&a->globals,&a->frontend,512))return false;
 }else
#endif
 if(!marvel_product_frontend_disc_prepare(&a->disc,&a->disc_ops,&a->process,&a->boot,&a->globals,&a->frontend,512))return false;'''),
('a->process.saving_cache.phase==10&&q&&p&&marvel_saving_source_owns_initialized','a->process.saving_cache.phase==10&&q&&!q->disposed&&p&&marvel_saving_source_owns_initialized')])
edit(s/'marvel_product_frontend_disc_provider.c',[
('bool marvel_product_frontend_disc_create_context(void*u,const MarvelBootContextRequest*q){','''bool marvel_product_frontend_disc_create_context(void*u,const MarvelBootContextRequest*q){
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelProductFrontendDiscProvider*prefix=u;
 if(prefix&&prefix->saving_prefix)return false;
#endif''')])
