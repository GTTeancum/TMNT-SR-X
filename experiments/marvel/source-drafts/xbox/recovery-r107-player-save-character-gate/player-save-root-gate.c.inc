#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
static bool character_prefix_player_scope(NativeApp*a,const MarvelProductPlayerSaveRegistry*r){
 const MarvelRecursiveMenuReader*rr=a?a->source_early_menu.recursive[1]:NULL;
 const MarvelRecursiveMenuRow*q=rr?rr->current:NULL;
 return popup_reader(a,rr)&&a->title_player_captured&&marvel_smoke_record[896]==100&&
  q==rr->rows+3&&marvel_recursive_menu_owns_dialog_visit(rr,q,2)&&!q->constructed&&!q->base_read&&
  r==&a->player_saves&&r->prepared&&r->initializing&&!r->initialized&&!r->failed&&!r->registered&&!r->requested&&
  r->source_manager_base_initialized&&r->source_manager_has_focus&&r->source_manager_messages&&r->globals==&a->globals&&
  a->globals.source_singletons==&a->singletons&&a->data.player_saves==r&&a->data.players_constructed&&!a->data.players_ready&&
  a->singletons.player&&a->singletons.player==a->data.player_manager&&!a->data.players.count&&
  marvel_source_players_owns_constructor(&a->data.players,a->data.player_manager,true)&&
  marvel_original_product_messages_owns_player_2_1(&a->messages,r,&a->data.players,a->data.player_manager)&&
  marvel_product_native_overlay_boot_owns_player_getter(&a->overlay_root);
}
static bool character_prefix_editor(void*u,const MarvelProductPlayerSaveRegistry*r,bool*out){
 NativeApp*a=u;bool editor=true;MarvelProductContextSnapshot s={0};
 if(!out||!character_prefix_player_scope(a,r)||a->player_init_editor||r->constructing||a->data.save.save.id||
    !marvel_product_context_state_read(&a->process.source_context_state,&s)||s.manager!=a->process.context||
    !marvel_product_native_core_read_editor(&a->core,&editor)||editor!=s.editor||editor)return false;
 *out=editor;a->player_init_editor=true;return true;
}
static bool character_prefix_max_players(void*u,const MarvelProductPlayerSaveRegistry*r,unsigned i,unsigned*out){
 NativeApp*a=u;const MarvelSourceObjectCacheItem*item=NULL;
 if(!out||!character_prefix_player_scope(a,r)||!a->player_init_editor||a->player_init_max_reads!=i||
    !marvel_product_settings_ctor_owns(&a->settings,MARVEL_CTOR_ENGINE_SETTINGS,a->settings.engine_id)||
    !marvel_source_object_cache_lookup(&a->process.typed_global,"global/enginesettings",&item)||item!=a->process.engine_cache_item||
    !item||item->object_identity!=a->settings.engine_id||item->object!=&a->settings.engine||a->settings.engine.max_players!=4||a->data.engine.max_players!=a->settings.engine.max_players)return false;
 *out=a->settings.engine.max_players;++a->player_init_max_reads;return true;
}
static bool character_prefix_save_system(void*u,const MarvelProductPlayerSaveRegistry*r,unsigned i,uint64_t*out){
 NativeApp*a=u;const MarvelProductOriginalType*t=NULL;
 if(!out||!character_prefix_player_scope(a,r)||!a->player_init_editor||a->player_init_max_reads!=i+1||i||
    a->player_init_save_system||a->core.saves!=&a->initial||a->initial.globals!=&a->globals||
    a->initial.player_count||a->initial.count!=2||!a->initial.lock||
    !marvel_product_initial_save_owns(&a->initial,MARVEL_CTOR_SAVE_SYSTEM_INIT,a->initial.identity)||
    !marvel_product_initial_save_owns(&a->initial,MARVEL_CTOR_BLOCK_SAVE_LOAD,a->initial.load_receipt)||
    a->globals.ctor[MARVEL_CTOR_SAVE_SYSTEM_INIT]!=a->initial.identity||
    !marvel_product_original_types_lookup(&a->types,MARVEL_TYPE_SAVE_GAME,&t)||!t||t->game_typedef!=0x0200003f||
    t->engine_backing_field!=0x040019bf||t->engine_setter!=10294)return false;
 *out=a->initial.identity;a->player_init_save_system=*out;a->player_init_save_type=t->game_typedef;return true;
}
static bool character_prefix_nested_scope(NativeApp*a,const MarvelStage01ProductGlobalData*d){
 const MarvelProductPlayerSaveRegistry*r=&a->player_saves;const MarvelSourceSaveOwner*o=&d->save;const MarvelSourceSaveGame*s=&o->save;
 if(!character_prefix_player_scope(a,r)||d!=&a->data||!a->player_init_editor||a->player_init_max_reads!=1||
    a->player_init_save_system!=a->initial.identity||a->player_init_save_type!=0x0200003f||r->constructing||
    !s->id||s->player_index||s->save_slot||!s->is_local||s->loaded||s->ready||s->accepted_eula||s->request_load||
    s->hero_count||s->stage_count||s->catalog||o->live||o->failed||o->source_ctor_complete||!o->source_product_ctor||o->source_version!=7||
    !s->source_collections_constructed||s->source_collections_reset||!s->source_base_reset||s->source_save_updated||!s->vibration||s->source_prehero_clears!=4||!s->source_stat_list_created||s->source_stat_count!=19||
    a->local.stat_count!=19||!marvel_product_local_services_owns(&a->local,MARVEL_GLOBAL_STATS_ADD,a->local.receipt[MARVEL_GLOBAL_STATS_ADD])||
    !a->singletons.character||d->character_manager!=a->singletons.character||a->globals.character_singleton||
    atomic_load_explicit(&a->globals.character_read_published,memory_order_acquire)||!d->character_source_list_identity||d->character_count||d->inventory_complete||d->characters_loaded||
    d->catalog.count||d->catalog.sealed||a->initial.player_count||a->process.paris_object_scope!=1||a->process.popup_menu_phase!=3||
    a->process.typed_global.loaded.count!=278||a->process.typed_global.stack.count!=280||a->process.fna_global.loaded_count!=270||
    a->process.content->count!=10||a->process.info_cache.nested_locked||
    !marvel_product_process_info_owns_texture(&a->process,a->process.info_cache.object,a->process.info_cache.identity))return false;
 for(unsigned i=0;i<19;i++){const MarvelSourceSaveStat*t=s->source_stats+i;
  if(!t->key||t->key!=a->local.stats[i].id||t->type!=a->local.stats[i].source_type||t->int_value||t->int_increment||t->float_value||t->float_increment)return false;}
 for(unsigned i=0;i<4;i++)if(r->receipts[i]||a->registered_save[i]||a->registered_save_id[i])return false;
 return true;
}
static bool character_prefix_manifest_owner(void*u,const MarvelProductProcessCtor*p,const char*path){
 NativeApp*a=u;char expect[256];
 if(!a||p!=&a->process||!path||!a->character_probe_live||!character_prefix_nested_scope(a,&a->data))return false;
 int n=snprintf(expect,sizeof expect,"D:/Content/Characters/%s",a->character_first_filename);
 return n>0&&(size_t)n<sizeof expect&&!strcmp(path,expect);
}
static bool character_prefix_fileexists(void*u,const MarvelStage01ProductGlobalData*d,const char*name,size_t count,size_t extent){
 NativeApp*a=u;if(!a||!name||!extent||count!=15||!character_prefix_nested_scope(a,d)||a->character_probe_live||
    a->character_first_filename[0]||a->character_first_exists||strlen(name)>=sizeof a->character_first_filename)return false;
 memcpy(a->character_first_filename,name,strlen(name)+1);a->character_first_count=count;a->character_first_extent=extent;
 a->character_probe_live=true;
 bool ok=marvel_product_process_character_first_manifest(&a->process,name);
 a->character_probe_live=false;a->character_first_exists=ok;return ok;
}
static bool character_prefix_gate(void*u,const MarvelStage01ProductGlobalData*d,const char*name,const char*key,size_t count,size_t extent){
 NativeApp*a=u;char expected[192];
 if(!name||!key||!a||a->character_prefix_captured||!a->character_first_exists||!a->process.character_first_manifest_complete||
    a->process.character_first_manifest_live||!character_prefix_nested_scope(a,d)||strcmp(name,a->character_first_filename)||
    key!=d->character_keys[0]||count!=a->character_first_count||extent!=a->character_first_extent)return false;
 size_t len=strlen(name);if(len<=5||len>120||strcmp(name+len-5,".zpbn"))return false;
 int n=snprintf(expected,sizeof expected,"Characters/%.*s",(int)len-5,name);
 if(n<=0||(size_t)n>=sizeof expected||strcmp(key,expected)||d->character_source[0].data||d->character_source[0].size)return false;
 const MarvelSourceObjectCacheItem*item=NULL;char cache_key[192];size_t klen=strlen(key);
 for(size_t i=0;i<=klen;i++){unsigned char ch=key[i];cache_key[i]=(char)(ch>='A'&&ch<='Z'?ch+32:ch);}
 if(!marvel_source_object_cache_lookup(&a->process.typed_global,cache_key,&item)||item)return false;
 volatile uint32_t*w=marvel_smoke_record+976;const MarvelSourceSaveGame*s=&d->save.save;
 w[1]=(uint32_t)d->player_manager;w[2]=(uint32_t)a->singletons.player;w[3]=(uint32_t)s->id;w[4]=(uint32_t)a->singletons.character;
 w[5]=(uint32_t)d->character_manager;w[6]=(uint32_t)a->globals.character_singleton;w[7]=(uint32_t)a->player_init_save_system;
 w[8]=a->player_init_save_type;w[9]=a->player_init_editor;w[10]=a->player_init_max_reads;w[11]=d->engine.max_players;
 w[12]=a->player_saves.source_manager_base_initialized;w[13]=a->player_saves.source_manager_has_focus;w[14]=a->player_saves.source_manager_messages;
 w[15]=(uint32_t)a->messages.link_count;w[16]=(uint32_t)s->source_stat_count;w[17]=s->source_stat_list_created;w[18]=s->source_collections_constructed;
 w[19]=d->save.source_version;w[20]=s->player_index;w[21]=(uint32_t)d->character_count;w[22]=(uint32_t)a->player_saves.registered;
 w[23]=(uint32_t)a->process.typed_global.loaded.count;w[24]=(uint32_t)a->process.typed_global.stack.count;w[25]=(uint32_t)a->process.fna_global.loaded_count;
 w[26]=(uint32_t)a->process.content->count;w[27]=a->process.paris_object_scope;w[28]=(uint32_t)a->process.popup_menu_content;
 w[29]=(uint32_t)count;w[30]=(uint32_t)extent;w[31]=(uint32_t)len;w[32]=a->character_first_exists;w[33]=!d->character_source[0].data;
 w[64]=s->vibration;w[65]=s->source_prehero_clears;w[66]=!s->source_collections_reset;w[67]=(uint32_t)d->character_source_list_identity;w[68]=s->source_base_reset;w[69]=!s->source_save_updated;
 for(size_t j=0;j<len;j++)w[34+j/4]|=(uint32_t)(uint8_t)name[j]<<((j&3)*8);
 a->character_prefix_captured=true;w[0]=100;
 /* Actual first #1106 typed source CharacterInfo LoadContent occurrence,
    no typed owner/read/publication or successful CharacterManager return. */
 return false;
}
#endif
