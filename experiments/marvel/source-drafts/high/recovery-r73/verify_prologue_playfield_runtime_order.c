/* Host source order fixture only. No native map or source physical Scene
 * constructed. Deliberately refuses map at original comparison boundary. */
#include "marvel_prologue_playfield_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {MarvelProloguePlayfieldRuntime r;Scene scene;int token[8];unsigned log[64],n;bool allow;}Fixture;
static bool step(Fixture*f,unsigned v){assert(f->n<64);f->log[f->n++]=v;return true;}
static bool owns(void*u,const MarvelProloguePlayfieldRuntime*r,MarvelProloguePlayfieldVisit v,unsigned round){Fixture*f=u;return f->allow&&r==&f->r&&v==MPF_INIT&&round==0;}
static bool source(void*u,const MarvelProloguePlayfieldRuntime*r,MarvelCookedBytes k,MarvelCookedBytes b){Fixture*f=u;return f->allow&&r==&f->r&&k.data==r->source_key.data&&b.data==r->decoded.data;}
static bool cm(void*u,const MarvelProloguePlayfieldRuntime*r){(void)r;return step(u,1);}
static bool shadow(void*u,const MarvelProloguePlayfieldRuntime*r,const void**out){(void)r;*out=NULL;return step(u,2);}
static bool create(void*u,const MarvelProloguePlayfieldRuntime*r,const void**out){Fixture*f=u;(void)r;*out=f->token+3;return step(f,3);}
static bool bind(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t){Fixture*f=u;(void)r;assert(t==f->token+3);return step(f,4);}
static bool editor(void*u,bool*out){*out=false;return step(u,5);}
static bool overlay(void*u,const MarvelProloguePlayfieldRuntime*r,bool fg){(void)r;return step(u,fg?7:6);}
static bool layer(void*u,const MarvelProloguePlayfieldRuntime*r,unsigned i,const void*t){Fixture*f=u;(void)r;assert(i<3&&t==f->token+i);return step(f,8+i);}
static bool hide(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t){Fixture*f=u;(void)r;assert(t==f->token);return step(f,11);}
static bool clear(void*u,const MarvelProloguePlayfieldRuntime*r){(void)r;return step(u,12);}
static bool readtile(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t,const void**out){Fixture*f=u;(void)r;assert(t==f->token||t==f->token+1);*out=t==f->token?NULL:&f->token[4];return step(f,t==f->token?13:14);}
static bool resettile(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t){Fixture*f=u;(void)r;assert(t==f->token+4);return step(f,15);}
static bool appendtile(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t){Fixture*f=u;(void)r;assert(t==f->token+4);return step(f,16);}
static bool freeze(void*u,const MarvelProloguePlayfieldRuntime*r,bool v){(void)r;assert(!v);return step(u,17);}
static bool ticktile(void*u,const MarvelProloguePlayfieldRuntime*r,const void*t,float dt){Fixture*f=u;(void)r;assert(!dt&&t==f->token+4);return step(f,18);}
static bool publish(void*u,const MarvelProloguePlayfieldRuntime*r,const MarvelCookedTileLayer*l,const MarvelCookedHeight*h,size_t n){(void)r;assert(l->width==357&&l->height==36&&n==12852&&h[19*357+134].flag==512);return step(u,19);}
static bool readmap(void*u,const MarvelProloguePlayfieldRuntime*r,MarvelPrologueNativeMapLease*out){(void)r;*out=(MarvelPrologueNativeMapLease){0};return step(u,20);}
static bool ownmap(void*u,const MarvelProloguePlayfieldRuntime*r,const MarvelPrologueNativeMapLease*m){(void)u;(void)r;(void)m;return false;}
static bool ownheight(void*u,const MarvelProloguePlayfieldRuntime*r,const MarvelCookedHeight*h,size_t n){(void)u;(void)r;(void)h;(void)n;return false;}
static bool impossible_toggle(void*u,const MarvelProloguePlayfieldRuntime*r,bool v){(void)u;(void)r;(void)v;assert(0);return false;}
static bool impossible_layer(void*u,const MarvelProloguePlayfieldRuntime*r,unsigned i,const void*t,unsigned n){(void)u;(void)r;(void)i;(void)t;(void)n;assert(0);return false;}
static bool impossible_round(void*u,const MarvelProloguePlayfieldRuntime*r,unsigned n){(void)u;(void)r;(void)n;assert(0);return false;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*b=malloc(51834);assert(b);size_t n=fread(b,1,51834,f);assert(n==51833&&feof(f)&&!fclose(f));
 Fixture*w=calloc(1,sizeof *w);MarvelCookedHeight*h=calloc(12852,sizeof *h);assert(w&&h);w->allow=true;
 const MarvelProloguePlayfieldRuntimeOps ops={w,owns,source,cm,shadow,create,bind,editor,overlay,layer,hide,clear,readtile,resettile,appendtile,freeze,ticktile,publish,readmap,ownmap,ownheight,impossible_toggle,impossible_toggle,impossible_layer,impossible_round,impossible_round,impossible_round};
 const void*layers[]={w->token,w->token+1,w->token+2};const char*k="Level\\Playfield\\LevelPrologue\\LevelPrologue";
 assert(marvel_prologue_playfield_runtime_prepare(&w->r,&ops,w->token+5,w->token+6,w->token+7,&w->scene,1,2,3,4,layers,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,n},h,12852));
 assert(!marvel_prologue_playfield_runtime_init(&w->r)&&w->r.failed&&!w->r.initialized);
 assert(w->r.layer_inits==3&&w->r.tile_count==1&&!w->r.resets&&!w->r.collision_resets);
 const unsigned expected[]={1,2,3,4,5,6,7,8,11,9,10,12,13,14,15,16,17,18,19,20};
 assert(w->n==sizeof expected/sizeof expected[0]&&!memcmp(w->log,expected,sizeof expected));
 assert(!marvel_prologue_playfield_runtime_reset(&w->r,1)&&!marvel_prologue_playfield_runtime_collision_reset(&w->r,1));
 puts("Prologue source order host fixture PASS through actual named heightmap generation; deliberately absent native map refuses Init, Reset/CollisionReset not reached");
 free(h);free(w);free(b);
}
