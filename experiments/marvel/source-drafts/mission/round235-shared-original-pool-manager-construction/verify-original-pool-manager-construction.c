#include "marvel_original_pool_manager_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[24];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[48];size_t n,fail,lose;bool own,deny_ctor,null_maxes,swap_store;unsigned reads,writes,fields;MarvelOriginalRepresentativeRef sequence[5],published;MarvelOriginalPoolManagerCtorOps ctor;}F;
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool owns_ctor(void*p,const MarvelOriginalPoolManagerCtorRef*r){F*f=p;return f->own&&!f->deny_ctor&&same(r->manager,R(2))&&same(r->occurrence,R(3));}
#define NEW(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(id);return step(p,code);}
NEW(lock,'l',4) NEW(maxes,'m',5) NEW(pools,'p',6) NEW(owned,'o',7) NEW(stack,'s',8)
static bool store(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalPoolManagerCtorField k,MarvelOriginalRepresentativeRef v){F*f=p;assert(same(r,R(2))&&(unsigned)k==f->fields&&same(v,R(4+k)));++f->fields;return step(p,(char)('A'+k));}
static bool base(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(2)));return step(p,'B');}
static bool owns_static(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(0));}
static bool own_cctor(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef occurrence){return owns_static(p,r)&&same(occurrence,R(1));}
static bool logger(void*p,MarvelOriginalRepresentativeRef*out){*out=R(10);return step(p,'g');}
static bool store_logger(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(same(r,R(0))&&same(v,R(10)));return step(p,'G');}
static bool read_singleton(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));*out=f->sequence[f->reads++];return step(p,'r');}
static bool receiver(void*p,MarvelOriginalRepresentativeRef backing,MarvelOriginalPoolManagerCtorRef*out,const MarvelOriginalPoolManagerCtorOps**o){F*f=p;assert(same(backing,R(0)));*out=(MarvelOriginalPoolManagerCtorRef){R(2),R(3)};*o=&f->ctor;return step(p,'N');}
static bool owns_new(void*p,MarvelOriginalRepresentativeRef backing,const MarvelOriginalPoolManagerCtorRef*r){return owns_static(p,backing)&&owns_ctor(p,r);}
static bool write_singleton(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){F*f=p;assert(same(r,R(0))&&same(v,R(2)));++f->writes;f->published=f->swap_store?R(12):v;return step(p,'W');}
static bool read_maxes(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(13)));*out=f->null_maxes?(MarvelOriginalRepresentativeRef){0}:R(5);return step(p,'P');}
static bool owns_init(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef occurrence){return ((F*)p)->own&&same(r,R(2))&&same(occurrence,R(3));}
static void reset(F*f){memset(f,0,sizeof*f);f->own=true;f->ctor=(MarvelOriginalPoolManagerCtorOps){f,owns_ctor,lock,maxes,pools,owned,stack,store,base};}
int main(void){
 F f;reset(&f);MarvelOriginalPoolManagerCtorRef r={R(2),R(3)};
 const char*ctor="lAmBpCoDsEB";
 T(marvel_original_pool_manager_construct(&r,&f.ctor)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,ctor)&&f.fields==5);
 for(size_t i=1;i<=strlen(ctor);i++){reset(&f);f.fail=i;T(marvel_original_pool_manager_construct(&r,&f.ctor)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,ctor,i));reset(&f);f.lose=i;T(marvel_original_pool_manager_construct(&r,&f.ctor)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,ctor,i));}
 MarvelOriginalPoolManagerStaticOps o={&f,owns_static,own_cctor,logger,store_logger,read_singleton,receiver,owns_new,write_singleton,read_maxes};
 reset(&f);T(marvel_original_pool_manager_static_construct(R(0),R(1),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"gG"));
 reset(&f);T(marvel_original_pool_manager_static_construct(R(0),R(3),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 MarvelOriginalRepresentativeRef out=R(20),null={0};const char*full="rNlAmBpCoDsEBW";
 reset(&f);f.swap_store=true;T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,R(2))&&same(f.published,R(12))&&!strcmp(f.log,full)&&f.reads==1&&f.writes==1);
 for(size_t i=1;i<=strlen(full);i++){reset(&f);f.fail=i;out=R(20);T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,R(20))&&f.n==i);reset(&f);f.lose=i;T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,R(20))&&f.n==i);}
 reset(&f);f.sequence[0]=R(11);f.sequence[1]=R(12);T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,R(12))&&!strcmp(f.log,"rr")&&!f.writes);
 reset(&f);f.sequence[0]=R(11);T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,null)&&!strcmp(f.log,"rr"));
 reset(&f);f.ctor.ctx=NULL;T(marvel_original_pool_manager_get_singleton(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"rN"));
 bool b=true;reset(&f);f.sequence[0]=R(11);T(marvel_original_pool_manager_get_preloading_started(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"rr"));
 reset(&f);f.sequence[0]=R(11);f.sequence[1]=R(12);f.sequence[2]=R(12);f.sequence[3]=R(13);T(marvel_original_pool_manager_get_preloading_started(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"rrrrP"));
 reset(&f);f.null_maxes=true;f.sequence[0]=R(11);f.sequence[1]=R(12);f.sequence[2]=R(12);f.sequence[3]=R(13);T(marvel_original_pool_manager_get_preloading_started(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"rrrrP"));
 reset(&f);f.sequence[0]=R(11);f.sequence[1]=R(12);f.sequence[2]=R(12);b=true;T(marvel_original_pool_manager_get_preloading_started(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&!strcmp(f.log,"rrrr"));
 reset(&f);MarvelOriginalPoolManagerInitOps i={&f,owns_init};T(marvel_original_pool_manager_init(R(2),R(3),&i)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.n);T(marvel_original_pool_manager_init(R(2),R(1),&i)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original shared pool manager constructor/singleton checks\n",checks);
}
