#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
static bool popup_root_object(void*u,const MarvelProductProcessCtor*p,const void*object,uint64_t id,bool native){
 NativeApp*a=u;return root(a)&&a->popup_prefix_scope&&p==&a->process&&
  marvel_warning_nine_source_owns_object(&a->popup_warning.warning,p,object,id,native);
}
static bool popup_warning_begin(void*u,MarvelPopupWarningPrefixOwner*o,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,MarvelSourceObjectCacheItem**out){
 NativeApp*a=u;return root(a)&&a->popup_prefix_scope&&o==&a->popup_warning&&
  marvel_product_process_warning_texture_begin(&a->process,r,q,o->warning.physical_owner,k,out);
}
static bool popup_warning_read(void*u,MarvelPopupWarningPrefixOwner*o,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes*raw,MarvelCookedBytes*decoded,uint64_t*content){
 NativeApp*a=u;return root(a)&&a->popup_prefix_scope&&o==&a->popup_warning&&
  marvel_product_process_warning_texture_read(&a->process,i,o->warning.physical_owner,raw,decoded,content);
}
static bool popup_warning_register(void*u,MarvelPopupWarningPrefixOwner*o,const MarvelSourceObjectCacheItem*i,const void*object,uint64_t id,const MarvelSourceGraphicsResourceLink**link){
 NativeApp*a=u;if(!root(a)||!a->popup_prefix_scope||o!=&a->popup_warning||!link||*link||
  !marvel_product_process_warning_texture_register(&a->process,i,object,id))return false;
 *link=&a->process.warning_cache.link;return true;
}
static bool popup_warning_publish(void*u,MarvelPopupWarningPrefixOwner*o,const MarvelSourceObjectCacheItem*i,const void*object,uint64_t id){
 NativeApp*a=u;return root(a)&&a->popup_prefix_scope&&o==&a->popup_warning&&marvel_product_process_warning_texture_publish(&a->process,i,object,id);
}
static bool popup_warning_abort(void*u,MarvelPopupWarningPrefixOwner*o){
 NativeApp*a=u;return a&&a==actual&&a->popup_prefix_scope&&o==&a->popup_warning&&a->process.warning_cache.nested_locked&&
  marvel_product_process_warning_abort(&a->process);
}
static bool popup_reader(const NativeApp*a,const MarvelRecursiveMenuReader*r){
 return root(a)&&a->popup_prefix_scope&&r&&a->source_early_menu.recursive[1]==r;
}
/* Strict partial terminal: genuine first Warning retained and source Info
   TexturePath setter reached, no Info texture load or Popup successful return. */
static void capture_popup_warning_prefix(NativeApp*a,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 if(!popup_reader(a,r)||!a->saving_prefix_captured||marvel_smoke_record[608]!=100||a->popup_prefix_captured||q!=r->rows+2||
    !a->popup_warning.blocked_info||!marvel_popup_warning_prefix_owns_info_gate(&a->popup_warning))return;
 MarvelProductProcessCtor*p=&a->process;const MarvelSourcePopupWarningCache*c=&p->warning_cache;
 const MarvelWarningNineSourceOwner*o=&a->popup_warning.warning;const MarvelWarningNineTexture2D*t=&o->texture;
 const MarvelNativeControllerTexture*n=t->native;const MarvelOriginalMainGameMenu*m=r->root;
 const MarvelNativeEarlyMenuSource*s=&a->source_early_menu;
 size_t refs=0;
 if(!m||!n||c->phase!=6||c->nested_locked||c->failed||o->phase!=4||o->bracket||p->popup_menu_phase!=3||p->paris_object_scope!=1||
    !p->popup_menu_item||p->popup_menu_item!=m->item||p->popup_menu_item->parent!=p->saving_cache.texture_item||
    p->popup_menu_item->object||p->popup_menu_item->object_identity||p->popup_menu_item->elapsed_ms||
    c->item!=o->item||!c->item||c->item->parent!=p->popup_menu_item||c->link.self_reference!=o->link->self_reference||
    !marvel_product_process_popup_menu_owns_read(p,p->popup_menu_item,p->popup_menu_source,p->popup_menu_content)||
    !marvel_product_process_warning_owns_texture(p,t,t->identity)||
    p->typed_global.loaded.count!=277||p->typed_global.stack.count!=279||p->fna_global.loaded_count!=269||p->fna_global.disposable_count!=269||
    !marvel_source_graphics_resources_count(a->render.renderer.source_resources,&refs)||refs!=277||p->content->count!=10||
    p->popup_menu_source.size!=3452||c->raw.size!=111||c->decoded.size!=2389||t->width!=24||t->height!=24||
    n->native_width!=32||n->native_height!=32||n->decoded_bytes!=4096||n->file_bytes!=4117||!n->resource||!n->lease||
    r->completed!=2||r->constructed!=3||m->root_count!=2||m->plan.count!=55||q->field_count!=6||q->source_texture||q->texture_identity||
    !s->popup.getter_complete||s->popup.tail||s->popup.menu||s->completed[1]||s->ended[1]||!s->active[1]||
    a->overlays.rows[1].initialized||a->overlays.context_initialized||a->boot.prepared||a->data.players_constructed||
    !marvel_port_save_slot_absent(NULL))return;
 volatile uint32_t*w=marvel_smoke_record+752;
 w[1]=(uint32_t)s->popup.context;w[2]=(uint32_t)s->popup.manager_identity;w[3]=(uint32_t)p->popup_menu_content;
 w[4]=(uint32_t)r->completed;w[5]=(uint32_t)r->constructed;w[6]=(uint32_t)m->root_count;w[7]=(uint32_t)m->completed;
 w[8]=(uint32_t)m->plan.count;w[9]=(uint32_t)(q-r->rows);w[10]=(uint32_t)q->field_count;w[11]=p->paris_object_scope;
 w[12]=p->popup_menu_phase;w[13]=c->phase;w[14]=o->phase;w[15]=(uint32_t)p->typed_global.loaded.count;
 w[16]=(uint32_t)p->typed_global.stack.count;w[17]=(uint32_t)p->fna_global.loaded_count;w[18]=(uint32_t)p->fna_global.disposable_count;
 w[19]=(uint32_t)refs;w[20]=(uint32_t)p->content->count;w[21]=(uint32_t)p->popup_menu_source.size;
 w[22]=(uint32_t)c->raw.size;w[23]=(uint32_t)c->decoded.size;w[24]=t->width;w[25]=t->height;
 w[26]=n->native_width;w[27]=n->native_height;w[28]=(uint32_t)n->decoded_bytes;w[29]=(uint32_t)n->file_bytes;
 w[30]=(uint32_t)t->identity;w[31]=(uint32_t)t->content;w[32]=(uint32_t)n->resource;w[33]=(uint32_t)n->lease;
 w[34]=(uint32_t)o->manager_getter[0];w[35]=(uint32_t)o->manager_getter[1];
 w[36]=a->popup_warning.guid_visits;w[37]=a->popup_warning.unlink_visits;w[38]=a->popup_warning.writer_visits;
 w[39]=(uint32_t)o->physical_owner->raw.loaded;w[40]=(uint32_t)o->physical_owner->raw.visits;w[41]=(uint32_t)o->physical_owner->textures.loaded_count;
 w[42]=1;w[43]=1;w[44]=(uint32_t)p->saving_cache.texture_identity;w[45]=!p->popup_menu_item->object;
 w[46]=!p->popup_menu_item->object_identity;w[47]=!p->popup_menu_item->elapsed_ms;
 a->popup_prefix_captured=true;w[0]=100;
}
#endif
