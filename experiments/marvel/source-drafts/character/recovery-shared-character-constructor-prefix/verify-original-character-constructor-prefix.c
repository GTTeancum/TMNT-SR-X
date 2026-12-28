#include "marvel_original_character_constructor_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateTaker{int token;};struct MarvelDamageStateHealthStat{int token;};struct MarvelOriginalFreezable{int token;};
typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalAnimatorRef R;typedef MarvelDamageTakerSetupCall D;typedef MarvelFreezableSetupCall Fz;typedef MarvelHealthStatCtorCall H;typedef MarvelCombatServiceCall S;typedef MarvelOriginalShadowCall Sh;typedef MarvelOriginalAnimationIDCall ID;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
static const unsigned fields[]={0xb62,0xb64,0xb75,0xb76,0xb77,0xb78,0xb7b,0xb97,0xb98,0xb99,0xb9a,0xba3,0xba4};
typedef struct F{char trace[192];unsigned n,nrefs,nvisits,stores,arrays,ids,id_ctors,id_step,taker_flags,push_vectors,push_bools,bool_stores,collection_count;bool ready,bad_health,duplicate_array,bad_id_visit,bad_shadow_owner,fail_shadow_object;struct MarvelDamageStateTaker taker;struct MarvelDamageStateHealthStat health;struct MarvelOriginalFreezable freeze;R first_array,pending;uint64_t current_id_visit;R current_id;bool taker_stored,freeze_stored,health_stored,shadow_id_stored;}F;
static bool st(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return true;}
static F fresh(void){F f={0};f.ready=true;return f;}
static R ref(F*f){f->pending=20+ ++f->nrefs;return f->pending;}
static uint64_t visit(F*f){return 100+ ++f->nvisits;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return a->object==1&&a->source_visit==10&&first==0&&last==0xd7&&f->ready&&st(f,'Q');}
static bool reserve_taker(void*c,const A*a,D*v){F*f=c;(void)a;*v=(D){&f->taker,visit(f)};return st(f,'D');}
static bool taker_own(void*c,const D*a){F*f=c;return a->taker==&f->taker&&st(f,'d');}
static bool health_reserve(void*c,const D*a,H*v){F*f=c;*v=(H){&f->health,f->bad_health?a->source_visit:501};return st(f,'H');}
static bool health_own(void*c,const H*a){F*f=c;return a->health==&f->health&&a->source_visit==501&&st(f,'h');}
static bool hp(void*c,const H*a,int32_t n){F*f=c;(void)a;return n==1&&st(f,'p');}
static bool max_hp(void*c,const H*a,int32_t n){F*f=c;(void)a;return n==1&&st(f,'m');}
static bool health_object(void*c,const H*a){F*f=c;(void)a;return st(f,'O');}
static bool health_store(void*c,const D*a,MarvelDamageStateHealthStat*r){F*f=c;(void)a;assert(r==&f->health);f->health_stored=true;return st(f,'s');}
static bool taker_bool(void*c,const D*a,unsigned field,bool b){F*f=c;(void)a;assert(field==0x2b56+f->taker_flags&&b);++f->taker_flags;return st(f,'b');}
static bool taker_object(void*c,const D*a){F*f=c;(void)a;return st(f,'o');}
static bool taker_store(void*c,const A*a,MarvelDamageStateTaker*r){F*f=c;(void)a;assert(r==&f->taker&&f->health_stored&&f->taker_flags==3);f->taker_stored=true;return st(f,'T');}
static bool reserve_freeze(void*c,const A*a,Fz*v){F*f=c;(void)a;*v=(Fz){&f->freeze,visit(f)};return st(f,'F');}
static bool freeze_own(void*c,const Fz*a){F*f=c;return a->freezable==&f->freeze&&st(f,'f');}
static bool freeze_object(void*c,const Fz*a){F*f=c;(void)a;return st(f,'O');}
static bool freeze_store(void*c,const A*a,MarvelOriginalFreezable*r){F*f=c;(void)a;assert(r==&f->freeze);f->freeze_stored=true;return st(f,'e');}
static bool reserve_service(void*c,const A*a,MarvelCombatServiceCtorMethod m,S*v){F*f=c;(void)a;*v=(S){ref(f),visit(f)};return st(f,m==MARVEL_PUSHBACK_CTOR?'P':'S');}
static bool service_own(void*c,const S*a,MarvelCombatServiceCtorMethod m){F*f=c;assert(a->service==f->pending);return st(f,m==MARVEL_PUSHBACK_CTOR?'p':'s');}
static bool push_zero(void*c,const S*a,unsigned field){F*f=c;(void)a;static const unsigned expect[]={0x2b6d,0x2b6e,0x2b71};assert(f->push_vectors<3&&field==expect[f->push_vectors++]);return st(f,'z');}
static bool push_factor(void*c,const S*a,float value){F*f=c;(void)a;return value==1.0f&&st(f,'f');}
static bool service_object(void*c,const S*a,MarvelCombatServiceCtorMethod m){F*f=c;(void)a;(void)m;return st(f,'O');}
static bool push_bool(void*c,const S*a,unsigned m,bool b){F*f=c;(void)a;assert(m==20215+2*f->push_bools&&b);++f->push_bools;return st(f,'b');}
static bool store_ref(void*c,const A*a,MarvelCharacterCtorField field,R r){F*f=c;(void)a;assert(f->stores<sizeof(fields)/sizeof(fields[0])&&field==fields[f->stores]&&r==f->pending);++f->stores;return st(f,'R');}
static bool new_array(void*c,const A*a,MarvelCharacterCtorField field,int32_t n,R*r){F*f=c;(void)a;assert(n==2&&field==0xb75+f->arrays);++f->arrays;*r=ref(f);if(f->arrays==1)f->first_array=*r;if(f->arrays==2&&f->duplicate_array)*r=f->first_array;return st(f,'A');}
static bool empty(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->pending=900;return st(f,'L');}
static bool store_bool(void*c,const A*a,MarvelCharacterCtorField field,bool b){F*f=c;(void)a;static const unsigned expected[]={0xb7e,0xb85,0xb95,0xba1};assert(f->bool_stores<4&&field==expected[f->bool_stores++]&&b);return st(f,'X');}
static bool store_int(void*c,const A*a,MarvelCharacterCtorField field,int32_t n){F*f=c;(void)a;return field==0xb87&&n==1&&st(f,'I');}
static bool store_zero(void*c,const A*a,MarvelCharacterCtorField field){F*f=c;(void)a;return field==0xb8c&&st(f,'V');}
static bool reserve_id(void*c,const A*a,MarvelCharacterCtorField field,ID*v){F*f=c;assert(field==0xb97+f->ids);++f->ids;*v=(ID){ref(f),f->bad_id_visit?a->source_visit:visit(f)};f->current_id=v->id;f->current_id_visit=v->source_visit;f->id_step=0;return st(f,'N');}
static bool id_own(void*c,const ID*a,unsigned m){F*f=c;bool named=a->id==1000;unsigned expected=f->id_step==0?(named?17050u:17049u):f->id_step==1?(named?16778u:16777u):(named?9157u:9156u);assert(a->id==f->current_id&&a->source_visit==f->current_id_visit&&m==expected&&f->id_step<3);if(f->id_step++==0){++f->id_ctors;return st(f,'i');}return true;}
static bool id_index(void*c,const ID*a,int32_t v){F*f=c;return a->id==f->current_id&&v==-1&&st(f,'k');}
static bool id_base(void*c,const ID*a,bool with_value,R r){F*f=c;assert(a->id==f->current_id&&f->id_step==3);return (with_value?r==901:r==0)&&st(f,with_value?'c':'b');}
static bool reserve_shadow(void*c,const A*a,Sh*v){F*f=c;(void)a;*v=(Sh){ref(f),visit(f)};return st(f,'W');}
static bool shadow_own(void*c,const Sh*a){F*f=c;return a->shadow==f->pending&&st(f,'w');}
static bool shadow_zero(void*c,const Sh*a){F*f=c;(void)a;return st(f,'z');}
static bool shadow_visible(void*c,const Sh*a,bool b){F*f=c;(void)a;return b&&st(f,'v');}
static bool medium(void*c,const Sh*a,R*r){F*f=c;(void)a;*r=901;return st(f,'L');}
static bool blob_reserve(void*c,const Sh*a,ID*v){F*f=c;(void)a;*v=(ID){1000,502};f->current_id=v->id;f->current_id_visit=v->source_visit;f->id_step=0;return st(f,'n');}
static bool blob_store(void*c,const Sh*a,R r){F*f=c;(void)a;assert(r==1000);f->shadow_id_stored=true;return st(f,'B');}
static bool shadow_object(void*c,const Sh*a){F*f=c;(void)a;return st(f,'O')&&!f->fail_shadow_object;}
static bool collection(void*c,const A*a,MarvelCharacterCtorField field,R*r){F*f=c;(void)a;assert(field==0xba3+f->collection_count++);*r=ref(f);return st(f,'C');}
static MarvelComponentStatus run(F*f){MarvelOriginalAnimationIDOps id_fields={.ctx=f,.store_anim_index=id_index};MarvelOriginalAnimationIDConstructorOps id={f,&id_fields,id_own,id_base},other=id;
 MarvelCharacterChildCtorOps child={health_own,hp,max_hp,health_object,taker_own,health_reserve,health_store,taker_bool,taker_object,freeze_own,freeze_object,service_own,push_zero,push_factor,service_object,push_bool};
 MarvelShadowCtorOps shadow={f->bad_shadow_owner?&other:&id,shadow_own,shadow_zero,shadow_visible,medium,blob_reserve,blob_store,shadow_object};
 MarvelCharacterConstructorPrefixOps o={&child,&id,&shadow,phase,reserve_taker,taker_store,reserve_freeze,freeze_store,reserve_service,store_ref,new_array,empty,store_bool,store_int,store_zero,reserve_id,reserve_shadow,collection};const A a={1,10};return marvel_original_character_constructor_prefix(&o,f,&a);}
