#ifndef MARVEL_SOURCE_RENDERER_INIT_TAIL_H
#define MARVEL_SOURCE_RENDERER_INIT_TAIL_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Exact reached native source Renderer.Init/GraphicsDevice state. Device
 * resource WeakReference history and unsupported sampler slots are NOT
 * represented by this qualified slot1/source viewport owner. */
typedef struct MarvelSourceViewport {
 int x,y,width,height;
 float min_depth,max_depth;
} MarvelSourceViewport;
typedef struct MarvelSourceSamplerState {
 const char*name;
 uint64_t identity;
 int filter,address_u,address_v,address_w,max_anisotropy,max_mip_level;
 float lod_bias;
} MarvelSourceSamplerState;
typedef struct MarvelSourceRendererInitTail {
 const void*platform;
 const void*renderer;
 uint64_t generation,*serial,device_identity,renderer_identity;
 uint64_t sampler_collection_identity,sampler_array_identity,modified_array_identity,modified_vertex_array_identity;
 MarvelSourceSamplerState static_sampler[6];
 /* Actual reached SamplerStates slot1 only. Others not claimed. */
 const MarvelSourceSamplerState*sampler_slot1;
 bool modified_samplers[16],modified_vertex_samplers[4];
 unsigned device_width,device_height;
 float default_projection[16],current_projection[16];
 MarvelSourceViewport default_viewport,graphics_viewport;
 float game_scale;
 bool renderer_ctor,device_begin,device_ctor,bound,backbuffer,viewport_default,
      viewport_source_store,viewport_native_store,sampler1_set,final_projection;
} MarvelSourceRendererInitTail;
bool marvel_source_renderer_init_ctor(MarvelSourceRendererInitTail*,const void*,uint64_t,uint64_t*);
bool marvel_source_renderer_device_begin(MarvelSourceRendererInitTail*);
bool marvel_source_renderer_device_ctor(MarvelSourceRendererInitTail*,unsigned,unsigned);
bool marvel_source_renderer_init_bind(MarvelSourceRendererInitTail*,const void*,uint64_t);
bool marvel_source_renderer_init_backbuffer(MarvelSourceRendererInitTail*,unsigned,unsigned,float,float,bool);
bool marvel_source_renderer_default_viewport(unsigned,unsigned,float,float,float,MarvelSourceViewport*);
bool marvel_source_renderer_viewport_projection(const MarvelSourceViewport*,float[16]);
bool marvel_source_renderer_init_viewport(MarvelSourceRendererInitTail*,float,float,
 bool(*)(uint64_t,unsigned,unsigned,int,int,int,int),
 bool(*)(uint64_t,int*,int*,int*,int*));
bool marvel_source_renderer_init_sampler1(MarvelSourceRendererInitTail*);
bool marvel_source_renderer_init_finalize(MarvelSourceRendererInitTail*,
 bool(*)(uint64_t,int*,int*,int*,int*));
#endif
