#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_layer_init.h"
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int id[40];
static MarvelOriginalRepresentativeRef ref(int n){return (MarvelOriginalRepresentativeRef){&id[n],(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct Fixture{char log[128];int n,fail,invalidate,active_reads,read_actor;bool owned,null_active,null_list,null_data,null_actor,all_ready;} Fixture;
static bool step(Fixture*f,char c){f->log[f->n++]=c;if(f->invalidate==f->n)f->owned=false;return f->fail!=f->n;}
static bool own_ctor(void*p,const MarvelOriginalLayerCtorRef*r){Fixture*f=p;return f->owned&&eq(r->layer,ref(1))&&eq(r->occurrence,ref(2));}
static bool own_layer(void*p,MarvelOriginalRepresentativeRef r){Fixture*f=p;return f->owned&&eq(r,ref(1));}
#define SIMPLE(name,code) static bool name(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,ref(1)));return step(p,code);}
SIMPLE(desc,'D') SIMPLE(base,'B')
#define NEW(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=ref(num);return step(p,code);}
NEW(cmp,'c',3) NEW(hash,'h',4) NEW(ticks,'t',5)
#define WRITE(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,ref(1))&&eq(v,ref(num)));return step(p,code);}
WRITE(wcmp,'C',3) WRITE(whash,'H',4) WRITE(wticks,'T',5)
static bool empty(void*p,MarvelOriginalScreenRect*out){*out=(MarvelOriginalScreenRect){0,0,0,0};return step(p,'e');}
static bool bounds(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenRect v){assert(eq(r,ref(1))&&!v.x&&!v.y&&!v.width&&!v.height);return step(p,'E');}
static bool active(void*p,MarvelOriginalRepresentativeRef*out){Fixture*f=p;*out=f->null_active?(MarvelOriginalRepresentativeRef){0}:ref(6+(f->active_reads++%2));return step(f,'A');}
static bool list(void*p,MarvelOriginalRepresentativeRef scene,MarvelOriginalRepresentativeRef*out){Fixture*f=p;assert(eq(scene,ref(6+(f->active_reads-1)%2)));*out=f->null_list?(MarvelOriginalRepresentativeRef){0}:ref(8+(f->active_reads-1)%2);return step(f,'L');}
static bool count(void*p,MarvelOriginalRepresentativeRef l,int32_t*out){Fixture*f=p;assert(eq(l,ref(8+(f->active_reads-1)%2)));*out=2;return step(p,'C');}
static bool item(void*p,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){Fixture*f=p;assert(eq(l,ref(8+(f->active_reads-1)%2))&&i>=0&&i<2);*out=f->null_data?(MarvelOriginalRepresentativeRef){0}:ref(10+f->read_actor);return step(p,'I');}
static bool actor(void*p,MarvelOriginalRepresentativeRef d,MarvelOriginalRepresentativeRef*out){Fixture*f=p;assert(eq(d,ref(10+f->read_actor)));*out=f->null_actor?(MarvelOriginalRepresentativeRef){0}:ref(20+f->read_actor++);return step(p,'O');}
static bool initialized(void*p,MarvelOriginalRepresentativeRef a,bool*out){Fixture*f=p;assert(eq(a,ref(19+f->read_actor)));*out=f->all_ready||f->read_actor>1;return step(p,'R');}
static bool init(void*p,MarvelOriginalRepresentativeRef a){Fixture*f=p;assert(eq(a,ref(21))&&f->read_actor==2);return step(p,'V');}
static Fixture reset(void){Fixture f={0};f.owned=true;return f;}
int main(void){
 Fixture f=reset();MarvelOriginalLayerCtorRef r={ref(1),ref(2)};
 MarvelOriginalLayerCtorOps c={&f,own_ctor,desc,base,cmp,hash,ticks,wcmp,whash,wticks,empty,bounds};
 MarvelOriginalLayerInitOps o={&f,own_layer,active,list,count,item,actor,initialized,init};
 T(marvel_original_layer_construct(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(!strcmp(f.log,"DB"));
 f=reset();T(marvel_original_game_object_layer_construct(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(!strcmp(f.log,"cChHtTeEDB"));
 for(int n=1;n<=10;n++){f=reset();f.fail=n;T(marvel_original_game_object_layer_construct(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.n==n);f=reset();f.invalidate=n;T(marvel_original_game_object_layer_construct(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.n==n);}
 f=reset();r.occurrence.lifetime++;T(marvel_original_game_object_layer_construct(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);T(!f.n);r.occurrence=ref(2);
 f=reset();T(marvel_original_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(!f.n);
 T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 const char*trace="ALCALIORALIOVALCALIORALC";T(!strcmp(f.log,trace));T(f.read_actor==3&&f.active_reads==6);
 for(int n=1;n<=(int)strlen(trace);n++){f=reset();f.fail=n;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.n==n);f=reset();f.invalidate=n;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.n==n);}
 f=reset();f.all_ready=true;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(!strcmp(f.log,"ALCALIORALCALIORALC"));
 MarvelOriginalRepresentativeRef listref=ref(39);f=reset();f.null_active=true;T(marvel_original_game_object_layer_get_list(ref(1),&o,&listref)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(!listref.object&&!listref.lifetime&&!strcmp(f.log,"A"));
 f=reset();f.null_active=true;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.log,"A"));
 f=reset();f.null_list=true;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.log,"AL"));
 f=reset();f.null_data=true;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.log,"ALCALI"));
 f=reset();f.null_actor=true;T(marvel_original_game_object_layer_init(ref(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.log,"ALCALIO"));
 f=reset();T(marvel_original_game_object_layer_init(ref(2),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);T(!f.n);
 printf("PASS %u original layer ctor/init checks\n",checks);
}
