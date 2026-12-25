#include "marvel_original_product_audio.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
static const char*const keys[]={"manifest/OriginalAudio.maud","manifest/OriginalAudioMix.mvca","manifest/OriginalAudioLayers.mly",
 "manifest/OriginalAudioVoiceCurves.mcv","manifest/OriginalAudioIdentity.maio","manifest/OriginalAudioDescription.madp","manifest/OriginalLogoOrder.mlgo"};
static const char*const hashes[]={
 "df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997",
 "30c88032bda82cee0fab8641d94e0b2514ad8bb6836471581e49956eefaca86c",
 "b3d5bac95327e424c3779ea21e0b2df65183887ba3db321b6aad0986280cd3a7",
 "4fd3bda56962243d655c986061efc170d4b4f97044d0a16b459a6c939b1099b6",
 "53f835e92af2fe8224e7194ce9295d56d39ec75edea587e74e3f42177b28a1b8",
 "a5db1f4ec45919885b7a9673d17cf9cc7ec3ee53d726e355b931dd4365820a3f",
 "2364af9767c5ac81c3b3c500fd0efdb38ea796fab282f62fdf15b27a118d1823"};
#define KEY(k) ((MarvelCookedBytes){(const uint8_t*)k,sizeof(k)-1})
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size==b.size;}
static bool dig(const char*s,uint8_t*out){if(!s||strlen(s)!=64)return false;for(unsigned i=0;i<32;i++){unsigned v=0;for(unsigned j=0;j<2;j++){
 char c=s[2*i+j];if(c>='0'&&c<='9')v=v*16+c-'0';else if(c>='a'&&c<='f')v=v*16+c-'a'+10;else return false;}out[i]=v;}return true;}
static bool sha(MarvelCookedBytes b,const uint8_t*h){uint8_t x[32];if(!b.data||!b.size)return false;marvel_source_sha256(b.data,b.size,x);return !memcmp(x,h,32);}
bool marvel_original_product_audio_current_config(MarvelOriginalProductAudioConfig*c){
 if(!c)return false;for(unsigned i=0;i<7;i++)if(!dig(hashes[i],c->sha[i]))return false;
 return dig("8b0aa4fbe27325560d2adf5bcd3ed2cdd26cb630434bf3cbf6086e8aa16e9195",c->sound_settings_sha);
}
static bool fail(MarvelOriginalProductAudio*p){if(p)p->failed=true;return false;}
static bool live(MarvelOriginalProductAudio*p)
{return p&&p->prepared&&!p->failed&&p->globals&&p->globals->constructed&&!p->globals->failed&&p->globals->generation==p->generation&&
 p->workers==p->globals->preload&&p->ops.owns_actual_boot_epoch(p->ops.ctx,p->globals,p->generation);}
static bool auth(MarvelOriginalProductAudio*p,uint64_t g,MarvelCookedBytes b,unsigned i)
{return live(p)&&g==p->generation&&same(b,p->manifest[i])&&sha(b,p->config.sha[i])&&p->ops.owns_actual_manifest(p->ops.ctx,keys[i],b,g);}
static bool catalog_auth(void*u,uint64_t g,MarvelCookedBytes m,MarvelCookedBytes settings)
{MarvelOriginalProductAudio*p=u;return auth(p,g,m,0)&&same(settings,p->source_settings)&&sha(settings,p->config.sound_settings_sha);}
static bool mix_auth(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,1);}
static bool layer_auth(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,2);}
static bool curve_auth(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,3);}
static bool id_auth(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){MarvelOriginalProductAudio*p=u;return c==&p->catalog&&auth(p,p->generation,b,4);}
static bool desc_auth(void*u,const MarvelOriginalAudioIdentityOrder*i,MarvelCookedBytes b){MarvelOriginalProductAudio*p=u;return i==&p->identities&&auth(p,p->generation,b,5);}
static bool logo_auth(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){MarvelOriginalProductAudio*p=u;return c==&p->catalog&&auth(p,p->generation,b,6);}
static bool storage(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t g,MarvelCookedBytes e)
{MarvelOriginalProductAudio*p=u;return live(p)&&o==&p->manager&&g==p->generation&&same(e,p->globals->engine)&&p->descriptions.accepted;}
static bool actual_manager(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t g,MarvelCookedBytes e)
{MarvelOriginalProductAudio*p=u;return storage(p,o,g,e)&&p->activated&&p->source_class_selected&&p->identity&&p->event_class_identity;}
static bool manager_identity(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t*out)
{MarvelOriginalProductAudio*p=u;if(!out||!actual_manager(p,o,p->generation,p->globals->engine))return false;*out=p->identity;return true;}
static bool actual_worker(void*u,const MarvelOriginalAudioInitOwner*o){MarvelOriginalProductAudio*p=u;return live(p)&&marvel_original_audio_product_preload_current(&p->preload,o);}
static bool owns_endpoint_epoch(void*u,uint64_t g){
 MarvelOriginalProductAudio*p=u;
 if(!live(p)||g!=p->generation||!p->activated||!p->ops.owns_actual_native_endpoint(p->ops.ctx,g))return false;
#ifdef TMNX_MARVEL_AUDIO_EXCLUSIVE_SOURCE_ENDPOINT
 if(p->frontend.backend){bool physical=false;return tmnxAudioProductEndpointRead(&p->frontend,&physical)&&physical;}
 return actual_worker(p,&p->manager)&&tmnxAudioProductEndpointAvailable();
#else
 return false;
#endif
}
static bool owns_menu(void*u,MarvelCookedBytes m,uint64_t g){MarvelOriginalProductAudio*p=u;return live(p)&&g==p->generation&&same(m,p->globals->data->menu_source)&&
 marvel_stage01_product_global_content_owns(p->globals->content,KEY("Global/MenuSettings"),m,g);}
