#include "marvel_source_context_targets.h"
#include <math.h>
#include <limits.h>
#include <string.h>
static bool fail(MarvelSourceContextTargets*s){if(s)s->failed=true;return false;}
static bool live(const MarvelSourceContextTargets*s,bool constructing){
 return s&&!s->failed&&s->ops&&s->device&&s->resources&&s->renderer&&s->manager&&s->generation&&s->serial&&
  s->device->renderer==s->renderer&&s->device->generation==s->generation&&s->device->serial==s->serial&&
  s->resources->actual_device==s->device&&s->resources->device_identity==s->device->device_identity&&
  s->resources->generation==s->generation&&s->constructing==constructing&&s->completed!=constructing&&
  s->ops->owns_current(s->ops->ctx,s,constructing);
}
static float mul(float a,float b){volatile float v=a*b;return v;}
static float add(float a,float b){volatile float v=a+b;return v;}
bool marvel_source_context_projection(float width,float height,float out[16]){
 if(!out||!isfinite(width)||!isfinite(height)||width<=0||height<=0)return false;
 /* #20061 calls actual FNA #1836 off-center orthographic followed by
    #1890/#1873 Matrix.Multiply with Scale(1,1,-1). Original source inputs
    floating GameResolution, not truncated native viewport. */
 double left=0,right=(double)width,bottom=(double)height,top=0,nearz=0,farz=1;
 float o[16]={0},scale[16]={0},v[16];
 o[0]=(float)(2.0/(right-left));o[5]=(float)(2.0/(top-bottom));o[10]=(float)(1.0/(nearz-farz));
 o[12]=(float)((left+right)/(left-right));o[13]=(float)((top+bottom)/(bottom-top));o[14]=(float)(nearz/(nearz-farz));o[15]=1.f;
 scale[0]=scale[5]=scale[15]=1.f;scale[10]=-1.f;
 for(unsigned r=0;r<4;r++)for(unsigned c=0;c<4;c++)
  v[4*r+c]=add(add(add(mul(o[4*r],scale[c]),mul(o[4*r+1],scale[4+c])),mul(o[4*r+2],scale[8+c])),mul(o[4*r+3],scale[12+c]));
 memcpy(out,v,sizeof v);return true;
}
static bool target_construct(MarvelSourceContextTargets*s,unsigned i,int w,int h){
 MarvelSourceContextTarget*t=s->objects+i;
 if(!live(s,true)||i>=2||t->identity||*s->serial==UINT64_MAX)return false;
 /* Actual FNA #3573 invokes #3762 Texture2D base first. New same
    RenderTarget2D GraphicsResource, weak ref before native color. */
 t->identity=++*s->serial;
 if(!marvel_source_graphics_resources_add(s->resources,t,t->identity,&t->graphics_resource))return false;
 t->width=w;t->height=h;t->mipmap=false;t->level_count=1;t->format=0;t->is_render_target=true;
 s->phase=1+6*i;
 if(!s->ops->create_color(s->ops->ctx,s,i,t,&t->native,&t->color,&t->color_identity)||
    !t->native||!t->color||!t->color_identity||t->identity==t->color_identity||
    !s->ops->owns_native(s->ops->ctx,s,i,t,false))return false;
 t->color_created=true;
 /* RenderTarget2D tail after true base return: DepthFormat2 -> actual
    native MSAA query (requested ClosestMSAAPower(0)=0) -> Usage1.
    No separate glColorBuffer for MSAA0; actual depth backing distinct. */
 t->depth_format=2;s->phase=2+6*i;
 int samples=-1;if(!s->ops->query_msaa(s->ops->ctx,s,i,t,0,&samples)||samples!=0)return false;t->multisample=samples;t->usage=1;
 s->phase=3+6*i;
 if(!s->ops->create_depth(s->ops->ctx,s,i,t,&t->depth,&t->depth_identity)||!t->depth||!t->depth_identity||
    t->depth==t->color||t->depth_identity==t->identity||t->depth_identity==t->color_identity||
    !s->ops->owns_native(s->ops->ctx,s,i,t,true))return false;
 t->depth_created=t->constructed=true;s->phase=4+6*i;
 return true;
}
bool marvel_source_context_targets_construct(MarvelSourceContextTargets*s,const MarvelSourceContextTargetOps*o,MarvelSourceRendererInitTail*d,MarvelSourceGraphicsResources*g,const void*r,uint64_t manager,uint64_t gen,uint64_t*serial,float width,float height){
 if(!s||s->constructing||s->completed||s->failed||!o||!d||!g||!r||!manager||!gen||!serial||
  !o->owns_current||!o->create_color||!o->query_msaa||!o->create_depth||!o->owns_native||
  !isfinite(width)||!isfinite(height)||width<1||height<1||(double)width>INT_MAX||(double)height>INT_MAX)return false;
 *s=(MarvelSourceContextTargets){.ops=o,.device=d,.resources=g,.renderer=r,.manager=manager,.generation=gen,.serial=serial,.resolution={width,height},.constructing=true};
 size_t prior=0;if(!live(s,true)||!marvel_source_graphics_resources_count(g,&prior)||prior!=273)return fail(s);
 int w=(int)width,h=(int)height;
 if(!target_construct(s,0,w,h))return fail(s);
 s->post_field=s->objects;s->phase=5;
 if(!target_construct(s,1,w,h))return fail(s);
 s->display_field=s->objects+1;s->phase=11;
 if(s->post_field->native==s->display_field->native||s->post_field->color==s->display_field->color||
    s->post_field->depth==s->display_field->depth||s->post_field->color==s->display_field->depth||
    s->post_field->depth==s->display_field->color||!marvel_source_graphics_resources_count(g,&prior)||prior!=275)return fail(s);
 /* Actual static source fields after true second target constructor. */
 s->viewport=(MarvelSourceViewport){0,0,w,h,0,1};
 if(!marvel_source_context_projection(width,height,s->projection))return fail(s);
 s->phase=12;s->constructing=false;s->completed=true;return marvel_source_context_targets_owns(s)||fail(s);
}
bool marvel_source_context_targets_owns(const MarvelSourceContextTargets*s){
 if(!live(s,false)||s->phase!=12||s->post_field!=s->objects||s->display_field!=s->objects+1||
  s->viewport.x||s->viewport.y||s->viewport.width!=(int)s->resolution[0]||s->viewport.height!=(int)s->resolution[1]||
  s->viewport.min_depth!=0||s->viewport.max_depth!=1)return false;
 float projection[16];if(!marvel_source_context_projection(s->resolution[0],s->resolution[1],projection)||memcmp(projection,s->projection,sizeof projection))return false;
 for(unsigned i=0;i<2;i++){
  const MarvelSourceContextTarget*t=s->objects+i;
  if(!t->constructed||!t->depth_created||!t->color_created||!t->is_render_target||t->mipmap||t->level_count!=1||t->format!=0||
    t->depth_format!=2||t->multisample||t->usage!=1||t->width!=s->viewport.width||t->height!=s->viewport.height||
    !marvel_source_graphics_resources_owns(s->resources,t,t->identity,&t->graphics_resource)||
    !s->ops->owns_native(s->ops->ctx,s,i,t,true))return false;
 }
 return s->objects[0].native!=s->objects[1].native&&s->objects[0].color!=s->objects[1].color&&s->objects[0].depth!=s->objects[1].depth;
}
