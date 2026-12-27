from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
edit('marvel_stage01_source_input_registry.h',lambda s:rep(rep(s,'    bool ready,settings_ready,failed,visual_readonly,source_product_ctor;','''    bool ready,settings_ready,failed,visual_readonly,source_product_ctor;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    /* Source list object and actual selected path List are distinct from
       manager and two InputActionSet catalog objects. */
    struct {uint64_t identity,items_identity,item_identity[2];MarvelCookedBytes path[2];size_t count;} source_list;
    uint64_t path_list_identity,set_identity[2];
    MarvelCookedBytes source_paths[2];
    const void *source_sets[2];
    size_t source_set_count;
    bool source_serializing,source_phased;
#endif'''),'bool marvel_source_input_registry_product_ctor(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_source_input_registry_source_list(MarvelSourceInputRegistry*,const MarvelSourceInputRegistryOps*,uint64_t*,uint64_t,const MarvelCookedBootEngineSettings*,MarvelCookedBytes);
bool marvel_source_input_registry_source_select_paths(MarvelSourceInputRegistry*,uint64_t*);
bool marvel_source_input_registry_source_set(MarvelSourceInputRegistry*,unsigned,uint64_t*,MarvelCookedBytes);
bool marvel_source_input_registry_source_add(MarvelSourceInputRegistry*,unsigned,const void*,uint64_t);
bool marvel_source_input_registry_source_finish(MarvelSourceInputRegistry*);
#endif
bool marvel_source_input_registry_product_ctor('''))
edit('marvel_stage01_source_input_registry.c',lambda s:rep(s,'static bool load(MarvelSourceInputRegistry*o,','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_source_input_registry_source_list(MarvelSourceInputRegistry*o,const MarvelSourceInputRegistryOps*p,uint64_t*serial,uint64_t gen,const MarvelCookedBootEngineSettings*engine,MarvelCookedBytes root){
 if(!o||o->ready||o->failed||!o->source_product_ctor||o->generation!=gen||!o->id||o->source_phased||o->root.data||
   !p||!p->owns_original_content||!p->owns_missing_settings||!p->owns_settings_input_defaults||!p->owns_controller_visit||!p->owns_controller_tick||
   !serial||*serial>UINT64_MAX-45||!engine||!marvel_cooked_string_equals(engine->action_sets,"Global\\\\InputActionSets")||
   !p->owns_original_content(p->ctx,gen,engine->action_sets,root))return fail(o);
 /* Actual InputActionSetList .ctor #11920 creates Items; each distinct
    typed item .ctor#11923 and actual Path setter Read follow in source order. */
 MarvelCookedReader r={.bytes=root};int32_t count;
 o->source_phased=true;o->ops=p;o->root=root;o->source_list.identity=++*serial;o->source_list.items_identity=++*serial;
 if(!tag(&r,"ParisSerializer.InputActionSetListReadWriter")||!marvel_cooked_i32(&r,&count)||count!=2)return fail(o);
 static const char*paths[2]={"InputActions\\\\Menu","InputActions\\\\Player"};
 for(size_t i=0;i<2;i++){
  if(!tag(&r,"ParisSerializer.InputActionSetListItemReadWriter"))return fail(o);
  o->source_list.item_identity[i]=++*serial;
  if(!marvel_cooked_string(&r,&o->source_list.path[i])||!marvel_cooked_string_equals(o->source_list.path[i],paths[i]))return fail(o);
  o->source_list.count++;
 }
 return r.at==root.size||fail(o);
}
bool marvel_source_input_registry_source_select_paths(MarvelSourceInputRegistry*o,uint64_t*serial){
 if(!o||o->failed||!o->source_phased||o->source_list.count!=2||o->path_list_identity||o->source_serializing||
   !serial||*serial==UINT64_MAX)return fail(o);
 /* #11859 actual Items.Select(Path).ToList, then #11860 distinct
    InputActionManager._serializing true (not ContextManager.Serializing). */
 o->path_list_identity=++*serial;
 for(size_t i=0;i<2;i++)o->source_paths[i]=o->source_list.path[i];
 o->menu_key=o->source_paths[0];o->player_key=o->source_paths[1];o->source_serializing=true;return true;
}
bool marvel_source_input_registry_source_set(MarvelSourceInputRegistry*o,unsigned i,uint64_t*serial,MarvelCookedBytes b){
 if(!o||o->failed||!o->source_phased||!o->source_serializing||i>1||o->source_set_count!=i||o->set_identity[i]||
   !o->path_list_identity||!serial||*serial>UINT64_MAX-35||
   !o->ops->owns_original_content(o->ops->ctx,o->generation,o->source_paths[i],b))return fail(o);
 o->set_identity[i]=++*serial;
 if(!i){
  if(!marvel_source_menu_catalog_read(b,&o->menu,NULL)||o->menu.action_count!=17||o->menu.direction_count!=2)return fail(o);
  for(size_t j=0;j<17;j++)if(!add(o,&o->menu.actions[j].base,o->menu.actions+j,serial))return fail(o);
  for(size_t j=0;j<2;j++)o->direction_identity[j]=++*serial;
 }else{
  o->player=(MarvelCookedPlayerInputCatalog){.actions=o->player_actions,.inputs=o->player_inputs,.directions=o->player_directions,
    .action_capacity=15,.input_capacity=28,.direction_capacity=2};
  if(!marvel_cooked_player_input_catalog_read(b,&o->player,NULL)||o->player.action_count!=15||o->player.direction_count!=2)return fail(o);
  for(size_t j=0;j<15;j++)if(!add(o,o->player_actions+j,NULL,serial))return fail(o);
  for(size_t j=2;j<4;j++)o->direction_identity[j]=++*serial;
 }
 return true;
}
bool marvel_source_input_registry_source_add(MarvelSourceInputRegistry*o,unsigned i,const void*obj,uint64_t id){
 if(!o||o->failed||!o->source_serializing||i>1||i!=o->source_set_count||!id||id!=o->set_identity[i]||
   obj!=(i?(const void*)&o->player:(const void*)&o->menu)||o->source_sets[i])return fail(o);
 o->source_sets[o->source_set_count++]=obj;return true;
}
bool marvel_source_input_registry_source_finish(MarvelSourceInputRegistry*o){
 if(!o||o->failed||!o->source_phased||!o->source_serializing||o->source_set_count!=2||o->record_count!=32||o->ready||
   o->source_sets[0]!=&o->menu||o->source_sets[1]!=&o->player)return fail(o);
 o->source_serializing=false;o->ready=true;return owns(o)||fail(o);
}
#endif
static bool load(MarvelSourceInputRegistry*o,'''))
edit('marvel_stage01_product_global_data.h',lambda s:rep(s,'bool marvel_stage01_product_global_input_load(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_input_source_read(MarvelStage01ProductGlobalData*,unsigned,MarvelCookedBytes*);
bool marvel_stage01_product_global_input_source_decode(MarvelStage01ProductGlobalData*,unsigned,MarvelCookedBytes);
bool marvel_stage01_product_global_input_source_finish(MarvelStage01ProductGlobalData*);
#endif
bool marvel_stage01_product_global_input_load('''))
edit('marvel_stage01_product_global_data.c',lambda s:rep(s,'bool marvel_stage01_product_global_input_load(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_input_source_read(MarvelStage01ProductGlobalData*d,unsigned i,MarvelCookedBytes*out){
 if(!live(d)||d->input_loaded||!out||out->data||out->size||i>2)return false;
 MarvelSourceInputRegistry*r=&d->input;
 if(!i)return !r->source_phased&&marvel_stage01_product_global_content_read(d->content,d->engine.action_sets,65536,out);
 return r->source_serializing&&r->source_set_count==i-1&&
   marvel_stage01_product_global_content_read(d->content,r->source_paths[i-1],65536,out);
}
bool marvel_stage01_product_global_input_source_decode(MarvelStage01ProductGlobalData*d,unsigned i,MarvelCookedBytes b){
 if(!live(d)||d->input_loaded||i>2)return false;
 if(!i){
  d->input_ops=(MarvelSourceInputRegistryOps){d,input_content,settings_absent,settings_default,controller_visit,controller_tick};
  return marvel_source_input_registry_source_list(&d->input,&d->input_ops,d->serial,d->generation,&d->engine,b);
 }
 return marvel_source_input_registry_source_set(&d->input,i-1,d->serial,b);
}
bool marvel_stage01_product_global_input_source_finish(MarvelStage01ProductGlobalData*d){
 if(!live(d)||d->input_loaded||!marvel_source_input_registry_source_finish(&d->input))return fail(d);
 d->input_loaded=true;return true;
}
#endif
bool marvel_stage01_product_global_input_load('''))
edit('marvel_product_process_ctor.h',lambda s:rep(rep(s,' const struct MarvelPrologueTextureCache *manifest_texture_cache;',''' MarvelSourceObjectCacheItem *action_cache_item[3];
 unsigned action_scope,action_completed,action_manifest_bits;
 const struct MarvelPrologueTextureCache *manifest_texture_cache;'''),'/* Same process source manifest FileExists, real pending nested named','''bool marvel_product_process_action_load(MarvelProductProcessCtor*);
bool marvel_product_process_action_owns_raw(const MarvelProductProcessCtor*,MarvelCookedBytes);
 /* Same process source manifest FileExists, real pending nested named'''))
def pc(s):
 # type name and last basename independently (prior three unchanged)
 s=rep(s,'static bool early_asset_notice(MarvelProductProcessCtor*p,const char*name,bool complete){','static bool source_asset_notice(MarvelProductProcessCtor*p,const char*type,const char*name,bool complete){')
 s=rep(s,'!name||strlen(name)>24','!type||strlen(type)>24||!name||strlen(name)>24')
 s=rep(s,'name,name,complete?','type,name,complete?')
 s=rep(s,'static bool early_settings_cache_begin(','static bool early_asset_notice(MarvelProductProcessCtor*p,const char*name,bool complete){return source_asset_notice(p,name,name,complete);}\nstatic bool early_settings_cache_begin(')
 pos='static int manifest_bg_row('
 s=rep(s,pos,'''static const char*action_manifest_path(unsigned i){
 static const char*paths[]={"D:/Content/Global/InputActionSets.zpbn","D:/Content/InputActions/Menu.zpbn","D:/Content/InputActions/Player.zpbn"};
 return i<3?paths[i]:NULL;
}
static bool manifest_action_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 if(!same_thread(p)||!p->menu_create_or_load_complete||p->action_scope<1||p->action_scope>3||
   p->action_completed!=p->action_scope-1||!p->typed_disc||p->typed_disc->process!=p||
   p->typed_disc->global_manager!=p->typed_global.manager||p->paris_object_scope!=3||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ACTION_LOAD)||
   !marvel_product_context_state_read(&p->source_context_state,&s)||s.generation!=p->generation||s.context||s.worker||
   s.use_global_content||s.serializing||s.handed_off)return false;
 const MarvelSourceObjectCacheItem*x=p->action_cache_item[p->action_scope-1];
 return x&&marvel_source_object_cache_owns_item(&p->typed_global,x)&&!x->object&&!x->object_identity;
}
'''+pos)
 s=rep(s,' unsigned phase=p->manifest_texture_phase;', ''' if(manifest_action_scope(p))return manager==p->typed_global.manager&&m->initialized&&p->menu_manifest_reached&&
   !(p->action_manifest_bits&(1u<<(p->action_scope-1)))&&!strcmp(path,action_manifest_path(p->action_scope-1));
 unsigned phase=p->manifest_texture_phase;''')
 s=rep(s,'bool marvel_product_process_bind_global_json_cache(','''bool marvel_product_process_action_owns_raw(const MarvelProductProcessCtor*p,MarvelCookedBytes k){
 if(!manifest_action_scope(p))return false;
 static const char*slash[]={"Global/InputActionSets","InputActions/Menu","InputActions/Player"};
 static const char*back[]={"Global\\\\InputActionSets","InputActions\\\\Menu","InputActions\\\\Player"};
 unsigned i=p->action_scope-1;
 return (p->action_manifest_bits&(1u<<i))&&(marvel_cooked_string_equals(k,slash[i])||marvel_cooked_string_equals(k,back[i]));
}
bool marvel_product_process_action_load(MarvelProductProcessCtor*p){
 SDL_mutex*m=NULL;MarvelProductContextSnapshot state={0};
 if(!same_thread(p)||!p->menu_create_or_load_complete||!p->menu_manifest_reached||p->action_scope||p->action_completed||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ACTION_LOAD)||!marvel_product_process_content_monitor_read(p,&m)||
   !p->source_initial_preloaded_names||p->source_initial_preloaded_names->count||p->paris_object_scope!=3||
   !marvel_product_context_state_read(&p->source_context_state,&state)||state.context||state.worker||state.use_global_content||state.serializing||
   !p->globals->data->input.source_product_ctor||p->globals->data->input.id!=p->globals->ctor[MARVEL_CTOR_ACTION_MANAGER])return false;
 MarvelSourceInputRegistry*r=&p->globals->data->input;
 static const char*keys[]={"global/inputactionsets","inputactions/menu","inputactions/player"};
 static const char*names[]={"InputActionSets","Menu","Player"};
 static const char*types[]={"InputActionSetList","InputActionSet","InputActionSet"};
 for(unsigned i=0;i<3;i++){
  const MarvelSourceObjectCacheItem*prior=NULL;MarvelSourceObjectCacheItem*parent=i?p->action_cache_item[i-1]:p->menu_cache_item;
  /* #11859 explicit true,false; #11860 default overload uses actual
     UseGlobal=false, no current ContextInfo -> same actual global manager.
     Original #20055 still checks actual preloaded names/plain global key. */
  if(p->typed_global.loaded.count!=3+i||p->typed_global.stack.count!=3+i||p->content->count!=3+i||
    !parent||p->typed_global.stack.rows[2+i]!=parent||!parent->object_identity||
    !marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)||prior||SDL_TryLockMutex(m))return fail(p);
  bool ok=marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)&&!prior&&
    p->source->owns_actual_early_asset_route(p->source->ctx,p,MARVEL_CTOR_ACTION_LOAD,false);
  uint32_t started=SDL_GetTicks();
  ok=ok&&p->source->owns_actual_early_asset_route(p->source->ctx,p,MARVEL_CTOR_ACTION_LOAD,true)&&
    source_asset_notice(p,types[i],names[i],false)&&marvel_source_object_cache_begin(&p->typed_global,keys[i],names[i],started,&p->action_cache_item[i])&&
    p->action_cache_item[i]->parent==parent&&p->source_static_dlc&&!p->source_static_dlc->count;
  if(ok)p->action_scope=i+1;
  bool exists=false;MarvelCookedBytes b={0};
  ok=ok&&marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,
    p->source_working_directory,action_manifest_path(i),&exists)&&exists;
  if(ok)p->action_manifest_bits|=1u<<i;
  ok=ok&&marvel_stage01_product_global_input_source_read(p->globals->data,i,&b);
  if(ok){p->paris_object_scope=2;ok=marvel_stage01_product_global_input_source_decode(p->globals->data,i,b);}
  const void*obj=i==0?(const void*)&r->source_list:i==1?(const void*)&r->menu:(const void*)&r->player;
  uint64_t id=i?r->set_identity[i-1]:r->source_list.identity;
  if(ok){
   p->paris_object_scope=3;uint64_t finished=started+(uint32_t)(SDL_GetTicks()-started);
   ok=id&&marvel_source_object_cache_publish(&p->typed_global,p->action_cache_item[i],obj,id,finished)&&
      marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)&&prior==p->action_cache_item[i]&&source_asset_notice(p,types[i],names[i],true);
  }
  p->action_scope=0;
  if(SDL_UnlockMutex(m))ok=false;
  if(!ok)return fail(p);
  p->action_completed++;
  if(!i){if(!marvel_source_input_registry_source_select_paths(r,p->serial))return fail(p);}
  else if(!marvel_source_input_registry_source_add(r,i-1,obj,id))return fail(p);
 }
 return (p->action_completed==3&&p->action_manifest_bits==7&&marvel_stage01_product_global_input_source_finish(p->globals->data))||fail(p);
}
bool marvel_product_process_bind_global_json_cache(''')
 return s
edit('marvel_product_process_ctor.c',pc)
edit('marvel_stage01_product_global_services.c',lambda s:rep(s,'        case MARVEL_CTOR_ACTION_LOAD:\n','''        case MARVEL_CTOR_ACTION_LOAD:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                if(!marvel_product_process_action_load(s->binary_process))return fail(s);
                source=s->data->input.root;break;
            }
#endif
'''))
edit('marvel_product_native_context_main.c',lambda s:rep(rep(s,' case MARVEL_CTOR_ACTION_LOAD:return key(k,"Global/InputActionSets")||key(k,"InputActions/Menu")||key(k,"InputActions/Player");',''' case MARVEL_CTOR_ACTION_LOAD:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(a->globals.binary_process)return marvel_product_process_action_owns_raw(&a->process,k);
#endif
  return key(k,"Global/InputActionSets")||key(k,"InputActions/Menu")||key(k,"InputActions/Player");'''),'(step!=MARVEL_CTOR_MENU_SETTINGS||!p->game_create_or_load_complete))','(step!=MARVEL_CTOR_MENU_SETTINGS||!p->game_create_or_load_complete)&&\n    (step!=MARVEL_CTOR_ACTION_LOAD||!p->menu_create_or_load_complete))'))

edit('marvel_product_input_ctor.c',lambda s:rep(rep(s,'#include <string.h>', '#include <string.h>\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_product_process_ctor.h"\n#endif'), ' return r->source_product_ctor&&r->id==p->action_manager', '''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const MarvelProductProcessCtor*b=p->globals->binary_process;
 if(b){
  const MarvelSourceObjectCacheItem*list=NULL,*menu=NULL,*player=NULL;SDL_mutex*m=NULL;
  if(!marvel_product_process_content_monitor_read(b,&m)||SDL_LockMutex(m))return false;
  bool ok=!(!r->source_phased||r->source_serializing||r->source_set_count!=2||b->action_scope||b->action_completed!=3||b->action_manifest_bits!=7||
    !marvel_source_object_cache_lookup(&b->typed_global,"global/inputactionsets",&list)||list!=b->action_cache_item[0]||
    !marvel_source_object_cache_lookup(&b->typed_global,"inputactions/menu",&menu)||menu!=b->action_cache_item[1]||
    !marvel_source_object_cache_lookup(&b->typed_global,"inputactions/player",&player)||player!=b->action_cache_item[2]||
    !list||!menu||!player||list->object!=&r->source_list||menu->object!=&r->menu||player->object!=&r->player||
    list->object_identity!=r->source_list.identity||menu->object_identity!=r->set_identity[0]||player->object_identity!=r->set_identity[1]||
    menu->parent!=list||player->parent!=menu||r->source_sets[0]!=&r->menu||r->source_sets[1]!=&r->player);
  if(SDL_UnlockMutex(m)||!ok)return false;
 }
#endif
 return r->source_product_ctor&&r->id==p->action_manager'''))
