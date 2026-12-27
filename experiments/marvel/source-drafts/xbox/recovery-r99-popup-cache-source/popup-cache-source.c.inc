/* Original next #13895 Popup Load<GameMenu>, same global ContentManager
   and actual retained #9777 stack. Saving remains separately durable.
   This narrow diagnostic stops at actual unsupported Info texture setter. */
static const char popup_key[]="Menu/Project/Popup";
static const char popup_manifest[]="D:/Content/Menu/Project/Popup.zpbn";
static const char warning_key[]="Menu\\Window\\CountdownNinePatch";
static const char warning_cache_key[]="menu/window/countdownninepatch";
static const char warning_binary[]="D:/Content/Menu/Window/CountdownNinePatch.zpbn";
static const char warning_json[]="D:/Content/Menu/Window/CountdownNinePatch.zjson";
static const char warning_xnb[]="D:/Content/Menu/Window/CountdownNinePatch.zxnb";
static bool popup_source_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext c={0};
 return same_thread(p)&&p->source_pixel_renderer&&p->typed_disc&&p->typed_global.initialized&&
  p->source->owns_actual_early_menu_route&&p->source->owns_actual_warning_texture&&
  p->early_menu_phase==4&&p->saving_cache.phase==10&&!p->saving_cache.failed&&!p->saving_cache.nested_locked&&
  marvel_product_process_early_menu_owns_completed(p,0,p->early_menu_item,p->early_menu_source,p->early_menu_content)&&
  marvel_product_process_saving_owns_anim(p,p->saving_cache.animation,p->saving_cache.anim_identity)&&
  marvel_product_process_saving_owns_texture(p,p->saving_cache.texture,p->saving_cache.texture_identity)&&
  marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&!s.context&&!s.worker&&!s.worker_alive&&
  !s.handed_off&&!s.editor&&!s.use_global_content&&!s.serializing&&
  marvel_product_frontend_disc_read_context(p->typed_disc,&c)&&c.global&&!c.context&&c.manager==p->typed_global.manager&&
  p->source_static_dlc&&!p->source_static_dlc->count&&p->source_initial_preloaded_names&&!p->source_initial_preloaded_names->count&&
  p->source_manifest.initialized&&p->shader_count==5&&p->shader_constructed==5&&!p->shader_scope&&
  p->source->owns_actual_early_menu_route(p->source->ctx,p,1,false);
}
static bool popup_source_bytes(const MarvelProductProcessCtor*p,MarvelCookedBytes b,uint64_t content){
 if(!p||!p->typed_disc||!content||!b.data||b.size!=3452)return false;
 const MarvelProductEarlyMenuRead*r=p->typed_disc->early_menu+1;
 return r->identity==content&&r->manager==p->typed_global.manager&&r->source.data==b.data&&r->source.size==b.size&&
  marvel_stage01_product_global_content_owns(p->content,sc_bytes(popup_key),b,p->generation)&&
  mrpc_sha(b,"c86620bf80e0d6b0d662da1abde480680d46aca720d9069c888928c4d396341e");
}
bool marvel_product_process_popup_menu_begin(MarvelProductProcessCtor*p,MarvelSourceObjectCacheItem**out){
 SDL_mutex*m=NULL;const MarvelSourceObjectCacheItem*prior=NULL;
 if(!out||*out||!popup_source_scope(p)||p->popup_menu_phase||p->popup_menu_item||p->paris_object_scope!=3||
  !marvel_product_process_content_monitor_read(p,&m)||!marvel_source_object_cache_lookup(&p->typed_global,"menu/project/popup",&prior)||prior||
  SDL_TryLockMutex(m))return false;
 MarvelSourceObjectCacheItem*parent=p->saving_cache.texture_item;
 bool ok=parent&&p->typed_global.loaded.count==276&&p->typed_global.stack.count==277&&p->typed_global.stack.rows[276]==parent&&
  parent->object_identity&&p->fna_global.loaded_count==268&&p->fna_global.disposable_count==268&&p->content->count==9&&
  !p->typed_disc->early_menu[1].identity&&marvel_source_object_cache_lookup(&p->typed_global,"menu/project/popup",&prior)&&!prior&&
  p->source->owns_actual_early_menu_route(p->source->ctx,p,1,true)&&source_asset_notice(p,"GameMenu","Popup",false)&&
  marvel_source_object_cache_begin(&p->typed_global,"menu/project/popup","Popup",SDL_GetTicks(),&p->popup_menu_item)&&p->popup_menu_item->parent==parent;
 if(ok){p->popup_menu_phase=1;ok=sc_probe(p,popup_manifest,true);}
 if(ok){p->popup_menu_phase=2;*out=p->popup_menu_item;return true;}
 (void)SDL_UnlockMutex(m);return fail(p);
}
bool marvel_product_process_popup_menu_owns_raw(const MarvelProductProcessCtor*p){
 return popup_source_scope(p)&&p->popup_menu_phase==2&&p->popup_menu_item&&p->typed_global.stack.count==278&&
  p->typed_global.stack.rows[277]==p->popup_menu_item&&!p->popup_menu_item->object&&!p->popup_menu_item->object_identity&&
  !p->popup_menu_item->elapsed_ms&&p->paris_object_scope==3;
}
bool marvel_product_process_popup_menu_binary(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 if(!marvel_product_process_popup_menu_owns_raw(p)||item!=p->popup_menu_item||!popup_source_bytes(p,b,content))return false;
 p->popup_menu_content=content;p->popup_menu_source=b;p->paris_object_scope=2;p->popup_menu_phase=3;return true;
}
bool marvel_product_process_popup_menu_owns_read(const MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 const MarvelSourceObjectCacheItem*loaded=NULL;
 return popup_source_scope(p)&&p->popup_menu_phase==3&&item&&item==p->popup_menu_item&&p->typed_global.stack.count>=278&&
  p->typed_global.stack.rows[277]==item&&item->parent==p->saving_cache.texture_item&&marvel_source_object_cache_owns_item(&p->typed_global,item)&&
  !item->object&&!item->object_identity&&!item->elapsed_ms&&marvel_source_object_cache_lookup(&p->typed_global,"menu/project/popup",&loaded)&&!loaded&&
  (p->paris_object_scope==2||p->paris_object_scope==1)&&p->popup_menu_content==content&&p->popup_menu_source.data==b.data&&
  p->popup_menu_source.size==b.size&&popup_source_bytes(p,b,content);
}
static bool warning_base(const MarvelProductProcessCtor*p){
 const MarvelSourcePopupWarningCache*s=p?&p->warning_cache:NULL;const MarvelRecursiveMenuReader*r=s?s->recursive:NULL;const MarvelRecursiveMenuRow*q=s?s->row:NULL;
 return s&&!s->failed&&popup_source_scope(p)&&p->popup_menu_phase==3&&r&&q&&r->prepared&&!r->failed&&r->running&&
  r->root&&r->root->disc==p->typed_disc&&r->root->early_scope&&r->root->early_kind==MARVEL_EARLY_MENU_POPUP&&
  r->root->item==p->popup_menu_item&&r->root->locked&&r->root->phase==MMG_READ&&r->current==q&&r->visit==MRMV_NINE_TEXTURE&&
  q==r->rows+1&&q->control==r->tree->node+1&&q->type==MRM_NINE&&q->base_read&&q->field_count==6&&!q->read_complete&&
  r->completed==1&&r->constructed==2&&r->root->root_count==1&&marvel_cooked_string_equals(q->name,"Warning")&&
  s->key.data==q->texture_path.data&&s->key.size==q->texture_path.size&&marvel_cooked_string_equals(s->key,warning_key)&&
  marvel_product_process_popup_menu_owns_read(p,p->popup_menu_item,p->popup_menu_source,p->popup_menu_content);
}
static bool warning_unlock(MarvelProductProcessCtor*p){
 MarvelSourcePopupWarningCache*s=&p->warning_cache;if(!s->nested_locked)return false;
 s->nested_locked=false;return SDL_UnlockMutex(p->paris_content_monitor)==0;
}
bool marvel_product_process_warning_abort(MarvelProductProcessCtor*p){
 if(!p||p->thread!=SDL_ThreadID()||!p->warning_cache.nested_locked||!p->paris_content_monitor)return false;
 bool unlocked=warning_unlock(p);p->warning_cache.failed=true;p->failed=true;return unlocked;
}
static bool warning_fail(MarvelProductProcessCtor*p){
 if(p&&p->warning_cache.nested_locked)(void)marvel_product_process_warning_abort(p);
 if(p){p->warning_cache.failed=true;p->failed=true;}return false;
}
static bool warning_manifest(const MarvelProductProcessCtor*p,uint64_t manager,const char*path){
 const MarvelSourcePopupWarningCache*s=&p->warning_cache;
 return warning_base(p)&&s->nested_locked&&p->paris_object_scope==1&&manager==p->typed_global.manager&&
  ((s->phase==1&&!strcmp(path,warning_binary))||(s->phase==2&&!strcmp(path,warning_json))||(s->phase==3&&!strcmp(path,warning_xnb)));
}
bool marvel_product_process_warning_texture_begin(MarvelProductProcessCtor*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelProductMenuTextureContent*owner,MarvelCookedBytes k,MarvelSourceObjectCacheItem**out){
 if(!p||!r||!q||!owner||!out||*out||p->warning_cache.phase||p->warning_cache.recursive||
  !popup_source_scope(p)||p->popup_menu_phase!=3||p->paris_object_scope!=1||!marvel_recursive_menu_owns_asset_visit(r,q,MRMV_NINE_TEXTURE,k)||
  !marvel_cooked_string_equals(k,warning_key))return false;
 MarvelSourcePopupWarningCache*s=&p->warning_cache;s->recursive=r;s->row=q;s->owner=owner;s->key=k;
 if(!warning_base(p))return warning_fail(p);
 const MarvelSourceObjectCacheItem*prior=NULL;const MarvelFnaObjectEntry*fna=NULL;
 if(!marvel_source_object_cache_lookup(&p->typed_global,warning_cache_key,&prior)||prior||
  !marvel_source_fna_lookup(&p->fna_global,warning_key,&fna)||fna||SDL_TryLockMutex(p->paris_content_monitor))return warning_fail(p);
 s->nested_locked=true;
 if(p->typed_global.loaded.count!=276||p->typed_global.stack.count!=278||p->typed_global.stack.rows[277]!=p->popup_menu_item||
  p->fna_global.loaded_count!=268||p->fna_global.disposable_count!=268||p->content->count!=10||
  !source_asset_notice(p,"Texture2D","CountdownNinePatch",false)||
  !marvel_source_object_cache_begin(&p->typed_global,warning_cache_key,"CountdownNinePatch",SDL_GetTicks(),&s->item)||s->item->parent!=p->popup_menu_item)return warning_fail(p);
 s->phase=1;if(!sc_probe(p,warning_binary,false)||p->source_json_assembly||p->source_global_compressed_json_cache||p->source_global_compressed_json_identity)return warning_fail(p);
 s->phase=2;if(!sc_probe(p,warning_json,false))return warning_fail(p);s->phase=3;if(!sc_probe(p,warning_xnb,true))return warning_fail(p);
 *out=s->item;return true;
}
bool marvel_product_process_warning_texture_read(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,MarvelProductMenuTextureContent*owner,MarvelCookedBytes*raw,MarvelCookedBytes*decoded,uint64_t*content){
 if(!p||!warning_base(p)||!raw||raw->data||raw->size||!decoded||decoded->data||decoded->size||!content||*content)return false;
 MarvelSourcePopupWarningCache*s=&p->warning_cache;
 if(s->phase!=3||!s->nested_locked||p->paris_object_scope!=1||item!=s->item||owner!=s->owner||s->raw.data||s->decoded.data)return warning_fail(p);
 uint8_t*d=malloc(2390);MarvelCookedBytes b={0},x={0};uint64_t gen=0;
 if(!d||!marvel_product_menu_texture_read_warning_raw(owner,&b,&gen)||gen!=p->generation||
  !marvel_warning_source_texture_decode(b,d,2390,&x)||!sc_identity(p,&s->content)){free(d);return warning_fail(p);}
 s->raw=b;s->decoded=x;s->phase=4;*raw=b;*decoded=x;*content=s->content;return true;
}
bool marvel_product_process_warning_texture_register(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,const void*object,uint64_t id){
 if(!p||!warning_base(p))return false;MarvelSourcePopupWarningCache*s=&p->warning_cache;MarvelSourceGraphicsResources*g=p->source_pixel_renderer->source_resources;size_t count=0;
 if(s->phase!=4||!s->nested_locked||p->paris_object_scope!=1||item!=s->item||!object||!id||id==s->content||s->object||!g||
  !p->source->owns_actual_warning_texture(p->source->ctx,p,object,id,false)||!marvel_source_graphics_resources_count(g,&count)||count!=276||
  !marvel_source_graphics_resources_add(g,object,id,&s->link))return warning_fail(p);
 s->object=object;s->identity=id;s->phase=5;return true;
}
bool marvel_product_process_warning_owns_texture(const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 if(!same_thread(p))return false;const MarvelSourcePopupWarningCache*s=&p->warning_cache;const MarvelSourceObjectCacheItem*i=NULL;
 MarvelSourceGraphicsResources*g=p->source_pixel_renderer?p->source_pixel_renderer->source_resources:NULL;
 return s->phase==6&&!s->failed&&object&&id&&s->object==object&&s->identity==id&&g&&s->item&&s->item->parent==p->popup_menu_item&&
  p->typed_global.stack.count>=279&&p->typed_global.stack.rows[278]==s->item&&
  marvel_source_object_cache_lookup(&p->typed_global,warning_cache_key,&i)&&i==s->item&&i->object==object&&i->object_identity==id&&
  marvel_source_fna_owns(&p->fna_global,warning_key,object,id,MFNA_TEXTURE2D)&&marvel_source_graphics_resources_owns(g,object,id,&s->link)&&
  s->content&&s->raw.size==111&&s->decoded.size==2389;
}
bool marvel_product_process_warning_texture_publish(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,const void*object,uint64_t id){
 if(!p||!warning_base(p))return false;MarvelSourcePopupWarningCache*s=&p->warning_cache;MarvelSourceGraphicsResources*g=p->source_pixel_renderer->source_resources;size_t count=0;
 const MarvelFnaObjectEntry*fna=NULL;
 if(s->phase!=5||!s->nested_locked||p->paris_object_scope!=1||item!=s->item||object!=s->object||id!=s->identity||
  !marvel_source_graphics_resources_count(g,&count)||count!=277||!marvel_source_graphics_resources_owns(g,object,id,&s->link)||
  !p->source->owns_actual_warning_texture(p->source->ctx,p,object,id,true)||!marvel_source_fna_lookup(&p->fna_global,warning_key,&fna)||fna)return warning_fail(p);
 uint64_t start=item->started_ms;
 if(!marvel_source_fna_publish(&p->fna_global,warning_key,object,id,MFNA_TEXTURE2D)||
  !marvel_source_object_cache_publish(&p->typed_global,s->item,object,id,start+(uint32_t)(SDL_GetTicks()-(uint32_t)start))||
  !source_asset_notice(p,"Texture2D","CountdownNinePatch",true))return warning_fail(p);
 s->phase=6;if(p->typed_global.loaded.count!=277||p->typed_global.stack.count!=279||p->fna_global.loaded_count!=269||
  !marvel_product_process_warning_owns_texture(p,object,id)||!warning_unlock(p))return warning_fail(p);
 return true;
}
bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*p,bool read_ok){
 if(!p||p->thread!=SDL_ThreadID()||p->popup_menu_phase<2||p->popup_menu_phase>3||!p->paris_content_monitor)return false;
 if(p->warning_cache.nested_locked)(void)marvel_product_process_warning_abort(p);
 /* This explicit diagnostic never permits successful outer GameMenu return.
    Original exception finally releases actual Monitor, not source scope;
    no Obj/Time or DONE is manufactured. */
 (void)read_ok;bool unlocked=SDL_UnlockMutex(p->paris_content_monitor)==0;
 p->popup_menu_failed=true;p->failed=true;(void)unlocked;return false;
}
