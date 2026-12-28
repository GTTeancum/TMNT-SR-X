#include "marvel_original_character_ctor_dependencies.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateActor{int tag;};struct MarvelDamageStateTaker{int tag;};struct MarvelDamageStateHealthStat{int tag;};struct MarvelOriginalStatusList{int tag;};struct MarvelOriginalStatusOwner{int tag;};
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalGameObjectCall A;typedef MarvelStatusListCtorCall L;typedef MarvelOriginalActorCollisionRect Rect;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
typedef struct F{char trace[128];unsigned n,method,context_reads,body_reads;bool context_null,second_context_null,editor,body_present,body_late_null,bad_status_child,derived_called,invulnerable,blink;int32_t hp,min,max,derived_arg;struct MarvelDamageStateActor actor;struct MarvelDamageStateTaker taker;struct MarvelDamageStateHealthStat health;struct MarvelOriginalStatusList list;struct MarvelOriginalStatusOwner owner;MarvelOriginalStatusOwner*stored_owner;R rect_body;Rect box;}F;
static bool st(F*f,char k){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=k;return true;}
static F fresh(void){F f={0};f.method=20168;f.hp=5;f.max=9;f.invulnerable=f.blink=true;return f;}
static bool own_actor(void*c,MarvelDamageStateActor*a,unsigned m){F*f=c;return a==&f->actor&&m==5319&&st(f,'A');}
static bool own_taker(void*c,MarvelDamageStateTaker*t,unsigned m){F*f=c;return t==&f->taker&&(m==20132||m==20140||m==20142)&&st(f,m==20132?'T':'F');}
static bool own_health(void*c,const MarvelDamageStateHealthStat*h,unsigned m){F*f=c;return h==&f->health&&(m==20168||m==11226)&&st(f,m==20168?'B':'P');}
static bool taker_field(void*c,MarvelDamageStateActor*a,MarvelDamageStateFieldOwner owner,MarvelDamageStateTaker**r){F*f=c;assert(a==&f->actor&&owner==MARVEL_DAMAGE_FIELD_CHARACTER);*r=&f->taker;return st(f,'t');}
static bool health_field(void*c,MarvelDamageStateTaker*t,const MarvelDamageStateHealthStat**r){F*f=c;assert(t==&f->taker);*r=&f->health;return st(f,'h');}
static bool resolve(void*c,const MarvelDamageStateHealthStat*h,unsigned*m){F*f=c;assert(h==&f->health);*m=f->method;return st(f,'r');}
static bool min_store(void*c,const MarvelDamageStateHealthStat*h,int32_t n){F*f=c;assert(h==&f->health);f->min=n;return st(f,'M');}
static bool hp_field(void*c,const MarvelDamageStateHealthStat*h,int32_t*r){F*f=c;(void)h;*r=f->hp;return st(f,'p');}
static bool min_field(void*c,const MarvelDamageStateHealthStat*h,int32_t*r){F*f=c;(void)h;*r=f->min;return st(f,'m');}
static bool max_field(void*c,const MarvelDamageStateHealthStat*h,int32_t*r){F*f=c;(void)h;*r=f->max;return st(f,'x');}
static bool hp_store(void*c,const MarvelDamageStateHealthStat*h,int32_t n){F*f=c;(void)h;f->hp=n;return st(f,'H');}
static bool derived(void*c,const MarvelDamageStateHealthStat*h,int32_t n){F*f=c;(void)h;f->derived_called=true;f->derived_arg=n;return st(f,'D');}
static bool flags(void*c,MarvelDamageStateTaker*t,unsigned m,bool b){F*f=c;assert(t==&f->taker);if(m==20140)f->invulnerable=b;else{assert(m==20142);f->blink=b;}return st(f,m==20140?'i':'b');}
static MarvelOriginalCharacterCtorSetterOps setters(F*f,const MarvelDamageStateOps*d){return (MarvelOriginalCharacterCtorSetterOps){.ctx=f,.damage_state=d,.owns_actor_method=own_actor,.owns_taker_method=own_taker,.owns_health_method=own_health,.health_hp_field=hp_field,.health_min_hp_field=min_field,.health_max_hp_field=max_field,.store_hp=hp_store};}
static bool min_run(F*f,int32_t value){MarvelDamageStateOps d={.damage_taker_field=taker_field,.health_stat=health_field};MarvelOriginalCharacterCtorSetterOps s=setters(f,&d);MarvelCharacterMinHPOps o={&s,resolve,min_store,derived,flags};return marvel_original_character_set_min_hp(&o,&f->actor,value);}
static bool flag_run(F*f){MarvelDamageStateOps d={.damage_taker_field=taker_field,.health_stat=health_field};MarvelOriginalCharacterCtorSetterOps s=setters(f,&d);MarvelCharacterMinHPOps o={&s,resolve,min_store,derived,flags};return marvel_original_damage_taker_set_ctor_flag(&o,&f->taker,20140,false)&&marvel_original_damage_taker_set_ctor_flag(&o,&f->taker,20142,false);}
static bool box_own(void*c,const A*a){F*f=c;return a->object==1&&a->source_visit==10&&st(f,'Q');}
static bool box_store(void*c,const A*a,Rect r){F*f=c;(void)a;f->box=r;return st(f,'B');}
static bool context(void*c,const A*a,R*r){F*f=c;(void)a;++f->context_reads;*r=f->context_null||(f->context_reads>1&&f->second_context_null)?0:20+f->context_reads;return st(f,'M');}
static bool editor(void*c,const A*a,R manager,bool*b){F*f=c;(void)a;*b=f->editor;return manager==22&&st(f,'e');}
static bool body(void*c,const A*a,R*r){F*f=c;(void)a;++f->body_reads;*r=!f->body_present||(f->body_reads>1&&f->body_late_null)?0:30+f->body_reads;return st(f,'b');}
static bool collision_rect(void*c,const A*a,R r,Rect box){F*f=c;(void)a;assert(box.x==0&&box.y==0&&box.width==1&&box.height==1);f->rect_body=r;return st(f,'R');}
static MarvelComponentStatus box_run(F*f){MarvelOriginalActor2dLifecycleOps life={.ctx=f,.body_component=body};MarvelOriginalActorConstructorOps actor={.ctx=f,.life=&life};MarvelOriginalActorCollisionBoxOps o={&actor,box_own,box_store,context,editor,0,collision_rect};const A a={1,10};return marvel_original_actor2d_set_collision_box(&o,f,&a,(Rect){0,0,1,1});}
static bool status_own(void*c,const L*a,unsigned m){F*f=c;return a->list==&f->list&&m==(a->source_visit==100?3880u:3879u)&&st(f,m==3880?'S':'O');}
static bool new_storage(void*c,const L*a,R*r){F*f=c;(void)a;*r=40;return st(f,'n');}
static bool store_storage(void*c,const L*a,R r){F*f=c;(void)a;return r==40&&st(f,'s');}
static bool object_ctor(void*c,const L*a){F*f=c;(void)a;return st(f,'o');}
static bool owner_visit(void*c,const L*a,L*v){F*f=c;*v=(L){a->list,f->bad_status_child?a->source_visit:101};return st(f,'v');}
static bool owner_store(void*c,const L*a,MarvelOriginalStatusOwner*r){F*f=c;(void)a;f->stored_owner=r;return st(f,'w');}
static const MarvelStatusListCtorOps status={status_own,new_storage,store_storage,object_ctor,owner_visit,owner_store};
static MarvelStatusListResult status_run(F*f){L a={&f->list,100};return marvel_original_status_list_ctor(&status,f,&a,&f->owner);}
#define CK(p) do{assert(p);++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(min_run(&f,7)&&f.min==7&&f.hp==7&&!strcmp(f.trace,"AtThrBMpmxH"));
 f=fresh();f.max=3;CK(min_run(&f,7)&&f.min==7&&f.hp==7);
 f=fresh();f.hp=-2;CK(min_run(&f,-4)&&!f.min&&!f.hp);
 f=fresh();f.method=11226;CK(min_run(&f,4)&&f.derived_called&&f.derived_arg==4&&f.hp==5&&!strcmp(f.trace,"AtThrPD"));
 f=fresh();f.method=999;CK(!min_run(&f,4)&&!strcmp(f.trace,"AtThr"));
 f=fresh();CK(flag_run(&f)&&!f.invulnerable&&!f.blink&&!strcmp(f.trace,"FiFb"));
 f=fresh();f.context_null=true;CK(box_run(&f)==DONE&&!strcmp(f.trace,"QBMb")&&f.context_reads==1&&f.body_reads==1);
 f=fresh();CK(box_run(&f)==DONE&&!strcmp(f.trace,"QBMMeb")&&f.context_reads==2);
 f=fresh();f.body_present=true;CK(box_run(&f)==DONE&&!strcmp(f.trace,"QBMMebbR")&&f.rect_body==32);
 f=fresh();f.body_present=true;f.body_late_null=true;CK(box_run(&f)==INC&&!strcmp(f.trace,"QBMMebb")&&!f.rect_body);
 f=fresh();f.editor=true;CK(box_run(&f)==INC&&!strcmp(f.trace,"QBMMe"));
 f=fresh();CK(status_run(&f)==MARVEL_STATUS_LIST_COMPLETE&&f.stored_owner==&f.owner&&!strcmp(f.trace,"SnsovOw"));
 f=fresh();f.bad_status_child=true;CK(status_run(&f)==MARVEL_STATUS_LIST_INCOMPLETE&&!f.stored_owner&&!strcmp(f.trace,"Snsov"));
 printf("PASS %u original Character ctor retained dependencies (no completed ctor)\n",count);return 0;}
