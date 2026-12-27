/* Actual native early source caller proof, not a generic GameMenu load. */
static bool actual_early_menu_route(void*u,const MarvelProductProcessCtor*p,unsigned k,bool log_phase){
 NativeApp*a=u;bool editor=true,enabled=true,assets=true;
 if(!root(a)||p!=&a->process||k!=MARVEL_EARLY_MENU_SAVING||
    a->globals.binary_process!=p||a->overlays.source_context_state!=&p->source_context_state||
    a->overlays.loading_state!=0||!p->source_context_state.context_initialized||p->source_context_state.loading_state!=0||
    a->overlays.context_initialized||p->source_pixel_renderer!=&a->render.renderer||
    !marvel_product_boot_renderer_owns_source_context_targets(&a->render.renderer)||
    !marvel_product_native_overlay_boot_owns_early_source_visit(&a->overlay_root,(MarvelProductEarlyMenuKind)k))return false;
 if(log_phase)return a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]==a->debug_epic.debug&&
   marvel_product_debug_epic_asset_log_read(&a->debug_epic,&enabled,&assets)&&!enabled&&!assets;
 return a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor&&
   !a->local.asset_packs_created&&!a->globals.receipt[MARVEL_GLOBAL_ASSET_PACKS_CREATE];
}
static bool actual_early_menu_return(void*u,const MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){
 NativeApp*a=u;return actual_early_menu_route(u,p,k,false)&&
  marvel_product_native_overlay_boot_early_source_return(&a->overlay_root,(MarvelProductEarlyMenuKind)k,item,b,content);
}
