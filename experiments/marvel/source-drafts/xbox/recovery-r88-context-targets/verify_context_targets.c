#include "marvel_source_context_targets.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/* Explicit host backend fixture, not guest, not native source device. */
typedef struct {unsigned steps;bool bad_msaa;int native[2],color[2],depth[2];} Fixture;
static bool current(void*u,const MarvelSourceContextTargets*s,bool c){(void)u;return s&&s->constructing==c;}
static bool color(void*u,const MarvelSourceContextTargets*s,unsigned i,MarvelSourceContextTarget*t,const void**n,const void**c,uint64_t*id){
 Fixture*f=u;assert(s->phase==1+6*i&&f->steps++==3*i);assert((i==0&&!s->post_field)||(i==1&&s->post_field==s->objects&&s->post_field->constructed));assert(marvel_source_graphics_resources_owns(s->resources,t,t->identity,&t->graphics_resource));*n=&f->native[i];*c=&f->color[i];*id=++*s->serial;return true;
}
static bool msaa(void*u,const MarvelSourceContextTargets*s,unsigned i,const MarvelSourceContextTarget*t,int req,int*out){
 Fixture*f=u;assert(s->phase==2+6*i&&f->steps++==3*i+1&&t->color_created&&t->depth_format==2&&req==0);*out=f->bad_msaa?1:0;return true;
}
static bool depth(void*u,const MarvelSourceContextTargets*s,unsigned i,MarvelSourceContextTarget*t,const void**z,uint64_t*id){
 Fixture*f=u;assert(s->phase==3+6*i&&f->steps++==3*i+2&&t->usage==1&&t->multisample==0);*z=&f->depth[i];*id=++*s->serial;return true;
}
static bool owns(void*u,const MarvelSourceContextTargets*s,unsigned i,const MarvelSourceContextTarget*t,bool complete){Fixture*f=u;(void)s;return t->native==&f->native[i]&&t->color==&f->color[i]&&(complete?t->depth==&f->depth[i]:!t->depth);}
static void run(bool bad){
 uint64_t serial=100;
 MarvelSourceRendererInitTail d={.generation=7,.serial=&serial,.device_identity=1};d.renderer=&d;
 MarvelSourceGraphicsResources g={0};assert(marvel_source_graphics_resources_ctor(&g,&d,1,7,&serial));
 int objects[273];MarvelSourceGraphicsResourceLink links[273]={0};
 for(unsigned i=0;i<273;i++)assert(marvel_source_graphics_resources_add(&g,&objects[i],++serial,&links[i]));
 Fixture f={.bad_msaa=bad};MarvelSourceContextTargetOps o={&f,current,color,msaa,depth,owns};MarvelSourceContextTargets s={0};
 bool ok=marvel_source_context_targets_construct(&s,&o,&d,&g,&d,5,7,&serial,480.f,270.f);
 size_t count=0;assert(marvel_source_graphics_resources_count(&g,&count));
 if(bad){assert(!ok&&s.failed&&s.phase==2&&f.steps==2&&count==274&&!s.post_field&&!s.objects[0].depth);return;}
 assert(ok&&s.phase==12&&f.steps==6&&count==275&&marvel_source_context_targets_owns(&s));
 uint32_t words[16];memcpy(words,s.projection,sizeof words);
 const uint32_t source[16]={0x3b888889,0,0,0,0,0xbbf2b9d6,0,0,0,0,0x3f800000,0,0xbf800000,0x3f800000,0,0x3f800000};
 assert(!memcmp(words,source,sizeof source));
 s.objects[1].depth=s.objects[0].depth;assert(!marvel_source_context_targets_owns(&s));
}
int main(void){run(false);run(true);puts("actual SDL registry/source ContextManager target ctor fixture PASS: 273->275, distinct source order, exact projection words, nonzero MSAA and wrong depth rejected; no guest/native device");}
