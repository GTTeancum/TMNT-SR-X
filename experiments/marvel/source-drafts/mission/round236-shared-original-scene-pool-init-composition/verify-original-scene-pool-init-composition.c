#include "marvel_original_scene_init_before_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[30];
static MarvelOriginalRepresentativeRef R(int n){return(MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{
 char log[48];size_t n,fail,lose;bool own,deny_lane,deny_call,deny_literal,existing,null_second,bad_occ;
 unsigned reads,fields,call_checks,legacy_calls;MarvelOriginalRepresentativeRef expected_manager;
 MarvelOriginalPoolManagerCtorOps ctor;MarvelOriginalPoolManagerStaticOps stat;MarvelOriginalPoolManagerInitOps init;
}F;
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool owns_scene(void*p,const MarvelOriginalSceneInitPrefixRef*r){return ((F*)p)->own&&eq(r->scene,R(0))&&eq(r->actual_init_occurrence,R(1));}
static bool owns_lane(void*p,const MarvelOriginalSceneInitPrefixRef*r){return owns_scene(p,r)&&!((F*)p)->deny_lane;}
static bool owns_static(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(2));}
static bool get_static(void*p,const MarvelOriginalSceneInitPrefixRef*r,MarvelOriginalRepresentativeRef*out,const MarvelOriginalPoolManagerStaticOps**ops){F*f=p;assert(owns_scene(p,r));*out=R(2);*ops=&f->stat;return step(f,'S');}
static bool owns_ctor(void*p,const MarvelOriginalPoolManagerCtorRef*r){return ((F*)p)->own&&eq(r->manager,R(3))&&eq(r->occurrence,R(4));}
static bool read_singleton(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(2)));unsigned read=f->reads++;*out=!f->existing?(MarvelOriginalRepresentativeRef){0}:read==0?R(5):f->null_second?(MarvelOriginalRepresentativeRef){0}:R(6);return step(f,'r');}
static bool new_manager(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalPoolManagerCtorRef*out,const MarvelOriginalPoolManagerCtorOps**ops){F*f=p;assert(eq(r,R(2)));*out=(MarvelOriginalPoolManagerCtorRef){R(3),R(4)};*ops=&f->ctor;return step(f,'N');}
static bool own_new(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalPoolManagerCtorRef*child){return owns_static(p,r)&&owns_ctor(p,child);}
#define NEW(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(num);return step(p,code);}
NEW(lock,'l',10) NEW(maxes,'m',11) NEW(pools,'p',12) NEW(owned,'o',13) NEW(stack,'s',14)
static bool store(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalPoolManagerCtorField k,MarvelOriginalRepresentativeRef v){F*f=p;assert(eq(r,R(3))&&(unsigned)k==f->fields&&eq(v,R(10+k)));++f->fields;return step(f,(char)('A'+k));}
static bool base(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(3)));return step(p,'B');}
static bool write_singleton(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(2))&&eq(v,R(3)));return step(p,'W');}
static bool bind_init(void*p,const MarvelOriginalSceneInitPrefixRef*r,MarvelOriginalRepresentativeRef manager,MarvelOriginalRepresentativeRef*out,const MarvelOriginalPoolManagerInitOps**ops){F*f=p;assert(owns_scene(p,r)&&eq(manager,f->expected_manager));*out=f->bad_occ?r->actual_init_occurrence:R(7);*ops=&f->init;return step(f,'I');}
static bool actual_call(void*p,const MarvelOriginalSceneInitPrefixRef*r,MarvelOriginalRepresentativeRef manager,MarvelOriginalRepresentativeRef occurrence){F*f=p;++f->call_checks;return owns_scene(p,r)&&!f->deny_call&&eq(manager,f->expected_manager)&&eq(occurrence,R(7));}
static bool literal_init(void*p,MarvelOriginalRepresentativeRef manager,MarvelOriginalRepresentativeRef occurrence){F*f=p;return f->own&&!f->deny_literal&&eq(manager,f->expected_manager)&&eq(occurrence,R(7));}
static bool legacy(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;++f->legacy_calls;*out=R(6);return step(f,'L');}
static bool denied_resource(void*p,const MarvelOriginalSceneInitPrefixRef*r,const MarvelOriginalSceneInitViewReceipt*s){(void)p;(void)r;(void)s;return false;}
static void reset(F*f){
 memset(f,0,sizeof*f);f->own=true;f->existing=true;f->expected_manager=R(6);
 f->ctor=(MarvelOriginalPoolManagerCtorOps){f,owns_ctor,lock,maxes,pools,owned,stack,store,base};
 f->stat=(MarvelOriginalPoolManagerStaticOps){.ctx=f,.owns_static=owns_static,.read_singleton=read_singleton,.new_manager_receiver=new_manager,.owns_new_receiver=own_new,.write_singleton=write_singleton};
 f->init=(MarvelOriginalPoolManagerInitOps){f,literal_init};
}
int main(void){
 F f;reset(&f);MarvelOriginalSceneInitPrefixRef r={R(0),R(1)};
 MarvelOriginalScenePoolInitBinding b={&f,owns_lane,get_static,bind_init,actual_call};
 MarvelOriginalSceneInitBeforeResetOps o={.ctx=&f,.owns_init_occurrence=owns_scene,.owns_actual_view_completion=denied_resource,.get_game_object_pool_manager=legacy,.pool_init_binding=&b};
 T(msibr_pool_init(&r,&o)&&!strcmp(f.log,"SrrI")&&f.call_checks==2&&!f.legacy_calls);
 reset(&f);f.existing=false;f.expected_manager=R(3);const char*trace="SrNlAmBpCoDsEBWI";
 T(msibr_pool_init(&r,&o)&&!strcmp(f.log,trace)&&f.fields==5&&f.call_checks==2&&!f.legacy_calls);
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.existing=false;f.expected_manager=R(3);f.fail=i;T(!msibr_pool_init(&r,&o)&&f.n==i&&!f.legacy_calls);reset(&f);f.existing=false;f.expected_manager=R(3);f.lose=i;T(!msibr_pool_init(&r,&o)&&f.n==i&&!f.legacy_calls);}
 reset(&f);f.null_second=true;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"Srr")&&!f.call_checks);
 reset(&f);f.deny_lane=true;T(!msibr_pool_init(&r,&o)&&!f.n&&!f.legacy_calls);
 reset(&f);f.deny_call=true;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"SrrI")&&f.call_checks==1&&!f.legacy_calls);
 reset(&f);f.deny_literal=true;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"SrrI")&&f.call_checks==1);
 reset(&f);f.bad_occ=true;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"SrrI")&&!f.call_checks);
 reset(&f);f.init.ctx=NULL;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"SrrI")&&!f.call_checks);
 reset(&f);f.stat.ctx=NULL;T(!msibr_pool_init(&r,&o)&&!strcmp(f.log,"S")&&!f.legacy_calls);
 reset(&f);b.ctx=NULL;T(!msibr_pool_init(&r,&o)&&!f.n&&!f.legacy_calls);b.ctx=&f;
 reset(&f);o.pool_init_binding=NULL;T(msibr_pool_init(&r,&o)&&!strcmp(f.log,"L")&&f.legacy_calls==1);o.pool_init_binding=&b;
 /* Structural prior-resource tuple alone denied; full Scene.Init
  * continuation cannot reach pool provider or other source callback. */
 reset(&f);MarvelOriginalSceneInitViewReceipt v={r.scene,r.actual_init_occurrence,R(20),R(21),R(22),13169,0x55,0x128,true};
 T(marvel_original_scene_init_before_reset(&r,&o,&v)==MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_UNAVAILABLE&&!f.n&&!f.call_checks&&!f.legacy_calls);
 printf("PASS %u original Scene.Init direct pool prerequisite checks\n",checks);
}
