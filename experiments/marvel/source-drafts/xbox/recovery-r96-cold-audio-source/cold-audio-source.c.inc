/* Original #20240 lazy getter; source #20365 before inherited #20234.
 * This diagnostic deliberately stops before #20265 AudioManager.Init.
 * Retained cold source objects are NOT complete audio data/preload/endpoint. */
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
static const char*const cold_parameters[5]={"Vol_Master","Vol_MUS","Vol_VO","Vol_SFX","MusicMarkers"};
bool marvel_original_product_audio_cold_bound(const MarvelOriginalProductAudio*p){
 return p&&p->cold.bound&&!p->prepared&&!p->failed&&p->globals&&p->globals->constructed&&!p->globals->failed&&
   p->generation==p->globals->generation&&p->workers==p->globals->preload&&p->ops.owns_actual_boot_epoch&&
   p->ops.owns_actual_boot_epoch(p->ops.ctx,p->globals,p->generation)&&!p->boot&&!p->source_settings.data&&
   !p->event_offsets&&!p->instances&&!p->settings_storage&&!p->manager.prepared&&!p->outer.prepared&&
   !p->manager.initialized&&!p->manager.initializing&&!p->manager.created&&!p->manager.global_count;
}
bool marvel_original_product_audio_bind_cold_prefix(MarvelOriginalProductAudio*p,MarvelProductGlobalServices*g,MarvelSourcePreloadOwner*w,
 const MarvelOriginalProductAudioConfig*c,MarvelOriginalProductAudioOps ops){
 if(!p||p->prepared||p->cold.bound||!g||!g->constructed||!g->initialize_renderer_prefix_complete||g->step_live||!g->binary_process||
    !w||g->preload!=w||!c||!ops.owns_actual_boot_epoch||!ops.owns_actual_audio_class_selection)return false;
 *p=(MarvelOriginalProductAudio){.globals=g,.workers=w,.ops=ops,.config=*c,.generation=g->generation};
 p->cold.bound=true;
 return marvel_original_product_audio_cold_bound(p)||fail(p);
}
static bool cold_engine_getter(MarvelOriginalProductAudio*p,unsigned visit,float*out){
 MarvelProductGlobalServices*g=p->globals;const MarvelProductProcessCtor*c=g->binary_process;
 const MarvelSourceObjectCacheItem*i=NULL;float music,sound,voice;
 if(!out||visit!=p->cold.engine_getters||visit>=3||!marvel_original_product_audio_cold_bound(p)||!p->cold.singleton||
    !c||c->globals!=g||c->thread!=SDL_ThreadID()||c->generation!=g->generation||
    !g->ops->owns_ctor(g->ops->ctx,MARVEL_CTOR_ENGINE_SETTINGS,g->ctor[MARVEL_CTOR_ENGINE_SETTINGS])||
    !c->engine_create_or_load_complete||!c->engine_binary_complete||
    !marvel_source_object_cache_lookup(&c->typed_global,"global/enginesettings",&i)||i!=c->engine_cache_item||
    !i->object||!i->object_identity||i->object_identity!=c->engine_binary_identity||i->object_identity!=g->ctor[MARVEL_CTOR_ENGINE_SETTINGS]||
    !marvel_cooked_boot_engine_audio_defaults(g->engine,&music,&sound,&voice)||
    !isfinite(music)||!isfinite(sound)||!isfinite(voice)||music<0||music>1||sound<0||sound>1||voice<0||voice>1)return false;
 if(visit==0){p->cold.engine=i->object;p->cold.engine_id=i->object_identity;}
 if(p->cold.engine!=i->object||p->cold.engine_id!=i->object_identity)return false;
 *out=visit==0?sound:visit==1?voice:music;p->cold.engine_getters++;return true;
}
static bool cold_objects(const MarvelOriginalProductAudio*p){
 if(!p->identity||p->cold.singleton!=&p->manager||p->cold.engine_getters!=3||!p->cold.engine||!p->cold.engine_id||
    p->cold.default_type!=0x02000c19u||!p->cold.current_music_name||*p->cold.current_music_name||
    p->cold.editor||p->manager.volumes.master!=1||!p->manager.volumes.game_active||
    atomic_load_explicit(&p->manager.game_active,memory_order_acquire)!=1)return false;
 for(unsigned i=0;i<10;i++){
  const MarvelOriginalColdAudioSlot*x=p->cold.slots[i];if(!x||!x->identity||x->identity<=p->identity||x->count||x->kind!=(i<3?1:i<5?2:3))return false;
  if(i<5){if(x->name)return false;}else if(x->name!=cold_parameters[i-5]||x->parameter_index!=-1)return false;
  for(unsigned j=0;j<i;j++)if(x==p->cold.slots[j]||x->identity<=p->cold.slots[j]->identity)return false;
 }
 return true;
}
static bool cold_select_class(MarvelOriginalProductAudio*p,uint64_t*out){
 if(!out||*out||!marvel_original_product_audio_cold_bound(p)||p->cold.constructed||p->cold.singleton||p->identity||
    p->activated||p->source_class_selected||!marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
    !marvel_product_global_services_identity_begin(p->globals))return false;
 p->cold.phase=1;bool ok=*p->globals->serial<=UINT64_MAX-12;
 if(ok)p->identity=++*p->globals->serial; /* real instance allocation before constructor */
 for(unsigned i=0;ok&&i<10;i++){
  MarvelOriginalColdAudioSlot*x=calloc(1,sizeof*x);if(!x){ok=false;break;}
  x->identity=++*p->globals->serial;x->kind=i<3?1:i<5?2:3;if(i>=5){x->parameter_index=-1;x->name=cold_parameters[i-5];x->parameter_index=-1;}
  p->cold.slots[i]=x;p->cold.phase=2+i;
 }
 /* #20365 default Type, then #20234 inherited fields, Object and static publication. */
 if(ok){
  p->cold.default_type=p->cold.event_type=0x02000c19u;
  p->manager.volumes=(MarvelOriginalAudioVolumes){1,1,1,1,true};atomic_init(&p->manager.game_active,1);
  atomic_init(&p->manager.published_events,0);atomic_init(&p->manager.published_sfx,0);atomic_init(&p->manager.published_music,0);
  atomic_init(&p->manager.endpoint_ready,0);atomic_init(&p->manager.source_initialized,0);
  p->cold.current_music_name="";p->cold.singleton=&p->manager;p->cold.editor=false;
  p->manager.volumes.master=1;p->cold.phase=12;
  ok=cold_engine_getter(p,0,&p->manager.volumes.sfx)&&cold_engine_getter(p,1,&p->manager.volumes.vo)&&cold_engine_getter(p,2,&p->manager.volumes.music);
 }
 if(ok){p->cold.constructed=cold_objects(p);ok=p->cold.constructed;}
 if(ok){p->game_ops=(MarvelOriginalGameSoundInstanceOps){p,source_class,player_character,loc};p->event_class_identity=++*p->globals->serial;p->cold.phase=13;}
 if(!marvel_product_global_services_identity_end(p->globals))ok=false;
 if(!ok||!p->ops.owns_actual_audio_class_selection(p->ops.ctx,p->globals,p->event_class_identity))return fail(p);
 /* Original #143 TypeDef Game.exe81 setter after actual getter returned. */
 p->cold.event_type=0x02000081u;p->activated=p->source_class_selected=true;*out=p->event_class_identity;p->cold.phase=14;return true;
}
bool marvel_original_product_audio_cold_owns_class(const MarvelOriginalProductAudio*p,uint64_t id){
 return marvel_original_product_audio_cold_bound(p)&&p->cold.constructed&&cold_objects(p)&&p->cold.phase==14&&
   p->cold.event_type==0x02000081u&&p->activated&&p->source_class_selected&&id&&id==p->event_class_identity&&id>p->identity&&
   !atomic_load_explicit(&p->manager.endpoint_ready,memory_order_acquire)&&!atomic_load_explicit(&p->manager.published_events,memory_order_acquire);
}
#endif
