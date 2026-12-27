/* Actual #20061 first GameMenu SavingHUD through default global manager.
 * Popup is intentionally not admitted until actual nested Saving source
 * history and source Init/Reset/loading animator have been retained. */
static const char early_saving_key[]="Menu/Project/SavingHUD";
static const char early_saving_manifest[]="D:/Content/Menu/Project/SavingHUD.zpbn";
static bool saving_source_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext c={0};
 return same_thread(p)&&p->source_pixel_renderer&&p->typed_disc&&p->typed_global.initialized&&
  p->source->owns_actual_early_menu_route&&
  marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&!s.context&&!s.worker&&!s.worker_alive&&
  !s.handed_off&&!s.editor&&!s.use_global_content&&!s.serializing&&
  marvel_product_frontend_disc_read_context(p->typed_disc,&c)&&c.global&&!c.context&&c.manager==p->typed_global.manager&&
  p->source_static_dlc&&!p->source_static_dlc->count&&p->source_initial_preloaded_names&&!p->source_initial_preloaded_names->count&&
  p->source_manifest.initialized&&p->shader_count==5&&p->shader_constructed==5&&!p->shader_scope&&
  p->source->owns_actual_early_menu_route(p->source->ctx,p,0,false);
}
static bool saving_raw_not_retained(MarvelProductProcessCtor*p){
 MarvelStage01ProductGlobalContent*c=p?p->content:NULL;
 if(!c||!c->lock||SDL_LockMutex(c->lock))return false;
 bool ok=c->count==7&&c->count<=sizeof c->files/sizeof*c->files;
 for(size_t i=0;ok&&i<c->count;i++)ok=strcmp(c->files[i].key,early_saving_key)!=0;
 return SDL_UnlockMutex(c->lock)==0&&ok;
}
static bool saving_source_bytes(const MarvelProductProcessCtor*p,MarvelCookedBytes b,uint64_t content){
 if(!p||!p->typed_disc||!content||!b.data||b.size!=470)return false;
 const MarvelProductEarlyMenuRead*r=p->typed_disc->early_menu;
 if(r->identity!=content||r->manager!=p->typed_global.manager||r->source.data!=b.data||r->source.size!=b.size||
    !marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){(const uint8_t*)early_saving_key,sizeof early_saving_key-1},b,p->generation))return false;
 uint8_t sha[32];marvel_source_sha256(b.data,b.size,sha);
 static const char expect[]="b23aab7103263e2ec8a292d9471337c49b11ee174e66b5f36e40c6e6e33d305e",hex[]="0123456789abcdef";
 for(unsigned i=0;i<32;i++)if(expect[2*i]!=hex[sha[i]>>4]||expect[2*i+1]!=hex[sha[i]&15])return false;
 return true;
}
bool marvel_product_process_early_menu_begin(MarvelProductProcessCtor*p,unsigned k,MarvelSourceObjectCacheItem**out){
 SDL_mutex*m=NULL;const MarvelSourceObjectCacheItem*prior=NULL;
 if(k||!out||*out||!saving_source_scope(p)||p->early_menu_phase||p->early_menu_item||
    p->paris_object_scope!=3||!marvel_product_process_content_monitor_read(p,&m)||
    !marvel_source_object_cache_lookup(&p->typed_global,"menu/project/savinghud",&prior)||prior||SDL_TryLockMutex(m))return false;
 MarvelSourceObjectCacheItem*parent=p->shader_item[4];
 bool ok=parent&&p->typed_global.loaded.count==274&&p->typed_global.stack.count==274&&p->typed_global.stack.rows[273]==parent&&
  parent->object_identity&&p->fna_global.loaded_count==267&&p->fna_global.disposable_count==267&&
  saving_raw_not_retained(p)&&!p->typed_disc->early_menu[0].identity&&
  marvel_source_object_cache_lookup(&p->typed_global,"menu/project/savinghud",&prior)&&!prior&&
  p->source->owns_actual_early_menu_route(p->source->ctx,p,0,true)&&
  source_asset_notice(p,"GameMenu","SavingHUD",false)&&
  marvel_source_object_cache_begin(&p->typed_global,"menu/project/savinghud","SavingHUD",SDL_GetTicks(),&p->early_menu_item)&&
  p->early_menu_item->parent==parent;
 if(ok){p->early_menu_phase=1;bool exists=false;ok=marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,p->source_working_directory,early_saving_manifest,&exists)&&exists;}
 if(ok){p->early_menu_phase=2;*out=p->early_menu_item;return true;}
 (void)SDL_UnlockMutex(m);return fail(p);
}
bool marvel_product_process_early_menu_owns_raw(const MarvelProductProcessCtor*p,unsigned k){
 return !k&&saving_source_scope(p)&&p->early_menu_phase==2&&p->early_menu_item&&
  p->typed_global.stack.count==275&&p->typed_global.stack.rows[274]==p->early_menu_item&&
  !p->early_menu_item->object&&!p->early_menu_item->object_identity&&!p->early_menu_item->elapsed_ms&&p->paris_object_scope==3;
}
bool marvel_product_process_early_menu_binary(MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 if(!marvel_product_process_early_menu_owns_raw(p,k)||item!=p->early_menu_item||!saving_source_bytes(p,b,content))return false;
 p->early_menu_content=content;p->early_menu_source=b;p->paris_object_scope=2;p->early_menu_phase=3;return true;
}
bool marvel_product_process_early_menu_owns_read(const MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 const MarvelSourceObjectCacheItem*loaded=NULL;
 return !k&&saving_source_scope(p)&&p->early_menu_phase==3&&item&&item==p->early_menu_item&&
   p->typed_global.stack.count>=275&&p->typed_global.stack.rows[274]==item&&item->parent==p->shader_item[4]&&
   marvel_source_object_cache_owns_item(&p->typed_global,item)&&!item->object&&!item->object_identity&&!item->elapsed_ms&&
   marvel_source_object_cache_lookup(&p->typed_global,"menu/project/savinghud",&loaded)&&!loaded&&
   (p->paris_object_scope==2||p->paris_object_scope==1)&&p->early_menu_content==content&&
   p->early_menu_source.data==b.data&&p->early_menu_source.size==b.size&&saving_source_bytes(p,b,content);
}
bool marvel_product_process_early_menu_end(MarvelProductProcessCtor*p,unsigned k,bool read_ok){
 if(!p||k||p->thread!=SDL_ThreadID()||p->early_menu_phase<2||p->early_menu_phase>3||!p->paris_content_monitor)return false;
 bool ok=read_ok&&p->paris_object_scope==2&&marvel_product_process_early_menu_owns_read(p,k,p->early_menu_item,p->early_menu_source,p->early_menu_content)&&
    p->source->owns_actual_early_menu_return&&p->source->owns_actual_early_menu_return(p->source->ctx,p,k,p->early_menu_item,p->early_menu_source,p->early_menu_content);
 /* #9777 expressly excludes GameMenu from Obj, Time, TryAdd. Retain
  * real parent/children/loadingStack, successful #10502 restore and DONE only. */
 if(ok){p->paris_object_scope=3;ok=source_asset_notice(p,"GameMenu","SavingHUD",true);if(ok)p->early_menu_phase=4;}
 bool unlocked=SDL_UnlockMutex(p->paris_content_monitor)==0;
 return (ok&&unlocked)||fail(p);
}
bool marvel_product_process_early_menu_owns_completed(const MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 const MarvelSourceObjectCacheItem*loaded=NULL;
 return !k&&same_thread(p)&&p->early_menu_phase==4&&item&&item==p->early_menu_item&&p->early_menu_content==content&&
  p->early_menu_source.data==b.data&&p->early_menu_source.size==b.size&&saving_source_bytes(p,b,content)&&
  !item->object&&!item->object_identity&&!item->elapsed_ms&&p->typed_global.stack.count>=275&&p->typed_global.stack.rows[274]==item&&
  marvel_source_object_cache_owns_item(&p->typed_global,item)&&marvel_source_object_cache_lookup(&p->typed_global,"menu/project/savinghud",&loaded)&&!loaded;
}
