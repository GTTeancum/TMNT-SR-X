#ifndef MARVEL_SOURCE_GRAPHICS_DEVICE_SERVICE_H
#define MARVEL_SOURCE_GRAPHICS_DEVICE_SERVICE_H
#include "marvel_source_fna_managers.h"
#include "marvel_source_renderer_init_tail.h"
#include "marvel_source_graphics_resources.h"
#if defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_DEVICE_SERVICE_SOURCE)
typedef struct MarvelSourceGraphicsManager MarvelSourceGraphicsManager;
/* Actual FNA Game.Window logical owner. The direct scanout backend has
   no desktop SDL/native HWND. Do not manufacture a desktop handle;
   retain actual source window owner and bind same hardware endpoint
   when source CreateDevice is reached. */
typedef struct MarvelSourceGameWindow {
 const void*game;
 const char*platform;
 uint64_t game_identity,identity,generation,client_size_delegate;
 const MarvelSourceGraphicsManager*client_size_target;
 const MarvelSourceRendererInitTail*scanout_device;
 uint64_t scanout_identity;
 unsigned borderless_writes,client_size_method;
 bool direct_scanout,constructed,borderless;
} MarvelSourceGameWindow;
typedef struct MarvelSourceGraphicsPresentation {
 uint64_t info_identity,identity;
 const MarvelSourceGameWindow*window;
 unsigned width,height,format,depth,multisample,interval,orientation;
 bool fullscreen; /* source logical preference, not invented HWND */
} MarvelSourceGraphicsPresentation;
typedef struct MarvelSourceGraphicsDelegate {
 const MarvelSourceGraphicsManager*target;
 const MarvelSourceRendererInitTail*device;
 uint64_t identity;
 unsigned source_method;
} MarvelSourceGraphicsDelegate;
struct MarvelSourceGraphicsManager {
 const void*game,*renderer_owner;
 MarvelSourceGameServices*services;
 MarvelSourceGameWindow*window;
 uint64_t generation,identity;
 uint64_t renderer_identity;
 const MarvelSourceRendererInitTail*device;
 MarvelSourceGraphicsResources*resources;
 uint64_t device_identity,device_handlers[3];
 MarvelSourceGraphicsDelegate handler[3];
 /* Original defaults and actual reached source fields. */
 unsigned preferred_width,preferred_height,preferred_format,preferred_depth,supported_orientation;
 bool vsync,fullscreen,prefer_multisample,prefs_changed,use_resized_backbuffer,supports_orientation;
 bool constructed,renderer_stored,vsync_written,device_inflight,device_created,backbuffer_reached,disposed;
 unsigned game_services_reads,manager_lookup_visits,manager_add_visits,service_add_visits;
 unsigned fullscreen_writes,multisampling_writes,apply_visits,device_create_visits,device_get_visits;
 unsigned vsync_manager_getters,backbuffer_manager_getters;
 unsigned device_created_visits,resetting_visits,reset_visits,device_disposing_visits,dispose_services_reads,dispose_removes;
 unsigned native_width,native_height;
 MarvelSourceGraphicsPresentation initial,reset;
 const MarvelSourceGraphicsPresentation*presentation;
 void*ctx;
 bool(*next_identity)(void*,uint64_t*);
};
typedef struct MarvelSourceFnaServiceType {
 unsigned type_def;
 const char*assembly,*name;
} MarvelSourceFnaServiceType;
const MarvelSourceFnaServiceType*marvel_source_fna_graphics_manager_type(void);
const MarvelSourceFnaServiceType*marvel_source_fna_graphics_service_type(void);
bool marvel_source_fna_window_ctor(MarvelSourceGameWindow*,const void*,uint64_t,uint64_t,const char*,bool,void*,bool(*)(void*,uint64_t*));
bool marvel_source_fna_graphics_manager_ctor(MarvelSourceGraphicsManager*,MarvelSourceGameServices*,MarvelSourceGameWindow*,const void*,uint64_t,void*,bool(*)(void*,uint64_t*));
/* Actual Renderer #15454 writes Window.BorderlessEXT before manager
   ctor, then manager.Fullscreen, PreferMultiSampling(false), field
   store to same retained source Renderer. */
bool marvel_source_fna_window_borderless(MarvelSourceGameWindow*,bool);
bool marvel_source_fna_graphics_renderer_store(MarvelSourceGraphicsManager*,int,uint64_t);
bool marvel_source_fna_graphics_manager_owns(const MarvelSourceGraphicsManager*,const MarvelSourceGameServices*,const void*,uint64_t);
bool marvel_source_fna_graphics_apply_initial(MarvelSourceGraphicsManager*,bool);
bool marvel_source_fna_graphics_publish_device(MarvelSourceGraphicsManager*,MarvelSourceRendererInitTail*,MarvelSourceGraphicsResources*,unsigned,unsigned);
bool marvel_source_fna_graphics_owns_device(const MarvelSourceGraphicsManager*,const MarvelSourceRendererInitTail*,const MarvelSourceGraphicsResources*);
/* Actual #15599 preferred dims/fullscreen then #1743 same-device
   ApplyChanges reset. Direct Xbox physical geometry must already match;
   source logical PresentationParameters distinct, no fake replacement. */
bool marvel_source_fna_graphics_apply_backbuffer(MarvelSourceGraphicsManager*,unsigned,unsigned,bool);
/* Actual #4260 lazy per-manager cached GraphicsDevice. First source
   getter through same real GameServiceContainer/IGraphicsDeviceService;
   subsequent reads return the same cached source device, no lookup. */
bool marvel_source_fna_content_device(MarvelSourceFnaManagerRegistry*,MarvelSourceFnaManager*,MarvelSourceGraphicsManager*,const void**,uint64_t*);
/* Actual original #1741 after caller authenticates real source shutdown;
   true source device disposal callback mandatory, never infers release. */
bool marvel_source_fna_graphics_manager_dispose(MarvelSourceGraphicsManager*,void*,bool(*)(void*,const MarvelSourceGraphicsManager*,const MarvelSourceRendererInitTail*,MarvelSourceGraphicsResources*));
#endif
#endif
