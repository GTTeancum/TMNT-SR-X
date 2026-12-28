#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
static void capture_popup_info_prefix(NativeApp*a,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 if(!popup_reader(a,r)||!a->popup_prefix_captured||marvel_smoke_record[608]!=100||marvel_smoke_record[752]!=100||
    a->popup_info_captured||!a->popup_warning.blocked_titletext||!marvel_popup_warning_prefix_owns_titletext_gate(&a->popup_warning)||q!=r->rows+3)return;
 MarvelProductProcessCtor*p=&a->process;const MarvelSourcePopupWarningCache*c=&p->info_cache;
 const MarvelInfoNineSourceOwner*o=&a->popup_warning.info;const MarvelInfoNineTexture2D*t=&o->texture;
 const MarvelNativeControllerTexture*n=t->native;const MarvelOriginalMainGameMenu*m=r->root;const MarvelNativeEarlyMenuSource*s=&a->source_early_menu;
 size_t refs=0;
 if(!m||!n||c->phase!=6||c->nested_locked||c->failed||o->phase!=4||o->bracket||p->popup_menu_phase!=3||p->paris_object_scope!=1||
    !p->popup_menu_item||p->popup_menu_item!=m->item||p->popup_menu_item->parent!=p->saving_cache.texture_item||
    p->popup_menu_item->object||p->popup_menu_item->object_identity||p->popup_menu_item->elapsed_ms||
    c->item!=o->item||!c->item||c->item->parent!=p->warning_cache.item||!o->link||c->link.self_reference!=o->link->self_reference||
    !marvel_product_process_popup_menu_owns_read(p,p->popup_menu_item,p->popup_menu_source,p->popup_menu_content)||
    !marvel_product_process_warning_owns_texture(p,p->warning_cache.object,p->warning_cache.identity)||
    !marvel_product_process_info_owns_texture(p,t,t->identity)||
    p->typed_global.loaded.count!=278||p->typed_global.stack.count!=280||p->fna_global.loaded_count!=270||p->fna_global.disposable_count!=270||
    !marvel_source_graphics_resources_count(a->render.renderer.source_resources,&refs)||refs!=278||p->content->count!=10||
    p->popup_menu_source.size!=3452||c->raw.size!=146||c->decoded.size!=2389||t->width!=24||t->height!=24||
    n->native_width!=32||n->native_height!=32||n->decoded_bytes!=4096||n->file_bytes!=4117||!n->resource||!n->lease||
    r->completed!=3||r->constructed!=3||m->root_count!=3||m->completed!=16||m->plan.count!=55||
    q->constructed||q->base_read||q->read_complete||q->end_read||q->dialog_reset_phase!=1||!q->dialog_inner_initialized||!q->dialog_identity||!q->dialog_font||!q->disposed||
    !s->popup.getter_complete||s->popup.tail||s->popup.menu||s->completed[1]||s->ended[1]||!s->active[1]||
    a->overlays.rows[1].initialized||a->overlays.context_initialized||a->boot.prepared||a->data.players_constructed||
    !marvel_port_save_slot_absent(NULL))return;
 volatile uint32_t*w=marvel_smoke_record+816;
 w[1]=(uint32_t)s->popup.context;w[2]=(uint32_t)s->popup.manager_identity;w[3]=(uint32_t)p->popup_menu_content;
 w[4]=(uint32_t)r->completed;w[5]=(uint32_t)r->constructed;w[6]=(uint32_t)m->root_count;w[7]=(uint32_t)m->completed;
 w[8]=(uint32_t)m->plan.count;w[9]=(uint32_t)(q-r->rows);w[10]=q->dialog_reset_phase;w[11]=p->paris_object_scope;
 w[12]=p->popup_menu_phase;w[13]=c->phase;w[14]=o->phase;w[15]=(uint32_t)p->typed_global.loaded.count;
 w[16]=(uint32_t)p->typed_global.stack.count;w[17]=(uint32_t)p->fna_global.loaded_count;w[18]=(uint32_t)p->fna_global.disposable_count;
 w[19]=(uint32_t)refs;w[20]=(uint32_t)p->content->count;w[21]=(uint32_t)p->popup_menu_source.size;
 w[22]=(uint32_t)c->raw.size;w[23]=(uint32_t)c->decoded.size;w[24]=t->width;w[25]=t->height;
 w[26]=n->native_width;w[27]=n->native_height;w[28]=(uint32_t)n->decoded_bytes;w[29]=(uint32_t)n->file_bytes;
 w[30]=(uint32_t)t->identity;w[31]=(uint32_t)t->content;w[32]=(uint32_t)n->resource;w[33]=(uint32_t)n->lease;
 w[34]=(uint32_t)o->manager_getter[0];w[35]=(uint32_t)o->manager_getter[1];
 w[36]=a->popup_warning.guid_visits;w[37]=a->popup_warning.unlink_visits;w[38]=a->popup_warning.writer_visits;
 w[39]=(uint32_t)o->physical_owner->raw.loaded;w[40]=(uint32_t)o->physical_owner->raw.visits;w[41]=(uint32_t)o->physical_owner->textures.loaded_count;
 w[42]=!q->constructed;w[43]=!q->base_read;w[44]=(uint32_t)p->warning_cache.identity;w[45]=(uint32_t)p->saving_cache.texture_identity;
 w[46]=!p->popup_menu_item->object;w[47]=!p->popup_menu_item->object_identity;w[48]=!p->popup_menu_item->elapsed_ms;
 w[49]=q->dialog_inner_initialized;w[50]=(uint32_t)q->dialog_identity;w[51]=(uint32_t)q->dialog_font;w[52]=q->disposed;
 a->popup_info_captured=true;w[0]=100;
}
static bool popup_titletext_editor(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,bool*out){
 NativeApp*a=u;if(!popup_reader(a,r)||!a->popup_warning.info_enabled||q!=r->rows+3)return false;
 bool ok=marvel_popup_warning_prefix_block_titletext(&a->popup_warning,r,q,out);
 if(!ok&&a->popup_warning.blocked_titletext)capture_popup_info_prefix(a,r,q);
 return ok;
}
#endif
