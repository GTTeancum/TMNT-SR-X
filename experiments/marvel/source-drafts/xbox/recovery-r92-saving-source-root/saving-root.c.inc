#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Only original reached SavingHUD source. Unsupported next Popup
 * dependencies are explicitly rejected before their source admission. */
static bool saving_root_object(void*u,const MarvelProductProcessCtor*p,unsigned k,const void*object,uint64_t id,bool native){
 NativeApp*a=u;return root(a)&&p==&a->process&&
  marvel_saving_source_owns_object(&a->saving_source,p,k,object,id,native);
}
static bool saving_menu_begin(void*u,MarvelProductEarlyMenuKind k,MarvelSourceObjectCacheItem**out){
 NativeApp*a=u;return root(a)&&marvel_product_process_early_menu_begin(&a->process,k,out);
}
static bool saving_menu_binary(void*u,MarvelProductEarlyMenuKind k,MarvelSourceObjectCacheItem*i,MarvelCookedBytes b,uint64_t content){
 NativeApp*a=u;return root(a)&&marvel_product_process_early_menu_binary(&a->process,k,i,b,content);
}
static bool saving_menu_read(void*u,MarvelProductEarlyMenuKind k,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes b,uint64_t content){
 NativeApp*a=u;return root(a)&&marvel_product_process_early_menu_owns_read(&a->process,k,i,b,content);
}
static bool saving_menu_end(void*u,MarvelProductEarlyMenuKind k,bool ok){
 NativeApp*a=u;return a&&a==actual&&marvel_product_process_early_menu_end(&a->process,k,ok);
}
static bool saving_menu_completed(void*u,MarvelProductEarlyMenuKind k,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes b,uint64_t content){
 NativeApp*a=u;return root(a)&&marvel_product_process_early_menu_owns_completed(&a->process,k,i,b,content);
}
static bool saving_recursive_root(void*u,const MarvelRecursiveMenuReader*r){
 NativeApp*a=u;return root(a)&&r&&r==a->source_early_menu.recursive[0]&&r->root&&r->root->early_kind==MARVEL_EARLY_MENU_SAVING&&
  r->root->disc==&a->disc&&r->root->binary==&a->binary_readers&&a->process.paris_object_scope==1&&
  marvel_product_native_overlay_boot_owns_early_recursive(&a->overlay_root,r);
}
static bool saving_recursive_current(NativeApp*a,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveMenuVisit visit){
 return saving_recursive_root(a,r)&&r->running&&r->current==q&&r->visit==visit&&r->tree&&r->tree->count==1&&
  q==r->rows&&q->control==r->tree->node&&q->control->live&&q->control->id&&q->control->ordinal==0&&
  q->typed==r->tree->typed->nodes&&marvel_cooked_string_equals(q->typed->base.name,"SaveIcon");
}
static bool saving_guid_scope(NativeApp*a){
 const MarvelRecursiveMenuReader*r=a?a->source_early_menu.recursive[0]:NULL;
 if(!r||!saving_recursive_current(a,r,r->current,MRMV_CTOR)||a->saving_guid_visits||
    a->process.typed_global.loaded.count!=274||a->process.typed_global.stack.count!=275||
    a->boot.prepared||a->boot.registry.current||a->data.players_constructed||a->data.stage_loaded)return false;
#ifdef TMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC
 /* First actual source GameObject ctor: same original process Scene
    static owner no constructed/current Scene, no previously registered
    native actor. Do not assume an empty later source registry. */
 const MarvelPrologueProcessSceneRoot*s=&a->prologue_scene;
 if(!marvel_prologue_process_scene_static_owns(s)||s->open.count||s->open.constructed_count||
    !s->common||s->common->active||s->common->room||s->common->link_count)return false;
 const MarvelStage01CommonRuntime*c=&s->common->common;
 for(size_t i=0;i<c->capacity;i++)if(!c->actors||c->actors[i].registered)return false;
 return true;
#else
 return false;
#endif
}
static bool saving_guid_serial(void*u,uint64_t*out){
 NativeApp*a=u;if(!out||!saving_guid_scope(a)||!marvel_product_global_services_identity_begin(&a->globals))return false;
 bool ok=a->serial<UINT64_MAX;if(ok)*out=++a->serial;
 return marvel_product_global_services_identity_end(&a->globals)&&ok;
}
static bool saving_guid_peer(void*u,MarvelCookedGuid g,bool*out){
 NativeApp*a=u;if(!out||!saving_guid_scope(a))return false;
 const MarvelRecursiveMenuReader*r=a->source_early_menu.recursive[0];
 /* Actual authored sole SaveIcon ID is not reused for Guid.NewGuid. */
 *out=!memcmp(g.identity,r->current->typed->base.id.identity,16);return true;
}
static bool saving_new_guid(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedGuid*out){
 NativeApp*a=u;if(!out||!saving_recursive_current(a,r,q,MRMV_CTOR)||!saving_guid_scope(a)||q->constructed||q->child_count||q->field_count||
    !marvel_source_new_guid(&a->saving_ctor_guid,out))return false;
 a->saving_guid_value=*out;++a->saving_guid_visits;return true;
}
static bool saving_unlink_subject(void*u,const void*o,uint64_t id){
 NativeApp*a=u;const MarvelRecursiveMenuReader*r=a?a->source_early_menu.recursive[0]:NULL;
 const MarvelRecursiveMenuRow*q=r?r->current:NULL;
 return r&&q&&saving_recursive_current(a,r,q,MRMV_UNLINK)&&q->disposed&&!q->constructed&&
  q->control==o&&q->control->id==id&&a->saving_guid_visits==1&&!memcmp(q->ctor_guid.identity,a->saving_guid_value.identity,16);
}
static bool saving_unlink(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q){
 NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_UNLINK)&&
   marvel_original_product_messages_unlink_all(&a->messages,q->control,q->control->id,true,a,saving_unlink_subject);
}
static bool saving_write_reader(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelOriginalBinaryReader*x){
 NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_END_WRITE)&&q->read_complete&&!q->end_read&&
  a->process.paris_object_scope==q->saved_scope&&x&&x==q->reader&&
  marvel_original_binary_readers_owns_registered(&a->binary_readers,x)&&
  marvel_original_binary_readers_linked_type(&a->binary_readers,x->linked_type.assembly,x->linked_type.type_def)==&x->linked_type;
}
static bool saving_load_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**object,uint64_t*id,MarvelFrontendAnimLease*l){
 NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_ANIMATION_PATH)&&marvel_saving_source_load(&a->saving_source,r,q,k,object,id,l);
}
static bool saving_owns_anim(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*o,uint64_t id,const MarvelFrontendAnimLease*l){
 NativeApp*a=u;return root(a)&&r==a->source_early_menu.recursive[0]&&q==r->rows&&marvel_saving_source_owns(&a->saving_source,r,q,k,o,id,l);
}
static bool saving_init_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,const void*o,uint64_t id,const MarvelFrontendAnimLease*l){
 NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_ANIMATOR_INIT)&&marvel_saving_source_init_data(&a->saving_source,r,q,o,id,l);
}
static bool saving_anim_initialized(void*u,const MarvelProductNativeOverlayBoot*b,const MarvelRecursiveMenuRow*q,const MarvelFrontendPresentedControl*p){
 NativeApp*a=u;return root(a)&&b==&a->overlay_root&&a->source_early_menu.completed[0]&&a->process.early_menu_phase==4&&
  a->process.saving_cache.phase==10&&q&&p&&marvel_saving_source_owns_initialized(&a->saving_source,q,p);
}
static bool saving_menu_init_tail(void*u,const MarvelProductNativeOverlayBoot*b,MarvelProductEarlyMenuKind k,const MarvelNativeMenuTree*t){
 NativeApp*a=u;bool editor=true;
 return root(a)&&b==&a->overlay_root&&k==MARVEL_EARLY_MENU_SAVING&&t==&a->overlays.rows[0].tree&&
  a->source_early_menu.completed[0]&&a->source_early_menu.saving_anim_inited&&t->count==1&&
  a->process.saving_cache.phase==10&&a->process.early_menu_phase==4&&
  a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor;
}
/* Required table slots for source methods that cannot be reached by the
   actual sole Saving control. Fail closed: no substitute typed art, source
   controller/UI, or invented Popup constructor completion. */