#define CK(x) do{assert(x);++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(run(&f)==DONE&&f.stores==13&&f.nrefs==12&&f.nvisits==8&&f.taker_stored&&f.freeze_stored&&f.push_vectors==3&&f.push_bools==2&&f.arrays==4&&f.ids==3&&f.id_ctors==4&&f.shadow_id_stored&&f.bool_stores==4&&f.collection_count==2);
 CK(!strcmp(f.trace,"QDdHhpmOsbbboTPpzzzfObbRFfOeSsORARARARARLRXXIVXNikbRNikbRNikbRWwzvLnikcBORXCRCR"));
 f=fresh();f.ready=false;CK(run(&f)==NS&&!f.n);
 f=fresh();f.bad_health=true;CK(run(&f)==INC&&!f.health_stored&&!f.taker_stored&&!strcmp(f.trace,"QDdH"));
 f=fresh();f.duplicate_array=true;CK(run(&f)==INC&&f.arrays==2&&f.stores==3&&!f.ids);
 f=fresh();f.bad_id_visit=true;CK(run(&f)==INC&&f.ids==1&&!f.id_ctors&&f.stores==7);
 f=fresh();f.bad_shadow_owner=true;CK(run(&f)==INC&&f.ids==3&&f.id_ctors==3&&!f.shadow_id_stored&&f.stores==10);
 f=fresh();f.fail_shadow_object=true;CK(run(&f)==INC&&f.shadow_id_stored&&f.stores==10&&!f.collection_count);
 CK(f.taker_stored&&f.freeze_stored&&f.health_stored);
 f=fresh();CK(run(&f)==DONE&&f.taker_flags==3&&f.health_stored);
 printf("PASS %u original Character ctor prefix checks\n",count);return 0;}
