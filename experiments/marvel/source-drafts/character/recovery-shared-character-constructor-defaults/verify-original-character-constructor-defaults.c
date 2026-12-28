#include "marvel_original_character_constructor_defaults.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalAnimationIDCall ID;typedef MarvelOriginalAnimatorRef R;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
static const unsigned sequence[]={0xbb4,0xbb5,0xbbe,0xbbf,0xbc0,0xbc4,0xbc5,0xbc6,0xbc7,0xbc8,0xbc9,0xbcb,0xbcc,0xbce,0xbd1,0xbd3,0xbd4,0xbd5,0xbd6,0xbd7,0xbd8,0xbd9,0xbda,0xbdb,0xbdc,0xbdd,0xbde,0xbdf,0xbe0,0xbe1,0xbe2,0xbe3,0xbe4,0xbe5,0xbe6,0xbe7,0xbe8,0xbe9,0xbea};
typedef struct F{bool own,previous,bad_prior_id,duplicate_id,duplicate_visit,null_settings,fail_color;unsigned stores,reserves,ctors,id_step,named,defaults,literals,transparent,impulses;R pending,last_literal,id_ref;uint64_t id_visit;MarvelCharacterDefaultField id_field;MarvelOriginalRangeValue range;}F;
static F fresh(void){F f={0};f.own=f.previous=true;return f;}
static bool record(F*f,MarvelCharacterDefaultField field){assert(f->stores<sizeof(sequence)/sizeof(sequence[0])&&field==sequence[f->stores]);++f->stores;return true;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return a->object==1&&a->source_visit==10&&first==0xd7&&last==0x2cc&&f->own;}
static bool prior(void*c,const A*a){F*f=c;return a->object==1&&a->source_visit==10&&f->previous;}
static bool boolean(void*c,const A*a,MarvelCharacterDefaultField field,bool b){F*f=c;(void)a;return b&&record(f,field);}
static bool integer(void*c,const A*a,MarvelCharacterDefaultField field,int32_t x){F*f=c;(void)a;return field==0xbbf&&x==-1&&record(f,field);}
static bool single(void*c,const A*a,MarvelCharacterDefaultField field,float x){F*f=c;(void)a;return x==1.0f&&record(f,field);}
static bool vector2(void*c,const A*a,MarvelCharacterDefaultField field,float x,float y){F*f=c;(void)a;return field==0xbc4&&x==37.0f&&y==-0.1f&&record(f,field);}
static bool settings(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->null_settings?0:2;return true;}
static bool vulnerability(void*c,const A*a,R r,MarvelOriginalRangeValue*v){(void)c;(void)a;assert(r==2);*v=(MarvelOriginalRangeValue){9.0f,-3.0f};return true;}
static bool range_store(void*c,const A*a,MarvelCharacterDefaultField field,MarvelOriginalRangeValue v){F*f=c;(void)a;assert(v.min==9&&v.max==-3);f->range=v;return record(f,field);}
static bool impulse_store(void*c,const A*a,MarvelCharacterDefaultField field,MarvelOriginalAttackImpulse v){F*f=c;(void)a;static const float speed[]={100,100,250,200},decel[]={200,0,100,0};assert(f->impulses<4&&field==0xbc6+f->impulses&&v.speed==speed[f->impulses]&&v.deceleration==decel[f->impulses]);++f->impulses;return record(f,field);}
static bool literal(void*c,const A*a,MarvelCharacterDefaultLiteral l,R*r){F*f=c;(void)a;assert((unsigned)l<=MARVEL_CHAR_LITERAL_DOWN);*r=f->last_literal=f->pending=900+(unsigned)l;++f->literals;return true;}
static bool ref_store(void*c,const A*a,MarvelCharacterDefaultField field,R r){F*f=c;(void)a;assert(r==f->pending);return record(f,field);}
static bool transparent(void*c,const A*a,MarvelCharacterDefaultField field){F*f=c;(void)a;assert(field==0xbd3+f->transparent);++f->transparent;if(f->fail_color&&f->transparent==2)return false;return record(f,field);}
static bool reserve(void*c,const A*a,MarvelCharacterDefaultField field,ID*v){F*f=c;(void)a;assert(f->reserves<17&&field==sequence[f->stores]);++f->reserves;R r=f->duplicate_id&&f->reserves==2?101:100+f->reserves;uint64_t visit=f->duplicate_visit&&f->reserves==2?201:200+f->reserves;*v=(ID){r,visit};f->id_ref=f->pending=r;f->id_visit=visit;f->id_field=field;f->id_step=0;return true;}
static bool own_new(void*c,const A*a,MarvelCharacterDefaultField f,const ID*v){F*x=c;(void)a;return !x->bad_prior_id&&f==x->id_field&&v->id==x->id_ref&&v->source_visit==x->id_visit;}
static bool named_field(unsigned f){return f==0xbd6||f==0xbe1||f==0xbe2||(f>=0xbe5&&f<=0xbea);}
static bool id_own(void*c,const ID*a,unsigned m){F*f=c;bool named=named_field(f->id_field);unsigned expected=f->id_step==0?(named?17050u:17049u):f->id_step==1?(named?16778u:16777u):(named?9157u:9156u);assert(a->id==f->id_ref&&a->source_visit==f->id_visit&&m==expected&&f->id_step<3);if(f->id_step==0)++f->ctors;++f->id_step;return true;}
static bool index_store(void*c,const ID*a,int32_t v){F*f=c;return a->id==f->id_ref&&v==-1;}
static bool id_base(void*c,const ID*a,bool named,R r){F*f=c;assert(a->id==f->id_ref&&named==named_field(f->id_field)&&f->id_step==3);if(named){unsigned k=f->id_field;R expected=k==0xbd6?901:k==0xbe1||k==0xbe2?902:k==0xbe9||k==0xbea?904:900;assert(r==expected&&r==f->last_literal);++f->named;}else{assert(!r);++f->defaults;}return true;}
static MarvelComponentStatus run(F*f){MarvelOriginalAnimationIDOps fields={.ctx=f,.store_anim_index=index_store};MarvelOriginalAnimationIDConstructorOps id={f,&fields,id_own,id_base};MarvelCharacterConstructorDefaultsOps o={&id,phase,prior,boolean,integer,single,vector2,settings,vulnerability,range_store,impulse_store,literal,ref_store,transparent,reserve,own_new};const A a={1,10};return marvel_original_character_constructor_defaults(&o,f,&a);}
#define CK(p) do{assert(p);++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(run(&f)==DONE&&f.stores==39&&f.reserves==17&&f.ctors==17&&f.named==9&&f.defaults==8&&f.literals==12&&f.transparent==3&&f.impulses==4&&f.range.min==9&&f.range.max==-3);
 f=fresh();f.own=false;CK(run(&f)==NS&&!f.stores);
 f=fresh();f.previous=false;CK(run(&f)==NS&&!f.stores);
 f=fresh();f.null_settings=true;CK(run(&f)==INC&&f.stores==6&&!f.impulses&&!f.reserves);
 f=fresh();f.fail_color=true;CK(run(&f)==INC&&f.stores==16&&f.transparent==2&&!f.reserves);
 f=fresh();f.bad_prior_id=true;CK(run(&f)==INC&&f.stores==18&&f.reserves==1&&!f.ctors);
 f=fresh();f.duplicate_id=true;CK(run(&f)==INC&&f.stores==19&&f.reserves==2&&f.ctors==1);
 f=fresh();f.duplicate_visit=true;CK(run(&f)==INC&&f.stores==19&&f.reserves==2&&f.ctors==1);
 {MarvelOriginalAttackImpulse v;CK(marvel_original_impulse_value_ctor(-4,3,&v)&&v.speed==-4&&v.deceleration==3);}
 CK(!marvel_original_impulse_value_ctor(1,2,0));
 printf("PASS %u original Character prebase default checks\n",count);return 0;}
