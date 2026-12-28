#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
/* Exact next original #14726 call after real #19906 DefaultController
 * returned and before #10290 PlayerManager.Singleton. No fake player. */
static bool popup_titletext_player_getter(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,
 const MarvelProductMenuDefaultController*d,uint64_t ctl){
 NativeApp*a=u;
 if(!popup_reader(a,r)||!a->popup_info_captured||marvel_smoke_record[816]!=100||!a->title_editor_returned||a->title_player_captured||
    !a->popup_warning.info_enabled||q!=r->rows+3||!marvel_popup_warning_prefix_owns_recursive(&a->popup_warning,r)||
    !marvel_recursive_menu_owns_dialog_visit(r,q,2)||q->constructed||q->base_read||q->read_complete||!q->dialog_inner_initialized||
    !q->dialog_identity||!q->dialog_font||!q->disposed||q->dialog_reset_phase!=2||q->field_count!=0)return false;
 MarvelProductProcessCtor*p=&a->process;MarvelProductGlobalServices*g=&a->globals;MarvelSourceInputRegistry*in=&a->data.input;
 const MarvelProductMenuDialogOwner*dlg=r->controls->row[3].dialog;const MarvelOriginalMainGameMenu*m=r->root;
 const MarvelNativeEarlyMenuSource*e=&a->source_early_menu;
 if(!m||r->completed!=3||r->constructed!=3||m->root_count!=3||m->completed!=16||m->plan.count!=55||
    !dlg||dlg->node!=q->control||dlg->controller!=d||dlg->globals!=g||dlg->actual_controller||dlg->constructor_reset_visits||
    dlg->source_constructed||dlg->initialized||!dlg->done||dlg->played||dlg->text||dlg->text_size||dlg->plan.ready||q->dialog_cleared||!d||d!=&a->overlay_root.default_controller||
    d->globals!=g||!d->created||!d->test_disconnection||!ctl||d->identity!=ctl||
    g->binary_process!=p||g->data!=&a->data||g->source_singletons!=&a->singletons||!a->singletons.prepared||
    a->singletons.globals!=g||a->singletons.ops!=&a->singleton_ops||a->singletons.generation!=g->generation||a->singletons.serial!=g->serial||
    a->singletons.failed||a->singletons.player||a->singletons.character||g->data->player_saves!=&a->player_saves||a->player_saves.globals!=g||a->player_saves.ops!=&a->player_save_ops||!a->player_saves.prepared||a->player_saves.initializing||
    a->player_saves.initialized||a->player_saves.constructing||a->player_saves.registered||a->player_saves.requested||a->player_saves.failed||
    !marvel_product_native_overlay_boot_owns_player_getter(&a->overlay_root)||
    a->data.players_constructed||a->data.players_ready||a->data.characters_loaded||a->data.player_manager||a->data.players.count||
    p->action_completed!=3||p->action_manifest_bits!=7||p->action_scope||a->input.action_manager!=in->id||
    a->input.globals!=g||!marvel_product_input_ctor_owns(&a->input,MARVEL_CTOR_ACTION_LOAD,in->id)||
    !marvel_source_input_owns_menu(in,&in->menu)||!marvel_product_process_warning_owns_texture(p,p->warning_cache.object,p->warning_cache.identity)||
    !marvel_product_process_info_owns_texture(p,p->info_cache.object,p->info_cache.identity)||
    p->typed_global.loaded.count!=278||p->typed_global.stack.count!=280||p->fna_global.loaded_count!=270||p->fna_global.disposable_count!=270||
    p->warning_cache.nested_locked||p->info_cache.nested_locked||p->paris_object_scope!=1||p->popup_menu_phase!=3||
    !p->popup_menu_item||p->popup_menu_item->object||p->popup_menu_item->object_identity||p->popup_menu_item->elapsed_ms||
    !marvel_product_process_popup_menu_owns_read(p,p->popup_menu_item,p->popup_menu_source,p->popup_menu_content)||
    !e->popup.getter_complete||e->popup.tail||e->popup.menu||e->completed[1]||e->ended[1]||!e->active[1]||
    a->overlays.rows[1].initialized||a->overlays.context_initialized||a->boot.prepared||!marvel_port_save_slot_absent(NULL))return false;
 for(unsigned i=0;i<4;i++)if(a->player_saves.receipts[i]||a->registered_save[i]||a->registered_save_id[i])return false;
 for(unsigned i=0;i<15;i++){
  uint64_t tid=i<2?in->direction_identity[i]:in->record[i-2].identity;
  if(!d->wrappers[i]||!tid||d->target[i]!=tid||d->wrappers[i]==ctl||d->target[i]==ctl)return false;
  for(unsigned j=0;j<15;j++)if(d->wrappers[i]==d->target[j]||(i!=j&&(d->wrappers[i]==d->wrappers[j]||d->target[i]==d->target[j])))return false;
 }
 volatile uint32_t*w=marvel_smoke_record+896;
 w[1]=(uint32_t)ctl;w[2]=(uint32_t)in->id;w[3]=(uint32_t)g->ctor[MARVEL_CTOR_ACTION_MANAGER];
 w[4]=(uint32_t)in->source_list.identity;w[5]=(uint32_t)in->set_identity[0];w[6]=(uint32_t)in->set_identity[1];
 w[7]=(uint32_t)r->completed;w[8]=(uint32_t)m->root_count;w[9]=(uint32_t)m->completed;w[10]=q->dialog_reset_phase;
 w[11]=a->title_editor_returned;w[12]=!q->constructed;w[13]=!dlg->actual_controller;w[14]=d->test_disconnection;
 w[15]=g->source_singletons==&a->singletons;w[16]=a->singletons.prepared;w[17]=!a->data.players_constructed;w[18]=!a->data.characters_loaded;
 w[19]=(uint32_t)q->dialog_identity;w[20]=(uint32_t)q->dialog_font;w[21]=(uint32_t)p->typed_global.loaded.count;w[22]=(uint32_t)p->typed_global.stack.count;
 w[23]=(uint32_t)p->fna_global.loaded_count;w[24]=p->paris_object_scope;w[25]=(uint32_t)p->popup_menu_content;
 for(unsigned i=0;i<15;i++){w[26+i]=(uint32_t)d->wrappers[i];w[41+i]=(uint32_t)d->target[i];}
 w[56]=dlg->done;w[57]=a->player_saves.prepared;w[58]=!a->player_saves.registered;w[59]=!a->singletons.character;a->title_player_captured=true;w[0]=100;
 /* Actual #10290 source occurrence, prepared provider but its nested
    CharacterInfo typed source authority is unadmitted in this scope.
    Stop before singleton allocation; no PlayerManager return. */
 return false;
}
#endif
