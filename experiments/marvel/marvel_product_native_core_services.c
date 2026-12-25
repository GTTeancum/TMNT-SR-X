#include "marvel_product_native_core_services.h"
#include <windows.h>
#include <nxdk/mount.h>
#include <SDL.h>
#include <string.h>
static bool live(const MarvelProductNativeCoreServices*p){return p&&p->prepared&&p->source&&p->globals&&p->globals->prepared&&!p->globals->failed&&p->process&&p->platform&&p->source->owns_actual_application(p->source->ctx,p->globals,p->globals->generation);}
static bool ctor(void*u,MarvelProductCtorStep v){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_global_services_ctor_current(p->globals,v);}
static bool context(MarvelProductNativeCoreServices*p){
 return live(p)&&p->process->context&&marvel_product_process_ctor_owns(p->process,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->process->context);
}
bool marvel_product_native_core_storage(void*u,uint64_t storage,uint64_t gen){
 MarvelProductNativeCoreServices*p=u;return live(p)&&storage&&p->globals->storage==storage&&p->globals->generation==gen&&tmnxOriginalStorageOwns();
}
static bool backend(void*u){
 MarvelProductNativeCoreServices*p=u;unsigned n=0;bool xid=false;
 return live(p)&&p->process->paris&&tmnxOriginalPreRendererInputReady()&&tmnxOriginalPadTopology(&n,&xid)&&n==4&&xid;
}
bool marvel_product_native_core_read_steam(void*u,bool*out){
 MarvelProductNativeCoreServices*p=u;
 /* This actual native product backend is built from NXDK SDL XID, with
  * no compatible Steam provider registered. Not an arbitrary cloud
  * login/status assumption or a claim of Steam API execution. */
#ifdef TMNX_XBOX
 if(!out||!backend(p))return false;*out=false;return true;
#else
 (void)p;(void)out;return false;
#endif
}
bool marvel_product_native_core_read_epic_provider(void*u,bool*out){
 MarvelProductNativeCoreServices*p=u;
#ifdef TMNX_XBOX
 if(!out||!backend(p))return false;*out=false;return true;
#else
 (void)p;(void)out;return false;
#endif
}
bool marvel_product_native_core_read_editor(void*u,bool*out){
 MarvelProductNativeCoreServices*p=u;MarvelProductContextSnapshot s={0};if(!out||!context(p)||!marvel_product_context_state_read(&p->process->source_context_state,&s))return false;*out=s.editor;return true;
}
static bool debug_absent(void*u,bool*out){
 MarvelProductNativeCoreServices*p=u;if(!out||!live(p)||!p->platform->no_startup_args||!context(p)||!nxIsDriveMounted('D')||!ctor(p,MARVEL_CTOR_DEBUG_SETTINGS))return false;
 /* Actual dashboard native process source working directory is D: root:
  * Windows GetFullPath(CurrentDirectory/../../../debugsettings.json)
  * reaches drive root, never consult host/user PC. Native source path
  * probe once, refuses present/inaccessible rather than fresh defaults. */
 SetLastError(ERROR_SUCCESS);
 DWORD attrs=GetFileAttributesA("D:\\debugsettings.json");
 if(attrs!=INVALID_FILE_ATTRIBUTES){*out=false;return true;}
 DWORD code=GetLastError();if(code!=ERROR_FILE_NOT_FOUND)return false;*out=true;return true;
}
static bool init_epic(void*u,bool*available,bool*success){
 MarvelProductNativeCoreServices*p=u;bool provider=true;
 if(!available||!success||!ctor(p,MARVEL_CTOR_EPIC_INIT)||p->epic_attempted||!marvel_product_native_core_read_epic_provider(p,&provider)||provider)return false;
 /* Actual unsupported native platform provider branch. No remote SDK exists
  * and the original successful Initialize/interface path is not claimed. */
 p->epic_attempted=true;*available=false;*success=false;return true;
}
static bool owns_save_ctor(void*u,const MarvelProductInitialSaveOwner*s,MarvelProductCtorStep v){MarvelProductNativeCoreServices*p=u;return live(p)&&s==p->saves&&ctor(p,v)&&marvel_product_native_core_storage(p,p->globals->storage,p->globals->generation);}
static bool threaded(void*u,bool*out){
 MarvelProductNativeCoreServices*p=u;uint64_t id;bool load;
 return out&&context(p)&&marvel_product_process_context_read(p->process,&id,&load,out)&&id==p->process->context&&load;
}
static bool enter_save_thread(void*u,const MarvelProductInitialSaveOwner*s,SDL_threadID thread){
 MarvelProductNativeCoreServices*p=u;if(!live(p)||s!=p->saves||!s->loading||p->save_thread||thread!=SDL_ThreadID()||thread==s->main_thread||!thread)return false;
 /* Original Threading.SetThreadType(4) CPU count <2 literal return.
  * Actual native Xbox GetSystemInfo authentic one processor. On another
  * platform explicit source affinity mapping would be required. */
 SYSTEM_INFO info={0};GetSystemInfo(&info);if(info.dwNumberOfProcessors!=1)return false;
 p->save_thread=thread;return true;
}
static bool owns_save_thread(void*u,const MarvelProductInitialSaveOwner*s,SDL_threadID thread){MarvelProductNativeCoreServices*p=u;return live(p)&&s==p->saves&&s->loading&&thread&&thread==p->save_thread&&thread==SDL_ThreadID()&&s->load_thread_id==thread;}
static bool done9(void*u,const MarvelProductInitialSaveOwner*s,uint64_t id){MarvelProductNativeCoreServices*p=u;return live(p)&&p->messages&&marvel_original_product_messages_initial_save_done9(p->messages,s,id);}
static bool import_ugc(void*u,const MarvelProductInitialSaveOwner*s,uint64_t id,uint64_t*out){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_import_ugc(p->early,s,id,out);}
static bool owns_ugc(void*u,uint64_t id,uint64_t receipt){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_owns_ugc(p->early,id,receipt);}
static bool startup_display(void*u,bool*force,int*mode,float*scale,bool*vsync){
 MarvelProductNativeCoreServices*p=u;if(!live(p)||!force||!mode||!scale||!vsync||!p->platform->prepared||!p->platform->no_startup_args||
 !p->platform->params.read_actual_startup_params(p->platform,force,mode,scale)||!p->platform->params.owns_actual_startup_params(p->platform,*force,*mode,*scale))return false;
 /* Source SettingsSaveGame..cctor exact StaticVSync=true. */
 *vsync=true;return true;
}
static bool filter(void*u,const MarvelProductInitialSaveOwner*s,unsigned f){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_filter(p->early,s,f);}
static bool language(void*u,const MarvelProductInitialSaveOwner*s,const char*l){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_language(p->early,s,l);}
static bool login(void*u,const MarvelProductInitialSaveOwner*s,bool r){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_login(p->early,s,r);}
static bool settings_tail(void*u,const MarvelProductInitialSaveOwner*s){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_early_settings_owns_tail(p->early,s);}
static bool owns_settings_visit(void*u,const MarvelProductInitialSaveOwner*s,MarvelInitialSaveKind k){
 MarvelProductNativeCoreServices*p=u;return live(p)&&s==p->saves&&k<=MARVEL_INITIAL_SAVE_SETTINGS&&s->loading&&s->current==(int)k&&s->rows[k].request_load&&!s->rows[k].loaded&&owns_save_thread(p,s,s->load_thread_id)&&ctor(p,MARVEL_CTOR_BLOCK_SAVE_LOAD);
}
bool marvel_product_native_core_datetime(void*u,int64_t*out){
 MarvelProductNativeCoreServices*p=u;if(!out||!live(p))return false;SYSTEMTIME now={0};FILETIME ft={0};
 GetLocalTime(&now);if(now.wYear<1601||!SystemTimeToFileTime(&now,&ft))return false;
 uint64_t ticks=(uint64_t)ft.dwLowDateTime|((uint64_t)ft.dwHighDateTime<<32);
 /* .NET local DateTime ticks epoch 0001, native actual local FILETIME
  * epoch 1601; no invented wall-clock date. */
 const uint64_t offset=UINT64_C(504911232000000000);if(ticks>(uint64_t)INT64_MAX-offset)return false;
 *out=(int64_t)(ticks+offset);return true;
}
static bool filter_zero(void*u,uint64_t*out){MarvelProductNativeCoreServices*p=u;if(!out||!context(p)||!marvel_product_process_early_filter(p->process,0))return false;*out=p->process->context;return true;}
static bool owns_filter_zero(void*u,uint64_t id){MarvelProductNativeCoreServices*p=u;return context(p)&&id==p->process->context&&marvel_product_process_initial_filter_owns(p->process);}
static bool network_settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
 MarvelProductNativeCoreServices*p=u;return live(p)&&gen==p->globals->generation&&e.data==p->globals->engine.data&&e.size==p->globals->engine.size&&g.data==p->globals->game.data&&g.size==p->globals->game.size&&
 marvel_stage01_product_global_content_owns(p->globals->content,(MarvelCookedBytes){(const uint8_t*)"Global/EngineSettings",21},e,gen)&&
 marvel_stage01_product_global_content_owns(p->globals->content,(MarvelCookedBytes){(const uint8_t*)"Global/GameSettings",19},g,gen);
}
static bool network_ctor(void*u,uint64_t manager){MarvelProductNativeCoreServices*p=u;return live(p)&&p->early&&manager&&manager==p->early->network_manager&&owns_settings_visit(p,p->saves,MARVEL_INITIAL_SAVE_SETTINGS)&&p->early->loc_ctor&&!p->network->prepared;}
static bool game_packets(void*u,uint64_t id){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_ADD_GAME_PACKETS);}
static bool channels(void*u,uint64_t id){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_NETWORK_CHANNELS);}
static bool network_login(void*u,uint64_t id,bool r){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&
 ((!r&&owns_settings_visit(p,p->saves,MARVEL_INITIAL_SAVE_SETTINGS)&&!p->early->login_reached)||p->source->owns_actual_network_login(p->source->ctx,id,r));}
