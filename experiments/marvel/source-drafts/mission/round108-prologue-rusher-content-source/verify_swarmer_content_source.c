/* Host source-only qualifier: no actual ContentManager or native leases. */
#include "cooked_animation_read.h"
#include "marvel_prologue_swarmer_texture_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct Q {unsigned cc,cr,fc,fr,m,anchors,boxes[2],f,nc;size_t last_c,last_f;} Q;
static bool cb(void*u,size_t c){Q*q=u;assert(c==q->cr&&c==q->cc++);q->f=0;q->last_c=c;return true;}
static bool fb(void*u,size_t c,size_t f){Q*q=u;assert(c==q->last_c&&f==q->f&&q->fc++==q->fr);q->last_f=f;return true;}
static bool anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes k,float x,float y){Q*q=u;assert(c==q->last_c&&f==q->last_f&&i<16&&isfinite(x)&&isfinite(y));++q->anchors;return true;}
static bool box(void*u,size_t c,size_t f,size_t i,bool attack,MarvelCookedRect r,MarvelCookedBytes k){Q*q=u;assert(c==q->last_c&&f==q->last_f&&i<16);++q->boxes[attack];return true;}
static bool message(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){Q*q=u;assert(c==q->last_c&&f==q->last_f&&i<5);++q->m;return true;}
static bool frame(void*u,size_t c,size_t f,const MarvelCookedFrame*v){Q*q=u;assert(c==q->last_c&&f==q->last_f&&q->fc==q->fr+1&&f==q->f++&&v->texture_id==0&&isfinite(v->duration)&&v->duration>0&&v->atlas_rect.x>=0&&v->atlas_rect.y>=0&&v->atlas_rect.w>=0&&v->atlas_rect.h>=0&&v->atlas_rect.x+v->atlas_rect.w<=379&&v->atlas_rect.y+v->atlas_rect.h<=379);++q->fr;return true;}
static bool clip(void*u,size_t c,const MarvelCookedClip*v){Q*q=u;static const char*n[]={"Attack1","Idle","Kd","Walk","Fall","Land","Down","Downbounce"};unsigned frames[]={16,20,2,16,4,3,3,1};assert(c==q->cr++&&c<8&&v->frame_count==frames[c]&&v->frame_count==q->f&&marvel_cooked_string_equals(v->name,n[c]));return true;}
static bool palette(void*u,size_t i,MarvelCookedBytes n){return false;}
static bool texture(void*u,size_t i,MarvelCookedBytes n){Q*q=u;assert(!i&&!q->nc++&&marvel_cooked_string_equals(n,"SwarmerBiterTexture"));return true;}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){assert(argc==3);MarvelCookedBytes b=file(argv[1]),r=file(argv[2]);Q q={0};
 MarvelCookedAnimatorOps ops={.ctx=&q,.anchor=anchor,.hitbox=box,.message=message,.frame=frame,.clip=clip,.palette=palette,.texture=texture};
 MarvelCookedAnimatorCtorOps ctor={&q,cb,fb};MarvelCookedAnimatorMeta m={0};assert(marvel_cooked_animator_constructed(b,&ops,&ctor,&m)&&q.cc==8&&q.cr==8&&q.fc==65&&q.fr==65&&q.m==5&&q.nc==1&&m.clips==8&&m.base_texture_count==1&&m.texture_count==1&&!m.palette_count&&!m.shader_palette.size);
 uint8_t*d=malloc(574650);MarvelCookedBytes out={0};assert(d&&marvel_prologue_swarmer_texture_decode(r,d,574650,&out)&&out.size==574649);
 for(size_t n=0;n<r.size;++n){MarvelCookedBytes reject={0};assert(!marvel_prologue_swarmer_texture_decode((MarvelCookedBytes){r.data,n},d,574650,&reject)&&!reject.data);}
 ((uint8_t*)r.data)[100]^=1;MarvelCookedBytes reject={0};assert(!marvel_prologue_swarmer_texture_decode(r,d,574650,&reject)&&!reject.data);
 printf("Host exact source clips %u frames %u nested messages %u anchors %u hit/attack boxes %u/%u; strict XNB379x379 RGBA source and all truncations + mutation refused. No typed cache publication/native lease.\n",q.cr,q.fr,q.m,q.anchors,q.boxes[0],q.boxes[1]);free(d);free((void*)b.data);free((void*)r.data);
}
