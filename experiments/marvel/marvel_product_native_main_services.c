#include "marvel_product_native_main_services.h"
#include "marvel_stage01_native_title_join.h"
#include "marvel_source_sha256.h"
#include <SDL_thread.h>
#include <string.h>
#include <math.h>
static bool root(const MarvelProductNativeMainServices*n){return n&&n->prepared&&!n->failed&&n->overlays&&n->overlays->prepared&&!n->overlays->failed&&n->main&&n->audio&&n->reflection&&n->router&&n->router->prepared&&n->router->main==n->main&&n->router->audio==n->audio&&n->router->disc==n->overlays->disc&&n->router->render==n->overlays->render&&n->router->app&&n->router->app->boot==n->overlays->process->boot;}
static bool worker(const MarvelProductNativeMainServices*n){
 if(!root(n)||!n->router->worker_entered||!n->router->worker_suspended||n->router->worker_thread!=SDL_ThreadID())return false;
 MarvelStage01NativeBootRuntime*b=n->router->app->boot;return b->worker.request.target==MARVEL_BOOT_MAIN&&marvel_stage01_native_boot_load_on_worker(&b->worker,n->router->current_worker,&b->worker.request);
}
static bool current(const MarvelProductNativeMainServices*n,uint64_t id){
 if(!root(n)||!id||id!=n->main->context||!n->main->registry||!n->main->registry->current||n->main->registry->current->actual_source_object!=n->main)return false;
 return marvel_stage01_native_boot_registry_owns_registered(n->main->registry,MARVEL_BOOT_MAIN,id,n->main->ticket);
}
static bool at_init(const MarvelProductNativeMainServices*n,uint64_t id){return current(n,id)&&worker(n)&&n->main->menu.initialized&&!n->main->main.initialized&&!n->main->entered;}
static bool fixed(const MarvelProductNativeMainServices*n,float dt){return root(n)&&marvel_product_native_outer_owns_fixed(n->router->outer,n->router->outer->fixed,dt);}
static bool allocate(void*u,const MarvelProductMainBootOwner*m){MarvelProductNativeMainServices*n=u;return worker(n)&&m==n->main&&!m->allocated&&!m->registry&&!m->context&&!m->ticket&&n->router->app->boot->registry.current==NULL;}
static bool read_menu(void*u,uint64_t id,const char*k,uint64_t*out,MarvelCookedBytes*src){MarvelProductNativeMainServices*n=u;return worker(n)&&marvel_product_native_overlay_boot_main_read(n->overlays,id,k,out,src);}
static bool owns_menu(void*u,uint64_t id,uint64_t content,const MarvelFrontendMenu*m){MarvelProductNativeMainServices*n=u;return current(n,id)&&marvel_product_native_overlay_boot_main_owns(n->overlays,id,content,m);}
static const MarvelNativeMenuArtOps *art(void*u,MarvelProductMainBootOwner*m){MarvelProductNativeMainServices*n=u;return worker(n)&&m==n->main?marvel_product_native_overlay_boot_main_art(n->overlays,m):NULL;}
static bool bind(void*u,MarvelProductMainBootOwner*m){MarvelProductNativeMainServices*n=u;return worker(n)&&m==n->main&&marvel_product_native_overlay_boot_main_bind(n->overlays,m);}
static bool presenter(void*u,const MarvelProductMainBootOwner*m){MarvelProductNativeMainServices*n=u;return root(n)&&m==n->main&&marvel_product_native_overlay_boot_main_presenter_owns(n->overlays,m);}
static bool multi(void*u,uint64_t id,bool disabled){
 MarvelProductNativeMainServices*n=u;return at_init(n,id)&&disabled&&marvel_product_multidash_disable_game_creation(n->overlays->dash,disabled);
}
static int index(const char*k){if(!k)return -1;if(!strcmp(k,"HUD\\ArrowLeft"))return 0;if(!strcmp(k,"HUD\\ArrowRight"))return 1;return -1;}
static bool raw_owns(void*u,const char*k,uint64_t generation){
 MarvelNativeMainArrow*a=u;MarvelProductNativeMainServices*n=a?a->root:NULL;int i=index(k);
 if(i<0||!n||a!=n->arrows+i||!a->opened||a->id!=(i?MARVEL_BOOT_ARROW_RIGHT:MARVEL_BOOT_ARROW_LEFT)||!root(n)||generation!=n->overlays->globals->generation||!current(n,n->main->context))return false;
 MarvelProductContentContext consumer=n->overlays->disc->main_menu.consumer;
 if(a->actual_manager.global)return a->actual_manager.manager==n->overlays->global_content.manager&&!a->actual_manager.context;
 return a->actual_manager.context==n->main->context&&a->actual_manager.manager==consumer.manager&&!consumer.global&&consumer.context==a->actual_manager.context;
}
static bool load_arrow(void*u,uint64_t id,const char*k,uint64_t*out){
 MarvelProductNativeMainServices*n=u;int i=index(k);if(i<0||!out||*out||!at_init(n,id)||(i&&!n->arrows[0].ready))return false;
 MarvelNativeMainArrow*a=n->arrows+i;MarvelProductContextSnapshot snap={0};MarvelProductBootRenderRegistration*r=n->overlays->render;
 if(a->opened||!r->renderer.worker_live||!marvel_product_context_state_read(&n->overlays->process->source_context_state,&snap)||snap.context!=id||snap.ticket!=n->main->ticket||!snap.worker_alive||snap.actual_source_object!=n->main)return false;
 /* Actual first reached arrows have no resident raw/native BootTexture;
  * default overload picks actual shared global iff volatile UseGlobal.
  * Native original raw file owner is bound to that same actual manager. */
 if(r->textures.entries[a->id].live)return false;
 a->actual_manager=snap.use_global_content?n->overlays->global_content:n->overlays->disc->main_menu.consumer;
 a->opened=true;
 if(!marvel_boot_raw_texture_prepare(&a->raw,&r->textures,"D:/Marvel",n->overlays->globals->generation,1u<<a->id,a,raw_owns))return false;
 /* Separate short identity allocation from source resource work. Native
  * texture load receives two uniquely reserved original lease identities. */
 MarvelProductGlobalServices*g=n->overlays->globals;uint64_t local=0;
 if(!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<=UINT64_MAX-2;if(ok){local=*g->serial;*g->serial+=2;}
 if(!marvel_product_global_services_identity_end(g)||!ok)return false;
 if(!marvel_native_boot_texture_load(&r->textures,a->id,&a->raw.content,&local)||!marvel_native_boot_texture_live(&r->textures,a->id))return false;
 a->ready=true;*out=a->resource=r->textures.entries[a->id].resource;return true;
}
static bool arrow_owns(void*u,uint64_t id,const char*k,uint64_t receipt){
 MarvelProductNativeMainServices*n=u;int i=index(k);if(i<0||!current(n,id)||!receipt)return false;
 MarvelNativeMainArrow*a=n->arrows+i;MarvelNativeBootTextureOwner*r=&n->overlays->render->textures;
 return a->ready&&a->resource==receipt&&r->entries[a->id].source==&a->raw.content&&r->entries[a->id].resource==receipt&&marvel_native_boot_texture_live(r,a->id);
}
static bool options(void*u,MarvelProductMainMenuSettings*out){
 MarvelProductNativeMainServices*n=u;MarvelProductNativeCoreServices*c=n->overlays->core;MarvelProductBootRenderer*r=&n->overlays->render->renderer;
 if(!out||!at_init(n,n->main->context)||!c->saves->settings_static_defaults||!marvel_product_initial_save_owns_fresh_settings(c->saves,c->saves->rows[MARVEL_INITIAL_SAVE_SETTINGS].identity,c->globals->generation)||!marvel_product_settings_display_owns(&c->platform->settings)||!r->tail_ready||!r->device_width||!r->device_height)return false;
 MarvelProductFrontendContentOwner*f=c->globals->frontend;MarvelOriginalAudioVolumes v;
 if(!f->loc_ready||f->loc.selected<0||f->loc.selected>=13||!n->audio->audio||!marvel_original_audio_init_read_volumes(&n->audio->audio->manager,&v))return false;
 /* DialogBubble..cctor first source getter, literal true; no Settings.Read
  * reached in the authenticated missing-file branch. The SettingsSaveGame
  * own .cctor static vibration/shaking/damage flags are retained from
  * the actual earlier Settings source constructor. */
 if(!c->saves->subtitles_static_constructed){c->saves->subtitles_static_constructed=true;c->saves->settings_subtitles=true;}
 n->subtitles_read=true;
 *out=(MarvelProductMainMenuSettings){.language=(unsigned)f->loc.selected,.language_count=13,.filter=(unsigned)c->platform->settings.filter,.display_mode=(unsigned)c->platform->settings.mode,
  .display_width=r->device_width,.display_height=r->device_height,.game_width=c->globals->data->engine.logical_resolution[0],.game_height=c->globals->data->engine.logical_resolution[1],
  .game_scale=r->game_scale,.volume={v.master,v.music,v.sfx,v.vo},.subtitles=c->saves->settings_subtitles,.vibration=c->saves->settings_vibration,.shaking=c->saves->settings_shaking,.damage_numbers=c->saves->settings_damage_numbers,.vsync=c->platform->settings.vsync};
 return true;
}
static bool version(void*u,const char**out){
 static const uint8_t source_game[32]={0x40,0x42,0xe1,0x38,0xd6,0xf0,0x3a,0x9f,0x3a,0xb2,0x70,0x78,0xd6,0x30,0xe7,0x13,0x6e,0x79,0xa8,0x1f,0x09,0x6f,0x05,0x5a,0xa4,0x9d,0x9c,0x0d,0xf3,0x0b,0x1f,0x58};
 MarvelProductNativeMainServices*n=u;MarvelProductSourceReflectionCache*r=n->reflection;uint8_t hash[32];
 if(!out||!worker(n)||!current(n,n->main->context)||!n->main->menu.reset_visits||!r->prepared||r->generation!=n->overlays->globals->generation||r->manifest.size<84||!r->manifest.data||memcmp(r->manifest.data,"MPRF",4)||memcmp(r->manifest.data+52,source_game,32)||!r->owns_source_manifest(r->ctx,r->manifest,r->generation))return false;
 marvel_source_sha256(r->manifest.data,r->manifest.size,hash);if(memcmp(hash,r->manifest_sha,32))return false;
 /* Original MainMenu..cctor Assembly.GetExecutingAssembly().GetName().
  * Version.ToString(), ordinary authorized assembly metadata hash bound
  * above; no unsupported executable data in product. */
 *out="1.0.0.12208";return true;
}
static bool fsm(void*u,MarvelProductMainBootOwner*m,float dt){
 MarvelProductNativeMainServices*n=u;if(m!=n->main||!current(n,m->context)||!fixed(n,dt)||m->menu.state!=1||m->flow->main_state!=MARVEL_MAIN_TITLE)return false;
 /* Original FSM.CanChangeBetweenTicks CLR false -> PreTick sets HasChanged false. */
 m->menu.fsm_has_changed=false;n->last_tick=n->router->outer->fixed;return true;
}
static bool tick(void*u,MarvelProductMainBootOwner*m,uint64_t visit,float dt){MarvelProductNativeMainServices*n=u;return n->last_tick==visit&&fixed(n,dt)&&marvel_product_native_overlay_boot_main_tick_tail(n->overlays,m,visit,dt);}
static bool tail(void*u,MarvelProductMainBootOwner*m){
 MarvelProductNativeMainServices*n=u;if(m!=n->main||!current(n,m->context)||n->last_tick!=n->router->outer->fixed||m->menu.state!=1||m->flow->main_state!=MARVEL_MAIN_TITLE)return false;
 /* Original MainMenu.Tick description BG visible only source state3 and
  * (right BG) state4/5, hence exact source state1 writes false. */
 const char*const names[]={"MainSectionDescriptionBG","RightPanelDescriptionBG"};
 for(size_t i=0;i<2;i++){MarvelNativeMenuControl*q=NULL;for(size_t j=0;j<m->tree.count;j++)if(marvel_cooked_string_equals(m->tree.node[j].source->base.name,names[i])){if(q)return false;q=m->tree.node+j;}if(!q)return false;q->visible=false;}
 return true;
}
static bool draw_owns(void*u,const MarvelProductMainBootOwner*m){MarvelProductNativeMainServices*n=u;MarvelProductBootRenderer*r=&n->overlays->render->renderer;return m==n->main&&current(n,m->context)&&r->in_frame&&r->render_current&&r->frame_context==m->context;}
static bool draw(void*u,const MarvelProductMainBootOwner*m){
 MarvelProductNativeMainServices*n=u;if(!draw_owns(n,m)||m->flow->main_state!=MARVEL_MAIN_TITLE)return false;
 /* Original Context.ClearColor returns Color.Black then MenuContext.Render
  * no controller selects actual DefaultController, no active buttons. */
 uint8_t rgba[4]={0,0,0,255};if(!marvel_stage01_native_boot_registry_draw_base(m->registry,m->context,rgba))return false;
 MarvelProductNativeOverlayBoot*b=n->overlays;if(!b->default_controller.created||m->menu.button.active)return false;
 uint64_t active=b->default_controller.identity;if(m->menu.controller){if(!b->initial_player||!marvel_native_initial_player_no_menu_input(b->initial_player,m->menu.controller))return false;active=m->menu.controller;}
 b->button_controller=active;n->main->menu.button.controller=active;
 return marvel_product_native_overlay_boot_main_draw(b,m);
}
bool marvel_product_native_main_services_prepare(MarvelProductNativeMainServices*n,MarvelProductNativeOverlayBoot*b,MarvelProductNativeBootRouter*r,MarvelProductMainBootOwner*m,MarvelOriginalProductAudioAppRoot*a,MarvelProductSourceReflectionCache*f,MarvelFrontendFlow*flow){
 if(!n||n->prepared||!b||!b->prepared||!r||!m||!a||!f||!flow||!flow->contexts||flow->contexts->live)return false;
 n->overlays=b;n->router=r;n->main=m;n->audio=a;n->reflection=f;n->arrows[0]=(MarvelNativeMainArrow){.root=n,.id=MARVEL_BOOT_ARROW_LEFT};n->arrows[1]=(MarvelNativeMainArrow){.root=n,.id=MARVEL_BOOT_ARROW_RIGHT};
 n->state_ops=(MarvelProductNativeMainSourceOps){n,multi,load_arrow,arrow_owns,options,version};
 n->boot_ops=(MarvelProductMainBootOps){n,allocate,read_menu,owns_menu,art,bind,presenter,fsm,tick,tail,draw,draw_owns};
 if(!marvel_product_native_overlay_boot_prepare_main(b,m)||!marvel_product_native_main_state_prepare(&n->state,&n->state_ops,b,m)||!marvel_product_main_boot_prepare(m,&n->boot_ops,&b->registered_main.binding.ops,&n->state.ops,b->globals,flow))return false;
 n->prepared=true;return true;
}
bool marvel_product_native_main_services_title_press(void*u,uint64_t id,uint64_t visit,MarvelFrontendTitlePress*out){
 MarvelProductNativeMainServices*n=u;TmnxOriginalPadSample p[4];if(!out||!current(n,id)||!fixed(n,n->router->outer->fixed_dt)||visit!=n->last_tick)return false;
 for(unsigned i=0;i<4;i++)if(!tmnxOriginalPadRead(i,p+i))return false;
 if(!marvel_source_title_press_from_scan(p,visit,out))return false;
 n->raw_scan=p[0].scan_epoch;
 if(n->main->menu.disable_input)*out=(MarvelFrontendTitlePress){.visit=visit,.input_type=11};
 return true;
}
bool marvel_product_native_main_services_music(void*u,const char*k){MarvelProductNativeMainServices*n=u;return root(n)&&marvel_original_product_audio_app_root_menu_music(n->audio,k);}
bool marvel_product_native_main_services_sound(void*u,const char*k){MarvelProductNativeMainServices*n=u;return root(n)&&marvel_original_product_audio_app_root_menu_sound(n->audio,k);}