static bool volumes(void*u,MarvelOriginalAudioVolumes*v){MarvelOriginalProductAudio*p=u;return marvel_original_audio_init_read_volumes(&p->manager,v);}
static bool prepare_endpoint(void*u,MarvelOriginalAudioInitOwner*o,MarvelOriginalFrontendAudio*a)
{MarvelOriginalProductAudio*p=u;return actual_worker(p,o)&&a==&p->frontend&&marvel_original_frontend_audio_prepare(a,&p->catalog,&p->mix,&p->layers,&p->curves,p->globals->data->menu_source,&p->frontend_ops);}
static bool endpoint(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalFrontendAudio*a)
{MarvelOriginalProductAudio*p=u;return actual_manager(p,o,p->generation,p->globals->engine)&&a==&p->frontend&&marvel_original_frontend_audio_shared_endpoint((void*)a,p->generation);}
static bool load_settings(void*u,const MarvelOriginalAudioInitOwner*o,MarvelCookedBytes expected){
 MarvelOriginalProductAudio*p=u;MarvelCookedBytes current={0};
 if(!actual_worker(p,o)||p->actual_settings_loaded||!same(expected,p->source_settings)||
    !marvel_stage01_product_global_content_read(p->globals->content,KEY("Audio/SoundsSettings"),256u*1024u,&current)||
    !marvel_stage01_product_global_content_owns(p->globals->content,KEY("Audio/SoundsSettings"),current,p->generation)||!eq(current,expected))return false;
 p->actual_settings_loaded=true;return true;
}
static bool global_parameter(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceParameter*a,float f,bool initial)
{MarvelOriginalProductAudio*p=u;return actual_manager(p,o,p->generation,p->globals->engine)&&(!initial||actual_worker(p,o))&&p->ops.owns_actual_global_parameter(p->ops.ctx,a,f,initial);}
static bool source_class(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceInstance*x)
{MarvelOriginalProductAudio*p=u;return actual_worker(p,o)&&x>=p->instances&&x<p->instances+MARVEL_ORIGINAL_PUBLIC_EVENTS&&x->ordinal==(size_t)(x-p->instances)&&x->ordinal==o->created;}
static bool player_character(void*u,MarvelCookedBytes lower,MarvelCookedBytes*out){
 MarvelOriginalProductAudio*p=u;if(!live(p)||!out||!lower.data||!marvel_product_global_services_character_singleton(p->globals))return false;
 MarvelStage01ProductGlobalData*d=p->globals->data;
 if(!d->characters_loaded||!d->character_manager||d->character_manager!=p->globals->character_singleton||!d->character_count||d->character_count>64)return false;
 *out=(MarvelCookedBytes){0};
 for(size_t j=0;j<d->character_count;j++){const MarvelStage01CharacterInfo*a=d->ordered[j];if(!a||!a->internal_name.data)return false;
    MarvelCookedBytes n=a->internal_name;if(n.size!=lower.size)continue;
    bool equal=true;for(size_t i=0;i<n.size;i++){unsigned c=n.data[i];if(c>=128)return false;if(c>='A'&&c<='Z')c=c-'A'+'a';if(c!=lower.data[i])equal=false;}
    if(equal){*out=n;return true;}
 }return true;
}
static bool loc(void*u,MarvelCookedBytes candidate,MarvelCookedBytes*out,bool*found){
 MarvelOriginalProductAudio*p=u;if(!out||!found||!live(p)||!candidate.data||!p->globals->frontend||!p->globals->frontend->loc.initialized||
   p->globals->frontend->loc.generation!=p->generation||p->globals->frontend->loc.loaded!=MARVEL_ORIGINAL_LANGUAGE_COUNT)return false;
 const MarvelOriginalLocOwner*l=&p->globals->frontend->loc;int i=marvel_original_loc_index(l,candidate);*found=i>=0;*out=(MarvelCookedBytes){0};
 if(i>=0){if((size_t)i>=l->languages[0].count)return false;*out=l->languages[0].rows[i].id;if(!eq(*out,candidate))return false;}return true;
}
static bool init_game(void*u,const MarvelOriginalAudioInitOwner*o,MarvelOriginalAudioSourceInstance*x)
{MarvelOriginalProductAudio*p=u;return marvel_original_game_sound_instance_init(&p->game_ops,o,x);}
static bool read_state(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceInstance*x,uint32_t*out)
{MarvelOriginalProductAudio*p=u;return marvel_original_audio_init_read_frontend_playback(&p->manager,o,x,out);}
static bool menu_reached(void*u,const char*k,bool m,MarvelCookedBytes e){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.reached_menu_request(p->ops.ctx,k,m,e);}
static bool cinematic_reached(void*u,MarvelCookedBytes e,bool m,bool l,bool r,int32_t id){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.reached_cinematic_request(p->ops.ctx,e,m,l,r,id);}
static bool logo_reached(void*u,uint64_t id,const char*k,bool stop,int32_t player,bool fade,int32_t source)
{MarvelOriginalProductAudio*p=u;return live(p)&&p->boot&&marvel_stage01_native_boot_runtime_reached_logo(p->boot,id,k,stop,player,fade,source);}
static bool release_logo(void*u,uint64_t c,uint64_t clock){MarvelOriginalProductAudio*p=u;return live(p)&&marvel_original_audio_outer_reached_logo_release(&p->outer,c,clock);}
static bool release_music(void*u,uint64_t c,uint64_t clock){MarvelOriginalProductAudio*p=u;return live(p)&&marvel_original_audio_outer_reached_music_release(&p->outer,c,clock);}
static bool music_stop(void*u,uint64_t id,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*plan,float f){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.reached_music_stop(p->ops.ctx,id,e,plan,f);}
static bool replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,float f){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.qualify_music_replacement(p->ops.ctx,e,n,f);}
static bool reached_replacement(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*plan,MarvelCookedBytes n,float f,uint64_t*c){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.reached_music_replacement(p->ops.ctx,e,plan,n,f,c);}
static const MarvelOriginalAudioSourceInstance* event(MarvelOriginalProductAudio*p,const MarvelOriginalAudioEvent*e){
 if(!live(p)||!e||!p->frontend.pending_live||!eq(p->frontend.pending,e->name))return NULL;
 unsigned count=atomic_load_explicit(&p->manager.published_events,memory_order_acquire);
 for(unsigned i=0;i<count;i++){const MarvelOriginalAudioSourceInstance*x=p->instances+i;
    if(x->native_handle==e->handle&&eq(x->source_name,e->name)&&x->game_sound_instance&&x->parse_info_complete)return x;}return NULL;
}
static bool before_event(MarvelOriginalProductAudio*p,const MarvelOriginalAudioEvent*e){
 const MarvelOriginalAudioSourceInstance*x=event(p,e);float chance,cooldown;
 if(!x||p->message_pending||x->paused_on_start||x->onplay_pending||x->cooldown_timer>0||
   !marvel_original_audio_init_read_play_settings(&p->manager,x,&chance,&cooldown)||chance<1)return false;
 MarvelOriginalAudioSourceMessage m={.id=25,.sound=x->source_name,.source_event_ordinal=x->ordinal};
 if(!p->ops.send_actual_audio_message(p->ops.ctx,&m))return false;
 p->message_pending=true;p->pending_source_ordinal=x->ordinal;p->sound_messages++;return true;
}
static bool after_event(MarvelOriginalProductAudio*p,const MarvelOriginalAudioEvent*e){
 const MarvelOriginalAudioSourceInstance*x=event(p,e);
 if(!x||!p->message_pending||p->pending_source_ordinal!=x->ordinal||!marvel_original_audio_init_begin_actual_onplay(&p->manager,x->ordinal,e->handle))return false;
 if(x->source_bubble_loc.size){
   MarvelOriginalAudioSourceMessage m={.id=29,.sound=x->source_name,.character=x->source_character_name,.loc=x->source_bubble_loc,.original_duration=x->duration,.source_event_ordinal=x->ordinal};
   if(!p->ops.send_actual_audio_message(p->ops.ctx,&m))return false;p->bubble_messages++;}
 if(!marvel_original_audio_init_finish_actual_onplay(&p->manager,x->ordinal))return false;p->message_pending=false;return true;
}
static bool before_sound(void*u,const MarvelOriginalAudioEvent*e,int32_t player){(void)player;return before_event(u,e);}
static bool after_sound(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t frames){(void)player;return frames&&after_event(u,e);}
static bool before_music(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name){return eq(e->name,name)&&before_event(u,e);}
static bool after_music(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name,uint32_t frames){return frames&&eq(e->name,name)&&after_event(u,e);}
static bool outer_visit(void*u,uint64_t v,float d,bool a,bool f){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.owns_outer_visit(p->ops.ctx,v,d,a,f);}
static bool root_bus(void*u,bool ready,bool changed,float f){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.attempt_actual_root_bus(p->ops.ctx,ready,changed,f);}
static bool stop_loop(void*u,const MarvelOriginalAudioSourceInstance*x){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.stop_actual_unreplayed_loop(p->ops.ctx,x);}
static bool update(void*u,uint64_t v){MarvelOriginalProductAudio*p=u;return live(p)&&p->ops.owns_actual_scalar_update(p->ops.ctx,v);}
bool marvel_original_product_audio_prepare(MarvelOriginalProductAudio*p,MarvelProductGlobalServices*g,MarvelSourcePreloadOwner*w,
 const MarvelOriginalProductAudioConfig*c,MarvelOriginalProductAudioOps ops){
 if(!p||p->prepared||!g||!g->constructed||g->failed||!w||g->preload!=w||!c||!g->data||!g->content||
   !ops.owns_actual_boot_epoch||!ops.owns_actual_audio_class_selection||!ops.owns_actual_native_endpoint||!ops.owns_actual_manifest||
   !ops.reached_menu_request||!ops.reached_cinematic_request||!ops.reached_music_stop||!ops.reached_music_replacement||!ops.qualify_music_replacement||
   !ops.send_actual_audio_message||!ops.owns_outer_visit||!ops.attempt_actual_root_bus||!ops.stop_actual_unreplayed_loop||!ops.owns_actual_scalar_update||
   !ops.owns_actual_global_parameter)return false;
 *p=(MarvelOriginalProductAudio){.globals=g,.workers=w,.ops=ops,.config=*c,.generation=g->generation,.prepared=true};
 if(!live(p)||!marvel_stage01_product_global_content_owns(g->content,KEY("Global/EngineSettings"),g->engine,g->generation)||
   !owns_menu(p,g->data->menu_source,g->generation))return fail(p);
 p->event_offsets=calloc(2780,sizeof *p->event_offsets);p->instances=calloc(MARVEL_ORIGINAL_PUBLIC_EVENTS,sizeof *p->instances);p->settings_storage=malloc(256u*1024u);
 if(!p->event_offsets||!p->instances||!p->settings_storage)return fail(p);
 uint8_t scratch[4096];char path[512];MarvelXboxOwnedFiles f={.compressed_limit=256u*1024u};MarvelCookedFileOps read=marvel_xbox_owned_file_ops(&f);
 if(marvel_cooked_open_typed(KEY("Audio/SoundsSettings"),&read,path,sizeof path,p->settings_storage,256u*1024u,scratch,sizeof scratch,&p->source_settings)!=MARVEL_COOKED_CONTENT_OK||
   !sha(p->source_settings,c->sound_settings_sha))return fail(p);
 for(unsigned i=0;i<7;i++){size_t bytes=0;void*b=dataReadFile(keys[i],&bytes);p->manifest[i]=(MarvelCookedBytes){b,bytes};if(!auth(p,p->generation,p->manifest[i],i))return fail(p);}
 if(!marvel_original_audio_catalog_admit(&p->catalog,p->manifest[0],p->source_settings,p->generation,p->event_offsets,2780,catalog_auth,p)||
   !marvel_original_audio_scalar_admit(&p->mix,&p->catalog,p->manifest[1],mix_auth,p)||
   !marvel_original_layer_catalog_admit(&p->layers,&p->catalog,p->manifest[2],layer_auth,p)||
   !marvel_original_voice_curves_admit(&p->curves,&p->catalog,p->manifest[3],curve_auth,p)||
   !marvel_original_audio_identity_order_admit(&p->identities,&p->catalog,p->manifest[4],p,id_auth)||
   !marvel_original_audio_description_source_admit(&p->descriptions,&p->identities,p->manifest[5],p,desc_auth)||
   !marvel_original_logo_order_admit(&p->logo_order,&p->catalog,p->manifest[6],p,logo_auth))return fail(p);
 p->game_ops=(MarvelOriginalGameSoundInstanceOps){p,source_class,player_character,loc};
 p->init_ops=(MarvelOriginalAudioInitOps){.ctx=p,.owns_prepared_storage=storage,.owns_actual_source_manager=actual_manager,
   .owns_actual_init_visit=actual_worker,.load_actual_sound_settings=load_settings,.prepare_actual_endpoint=prepare_endpoint,
   .owns_actual_endpoint=endpoint,.owns_actual_global_write=global_parameter,.init_actual_game_sound_instance=init_game,.read_actual_playback_state=read_state};
 p->frontend_ops=(MarvelOriginalFrontendAudioOps){.ctx=p,.exclusive_source_endpoint=true,.owns_audio_session=owns_endpoint_epoch,.owns_menu_source=owns_menu,.owns_native_endpoint=owns_endpoint_epoch,
   .read_actual_source_volumes=volumes,.reached_menu_request=menu_reached,.reached_cinematic_request=cinematic_reached,.reached_logo_request=logo_reached,
   .reached_logo_release_update=release_logo,.reached_music_stop=music_stop,.reached_music_release_update=release_music,
   .before_source_sound=before_sound,.after_source_sound=after_sound,.qualify_music_replacement=replacement,.reached_music_replacement=reached_replacement,
   .before_source_music=before_music,.after_source_music=after_music};
 p->outer_ops=(MarvelOriginalAudioOuterOps){.ctx=p,.owns_outer_visit=outer_visit,.owns_studio_update=update,.attempt_original_root_bus=root_bus,.stop_actual_unreplayed_loop=stop_loop};
 return (marvel_original_audio_init_prepare(&p->manager,&p->descriptions,&p->frontend,g->engine,p->instances,MARVEL_ORIGINAL_PUBLIC_EVENTS,&p->init_ops)&&
    marvel_original_audio_product_preload_prepare(&p->preload,&p->manager,w,p,manager_identity))||fail(p);
}
bool marvel_original_product_audio_bind_boot(MarvelOriginalProductAudio*p,MarvelStage01NativeBootRuntime*b){
 if(!live(p)||p->boot||!b||!b->prepared||b->generation!=p->generation||b->config.audio_init!=&p->manager||b->config.audio!=&p->frontend||
   b->config.logo_order!=&p->logo_order)return false;p->boot=b;return true;
}
bool marvel_original_product_audio_select_class(void*u,uint64_t*out){
 MarvelOriginalProductAudio*p=u;
 if(!live(p)||!out||*out||p->activated||p->source_class_selected||!marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
   !marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->globals->serial<=UINT64_MAX-2;if(ok){p->identity=++*p->globals->serial;p->event_class_identity=++*p->globals->serial;}
 if(!marvel_product_global_services_identity_end(p->globals))ok=false;
 if(!ok||!p->ops.owns_actual_audio_class_selection(p->ops.ctx,p->globals,p->event_class_identity))return fail(p);
 p->activated=p->source_class_selected=true;*out=p->event_class_identity;
 return marvel_original_audio_outer_prepare_product(&p->outer,&p->manager,&p->outer_ops)||fail(p);
}
bool marvel_original_product_audio_owns_class(void*u,uint64_t id)
{MarvelOriginalProductAudio*p=u;return live(p)&&p->activated&&p->source_class_selected&&id==p->event_class_identity&&id;}
bool marvel_original_product_audio_init_worker(void*u,uint64_t*out)
{MarvelOriginalProductAudio*p=u;return live(p)&&marvel_original_audio_product_preload_init(&p->preload,out)&&p->actual_settings_loaded&&p->manager.game_instances==MARVEL_ORIGINAL_PUBLIC_EVENTS;}
bool marvel_original_product_audio_owns_worker(void*u,uint64_t r)
{MarvelOriginalProductAudio*p=u;return live(p)&&p->actual_settings_loaded&&p->manager.game_instances==MARVEL_ORIGINAL_PUBLIC_EVENTS&&marvel_original_audio_product_preload_owns(&p->preload,r);}
bool marvel_original_product_audio_outer_tick(void*u,uint64_t v,float d,bool a,bool f)
{MarvelOriginalProductAudio*p=u;return live(p)&&p->activated&&marvel_original_audio_outer_tick(&p->outer,v,d,a,f);}
