/* Isolated FNA source owner model. Actual SDL mutexes and source device
   backing structs; native scanout and actual GameFNA root are NOT created. */
#include "marvel_source_graphics_device_service.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool next_id(void*u,uint64_t*out){uint64_t*id=u;if(!out||*out||*id==UINT64_MAX)return false;*out=++*id;return true;}
typedef struct Fixture {uint64_t serial;unsigned dispose_calls;int game,renderer;} Fixture;
static bool actual_dispose(void*u,const MarvelSourceGraphicsManager*m,const MarvelSourceRendererInitTail*d,MarvelSourceGraphicsResources*r){
 Fixture*f=u;assert(!f->dispose_calls++&&m->services->count==0&&m->dispose_removes==2&&m->dispose_services_reads==2&&m->device_disposing_visits==1&&d==m->device&&r==m->resources);
 size_t n=1;assert(marvel_source_graphics_resources_count(r,&n)&&!n);
 /* Explicit fixture-only physical callback. No native GPU shutdown. */
 return true;
}
int main(void){
 Fixture f={.serial=100};MarvelSourceGameServices services={0};MarvelSourceFnaManagerRegistry registry={0};MarvelSourceFnaManager ordinary={0},global={0},local={0},other={0};
 MarvelSourceFnaCache ordinary_fna={0},global_fna={0},local_fna={0},other_fna={0};MarvelSourceObjectCache global_typed={0},local_typed={0},other_typed={0};
 MarvelSourceGameWindow window={0};MarvelSourceGraphicsManager manager={0},duplicate={0};MarvelSourceRendererInitTail device={0};MarvelSourceGraphicsResources resources={0};
 assert(marvel_source_game_services_ctor(&services,&f.game,99,&f.serial,next_id)&&marvel_source_fna_managers_cctor(&registry,&f.game,77,&f.serial,next_id));
 uint64_t i=0;assert(next_id(&f.serial,&i)&&marvel_source_fna_manager_ctor(&ordinary,&registry,&ordinary_fna,NULL,&services,i,""));
 assert(marvel_source_fna_window_ctor(&window,&f.game,99,77,SDL_GetPlatform(),true,&f.serial,next_id));
 i=0;assert(next_id(&f.serial,&i)&&marvel_source_fna_manager_ctor(&global,&registry,&global_fna,&global_typed,&services,i,"Content"));
 assert(marvel_source_fna_window_borderless(&window,true)&&!marvel_source_fna_window_borderless(&window,false));
 uint64_t renderer=0;assert(next_id(&f.serial,&renderer)&&marvel_source_renderer_init_ctor(&device,&f.renderer,77,&f.serial));
 assert(marvel_source_fna_graphics_manager_ctor(&manager,&services,&window,&f.renderer,77,&f.serial,next_id)&&
 manager.preferred_width==800&&manager.preferred_height==480&&manager.preferred_format==0&&manager.preferred_depth==2&&manager.vsync&&manager.prefs_changed&&
 !manager.device&&!manager.device_inflight&&manager.game_services_reads==3&&manager.manager_lookup_visits==1&&services.get_visits==1&&services.add_visits==2&&services.count==2&&
 services.entries[0].type==marvel_source_fna_graphics_manager_type()&&services.entries[1].type==marvel_source_fna_graphics_service_type()&&
 services.entries[0].provider==&manager&&services.entries[1].provider==&manager&&services.entries[0].identity==manager.identity&&services.entries[1].identity==manager.identity&&
 services.entries[0].type->type_def==37&&services.entries[1].type->type_def==135&&window.client_size_target==&manager&&window.client_size_delegate);
 assert(!marvel_source_fna_graphics_manager_ctor(&duplicate,&services,&window,&f.renderer,77,&f.serial,next_id)&&duplicate.manager_lookup_visits==1&&services.count==2&&services.get_visits==2);
 assert(marvel_source_fna_graphics_renderer_store(&manager,1,renderer)&&!manager.fullscreen&&!manager.prefer_multisample&&
 marvel_source_fna_graphics_manager_owns(&manager,&services,&f.renderer,renderer)&&!manager.device);
 const void*out=NULL;uint64_t device_id=0;assert(!marvel_source_fna_content_device(&registry,&global,&manager,&out,&device_id)&&!global.cached_graphics_device&&!out&&!device_id);
 assert(marvel_source_fna_graphics_apply_initial(&manager,true)&&manager.initial.width==800&&manager.initial.height==480&&!manager.initial.fullscreen&&manager.initial.interval==1&&manager.device_inflight&&manager.vsync_manager_getters==3);
 assert(!marvel_source_fna_graphics_apply_initial(&manager,true));
 /* Actual source backing constructor functions; fixture dimensions are
    explicit port-independent test values, not native graphics proof. */
 assert(marvel_source_renderer_device_begin(&device)&&marvel_source_graphics_resources_ctor(&resources,&device,device.device_identity,77,&f.serial)&&
 marvel_source_renderer_device_ctor(&device,640,480)&&marvel_source_fna_graphics_publish_device(&manager,&device,&resources,640,480)&&
 marvel_source_fna_graphics_owns_device(&manager,&device,&resources)&&manager.device_created_visits==1&&manager.device_create_visits==1&&manager.device_handlers[0]&&manager.device_handlers[1]&&manager.device_handlers[2]&&device.source_event_handlers[0]==&manager.handler[0]&&device.source_event_handlers[1]==&manager.handler[1]&&device.source_event_handlers[2]==&manager.handler[2]);
 assert(marvel_source_fna_content_device(&registry,&global,&manager,&out,&device_id)&&out==&device&&device_id==device.device_identity&&services.get_visits==3&&manager.device_get_visits==1);
 out=NULL;device_id=0;assert(marvel_source_fna_content_device(&registry,&global,&manager,&out,&device_id)&&services.get_visits==3&&manager.device_get_visits==1);
 i=0;assert(next_id(&f.serial,&i)&&marvel_source_fna_manager_ctor(&local,&registry,&local_fna,&local_typed,&services,i,"Content")&&!local.cached_graphics_device);
 out=NULL;device_id=0;assert(marvel_source_fna_content_device(&registry,&local,&manager,&out,&device_id)&&out==&device&&device_id==device.device_identity&&services.get_visits==4&&manager.device_get_visits==2&&
 global.cached_graphics_device==local.cached_graphics_device&&global.cache!=local.cache&&global.identity!=local.identity&&!ordinary.cached_graphics_device);
 out=NULL;device_id=0;assert(marvel_source_fna_content_device(&registry,&local,&manager,&out,&device_id)&&services.get_visits==4);
 i=0;assert(next_id(&f.serial,&i)&&marvel_source_fna_manager_ctor(&other,&registry,&other_fna,&other_typed,&services,i,"Content"));other.cached_graphics_device=&ordinary;other.cached_graphics_device_identity=ordinary.identity;
 out=NULL;device_id=0;assert(!marvel_source_fna_content_device(&registry,&other,&manager,&out,&device_id)&&!out&&!device_id&&services.get_visits==4);
 assert(!marvel_source_fna_graphics_apply_backbuffer(&manager,800,480,true)&&!manager.backbuffer_reached);
 assert(marvel_source_fna_graphics_apply_backbuffer(&manager,640,480,true)&&manager.presentation==&manager.reset&&manager.reset.identity!=manager.initial.identity&&manager.reset.width==640&&manager.reset.height==480&&manager.reset.fullscreen&&
 manager.device==&device&&manager.device_identity==device.device_identity&&manager.device_create_visits==1&&manager.resetting_visits==1&&manager.reset_visits==1&&manager.apply_visits==2&&manager.backbuffer_manager_getters==5);
 assert(!marvel_source_fna_graphics_apply_backbuffer(&manager,640,480,true)&&!marvel_source_fna_graphics_manager_dispose(&manager,&f,NULL)&&services.count==2);
 /* Genuine local empty owner retirement in fixture, then explicit
    source shutdown callback. This does NOT claim actual Game.Dispose. */
 assert(marvel_source_fna_manager_retire_empty(&registry,&local)&&marvel_source_fna_manager_retire_empty(&registry,&other)&&marvel_source_fna_manager_retire_empty(&registry,&global));
 assert(marvel_source_fna_graphics_manager_dispose(&manager,&f,actual_dispose)&&manager.disposed&&!manager.device&&services.count==0&&f.dispose_calls==1);
 out=NULL;device_id=0;assert(!marvel_source_fna_content_device(&registry,&ordinary,&manager,&out,&device_id)&&!out&&!device_id);
 for(size_t n=0;n<registry.count;++n)free(registry.rows[n]);free(registry.rows);free(resources.rows);SDL_DestroyMutex(registry.mutex);SDL_DestroyMutex(resources.lock);
 puts("Host exact source GraphicsDeviceManager early service registrations, lazy per ContentManager cached device, same-device ApplyChanges, wrong/duplicate/disposed guards PASS (fixture only)");
}
