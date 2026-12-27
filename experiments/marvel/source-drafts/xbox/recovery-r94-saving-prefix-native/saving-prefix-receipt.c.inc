#ifdef TMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION
/* Captured while the actual unsupported next source Popup getter is live,
 * before original source failure unwinds the context/global owner. Never
 * return success to the unimplemented Popup source method. */
static void saving_prefix_capture(NativeApp*a,const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*q){
 if(!root(a)||!a->saving_prefix_scope||a->saving_prefix_captured||b!=&a->overlay_root)return;
 volatile uint32_t*w=marvel_smoke_record+608;
 w[0]=1;
 if(!q||q!=&a->source_early_menu.popup||!marvel_product_native_overlay_boot_owns_popup_getter(b,q,q->manager_identity))return;
 w[0]=2;w[1]=(uint32_t)q->manager_identity;w[2]=(uint32_t)q->context;w[3]=q->getter_live;
 const MarvelProductProcessCtor*p=&a->process;const MarvelSourceSavingCache*c=&p->saving_cache;
 const MarvelNativeEarlyMenuSource*e=&a->source_early_menu;MarvelSavingSourceOwner*s=&a->saving_source;
 const MarvelBootOverlayTree*t=a->overlays.rows+MARVEL_BOOT_OVERLAY_SAVE;
 const MarvelRecursiveMenuReader*r=e->recursive[0];const MarvelRecursiveMenuRow*row=r?r->rows:NULL;
 const MarvelFrontendPresentedControl*view=r?r->presenter->presenter.nodes:NULL;
 if(!r||!row||!view||r!=s->reader||row!=s->row||!e->completed[0]||!e->saving_anim_inited||!e->saving_anim_reset||
  !e->init_tail[0]||!t->source_game_menu||!t->initialized||!t->tree.source_initialized||t->reset_visits!=1||t->tree.count!=1||
  t->source_hud_identity||t->source_hud_message0||row->disposed||!row->end_read||!row->read_complete||!row->anim_data_initialized||
  r->root->root_count!=1||r->root->completed!=r->root->plan.count||r->root->plan.count!=9||
  !marvel_saving_source_owns_initialized(s,row,view)||
  !marvel_product_process_early_menu_owns_completed(p,0,e->items[0],a->overlay_root.row[0].source,a->overlay_root.row[0].content))return;
 w[0]=3;w[4]=r->root->completed;w[5]=t->tree.source_constructed;w[6]=t->tree.source_initialized;w[7]=t->reset_visits;
 w[8]=row->disposed;w[9]=s->animator.frame_count;w[10]=s->animator.name_count;w[11]=(uint32_t)s->animator.identity;
 w[12]=(uint32_t)s->texture.identity;w[13]=(uint32_t)s->texture.resource;w[14]=(uint32_t)s->texture.lease;
 if(c->phase!=10||c->nested_locked||p->early_menu_phase!=4||p->paris_object_scope!=3||
  p->typed_global.loaded.count!=276||p->typed_global.stack.count!=277||p->fna_global.loaded_count!=268||p->fna_global.disposable_count!=268||
  p->content->count!=9||!marvel_product_process_saving_owns_anim(p,&s->animator,s->animator.identity)||
  !marvel_product_process_saving_owns_texture(p,&s->texture,s->texture.identity)||
  !s->texture.live||s->texture.width!=126||s->texture.height!=51||s->texture.native.width!=128||s->texture.native.height!=64||
  !s->master_ref||s->master_ref!=&a->disc.master||!a->disc.saving_prefix||a->disc.master.count!=1||
  !s->master_ref->assets[0].live||!s->master_ref->assets[0].paged||!s->lease.view||!s->lease.view->hdr||
  s->lease.view->hdr->frameCount!=28||s->lease.view->hdr->msgCount||!s->lease.resource||!s->lease.lease)return;
 size_t refs=0;if(!marvel_source_graphics_resources_count(a->render.renderer.source_resources,&refs)||refs!=276||
  !marvel_product_boot_renderer_owns_source_context_targets(&a->render.renderer))return;
 w[0]=4;w[15]=c->phase;w[16]=(uint32_t)p->typed_global.loaded.count;w[17]=(uint32_t)p->typed_global.stack.count;
 w[18]=(uint32_t)p->fna_global.loaded_count;w[19]=(uint32_t)p->fna_global.disposable_count;w[20]=(uint32_t)refs;
 w[21]=(uint32_t)p->content->count;w[22]=p->paris_object_scope;w[23]=(uint32_t)s->lease.resource;w[24]=(uint32_t)s->lease.lease;
 w[25]=(uint32_t)s->lease.view->hdr->frameCount;w[26]=(uint32_t)s->lease.view->hdr->msgCount;
 w[27]=(uint32_t)s->texture.native.size;w[28]=(uint32_t)c->anim_source.size;w[29]=(uint32_t)c->texture_raw.size;w[30]=(uint32_t)c->texture_decoded.size;
 if(!marvel_product_native_overlay_boot_owns_empty_loading((void*)b,&a->overlays)||a->overlays.loading_state||a->overlays.loading_type||
  a->overlays.loading_visible||a->overlays.should_render_loading||a->overlays.loading_x!=240.f||a->overlays.loading_y!=135.f||
  a->overlays.context_initialized||a->disc.early_menu[1].identity||e->items[1]||e->active[1]||q->getter_complete||
  a->boot.prepared||a->boot.manager.current||a->globals.initialize_context_prefix_complete||
  a->data.players_constructed||a->data.players.count||a->player_saves.initialized||a->preload.prepared||
  !marvel_port_save_slot_absent(NULL))return;
 w[0]=5;w[31]=1;w[32]=1;w[33]=1;w[34]=(uint32_t)p->context;w[35]=(uint32_t)a->render.renderer.source_context.post_field->identity;
 w[36]=(uint32_t)a->render.renderer.source_context.display_field->identity;
 w[37]=(uint32_t)a->disc.master.count;w[38]=(uint32_t)a->process.engine_manifest_reached;
 w[39]=(uint32_t)a->process.source_manifest.index.count;w[40]=(uint32_t)a->binary_readers.count;w[41]=(uint32_t)a->process.shader_count;
 w[42]=(uint32_t)a->frontend.controllers.live_count;w[43]=(uint32_t)a->render.renderer.priority_count;
 w[44]=a->data.players_constructed;w[45]=a->player_saves.initialized;w[46]=a->overlays.context_initialized;
 w[47]=a->boot.prepared;w[48]=q->getter_complete;w[49]=(uint32_t)e->items[1];
 w[50]=(uint32_t)a->disc.early_menu[1].identity;
 w[51]=(uint32_t)a->process.saving_cache.anim_content;w[52]=(uint32_t)a->process.saving_cache.texture_content;
 w[53]=(uint32_t)a->saving_guid_visits;w[54]=(uint32_t)e->completed[0];w[55]=(uint32_t)e->saving_anim_inited;
 w[56]=(uint32_t)e->saving_anim_reset;w[57]=(uint32_t)e->init_tail[0];
 a->saving_prefix_captured=true;w[0]=100;
}
#endif
