#include "marvel_source_sprite_batch.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Test-only source order fixture. Real SDL lock and actual supplied
   SpriteEffect raw; native renderer calls explicit fixture memory, not
   source backend proof. Physical Effect create deliberately missing. */
typedef struct {void*bytes;size_t n;uint64_t identity;} Buffer;
typedef struct {
 MarvelSourceSpriteBatch b;MarvelSourceSpriteStatics s;MarvelSourceRendererInitTail d;MarvelSourceGraphicsResources g;
 MarvelCookedBytes raw;uint64_t raw_id,serial;Buffer buffer[2];bool native_gate;
} Fixture;
static bool batch(void*u,const MarvelSourceSpriteBatch*b,bool constructing){
 Fixture*f=u;return b==&f->b&&b->constructing==constructing&&b->statics==&f->s&&b->device==&f->d&&b->resources==&f->g;
}
static bool rawowns(void*u,const MarvelSourceSpriteBatch*b,MarvelCookedBytes raw,uint64_t id){Fixture*f=u;return b==&f->b&&raw.data==f->raw.data&&raw.size==f->raw.size&&id==f->raw_id&&id;}
static bool rawread(void*u,const MarvelSourceSpriteBatch*b,MarvelCookedBytes*out,uint64_t*id){
 Fixture*f=u;if(!batch(u,b,true)||b->phase!=1||f->raw_id||!out||out->data||!id||*id)return false;
 *out=f->raw;*id=f->raw_id=++f->serial;return true;
}
static bool bufferowns(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const MarvelSourceVertexDeclaration*d){
 Fixture*f=u;if(b!=&f->b||v->kind<1||v->kind>2)return false;Buffer*p=f->buffer+v->kind-1;
 return v->native==p&&p->bytes&&p->identity==v->native_identity&&p->n==(size_t)v->count*v->stride&&
  (v->kind==1?d==&f->s.declaration&&d->elements_pin==d->elements:!d);
}
static bool buffercreate(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const MarvelSourceVertexDeclaration*d,const void**out,uint64_t*id){
 Fixture*f=u;assert(batch(u,b,true)&&v->kind>=1&&v->kind<=2&&v->usage==1&&v->dynamic);
 Buffer*p=f->buffer+v->kind-1;assert(!p->bytes&&!*out&&!*id);
 if(v->kind==1)assert(b->phase==4&&d==&f->s.declaration&&d->stride==24&&d->elements_pin==d->elements&&d->elements_pin!=d->constructor_elements&&v->count==8192&&v->stride==24);
 else assert(b->phase==5&&!d&&v->count==12288&&v->stride==2);
 p->n=(size_t)v->count*v->stride;p->bytes=malloc(p->n);if(!p->bytes)return false;
 *out=p;*id=p->identity=++f->serial;return true;
}
static bool upload(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const uint16_t*data,size_t n,uint64_t pin){
 Fixture*f=u;assert(b->phase==6&&b->index_pin_live&&pin==b->index_pin_identity&&v==&b->index_buffer&&data==f->s.index_data&&marvel_source_sprite_static_indices(data,n));
 memcpy(f->buffer[1].bytes,data,n*sizeof *data);return true;
}
static bool indexowns(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const uint16_t*data,size_t n){
 Fixture*f=u;return b==&f->b&&v==&b->index_buffer&&!b->index_pin_live&&data==f->s.index_data&&n==12288&&!memcmp(f->buffer[1].bytes,data,n*sizeof *data);
}
static bool nooverwrite(void*u,const MarvelSourceSpriteBatch*b,bool*out){(void)u;(void)b;(void)out;assert(!"physical Effect gate not completed");return false;}
static bool effect(void*u,const MarvelOriginalSpriteEffect*e,bool c){Fixture*f=u;return e==&f->b.effect&&e->constructing==c&&f->b.phase==7&&e->source_identity==f->b.effect_identity;}
static bool eresourceowns(void*u,const MarvelOriginalSpriteEffect*e,MarvelCookedBytes raw,uint64_t id){Fixture*f=u;return effect(u,e,true)&&rawowns(u,&f->b,raw,id);}
static bool eresource(void*u,const MarvelOriginalSpriteEffect*e,MarvelCookedBytes*out,uint64_t*id){
 Fixture*f=u;if(!effect(u,e,true)||!out||out->data||!id||*id)return false;*out=f->s.sprite_effect_code;*id=f->s.sprite_effect_code_identity;return eresourceowns(u,e,*out,*id);
}
static bool retain(void*u,MarvelOriginalSpriteEffect*e,MarvelSpriteEffectAllocationKind k,const void*p,unsigned ordinal,uint64_t*out){Fixture*f=u;(void)ordinal;return effect(u,e,true)&&k==MSE_SAMPLER_MAP&&p==&e->sampler_map&&out&&!*out&&(*out=++f->serial);}
static bool retainowns(void*u,const MarvelOriginalSpriteEffect*e,MarvelSpriteEffectAllocationKind k,const void*p,unsigned ordinal,uint64_t id){(void)ordinal;return effect(u,e,true)&&k==MSE_SAMPLER_MAP&&p==&e->sampler_map&&id==e->sampler_map;}
static bool ebase(void*u,MarvelOriginalSpriteEffect*e){Fixture*f=u;size_t n=0;return effect(u,e,true)&&marvel_source_graphics_resources_count(&f->g,&n)&&n==266&&marvel_source_graphics_resources_add(&f->g,e,e->source_identity,&f->b.effect_resource);}
static bool ecreate(void*u,MarvelOriginalSpriteEffect*e,const MarvelSpriteEffectMetadata*m,const void**n,uint64_t*id){
 Fixture*f=u;assert(effect(u,e,true)&&m==&e->metadata&&m->complete&&n&&!*n&&id&&!*id);
 f->native_gate=true;return false;
}
static bool enative(void*u,const MarvelOriginalSpriteEffect*e,const void*n,uint64_t id){(void)u;(void)e;(void)n;(void)id;return false;}
static bool evalues(void*u,const MarvelOriginalSpriteEffect*e,unsigned n,uint32_t**w,size_t*z){(void)u;(void)e;(void)n;(void)w;(void)z;return false;}
static bool evaluesowns(void*u,const MarvelOriginalSpriteEffect*e,unsigned n,const uint32_t*w,size_t z){(void)u;(void)e;(void)n;(void)w;(void)z;return false;}
static bool eselect(void*u,MarvelOriginalSpriteEffect*e,const MarvelOriginalEffectTechnique*t){(void)u;(void)e;(void)t;return false;}
static bool ebind(void*u,const MarvelOriginalSpriteEffect*e,const void*b,uint64_t id){(void)u;(void)e;(void)b;(void)id;return false;}
int main(int argc,char**argv){
 assert(argc==2&&SDL_Init(0)==0);Fixture*f=calloc(1,sizeof *f);assert(f);
 FILE*in=fopen(argv[1],"rb");assert(in);uint8_t*bytes=malloc(1104);assert(bytes&&fread(bytes,1,1104,in)==1104&&fgetc(in)==EOF&&!ferror(in)&&!fclose(in));
 f->raw=(MarvelCookedBytes){bytes,1104};int platform,renderer,obj[262];
 assert(marvel_source_renderer_init_ctor(&f->d,&platform,1,&f->serial)&&marvel_source_renderer_device_begin(&f->d));
 assert(marvel_source_graphics_resources_ctor(&f->g,&f->d,f->d.device_identity,1,&f->serial));
 assert(marvel_source_renderer_device_ctor(&f->d,640,480)&&marvel_source_renderer_init_bind(&f->d,&renderer,++f->serial));
 MarvelSourceGraphicsResourceLink prior[262]={0};for(unsigned i=0;i<262;i++)assert(marvel_source_graphics_resources_add(&f->g,obj+i,++f->serial,prior+i));
 MarvelSourceSpriteBatchOps o={f,batch,rawread,rawowns,buffercreate,bufferowns,upload,indexowns,nooverwrite};
 MarvelOriginalSpriteEffectOps eo={f,effect,eresource,eresourceowns,retain,retainowns,ebase,ecreate,enative,evalues,evaluesowns,eselect,ebind};
 assert(!marvel_source_sprite_batch_construct(&f->b,&f->s,&o,&eo,&f->d,&f->g,1,&f->serial)&&f->native_gate&&f->b.failed&&f->b.phase==7&&!f->b.constructed);
 assert(f->s.constructed&&f->b.vertex_buffer.constructed&&f->b.index_buffer.constructed&&f->b.index_buffer.index_data_set&&!f->b.index_pin_live);
 assert(f->b.vertex_info&&f->b.texture_info&&f->b.sprite_infos&&f->b.sorted_sprite_infos&&!f->b.sprite_effect&&!f->b.sprite_matrix_transform&&!f->b.sprite_effect_pass);
 assert(f->s.axis[0][0]==-1&&f->s.axis[1][2]==1&&f->s.axis[2][1]==1&&f->s.axis[5][3]==1);
 assert(f->buffer[0].n==196608&&f->buffer[1].n==24576&&marvel_source_sprite_static_indices(f->s.index_data,12288));
 size_t count=0;assert(marvel_source_graphics_resources_count(&f->g,&count)&&count==267);
 assert(f->g.rows[262]->target==&f->b&&f->g.rows[263]->target==&f->b.vertex_buffer&&f->g.rows[264]->target==&f->s.declaration&&f->g.rows[265]->target==&f->b.index_buffer&&f->g.rows[266]->target==&f->b.effect);
 MarvelSourceSpriteInfo a={.texture_hash=2,.depth=.2f},b={.texture_hash=3,.depth=.5f};
 assert(marvel_source_sprite_compare(f->s.comparer,&a,&b)==-1&&marvel_source_sprite_compare(f->s.comparer+1,&a,&b)==1&&marvel_source_sprite_compare(f->s.comparer+2,&a,&b)==-1);
 f->s.index_data[12287]^=1;assert(!marvel_source_sprite_static_indices(f->s.index_data,12288));
 for(unsigned i=0;i<6;i++)free(f->s.axis[i]);
 free(f->s.index_data);free(f->b.vertex_info);free(f->b.texture_info);free(f->b.sprite_infos);free(f->b.sorted_sprite_infos);
 free(f->buffer[0].bytes);free(f->buffer[1].bytes);
 for(size_t i=0;i<f->g.count;i++)free(f->g.rows[i]);free(f->g.rows);SDL_DestroyMutex(f->g.lock);free(bytes);free(f);SDL_Quit();
 puts("actual embedded SpriteEffect raw + source SpriteBatch arrays, 12288-index upload, 5 ordered device refs, missing physical CreateEffect fixture PASS");
}
