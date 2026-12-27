#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Exact retained source visit: SavingHUD's only actual AnimatedObjectControl
 * source setter. No generic manager, asset path or source type override. */
static const char saving_anim_key[]="Animations/Menu/Saving/Saving";
static const char saving_anim_cache_key[]="animations/menu/saving/saving";
static const char saving_anim_manifest[]="D:/Content/Animations/Menu/Saving/Saving.zpbn";
static const char saving_texture_key[]="Animations\\Menu\\Saving\\SavingTexture";
static const char saving_texture_cache_key[]="animations/menu/saving/savingtexture";
static const char saving_texture_binary[]="D:/Content/Animations/Menu/Saving/SavingTexture.zpbn";
static const char saving_texture_json[]="D:/Content/Animations/Menu/Saving/SavingTexture.zjson";
static const char saving_texture_xnb[]="D:/Content/Animations/Menu/Saving/SavingTexture.zxnb";
static MarvelCookedBytes sc_bytes(const char*k){return (MarvelCookedBytes){(const uint8_t*)k,strlen(k)};}
static bool sc_identity(MarvelProductProcessCtor*p,uint64_t*out){
 if(!out||*out||!marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->serial<UINT64_MAX;if(ok)*out=++*p->serial;
 return marvel_product_global_services_identity_end(p->globals)&&ok;
}
static bool sc_base(const MarvelProductProcessCtor*p){
 const MarvelSourceSavingCache*s=p?&p->saving_cache:NULL;
 const MarvelRecursiveMenuReader*r=s?s->recursive:NULL;
 const MarvelRecursiveMenuRow*q=s?s->row:NULL;
 return s&&!s->failed&&saving_source_scope(p)&&p->early_menu_phase==3&&r&&q&&r->prepared&&!r->failed&&r->running&&
  r->root&&r->root->disc==p->typed_disc&&r->root->early_scope&&r->root->early_kind==MARVEL_EARLY_MENU_SAVING&&
  r->root->item==p->early_menu_item&&r->root->locked&&r->root->phase==MMG_READ&&r->current==q&&r->visit==MRMV_ANIMATION_PATH&&
  q==r->rows&&q->control==r->tree->node&&q->type==MRM_ANIM&&q->base_read&&!q->field_count&&!q->read_complete&&
  marvel_cooked_string_equals(q->name,"SaveIcon")&&
  s->key.data==q->animation_path.data&&s->key.size==q->animation_path.size&&
  marvel_cooked_string_equals(s->key,"Animations\\Menu\\Saving\\Saving")&&
  marvel_product_process_early_menu_owns_read(p,0,p->early_menu_item,p->early_menu_source,p->early_menu_content);
}
static bool sc_unlock(MarvelProductProcessCtor*p){
 MarvelSourceSavingCache*s=&p->saving_cache;
 if(!s->nested_locked)return false;
 s->nested_locked=false;return SDL_UnlockMutex(p->paris_content_monitor)==0;
}
bool marvel_product_process_saving_abort(MarvelProductProcessCtor*p){
 if(!p||p->thread!=SDL_ThreadID()||!p->saving_cache.nested_locked||!p->paris_content_monitor)return false;
 bool unlocked=sc_unlock(p);p->saving_cache.failed=true;p->failed=true;return unlocked;
}
static bool sc_fail(MarvelProductProcessCtor*p){
 if(p&&p->saving_cache.nested_locked)(void)marvel_product_process_saving_abort(p);
 if(p){p->saving_cache.failed=true;p->failed=true;}return false;
}
static bool sc_manifest(const MarvelProductProcessCtor*p,uint64_t manager,const char*path){
 const MarvelSourceSavingCache*s=&p->saving_cache;
 if(!sc_base(p)||!s->nested_locked||p->paris_object_scope!=1||manager!=p->typed_global.manager)return false;
 return (s->phase==1&&!strcmp(path,saving_anim_manifest))||
  (s->phase==5&&!strcmp(path,saving_texture_binary))||(s->phase==6&&!strcmp(path,saving_texture_json))||
  (s->phase==7&&!strcmp(path,saving_texture_xnb));
}
static bool sc_probe(MarvelProductProcessCtor*p,const char*path,bool expected){
 bool exists=!expected;
 return marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,p->source_working_directory,path,&exists)&&exists==expected;
}
bool marvel_product_process_saving_anim_begin(MarvelProductProcessCtor*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,MarvelSourceObjectCacheItem**out){
 if(!p||!r||!q||!out||*out||p->saving_cache.phase||p->saving_cache.recursive||!p->source->owns_actual_saving_object||
  !saving_source_scope(p)||p->early_menu_phase!=3||p->paris_object_scope!=1||
  !marvel_recursive_menu_owns_asset_visit(r,q,MRMV_ANIMATION_PATH,k)||
  !marvel_cooked_string_equals(k,"Animations\\Menu\\Saving\\Saving"))return false;
 MarvelSourceSavingCache*s=&p->saving_cache;s->recursive=r;s->row=q;s->key=k;
 if(!sc_base(p))return sc_fail(p);
 const MarvelSourceObjectCacheItem*prior=NULL;
 if(!marvel_source_object_cache_lookup(&p->typed_global,saving_anim_cache_key,&prior)||prior||
    SDL_TryLockMutex(p->paris_content_monitor))return sc_fail(p);
 s->nested_locked=true;
 if(p->typed_global.loaded.count!=274||p->typed_global.stack.count!=275||p->typed_global.stack.rows[274]!=p->early_menu_item||
  p->fna_global.loaded_count!=267||p->content->count!=8||
  !marvel_source_object_cache_lookup(&p->typed_global,saving_anim_cache_key,&prior)||prior||
  !source_asset_notice(p,"Animator2dData","Saving",false)||
  !marvel_source_object_cache_begin(&p->typed_global,saving_anim_cache_key,"Saving",SDL_GetTicks(),&s->anim_item)||
  s->anim_item->parent!=p->early_menu_item)return sc_fail(p);
 s->phase=1;if(!sc_probe(p,saving_anim_manifest,true))return sc_fail(p);
 s->phase=2;*out=s->anim_item;return true;
}
bool marvel_product_process_saving_anim_owns_raw(const MarvelProductProcessCtor*p,MarvelCookedBytes k){
 if(!p||!sc_base(p))return false;
 const MarvelSourceSavingCache*s=&p->saving_cache;
 return s->phase==2&&s->nested_locked&&p->paris_object_scope==1&&s->anim_item&&
  p->typed_global.stack.count==276&&p->typed_global.stack.rows[275]==s->anim_item&&
  !s->anim_item->object&&!s->anim_item->object_identity&&!s->anim_source.data&&
  marvel_cooked_string_equals(k,saving_anim_key);
}
bool marvel_product_process_saving_anim_read(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,MarvelOriginalBinaryReaders*binary,MarvelCookedBytes*out,uint64_t*content){
 if(!p||!out||out->data||out->size||!content||*content||!binary||
  !marvel_product_process_saving_anim_owns_raw(p,sc_bytes(saving_anim_key)))return false;
 MarvelSourceSavingCache*s=&p->saving_cache;
 if(item!=s->anim_item||binary!=s->recursive->root->binary||binary->process!=p||binary->monitor!=p->paris_content_monitor||
   !marvel_stage01_product_global_content_read_exact_saving(p->content,&s->anim_source)||s->anim_source.size!=1377||
   !marvel_stage01_product_global_content_owns(p->content,sc_bytes(saving_anim_key),s->anim_source,p->generation)||
   !sc_identity(p,&s->anim_content))return sc_fail(p);
 s->binary=binary;
 /* #10502 actual nested source scope1 saved and writing2 before #10505. */
 p->paris_object_scope=2;MarvelCookedReader input={.bytes=s->anim_source};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&input,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.Animator2dDataReadWriter"))return sc_fail(p);
 s->anim_reader=marvel_original_binary_readers_retained(binary,tag);
 if(!s->anim_reader||s->anim_reader->reader_type.type_def!=336||s->anim_reader->linked_type.assembly!=2||
    s->anim_reader->linked_type.type_def!=2841||!marvel_original_binary_readers_owns_registered(binary,s->anim_reader))return sc_fail(p);
 s->phase=3;*out=s->anim_source;*content=s->anim_content;return true;
}
static bool sc_anim_cached(const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 const MarvelSourceSavingCache*s=&p->saving_cache;const MarvelSourceObjectCacheItem*item=NULL;
 return s->phase>=4&&!s->failed&&object&&id&&object==s->animation&&id==s->anim_identity&&s->anim_item&&s->anim_content&&
  s->anim_identity!=s->anim_content&&s->binary&&s->anim_reader&&marvel_original_binary_readers_owns_registered(s->binary,s->anim_reader)&&
  s->anim_item->parent==p->early_menu_item&&p->typed_global.stack.count>=276&&p->typed_global.stack.rows[275]==s->anim_item&&
  marvel_source_object_cache_lookup(&p->typed_global,saving_anim_cache_key,&item)&&item==s->anim_item&&
  item->object==object&&item->object_identity==id&&marvel_stage01_product_global_content_owns(p->content,sc_bytes(saving_anim_key),s->anim_source,p->generation);
}
bool marvel_product_process_saving_owns_anim(const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 return same_thread(p)&&sc_anim_cached(p,object,id);
}
bool marvel_product_process_saving_anim_publish(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,const void*object,uint64_t id){
 if(!p||!sc_base(p))return false;MarvelSourceSavingCache*s=&p->saving_cache;
 if(s->phase!=3||!s->nested_locked||p->paris_object_scope!=2||item!=s->anim_item||!object||!id||id==s->anim_content||
  s->animation||!s->anim_reader||!marvel_original_binary_readers_owns_registered(s->binary,s->anim_reader)||
  !p->source->owns_actual_saving_object(p->source->ctx,p,0,object,id,true))return sc_fail(p);
 /* Actual successful #10503 returns the source object, restores scope1,
    then #9777 publishes Obj/Time and DONE before nested LoadTextures. */
 p->paris_object_scope=1;s->animation=object;s->anim_identity=id;
 uint64_t start=item->started_ms;
 if(!marvel_source_object_cache_publish(&p->typed_global,s->anim_item,object,id,start+(uint32_t)(SDL_GetTicks()-(uint32_t)start))||
   !source_asset_notice(p,"Animator2dData","Saving",true))return sc_fail(p);
 s->phase=4;if(!sc_anim_cached(p,object,id)||!sc_unlock(p))return sc_fail(p);
 return true;
}
bool marvel_product_process_saving_texture_begin(MarvelProductProcessCtor*p,const void*object,uint64_t id,MarvelSourceObjectCacheItem**out){
 if(!p||!out||*out||!sc_base(p)||p->paris_object_scope!=1||!sc_anim_cached(p,object,id))return false;
 MarvelSourceSavingCache*s=&p->saving_cache;const MarvelSourceObjectCacheItem*prior=NULL;const MarvelFnaObjectEntry*fna=NULL;
 if(s->phase!=4||s->nested_locked||s->texture_item||
   !marvel_source_object_cache_lookup(&p->typed_global,saving_texture_cache_key,&prior)||prior||
   !marvel_source_fna_lookup(&p->fna_global,saving_texture_key,&fna)||fna||
   SDL_TryLockMutex(p->paris_content_monitor))return sc_fail(p);
 s->nested_locked=true;
 if(p->typed_global.loaded.count!=275||p->typed_global.stack.count!=276||p->typed_global.stack.rows[275]!=s->anim_item||
  p->fna_global.loaded_count!=267||p->fna_global.disposable_count!=267||
  !source_asset_notice(p,"Texture2D","SavingTexture",false)||
  !marvel_source_object_cache_begin(&p->typed_global,saving_texture_cache_key,"SavingTexture",SDL_GetTicks(),&s->texture_item)||
  s->texture_item->parent!=s->anim_item)return sc_fail(p);
 s->phase=5;if(!sc_probe(p,saving_texture_binary,false))return sc_fail(p);
 /* Original #9782 reference default null; #9772 JSON dictionary not yet
    created by later source worker. Then #9793 actual .zjson absent. */
 if(p->source_json_assembly||p->source_global_compressed_json_cache||p->source_global_compressed_json_identity)return sc_fail(p);
 s->phase=6;if(!sc_probe(p,saving_texture_json,false))return sc_fail(p);
 s->phase=7;if(!sc_probe(p,saving_texture_xnb,true))return sc_fail(p);
 *out=s->texture_item;return true;
}
bool marvel_product_process_saving_texture_read(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes*raw,MarvelCookedBytes*decoded,uint64_t*content){
 if(!p||!sc_base(p)||!raw||raw->data||raw->size||!decoded||decoded->data||decoded->size||!content||*content)return false;
 MarvelSourceSavingCache*s=&p->saving_cache;
 if(s->phase!=7||!s->nested_locked||p->paris_object_scope!=1||item!=s->texture_item||s->texture_raw.data||s->texture_decoded.data)return sc_fail(p);
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/Animations/Menu/Saving/SavingTexture.zxnb","rb");
 if(!f)return sc_fail(p);
 uint8_t*b=malloc(713),*d=malloc(25790);
 bool ok=b&&d&&fread(b,1,713,f)==713&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);
 if(fclose(f))ok=false;
 if(!ok){free(b);free(d);return sc_fail(p);}
 MarvelCookedBytes r={b,713},x={0};
 if(!marvel_saving_source_texture_decode(r,d,25790,&x)||!sc_identity(p,&s->texture_content)){free(b);free(d);return sc_fail(p);}
 s->texture_raw=r;s->texture_decoded=x;s->phase=8;*raw=r;*decoded=x;*content=s->texture_content;return true;
}
bool marvel_product_process_saving_texture_register(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,const void*object,uint64_t id){
 if(!p||!sc_base(p))return false;MarvelSourceSavingCache*s=&p->saving_cache;
 MarvelSourceGraphicsResources*g=p->source_pixel_renderer->source_resources;size_t count=0;
 if(s->phase!=8||!s->nested_locked||p->paris_object_scope!=1||item!=s->texture_item||!object||!id||
   id==s->texture_content||id==s->anim_identity||object==s->animation||s->texture||!g||
   !p->source->owns_actual_saving_object(p->source->ctx,p,1,object,id,false)||
   !marvel_source_graphics_resources_count(g,&count)||count!=275||
   !marvel_source_graphics_resources_add(g,object,id,&s->texture_link))return sc_fail(p);
 s->texture=object;s->texture_identity=id;s->phase=9;return true;
}
bool marvel_product_process_saving_owns_texture(const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 if(!same_thread(p))return false;const MarvelSourceSavingCache*s=&p->saving_cache;
 const MarvelSourceObjectCacheItem*i=NULL;MarvelSourceGraphicsResources*g=p->source_pixel_renderer?p->source_pixel_renderer->source_resources:NULL;
 return s->phase==10&&!s->failed&&object&&id&&s->texture==object&&s->texture_identity==id&&g&&s->texture_item&&
   s->texture_item->parent==s->anim_item&&p->typed_global.stack.count>=277&&p->typed_global.stack.rows[276]==s->texture_item&&
   marvel_source_object_cache_lookup(&p->typed_global,saving_texture_cache_key,&i)&&i==s->texture_item&&i->object==object&&i->object_identity==id&&
   marvel_source_fna_owns(&p->fna_global,saving_texture_key,object,id,MFNA_TEXTURE2D)&&
   marvel_source_graphics_resources_owns(g,object,id,&s->texture_link)&&s->texture_content&&s->texture_raw.size==713&&s->texture_decoded.size==25789;
}
bool marvel_product_process_saving_texture_publish(MarvelProductProcessCtor*p,const MarvelSourceObjectCacheItem*item,const void*object,uint64_t id){
 if(!p||!sc_base(p))return false;MarvelSourceSavingCache*s=&p->saving_cache;
 MarvelSourceGraphicsResources*g=p->source_pixel_renderer->source_resources;const MarvelFnaObjectEntry*fna=NULL;size_t count=0;
 if(s->phase!=9||!s->nested_locked||p->paris_object_scope!=1||item!=s->texture_item||object!=s->texture||id!=s->texture_identity||
   !marvel_source_graphics_resources_count(g,&count)||count!=276||!marvel_source_graphics_resources_owns(g,object,id,&s->texture_link)||
   !p->source->owns_actual_saving_object(p->source->ctx,p,1,object,id,true)||
   !marvel_source_fna_lookup(&p->fna_global,saving_texture_key,&fna)||fna)return sc_fail(p);
 uint64_t start=item->started_ms;
 /* Actual FNA ReadAsset native Texture2D/RecordDisposable/Add -> Paris Obj
    and DONE. Exact typed logical object distinct from derived ANM atlas. */
 if(!marvel_source_fna_publish(&p->fna_global,saving_texture_key,object,id,MFNA_TEXTURE2D)||
   !marvel_source_object_cache_publish(&p->typed_global,s->texture_item,object,id,start+(uint32_t)(SDL_GetTicks()-(uint32_t)start))||
   !source_asset_notice(p,"Texture2D","SavingTexture",true))return sc_fail(p);
 s->phase=10;if(p->typed_global.loaded.count!=276||p->typed_global.stack.count!=277||p->fna_global.loaded_count!=268||
   !marvel_product_process_saving_owns_texture(p,object,id)||!sc_unlock(p))return sc_fail(p);
 return true;
}
#endif
