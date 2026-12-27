#ifndef MARVEL_SOURCE_CONTEXT_TARGETS_H
#define MARVEL_SOURCE_CONTEXT_TARGETS_H
#include "marvel_source_renderer_init_tail.h"
#include "marvel_source_graphics_resources.h"
/* Original ContextManager.Init #20061 static source RenderTarget2D fields.
   Native physical color and depth are separate source constructor visits. */
typedef struct MarvelSourceContextTarget {
 uint64_t identity,color_identity,depth_identity;
 MarvelSourceGraphicsResourceLink graphics_resource;
 const void*native,*color,*depth;
 int width,height,level_count,format,depth_format,multisample,usage;
 bool mipmap,is_render_target,color_created,depth_created,constructed;
} MarvelSourceContextTarget;
typedef struct MarvelSourceContextTargets MarvelSourceContextTargets;
typedef struct MarvelSourceContextTargetOps {
 void*ctx;
 bool (*owns_current)(void*,const MarvelSourceContextTargets*,bool constructing);
 bool (*create_color)(void*,const MarvelSourceContextTargets*,unsigned,MarvelSourceContextTarget*,const void**,const void**,uint64_t*);
 bool (*query_msaa)(void*,const MarvelSourceContextTargets*,unsigned,const MarvelSourceContextTarget*,int request,int*);
 bool (*create_depth)(void*,const MarvelSourceContextTargets*,unsigned,MarvelSourceContextTarget*,const void**,uint64_t*);
 bool (*owns_native)(void*,const MarvelSourceContextTargets*,unsigned,const MarvelSourceContextTarget*,bool complete);
} MarvelSourceContextTargetOps;
struct MarvelSourceContextTargets {
 const MarvelSourceContextTargetOps*ops;
 MarvelSourceRendererInitTail*device;
 MarvelSourceGraphicsResources*resources;
 const void*renderer;
 uint64_t manager,generation,*serial;
 float resolution[2];
 MarvelSourceContextTarget objects[2];
 const MarvelSourceContextTarget *post_field,*display_field;
 MarvelSourceViewport viewport;
 float projection[16];
 unsigned phase;
 bool constructing,completed,failed;
};
bool marvel_source_context_projection(float,float,float[16]);
bool marvel_source_context_targets_construct(MarvelSourceContextTargets*,const MarvelSourceContextTargetOps*,MarvelSourceRendererInitTail*,MarvelSourceGraphicsResources*,const void*,uint64_t,uint64_t,uint64_t*,float,float);
bool marvel_source_context_targets_owns(const MarvelSourceContextTargets*);
#endif
