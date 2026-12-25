/* Strict original AttackList source data / callback-order host test.
 * Pool callbacks below are explicit host fixture adapters, NOT genuine
 * native global physical pool/worker readiness. No combat execution. */
#include "marvel_native_attack_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sched.h>
typedef struct TestCtx { MarvelCookedBytes attacks,settings; MarvelNativeAttackOwner *owner;
 unsigned adds,seen; bool worker; pthread_mutex_t pools; } TestCtx;
static MarvelCookedBytes readf(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);assert(n>0);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool source(void*u,MarvelCookedBytes a,MarvelCookedBytes g,uint64_t gen){TestCtx*t=u;return gen==1&&a.data==t->attacks.data&&a.size==t->attacks.size&&g.data==t->settings.data&&g.size==t->settings.size;}
static unsigned key(MarvelCookedBytes k){if(marvel_cooked_string_equals(k,"FX\\SlowFX"))return 1;if(marvel_cooked_string_equals(k,"FX\\Webbed"))return 2;if(marvel_cooked_string_equals(k,"FX\\CosmicHold"))return 4;return 0;}
static bool add(void*u,MarvelCookedBytes k,int32_t n,bool persistent){TestCtx*t=u;unsigned b=key(k);if(!b||n!=16||!persistent)return false;assert(!pthread_mutex_lock(&t->pools));t->adds++;t->seen|=b;assert(!pthread_mutex_unlock(&t->pools));sched_yield();return true;}
static bool owns(void*u,MarvelCookedBytes k,int32_t n,bool persistent){TestCtx*t=u;unsigned b=key(k);assert(!pthread_mutex_lock(&t->pools));bool ok=b&&(t->seen&b)&&n==16&&persistent;assert(!pthread_mutex_unlock(&t->pools));return ok;}
static bool reached(void*u,const MarvelNativeAttackOwner*o,bool force){TestCtx*t=u;return t->worker&&o==t->owner&&!force;}
static bool reached_name(void*u,const MarvelNativeAttackOwner*o,MarvelCookedBytes n){TestCtx*t=u;return t->worker&&o==t->owner&&marvel_cooked_string_equals(n,"PlayerGrabDetection");}
typedef struct Concurrent {
 MarvelNativeAttackOwner *owner;
 const MarvelNativeAttackOwnerOps *ops;
 const MarvelOriginalAttackSetupOps *setup;
 const MarvelOriginalAttackSetupReceipt *receipt;
 pthread_mutex_t start_lock;
 pthread_cond_t start_cond;
 unsigned entrants;
 bool init_ok,setup_ok;
} Concurrent;
static void both(Concurrent*c){
 assert(!pthread_mutex_lock(&c->start_lock));c->entrants++;
 if(c->entrants==2)assert(!pthread_cond_broadcast(&c->start_cond));
 else while(c->entrants<2)assert(!pthread_cond_wait(&c->start_cond,&c->start_lock));
 assert(!pthread_mutex_unlock(&c->start_lock));
}
static void*worker_setup(void*u){Concurrent*c=u;both(c);c->setup_ok=marvel_native_attack_owner_setup(c->owner,c->setup,false,&c->receipt);return NULL;}
static void*loader_init(void*u){Concurrent*c=u;both(c);c->init_ok=marvel_native_attack_owner_init(c->owner,c->ops,1);return NULL;}
int main(int argc,char**argv){assert(argc==3);TestCtx t={.attacks=readf(argv[1]),.settings=readf(argv[2])};
 assert(!pthread_mutex_init(&t.pools,NULL));MarvelNativeAttackOwner o={0};t.owner=&o;assert(marvel_native_attack_owner_prepare(&o,t.attacks,t.settings));
 MarvelNativeAttackOwnerOps ops={&t,source,add,owns};MarvelOriginalAttackSetupOps setup={&t,reached};
 const MarvelOriginalAttackSetupReceipt*r=NULL;
 assert(!marvel_native_attack_owner_setup(&o,&setup,false,&r));
 assert(marvel_native_attack_owner_publish_source(&o,&ops,1));
 assert(!marvel_native_attack_owner_setup(&o,&setup,false,&r));t.worker=true;
 assert(!marvel_native_attack_owner_still_live(&o));
 const char*name="PlayerGrabDetection";MarvelCookedBytes k={(const uint8_t*)name,strlen(name)};
 size_t ord=SIZE_MAX;const AttackStats*row=NULL;MarvelOriginalAttackGetterOps getter={.ctx=&t,.owns_reached_name=reached_name};
 assert(!marvel_native_attack_owner_peek_named(&o,k,&ord,&row));
 assert(marvel_native_attack_owner_published_live(&o)&&marvel_native_attack_owner_peek_named_published(&o,k,&ord,&row)&&row);
 const AttackStats*want=row;size_t wantord=ord;
 t.worker=false;assert(!marvel_native_attack_owner_read_named_reached(&o,k,&getter,&ord,&row)&&row==want&&ord==wantord);
 t.worker=true;assert(marvel_native_attack_owner_read_named_reached(&o,k,&getter,&ord,&row)&&row==want&&ord==wantord);
 unsigned reached_adds=t.adds;
 assert(marvel_native_attack_owner_setup(&o,&setup,false,&r)&&r&&marvel_native_attack_owner_setup_live(&o,r));
 assert(r->row_visits==576&&r->melee_rows==450&&r->nonempty_rows==106&&r->step_visits==156&&r->resolved==156&&r->pool_visits==21&&t.adds==21+reached_adds);
 assert(!marvel_native_attack_owner_still_live(&o)&&!o.init_started);
 assert(marvel_native_attack_owner_init(&o,&ops,1)&&o.load_init_pool_visits==43&&t.adds==64+reached_adds);
 assert(marvel_native_attack_owner_setup(&o,&setup,false,&r)&&t.adds==64+reached_adds&&marvel_native_attack_owner_setup_live(&o,r));
 assert(!marvel_native_attack_owner_setup(&o,&setup,true,&r));
 o.setup_steps[0].found_ordinal=SIZE_MAX;assert(!marvel_native_attack_owner_setup_live(&o,r));
 puts("Actual typed original source: 576 Setup rows, 450 melee-derived, 106 nonempty lists, 156 typed child target Init, original 21 AddPool calls before independent Load.Init43. Host fixture callbacks only; no actual physical pool/worker readiness.");
 marvel_native_attack_owner_release(&o);
 /* Re-run exact actual source rows concurrently under an explicit host
  * mutex fixture. This is independent host concurrency, not native SDL. */
 t.adds=0;t.seen=0;t.worker=true;
 assert(marvel_native_attack_owner_prepare(&o,t.attacks,t.settings));
 assert(marvel_native_attack_owner_publish_source(&o,&ops,1));
 Concurrent q={.owner=&o,.ops=&ops,.setup=&setup};
 assert(!pthread_mutex_init(&q.start_lock,NULL)&&!pthread_cond_init(&q.start_cond,NULL));
 pthread_t a,b;assert(!pthread_create(&a,NULL,worker_setup,&q)&&!pthread_create(&b,NULL,loader_init,&q));
 assert(!pthread_join(a,NULL)&&!pthread_join(b,NULL));
 assert(q.init_ok&&q.setup_ok&&q.receipt&&q.receipt->pool_visits==21&&o.load_init_pool_visits==43&&t.adds==64);
 assert(marvel_native_attack_owner_still_live(&o)&&marvel_native_attack_owner_setup_live(&o,q.receipt));
 puts("Concurrent host fixture explicit source publication and two real host threads: Init43 and Setup21 independent; all source cache row/physical-fixture registrations verified after join.");
 assert(!pthread_cond_destroy(&q.start_cond)&&!pthread_mutex_destroy(&q.start_lock)&&!pthread_mutex_destroy(&t.pools));
 marvel_native_attack_owner_release(&o);free((void*)t.attacks.data);free((void*)t.settings.data);return 0;}