static bool no_saving_popup(void*u,const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*p){(void)u;(void)b;(void)p;return false;}
static bool no_saving_nine_load(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**o,uint64_t*i,const MarvelNativeControllerTexture**t,MarvelProductMenuTextureContent**c){(void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}
static bool no_saving_nine_owns(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*o,uint64_t i,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){(void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}
static bool prepare_saving_source_root(NativeApp*a){
 if(!root(a)||a->globals.binary_process!=&a->process||!a->overlay_root.prepared||a->source_early_menu.prepared||
    !a->binary_readers.engine_read||!a->binary_readers.registered||a->process.paris_object_scope!=3||
    !a->process.asset_registry_lock||a->globals.step_live||a->overlays.context_initialized||!a->render.renderer.tail_ready)return false;
 size_t n=0;void*manifest=dataReadFile("manifest/ScopeSaving.manb",&n);
 if(!manifest||n!=267){free(manifest);return false;}a->saving_manifest=(MarvelCookedBytes){manifest,n};
 a->saving_ctor_guid=(MarvelSourceNewGuidOwner){.source_session=a->generation,.durable_serial=&a->serial,.ctx=a,.guid_exists=saving_guid_peer,.next_source_serial=saving_guid_serial};
 if(!marvel_saving_source_prepare(&a->saving_source,&a->process,&a->overlay_root,&a->disc.master_lock,a->saving_manifest))return false;
 a->source_early_menu_ops=(MarvelNativeEarlyMenuSourceOps){.ctx=a,.begin=saving_menu_begin,.binary=saving_menu_binary,.owns_read=saving_menu_read,
  .end=saving_menu_end,.owns_completed=saving_menu_completed,.owns_popup_prefix=no_saving_popup,.owns_popup_tail=no_saving_popup,
  .owns_saving_anim_init=saving_anim_initialized,.owns_saving_anim_reset=saving_anim_initialized,.owns_game_menu_init_tail=saving_menu_init_tail};
 a->saving_recursive_ops=(MarvelRecursiveMenuOps){.ctx=a,.owns_root=saving_recursive_root,.new_guid=saving_new_guid,.unlink=saving_unlink,
  .load_nine=no_saving_nine_load,.owns_nine=no_saving_nine_owns,.load_anim=saving_load_anim,.owns_anim=saving_owns_anim,
  .init_anim_data=saving_init_anim,.owns_write_reader=saving_write_reader};
 return marvel_product_native_overlay_boot_bind_early_game_menus(&a->overlay_root,&a->source_early_menu,&a->binary_readers,&a->source_early_menu_ops,&a->saving_recursive_ops);
}
#endif
