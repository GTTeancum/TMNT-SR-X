#include "marvel_original_character_combat_service_setup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateTaker{int token;};struct MarvelOriginalFreezable{int token;};
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelDamageTakerSetupCall D;typedef MarvelFreezableSetupCall Z;typedef MarvelCombatServiceCall V;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{struct MarvelDamageStateTaker d,other_d;struct MarvelOriginalFreezable z;bool ready,null_taker,null_freeze,null_push,bad_taker,bad_push;char fail,trace[64];unsigned n;R body,taker_owner,freeze_owner,freeze_body,push_owner,shake_owner;float factor,stored_factor;}F;
static bool st(F*f,char k){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=k;return f->fail!=k;}
static bool phase(void*c,const A*a,unsigned entry,unsigned exit){F*f=c;return f->ready&&a->object==1&&a->source_visit==10&&entry==0x2e4&&exit==0x314&&st(f,'Q');}
static bool taker(void*c,const A*a,MarvelDamageStateTaker**r){F*f=c;(void)a;*r=f->null_taker?0:&f->d;return st(f,'D');}
static bool taker_visit(void*c,const A*a,MarvelDamageStateTaker*r,D*v){F*f=c;(void)a;*v=(D){f->bad_taker?&f->other_d:r,11};return st(f,'d');}
static bool taker_own(void*c,const D*a){F*f=c;return a->taker==&f->d&&a->source_visit==11&&st(f,'T');}
static bool taker_owner(void*c,const D*a,R r){F*f=c;(void)a;if(!st(f,'t'))return false;f->taker_owner=r;return true;}
static bool freeze(void*c,const A*a,MarvelOriginalFreezable**r){F*f=c;(void)a;*r=f->null_freeze?0:&f->z;return st(f,'F');}
static bool body(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->body;return st(f,'B');}
static bool freeze_visit(void*c,const A*a,MarvelOriginalFreezable*r,Z*v){F*f=c;(void)a;*v=(Z){r,12};return st(f,'f');}
static bool freeze_own(void*c,const Z*a){F*f=c;return a->freezable==&f->z&&a->source_visit==12&&st(f,'Z');}
static bool freeze_owner(void*c,const Z*a,R r){F*f=c;(void)a;if(!st(f,'z'))return false;f->freeze_owner=r;return true;}
static bool freeze_body(void*c,const Z*a,R r){F*f=c;(void)a;if(!st(f,'b'))return false;f->freeze_body=r;return true;}
static bool push_visit(void*c,const A*a,A*v){F*f=c;*v=(A){a->object,f->bad_push?a->source_visit:13};return st(f,'P');}
static bool push_own(void*c,const A*a){F*f=c;return a->object==1&&a->source_visit==13&&st(f,'U');}
static bool push_field(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->null_push?0:21;return st(f,'p');}
static bool factor(void*c,const A*a,float*r){F*f=c;(void)a;*r=f->factor;return st(f,'x');}
static bool shake_field(void*c,const A*a,R*r){F*f=c;(void)a;*r=22;return st(f,'H');}
static bool service_visit(void*c,const A*a,R r,MarvelCombatServiceMethod m,V*v){F*f=c;(void)a;*v=(V){r,m==MARVEL_PUSHBACK_SETUP?14u:15u};return st(f,m==MARVEL_PUSHBACK_SETUP?'v':'w');}
static bool service_own(void*c,const V*a,MarvelCombatServiceMethod m){F*f=c;return (m==MARVEL_PUSHBACK_SETUP?a->service==21&&a->source_visit==14:a->service==22&&a->source_visit==15)&&st(f,m==MARVEL_PUSHBACK_SETUP?'V':'W');}
static bool service_owner(void*c,const V*a,MarvelCombatServiceMethod m,R r){F*f=c;(void)a;if(!st(f,m==MARVEL_PUSHBACK_SETUP?'o':'h'))return false;if(m==MARVEL_PUSHBACK_SETUP)f->push_owner=r;else f->shake_owner=r;return true;}
static bool store_factor(void*c,const V*a,float v){F*f=c;(void)a;if(!st(f,'s'))return false;f->stored_factor=v;return true;}
static const MarvelCombatServiceSetupOps service={taker_own,taker_owner,freeze_own,freeze_owner,freeze_body,service_own,service_owner,store_factor};
static F fresh(void){F f={0};f.ready=true;f.factor=0.75f;f.body=31;return f;}
static MarvelComponentStatus run(F*f){MarvelOriginalActor2dLifecycleOps actor={.ctx=f,.body_component=body};MarvelCharacterCombatServiceSetupOps o={&service,&actor,phase,taker,taker_visit,freeze,freeze_visit,push_visit,push_own,push_field,factor,shake_field,service_visit};const A a={1,10};return marvel_original_character_combat_service_setup(&o,f,&a);}
#define FULL "QDdTtFBfZzbPUpxvVosHwWh"
#define CK(w,t) do{MarvelComponentStatus r=run(&f);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(DONE,FULL);assert(f.taker_owner==1&&f.freeze_owner==1&&f.freeze_body==31&&f.push_owner==1&&f.shake_owner==1&&f.stored_factor==0.75f);
 f=fresh();f.body=0;CK(DONE,FULL);assert(!f.freeze_body);
 f=fresh();f.factor=-2.0f;CK(DONE,FULL);assert(f.stored_factor==-2.0f);
 f=fresh();f.ready=false;CK(NS,"");
 f=fresh();f.null_taker=true;CK(INC,"QD");
 f=fresh();f.bad_taker=true;CK(INC,"QDd");
 f=fresh();f.null_freeze=true;CK(INC,"QDdTtFB");
 f=fresh();f.fail='b';CK(INC,"QDdTtFBfZzb");assert(f.freeze_owner==1&&!f.freeze_body);
 f=fresh();f.bad_push=true;CK(INC,"QDdTtFBfZzbP");
 f=fresh();f.null_push=true;CK(INC,"QDdTtFBfZzbPUpx");
 f=fresh();f.fail='s';CK(INC,"QDdTtFBfZzbPUpxvVos");assert(f.push_owner==1&&!f.shake_owner);
 {f=fresh();D d={&f.d,11};Z z={&f.z,12};assert(marvel_original_damage_taker_setup(&service,&f,&d,0)==DONE&&marvel_original_freezable_setup(&service,&f,&z,0,0)==DONE&&!f.taker_owner&&!f.freeze_owner&&!f.freeze_body&&!strcmp(f.trace,"TtZzb"));++count;}
 printf("PASS %u original Character combat service setup checks\n",count);return 0;}
