#include "marvel_original_tile_layer_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[16];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[100];size_t n,fail,lose;int zeros,maps;bool own;MarvelOriginalTileCtorOps tileops;}F;
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,const MarvelOriginalLayerCtorRef*r){return ((F*)p)->own&&eq(r->layer,R(0))&&eq(r->occurrence,R(1));}
static bool owntile(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(10));}
#define INTWRITE(name,code,v) static bool name(void*p,MarvelOriginalRepresentativeRef r,int32_t x){assert(eq(r,R(0))&&x==v);return step(p,code);}
INTWRITE(size,'s',8) INTWRITE(scale,'S',8)
#define SIMPLE(name,code) static bool name(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(0)));return step(p,code);}
SIMPLE(filename,'f') SIMPLE(info,'i') SIMPLE(desc,'D') SIMPLE(base,'B')
#define NEW(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(num);return step(p,code);}
NEW(textures,'t',2) NEW(indexes,'n',3)
#define WRITE(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,R(num)));return step(p,code);}
WRITE(wtextures,'T',2) WRITE(windexes,'N',3) WRITE(wpriority,'P',4) WRITE(wmap,'M',5)
static bool zero(void*p,MarvelOriginalScreenVec2*out){F*f=p;*out=(MarvelOriginalScreenVec2){(float)f->zeros++,0};return step(f,'z');}
static bool pos(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2 v){assert(eq(r,R(0))&&v.x==0&&v.y==0);return step(p,'p');}
static bool speed(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2 v){assert(eq(r,R(0))&&v.x==1&&v.y==0);return step(p,'v');}
static bool priority(void*p,const char*s,MarvelOriginalRepresentativeRef*out){assert(!strcmp(s,"Background"));*out=R(4);return step(p,'r');}
static bool newmap(void*p,int32_t n,MarvelOriginalRepresentativeRef*out){assert(n==1);*out=R(5);return step(p,'m');}
static bool readmap(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));*out=R(6+f->maps++);return step(f,'g');}
static bool newrow(void*p,int32_t n,MarvelOriginalRepresentativeRef*out){assert(n==1);*out=R(8);return step(p,'a');}
static bool storerow(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalRepresentativeRef row){assert(eq(r,R(6))&&i==0&&eq(row,R(8)));return step(p,'A');}
static bool readrow(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(7))&&i==0);*out=R(9);return step(p,'j');}
static bool tilebase(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(10)));return step(p,'O');}
static bool tileid(void*p,MarvelOriginalRepresentativeRef r,int32_t id){assert(eq(r,R(10))&&id==0);return step(p,'I');}
static bool newtile(void*p,MarvelOriginalRepresentativeRef*out,const MarvelOriginalTileCtorOps**t){F*f=p;*out=R(10);*t=&f->tileops;return step(f,'k');}
static bool storetile(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalRepresentativeRef v){assert(eq(r,R(9))&&i==0&&eq(v,R(10)));return step(p,'K');}
static bool white(void*p,MarvelOriginalCameraColor*out){*out=(MarvelOriginalCameraColor){255,255,255,255};return step(p,'w');}
static bool tint(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCameraColor c){assert(eq(r,R(0))&&c.r==255&&c.g==255&&c.b==255&&c.a==255);return step(p,'W');}
static void reset(F*f){memset(f,0,sizeof *f);f->own=true;f->tileops=(MarvelOriginalTileCtorOps){f,owntile,tilebase,tileid};}
int main(void){
 F f;reset(&f);MarvelOriginalLayerCtorRef r={R(0),R(1)};
 MarvelOriginalLayerCtorOps b={.ctx=&f,.owns_constructor=own,.write_empty_description=desc,.object_ctor=base};
 MarvelOriginalTileLayerCtorOps o={&f,own,size,filename,textures,wtextures,scale,indexes,windexes,zero,pos,info,speed,priority,wpriority,&b,newmap,wmap,readmap,newrow,storerow,readrow,newtile,storetile,white,tint};
 const char*prefix="sftTSnNzpizvrPDB",*full="sftTSnNzpizvrPDBmMgaAgjkOIKwW";
 T(marvel_original_tile_layer_construct_bool(&r,&o,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,prefix));
 reset(&f);T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,prefix));
 reset(&f);T(marvel_original_tile_layer_construct_default(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,full));
 for(size_t i=1;i<=strlen(full);i++){reset(&f);f.fail=i;T(marvel_original_tile_layer_construct_default(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,full,i));reset(&f);f.lose=i;T(marvel_original_tile_layer_construct_default(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,full,i));}
 reset(&f);T(marvel_original_tile_layer_construct_bool(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(f.n==strlen(full)-2&&!strncmp(f.log,full,f.n));
 reset(&f);b.ctx=NULL;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"sftTSnNzpizvrP"));b.ctx=&f;
 reset(&f);f.tileops.ctx=NULL;T(marvel_original_tile_layer_construct_default(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.log[f.n-1]=='k');
 reset(&f);r.occurrence.lifetime++;T(marvel_original_tile_layer_construct_default(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original shared TileLayer ctor checks\n",checks);
}
