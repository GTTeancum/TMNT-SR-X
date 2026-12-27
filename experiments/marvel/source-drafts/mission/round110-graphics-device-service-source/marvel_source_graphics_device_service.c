#include "marvel_source_graphics_device_service.h"
#if defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_DEVICE_SERVICE_SOURCE)
#include <string.h>
static const MarvelSourceFnaServiceType manager_type={37,"FNA","Microsoft.Xna.Framework.IGraphicsDeviceManager"};
static const MarvelSourceFnaServiceType graphics_type={135,"FNA","Microsoft.Xna.Framework.Graphics.IGraphicsDeviceService"};
const MarvelSourceFnaServiceType*marvel_source_fna_graphics_manager_type(void){return &manager_type;}
const MarvelSourceFnaServiceType*marvel_source_fna_graphics_service_type(void){return &graphics_type;}
static bool next(void*u,bool(*f)(void*,uint64_t*),uint64_t*out){return out&&!*out&&f&&f(u,out)&&*out;}
static bool service_live(const MarvelSourceGameServices*s){return s&&s->constructed&&s->game&&s->game_identity&&s->identity&&s->dictionary_identity&&s->count<=2;}
static bool service_lookup(const MarvelSourceGameServices*s,const MarvelSourceFnaServiceType*t,const MarvelSourceGameServiceEntry**out){
 if(!service_live(s)||!out||*out||(t!=&manager_type&&t!=&graphics_type))return false;
 for(unsigned i=0;i<s->count;++i){
  const MarvelSourceGameServiceEntry*v=s->entries+i;
  if((v->type!=&manager_type&&v->type!=&graphics_type)||!v->provider||!v->identity)return false;
  if(v->type==t){if(*out)return false;*out=v;}
 }
 return true;
}
static bool service_get(MarvelSourceGameServices*s,const MarvelSourceFnaServiceType*t,const MarvelSourceGameServiceEntry**out){
 /* FNA #1660 actual dictionary TryGetValue, distinct from read-only
    source ownership proof. */
 if(!service_lookup(s,t,out))return false;
 ++s->get_visits;return true;
}
static bool service_add(MarvelSourceGameServices*s,const MarvelSourceFnaServiceType*t,const MarvelSourceGraphicsManager*m){
 const MarvelSourceGameServiceEntry*old=NULL;
 /* Original #1659 exact type not-null, assignable provider class
    GraphicsDeviceManager TypeDef34 implements both interfaces,
    then actual distinct dictionary.Add. */
 if(!service_live(s)||!m||m->services!=s||!m->identity||s->count>=2||!service_lookup(s,t,&old)||old)return false;
 s->entries[s->count++]=(MarvelSourceGameServiceEntry){t,m,m->identity};++s->add_visits;return true;
}
static bool has_services(const MarvelSourceGraphicsManager*m,const MarvelSourceGameServices*s){
 const MarvelSourceGameServiceEntry*a=NULL,*b=NULL;
 return m&&s==m->services&&service_lookup(s,&manager_type,&a)&&service_lookup(s,&graphics_type,&b)&&a&&b&&a!=b&&
 a->provider==m&&b->provider==m&&a->identity==m->identity&&b->identity==m->identity&&s->count==2&&s->add_visits==2;
}
bool marvel_source_fna_window_ctor(MarvelSourceGameWindow*w,const void*g,uint64_t game,uint64_t gen,const char*platform,bool direct,void*u,bool(*f)(void*,uint64_t*)){
 if(!w||w->constructed||w->game||!g||!game||!gen||!platform||!*platform||!direct||!next(u,f,&w->identity))return false;
 /* Actual source Game.Window field after Game.Content in base Game
    ctor. Direct Xbox has no desktop handle; logical source window
    owns same actual process/endpoint and later actual scanout. */
 w->game=g;w->game_identity=game;w->generation=gen;w->platform=platform;w->direct_scanout=direct;w->constructed=true;return true;
}
bool marvel_source_fna_window_borderless(MarvelSourceGameWindow*w,bool value){
 if(!w||!w->constructed||w->borderless_writes||w->client_size_target)return false;
 w->borderless=value;++w->borderless_writes;return true;
}
bool marvel_source_fna_graphics_manager_ctor(MarvelSourceGraphicsManager*m,MarvelSourceGameServices*s,MarvelSourceGameWindow*w,const void*renderer,uint64_t gen,void*u,bool(*f)(void*,uint64_t*)){
 if(!m||m->constructed||m->services||!service_live(s)||!w||!w->constructed||!w->direct_scanout||w->game!=s->game||w->game_identity!=s->game_identity||
 w->generation!=gen||w->borderless_writes!=1||!renderer||!next(u,f,&m->identity))return false;
 m->game=s->game;m->services=s;m->window=w;m->renderer_owner=renderer;m->generation=gen;m->ctx=u;m->next_identity=f;
 /* FNA #1758 static 800x480. #1739 source manager fields before
    actual Game.Services getter and Type lookup. */
 m->preferred_height=480;m->preferred_width=800;m->preferred_format=0;m->preferred_depth=2;
 m->vsync=true;m->prefer_multisample=false;m->supported_orientation=0;
 const MarvelSourceGameServiceEntry*existing=NULL;
 ++m->game_services_reads;if(!service_get(s,&manager_type,&existing))return false;
 ++m->manager_lookup_visits;if(existing||w->client_size_target)return false;
 ++m->game_services_reads;if(!service_add(s,&manager_type,m))return false;++m->manager_add_visits;
 ++m->game_services_reads;if(!service_add(s,&graphics_type,m))return false;++m->service_add_visits;
 m->prefs_changed=true;m->use_resized_backbuffer=false;
 /* SDL2_FNAPlatform #1504 actual platform string iOS or Android.
    Actual source Xbox direct scanout endpoint cannot rotate; do
    not infer desktop Handle or invoke a resize. */
 m->supports_orientation=!strcmp(w->platform,"iOS")||!strcmp(w->platform,"Android");
 if(m->supports_orientation||!next(u,f,&w->client_size_delegate))return false;
 w->client_size_target=m;w->client_size_method=1753;m->constructed=true;return true;
}
bool marvel_source_fna_graphics_renderer_store(MarvelSourceGraphicsManager*m,int mode,uint64_t renderer){
 if(!m||!m->constructed||m->renderer_stored||!renderer||renderer==m->identity||(mode!=1&&mode!=2)||m->device||!has_services(m,m->services)||
 m->window->borderless!=(mode==1))return false;
 /* Original #15454 IsFullScreen(mode==2), PreferMultiSampling(false),
    then actual same _graphicsMgr field store. Both setters dirty. */
 m->fullscreen=mode==2;++m->fullscreen_writes;m->prefs_changed=true;
 m->prefer_multisample=false;++m->multisampling_writes;m->prefs_changed=true;
 m->renderer_identity=renderer;m->renderer_stored=true;return true;
}
bool marvel_source_fna_graphics_manager_owns(const MarvelSourceGraphicsManager*m,const MarvelSourceGameServices*s,const void*r,uint64_t id){
 return m&&s&&m->constructed&&!m->disposed&&m->renderer_stored&&m->renderer_owner==r&&m->renderer_identity==id&&m->identity&&
 m->game==s->game&&m->window&&m->window->game==m->game&&m->window->client_size_delegate&&m->window->client_size_method==1753&&m->window->client_size_target==m&&
 m->game_services_reads==3&&m->manager_lookup_visits==1&&m->manager_add_visits==1&&m->service_add_visits==1&&has_services(m,s);
}
static bool presentation(MarvelSourceGraphicsManager*m,MarvelSourceGraphicsPresentation*q){
 if(!next(m->ctx,m->next_identity,&q->info_identity)||!next(m->ctx,m->next_identity,&q->identity))return false;
 /* Original #1755 new GraphicsDeviceInformation and PresentationParameters
    then #1754 preferences. Actual direct scanout has no desktop HWND;
    retain exact source window owner, no fake native handle. */
 q->window=m->window;q->width=m->preferred_width;q->height=m->preferred_height;q->format=m->preferred_format;
 q->depth=m->preferred_depth;q->fullscreen=m->fullscreen;q->multisample=0;q->interval=m->vsync?1:3;q->orientation=m->supported_orientation;
 return !m->prefer_multisample&&!m->supports_orientation;
}
bool marvel_source_fna_graphics_apply_initial(MarvelSourceGraphicsManager*m,bool vsync){
 if(!m||!marvel_source_fna_graphics_manager_owns(m,m->services,m->renderer_owner,m->renderer_identity)||m->vsync_written||m->device||m->device_inflight||
 m->apply_visits||m->device_create_visits)return false;
 /* Original #15528 VSync setter #1724 then ApplyChanges #1743;
    actual GraphicsDevice null => CreateDevice #1755, not ctor time. */
 m->vsync_manager_getters=3;m->vsync=vsync;m->vsync_written=true;m->prefs_changed=true;++m->apply_visits;
 if(!presentation(m,&m->initial))return false;
 m->device_inflight=true;++m->device_create_visits;return true;
}
bool marvel_source_fna_graphics_publish_device(MarvelSourceGraphicsManager*m,MarvelSourceRendererInitTail*d,MarvelSourceGraphicsResources*r,unsigned w,unsigned h){
 if(!m||!m->device_inflight||m->device||m->device_created||m->device_create_visits!=1||!d||!d->renderer_ctor||!d->device_ctor||d->platform!=m->renderer_owner||
 d->generation!=m->generation||!d->device_identity||d->device_width!=w||d->device_height!=h||!w||!h||!r||!r->initialized||r->failed||r->actual_device!=d||r->device_identity!=d->device_identity||r->generation!=m->generation)return false;
 /* #1755 actual GraphicsDevice store after physical creation. Then
    three exact source event subscriptions (Disposing, Resetting,
    Reset) on same device. Actual DeviceCreated delegate null. */
 m->device=d;m->device_identity=d->device_identity;m->resources=r;m->presentation=&m->initial;
 m->native_width=w;m->native_height=h;
 static const unsigned methods[]={1746,1748,1747};
 for(unsigned i=0;i<3;++i){
  if(d->source_event_handlers[i]||!next(m->ctx,m->next_identity,&m->device_handlers[i]))return false;
  m->handler[i]=(MarvelSourceGraphicsDelegate){m,d,m->device_handlers[i],methods[i]};
  d->source_event_handlers[i]=&m->handler[i];
 }
 m->window->scanout_device=d;m->window->scanout_identity=d->device_identity;
 ++m->device_created_visits;m->device_created=true;m->device_inflight=false;return true;
}
bool marvel_source_fna_graphics_owns_device(const MarvelSourceGraphicsManager*m,const MarvelSourceRendererInitTail*d,const MarvelSourceGraphicsResources*r){
 return m&&m->device_created&&!m->device_inflight&&!m->disposed&&m->device==d&&m->resources==r&&d&&r&&d->device_ctor&&r->initialized&&!r->failed&&
 m->device_identity==d->device_identity&&r->actual_device==d&&r->device_identity==m->device_identity&&m->generation==r->generation&&
 m->window->scanout_device==d&&m->window->scanout_identity==m->device_identity&&m->device_handlers[0]&&m->device_handlers[1]&&m->device_handlers[2]&&
 d->source_event_handlers[0]==&m->handler[0]&&d->source_event_handlers[1]==&m->handler[1]&&d->source_event_handlers[2]==&m->handler[2]&&
 m->handler[0].target==m&&m->handler[1].target==m&&m->handler[2].target==m&&
 m->handler[0].device==d&&m->handler[1].device==d&&m->handler[2].device==d&&
 m->handler[0].source_method==1746&&m->handler[1].source_method==1748&&m->handler[2].source_method==1747&&
 m->device_create_visits==1&&m->device_created_visits==1&&m->presentation&&m->native_width==d->device_width&&m->native_height==d->device_height&&
 has_services(m,m->services);
}
bool marvel_source_fna_graphics_apply_backbuffer(MarvelSourceGraphicsManager*m,unsigned w,unsigned h,bool full){
 if(!m||!marvel_source_fna_graphics_owns_device(m,m->device,m->resources)||m->backbuffer_reached||!full||
 w!=m->native_width||h!=m->native_height||m->apply_visits!=1||m->resetting_visits||m->reset_visits)return false;
 /* Actual #15599 preferred dims/fullscreen then #1743 same device
    ApplyChanges. Caller independently checks real direct scanout still
    full viewport; no new device or physical mode change is required
    when the actual native output already has this geometry. Source
    Reset events are the registered manager delegates, no external
    listener inferred. */
 m->backbuffer_manager_getters=5;m->preferred_width=w;m->preferred_height=h;m->fullscreen=full;++m->fullscreen_writes;m->prefs_changed=true;
 ++m->apply_visits;if(!presentation(m,&m->reset))return false;
 m->presentation=&m->reset;++m->resetting_visits;++m->reset_visits;
 m->prefs_changed=false;m->backbuffer_reached=true;return true;
}
bool marvel_source_fna_content_device(MarvelSourceFnaManagerRegistry*r,MarvelSourceFnaManager*c,MarvelSourceGraphicsManager*m,const void**out,uint64_t*identity){
 if(!r||!c||!m||!out||*out||!identity||*identity||c->services!=m->services||!marvel_source_fna_manager_owns(r,c,c->identity)||
 !marvel_source_fna_graphics_owns_device(m,m->device,m->resources))return false;
 if(c->cached_graphics_device){
  if(c->cached_graphics_device!=m->device||c->cached_graphics_device_identity!=m->device_identity)return false;
 }else{
  /* FNA #4260 get_ServiceProvider.GetService(IGraphicsDeviceService),
     exact source TypeDef135, virtual get_GraphicsDevice #1710 on
     same concrete manager. Distinct cached device per ContentManager. */
  const MarvelSourceGameServiceEntry*s=NULL;
  if(!service_get(m->services,&graphics_type,&s)||!s||s->provider!=m||s->identity!=m->identity)return false;
  ++m->device_get_visits;
  c->cached_graphics_device=m->device;c->cached_graphics_device_identity=m->device_identity;
 }
 *out=c->cached_graphics_device;*identity=c->cached_graphics_device_identity;return true;
}
bool marvel_source_fna_graphics_manager_dispose(MarvelSourceGraphicsManager*m,void*u,bool(*actual)(void*,const MarvelSourceGraphicsManager*,const MarvelSourceRendererInitTail*,MarvelSourceGraphicsResources*)){
 if(!m||!actual||m->disposed||m->device_disposing_visits||!marvel_source_fna_graphics_owns_device(m,m->device,m->resources))return false;
 MarvelSourceGameServices*s=m->services;
 /* #1741 actual Game.Services -> RemoveService(IGraphicsDeviceManager)
    then distinct Game.Services -> RemoveService(IGraphicsDeviceService).
    Retained entries may be removed only at genuine source shutdown. */
 if(s->count!=2||s->entries[0].type!=&manager_type||s->entries[1].type!=&graphics_type)return false;
 ++m->dispose_services_reads;s->entries[0]=s->entries[1];memset(s->entries+1,0,sizeof s->entries[1]);--s->count;++m->dispose_removes;
 ++m->dispose_services_reads;memset(s->entries,0,sizeof s->entries[0]);--s->count;++m->dispose_removes;
 /* Source GraphicsDevice.Dispose(true) MUST own actual three event
    registrations, source resources/device release. No fake Dispose
    on a retained live graphics object or nonempty resource graph. */
 ++m->device_disposing_visits;
 if(!actual(u,m,m->device,m->resources))return false;
 m->device=NULL;m->device_identity=0;m->resources=NULL;m->disposed=true;return true;
}
#endif
