#include "marvel_original_hit_metadata_query.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageRecordActor{int opaque;};struct MarvelDamageRecord{int opaque;};struct MarvelOriginalHitEvent{int opaque;};struct MarvelOriginalHitHistory{int opaque;};struct MarvelArmorCharacter{int opaque;};struct MarvelOriginalFreezable{int opaque;};
static MarvelDamageRecordActor target,owner1,owner2;static MarvelArmorCharacter wrong_character;static MarvelDamageRecord damage;static MarvelOriginalHitEvent event;static MarvelOriginalHitHistory history;static MarvelOriginalFreezable freezables[2];static unsigned cases;
typedef struct Fixture{bool null_damage,null_history,found,null_event,bad_absent,infinite,just,bad_character;int32_t ids[2],quantity,slot;float multi_timer,freeze_timer;MarvelHitIgnoreMethod method;MarvelDamageRecordActor *owners[2];unsigned n,fail,id_reads,owner_reads,field_reads;char trace[48];}Fixture;
static Fixture fresh(void){Fixture f={0};f.ids[0]=17;f.ids[1]=29;f.owners[0]=&owner1;f.owners[1]=&owner2;f.slot=MARVEL_GAME_OBJECT_CAN_HIT_NEW_VICTIM;f.method=MARVEL_HIT_EVENT_IGNORE;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelDamageRecordActor*a,MarvelDamageRecord*d){Fixture*f=c;assert(a==&target&&d==(f->null_damage?NULL:&damage));return step(f,'Q');}
static bool qualify_event(void*c,MarvelOriginalHitEvent*e,MarvelHitIgnoreMethod m){Fixture*f=c;assert(e==&event&&m==f->method);return step(f,'V');}
static bool qualify_damage(void*c,MarvelDamageRecord*d,MarvelAttackRecordMethod m){Fixture*f=c;assert(d==&damage&&m==MARVEL_ATTACK_RECORD_DAMAGE_VALID);return step(f,'D');}
static bool attack_id(void*c,MarvelDamageRecord*d,int32_t*v){Fixture*f=c;assert(d==&damage&&f->id_reads<2);if(!step(f,'A'))return false;*v=f->ids[f->id_reads++];return true;}
static bool history_field(void*c,MarvelDamageRecordActor*a,MarvelOriginalHitHistory**v){Fixture*f=c;assert(a==&target);if(!step(f,'H'))return false;*v=f->null_history?NULL:&history;return true;}
static bool try_get(void*c,MarvelOriginalHitHistory*h,int32_t id,bool*found,MarvelOriginalHitEvent**v){Fixture*f=c;assert(h==&history&&id==f->ids[1]&&f->id_reads==2);if(!step(f,'G'))return false;*found=f->found;*v=((f->found&&!f->null_event)||f->bad_absent)?&event:NULL;return true;}
static bool resolve_event(void*c,MarvelOriginalHitEvent*e,MarvelHitIgnoreMethod*m){Fixture*f=c;assert(e==&event);if(!step(f,'E'))return false;*m=f->method;return true;}
static bool timer(void*c,MarvelOriginalHitEvent*e,float*v){Fixture*f=c;assert(e==&event);if(!step(f,'T'))return false;*v=f->multi_timer;return true;}
static bool infinite(void*c,MarvelOriginalHitEvent*e,bool*v){Fixture*f=c;assert(e==&event);if(!step(f,'I'))return false;*v=f->infinite;return true;}
static bool quantity(void*c,MarvelOriginalHitEvent*e,int32_t*v){Fixture*f=c;assert(e==&event);if(!step(f,'N'))return false;*v=f->quantity;return true;}
static bool damage_owner(void*c,MarvelDamageRecord*d,MarvelDamageRecordActor**v){Fixture*f=c;assert(d==&damage&&f->owner_reads<2);if(!step(f,'O'))return false;*v=f->owners[f->owner_reads++];return true;}
static bool resolve_owner(void*c,MarvelDamageRecordActor*a,int32_t*m,MarvelArmorCharacter**v){Fixture*f=c;assert(a==&owner2&&f->owner_reads==2);if(!step(f,'R'))return false;*m=f->slot;*v=f->slot==MARVEL_GAME_OBJECT_CAN_HIT_NEW_VICTIM?NULL:(f->bad_character?&wrong_character:(MarvelArmorCharacter*)(void*)&owner2);return true;}
static bool qualify_character(void*c,MarvelArmorCharacter*a,MarvelFreezeReadinessMethod m){Fixture*f=c;assert((void*)a==(void*)&owner2&&m==(MarvelFreezeReadinessMethod)f->slot);return step(f,'c');}
static bool freezable_field(void*c,MarvelArmorCharacter*a,MarvelOriginalFreezable**v){Fixture*f=c;assert((void*)a==(void*)&owner2&&f->field_reads<2);if(!step(f,'f'))return false;*v=&freezables[f->field_reads++];return true;}
static bool freeze_timer(void*c,MarvelOriginalFreezable*a,float*v){Fixture*f=c;assert(a==&freezables[0]);if(!step(f,'t'))return false;*v=f->freeze_timer;return true;}
static bool just(void*c,MarvelOriginalFreezable*a,bool*v){Fixture*f=c;assert(a==&freezables[1]);if(!step(f,'j'))return false;*v=f->just;return true;}
static const MarvelHitMetadataQueryOps ops={qualify,qualify_event,history_field,try_get,resolve_event,timer,infinite,quantity,resolve_owner};
static const MarvelAttackRecordMetadataOps metadata={.qualify_damage=qualify_damage,.attack_id=attack_id,.damage_owner=damage_owner};
static const MarvelFreezeReadinessOps freeze={.qualify_actor=qualify_character,.freezable_field=freezable_field,.freeze_timer_field=freeze_timer,.just_started_field=just};
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
static void check(Fixture*f,const char*t,MarvelDamageRecordStatus r,MarvelDamageRecordStatus want,bool actual,bool expected){if(r!=want||strcmp(t,f->trace)||actual!=expected)fprintf(stderr,"actual %s %d %d expected %s %d %d\n",f->trace,(int)r,actual,t,(int)want,expected);assert(r==want&&!strcmp(t,f->trace)&&actual==expected);++cases;}
static void query(Fixture*f,const char*t,MarvelDamageRecordStatus want,bool expected){bool v=!expected; if(want!=DONE)v=expected;MarvelDamageRecordStatus r=marvel_original_game_object_should_ignore_attack(&ops,&metadata,&freeze,f,&target,f->null_damage?NULL:&damage,&v);check(f,t,r,want,v,expected);}
static void hit(Fixture*f,const char*t,MarvelDamageRecordStatus want,bool expected){bool v=!expected;if(want!=DONE)v=expected;MarvelDamageRecordStatus r=marvel_original_hit_event_ignore(&ops,f,&event,f->method,&v);check(f,t,r,want,v,expected);}
#define FULL "QDAHAGOORcftfj"
int main(void){Fixture f=fresh();f.null_damage=true;query(&f,"Q",DONE,true);f=fresh();f.ids[0]=0;query(&f,"QDA",DONE,true);f=fresh();f.null_history=true;query(&f,"QDAHA",INC,false);
 f=fresh();f.found=true;query(&f,"QDAHAGE",DONE,true);f=fresh();f.found=true;f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.multi_timer=1;query(&f,"QDAHAGET",DONE,true);f=fresh();f.found=true;f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.infinite=true;query(&f,"QDAHAGETI",DONE,false);f=fresh();f.found=true;f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.quantity=0;query(&f,"QDAHAGETIN",DONE,true);f=fresh();f.found=true;f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.quantity=1;query(&f,"QDAHAGETIN",DONE,false);f=fresh();f.found=true;f.null_event=true;query(&f,"QDAHAG",INC,false);f=fresh();f.bad_absent=true;query(&f,"QDAHAG",INC,true);
 f=fresh();f.owners[0]=NULL;query(&f,"QDAHAGO",DONE,false);f=fresh();f.owners[1]=NULL;query(&f,"QDAHAGOO",INC,false);f=fresh();query(&f,"QDAHAGOOR",DONE,false);f=fresh();f.slot=0;query(&f,"QDAHAGOOR",INC,true);f=fresh();f.slot=MARVEL_FREEZE_CHARACTER_CAN_HIT;query(&f,"QDAHAGOORcft",DONE,false);f=fresh();f.slot=MARVEL_FREEZE_CHARACTER_CAN_HIT;f.freeze_timer=1;query(&f,FULL,DONE,true);f=fresh();f.slot=MARVEL_FREEZE_CHARACTER_CAN_HIT;f.freeze_timer=1;f.just=true;query(&f,FULL,DONE,false);f=fresh();f.slot=MARVEL_FREEZE_CHARACTER_CAN_HIT;f.bad_character=true;query(&f,"QDAHAGOOR",INC,false);f=fresh();f.slot=MARVEL_FREEZE_BREAKABLE_CAN_HIT;query(&f,"QDAHAGOORc",DONE,false);
 f=fresh();hit(&f,"V",DONE,true);f=fresh();f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.multi_timer=NAN;f.quantity=-1;hit(&f,"VTIN",DONE,true);f=fresh();f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.multi_timer=INFINITY;hit(&f,"VT",DONE,true);f=fresh();f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.infinite=true;hit(&f,"VTI",DONE,false);f=fresh();f.method=MARVEL_MULTI_HIT_EVENT_IGNORE;f.quantity=3;hit(&f,"VTIN",DONE,false);
 {const char*t=FULL;char p[48];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh();f.slot=MARVEL_FREEZE_CHARACTER_CAN_HIT;f.freeze_timer=1;f.fail=i;query(&f,p,i==1?NS:INC,true);}}
 printf("PASS %u original hit metadata query cases\n",cases);return 0;}