static bool network_channel(void*u,uint64_t id,unsigned ch){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&p->source->owns_actual_network_channel(p->source->ctx,id,ch);}
static bool network_tick(void*u,uint64_t id,uint64_t v,float dt){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&p->source->owns_actual_network_outer_tick(p->source->ctx,id,v,dt);}
static bool network_players(void*u,size_t*out,bool*remote){
 MarvelProductNativeCoreServices*p=u;if(!live(p)||!out||!remote||!p->globals->data->players_constructed)return false;
 MarvelSourcePlayerManager*m=&p->globals->data->players;if(m->failed||m->class_empty_only||m->count>4)return false;
 *out=m->count;*remote=false;for(size_t i=0;i<m->count;++i){if(!m->rows[i].live)return false;if(!m->rows[i].local)*remote=true;}return true;
}
static bool network_loading(void*u,bool*out){MarvelProductNativeCoreServices*p=u;MarvelProductContextSnapshot s={0};if(!out||!context(p)||!marvel_product_context_state_read(&p->process->source_context_state,&s))return false;if(s.handed_off)return p->source->read_actual_postboot_loading&&p->source->read_actual_postboot_loading(p->source->ctx,out);*out=s.loading;return true;}
static bool packet(void*u,uint64_t id,uint64_t visit,unsigned type,const void*data,bool reliable,const void*recipient){MarvelProductNativeCoreServices*p=u;return live(p)&&id&&id==p->early->network_manager&&p->source->owns_actual_packet_request(p->source->ctx,id,visit,type,data,reliable,recipient);}
bool marvel_product_native_core_services_prepare(MarvelProductNativeCoreServices*p,const MarvelProductNativeCoreSourceOps*o,MarvelProductGlobalServices*g,MarvelProductProcessCtor*process,MarvelProductNativePlatformCtor*platform,MarvelProductInitialSaveOwner*s,MarvelProductInputCtor*i,MarvelProductDebugEpicCtor*d,MarvelProductEarlySettingsServices*e,MarvelProductLocalNetwork*n,MarvelOriginalProductMessageSystem*m){
 if(!p||p->prepared||!o||!g||!g->prepared||g->constructed||!process||!process->prepared||process->globals!=g||!platform||!platform->prepared||platform->globals!=g||!s||!i||!d||!e||!n||!m||
 !o->owns_actual_application||!o->owns_actual_network_channel||!o->owns_actual_network_outer_tick||!o->owns_actual_network_login||!o->owns_actual_packet_request)return false;
 *p=(MarvelProductNativeCoreServices){.source=o,.globals=g,.process=process,.platform=platform,.saves=s,.input=i,.debug_epic=d,.early=e,.network=n,.messages=m,.prepared=true};
 p->save_ops=(MarvelProductInitialSaveOps){.ctx=p,.owns_actual_ctor=owns_save_ctor,.owns_actual_native_storage=marvel_product_native_core_storage,.read_actual_steam_initialized=marvel_product_native_core_read_steam,.read_actual_threaded_save_system=threaded,.enter_actual_save_thread_type4=enter_save_thread,.owns_actual_save_thread_type4=owns_save_thread,.send_initial_done_loading9=done9,.import_empty_original_ugc=import_ugc,.owns_ugc_import=owns_ugc,.read_actual_startup_display=startup_display,.apply_actual_initial_display_filter=filter,.set_actual_initial_language=language,.login_actual_initial_network=login,.owns_initial_settings_tail=settings_tail};
 p->early_ops=(MarvelProductEarlySettingsOps){.ctx=p,.owns_current_original_settings_visit=owns_settings_visit,.read_actual_steam_initialized=marvel_product_native_core_read_steam,.read_actual_editor_mode=marvel_product_native_core_read_editor,.actual_local_datetime_now=marvel_product_native_core_datetime,.apply_actual_context_filter_zero=filter_zero,.owns_actual_context_filter_zero=owns_filter_zero};
 p->input_ops=(MarvelProductInputCtorOps){p,ctor,backend,marvel_product_native_core_read_steam};
 p->debug_ops=(MarvelProductDebugEpicOps){p,ctor,debug_absent,marvel_product_native_core_read_editor,marvel_product_native_core_read_epic_provider,init_epic};
 p->network_ops=(MarvelProductLocalNetworkOps){.ctx=p,.owns_source_settings=network_settings,.read_actual_native_provider=marvel_product_native_core_read_epic_provider,.owns_singleton_constructor=network_ctor,.owns_game_packet_append=game_packets,.owns_channels_assignment=channels,.owns_login_visit=network_login,.owns_channel_visit=network_channel,.owns_outer_network_tick=network_tick,.read_actual_local_players=network_players,.read_context_loading=network_loading,.owns_packet_request=packet};
 return live(p)&&marvel_product_initial_save_prepare(s,&p->save_ops,g)&&marvel_product_early_settings_prepare(e,&p->early_ops,s,n,&p->network_ops)&&marvel_product_input_ctor_prepare(i,&p->input_ops,g)&&marvel_product_debug_epic_prepare(d,&p->debug_ops,g);
}
bool marvel_product_native_core_read_settings(void*u,uint64_t*out){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_initial_save_read_settings(p->saves,out);}
bool marvel_product_native_core_owns_fresh_settings(void*u,uint64_t id,uint64_t gen){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_initial_save_owns_fresh_settings(p->saves,id,gen);}
bool marvel_product_native_core_player_save_register(void*u,unsigned i,MarvelSourceSaveGame*s,uint64_t*out){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_initial_save_register_player(p->saves,i,s,out);}
bool marvel_product_native_core_player_save_owns(void*u,unsigned i,const MarvelSourceSaveGame*s,uint64_t receipt){MarvelProductNativeCoreServices*p=u;return live(p)&&marvel_product_initial_save_owns_player(p->saves,i,s,receipt);}
