/* Strict original AttackList source data / callback-order host test.
 * Pool callbacks below are explicit host fixture adapters, NOT genuine
 * native global physical pool/worker readiness. No combat execution. */
#include "marvel_native_attack_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct TestCtx { MarvelCookedBytes attacks,settings; MarvelNativeAttackOwner *owner;
 unsigned adds,seen; bool worker; } TestCtx;
static MarvelCookedBytes readf(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);assert(n>0);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool source(void*u,MarvelCookedBytes a,MarvelCookedBytes g,uint64_t gen){TestCtx*t=u;return gen==1&&a.data==t->attacks.data&&a.size==t->attacks.size&&g.data==t->settings.data&&g.size==t->settings.size;}
static unsigned key(MarvelCookedBytes k){if(marvel_cooked_string_equals(k,"FX\\SlowFX"))return 1;if(marvel_cooked_string_equals(k,"FX\\Webbed"))return 2;if(marvel_cooked_string_equals(k,"FX\\CosmicHold"))return 4;return 0;}
static bool add(void*u,MarvelCookedBytes k,int32_t n,bool persistent){TestCtx*t=u;unsigned b=key(k);if(!b||n!=16||!persistent)return false;t->adds++;t->seen|=b;return true;}
static bool owns(void*u,MarvelCookedBytes k,int32_t n,bool persistent){TestCtx*t=u;unsigned b=key(k);return b&&(t->seen&b)&&n==16&&persistent;}
static bool reached(void*u,const MarvelNativeAttackOwner*o,bool force){TestCtx*t=u;return t->worker&&o==t->owner&&!force;}
int main(int argc,char**argv){assert(argc==3);TestCtx t={.attacks=readf(argv[1]),.settings=readf(argv[2])};
 MarvelNativeAttackOwner o={0};t.owner=&o;assert(marvel_native_attack_owner_prepare(&o,t.attacks,t.settings));
 MarvelNativeAttackOwnerOps ops={&t,source,add,owns};MarvelOriginalAttackSetupOps setup={&t,reached};
 const MarvelOriginalAttackSetupReceipt*r=NULL;
 assert(!marvel_native_attack_owner_setup(&o,&setup,false,&r));
 assert(marvel_native_attack_owner_publish_source(&o,&ops,1));
 assert(!marvel_native_attack_owner_setup(&o,&setup,false,&r));t.worker=true;
 assert(!marvel_native_attack_owner_still_live(&o));
 assert(marvel_native_attack_owner_setup(&o,&setup,false,&r)&&r&&marvel_native_attack_owner_setup_live(&o,r));
 assert(r->row_visits==576&&r->melee_rows==450&&r->nonempty_rows==106&&r->step_visits==156&&r->resolved==156&&r->pool_visits==21&&t.adds==21);
 assert(!marvel_native_attack_owner_still_live(&o)&&!o.init_started);
 assert(marvel_native_attack_owner_init(&o,&ops,1)&&o.load_init_pool_visits==43&&t.adds==64);
 assert(marvel_native_attack_owner_setup(&o,&setup,false,&r)&&t.adds==64&&marvel_native_attack_owner_setup_live(&o,r));
 assert(!marvel_native_attack_owner_setup(&o,&setup,true,&r));
 o.setup_steps[0].found_ordinal=SIZE_MAX;assert(!marvel_native_attack_owner_setup_live(&o,r));
 puts("Actual typed original source: 576 Setup rows, 450 melee-derived, 106 nonempty lists, 156 typed child target Init, original 21 AddPool calls before independent Load.Init43. Host fixture callbacks only; no actual physical pool/worker readiness.");
 marvel_native_attack_owner_release(&o);free((void*)t.attacks.data);free((void*)t.settings.data);return 0;}
