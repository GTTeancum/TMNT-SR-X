#include "marvel_original_attack_box_record_selector.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelArmorCharacter{int opaque;};struct MarvelDamageRecord{int opaque;};
static MarvelArmorCharacter actor;static const MarvelOriginalAnimatorRef box=41;static MarvelDamageRecord records[3],sentinel;static unsigned cases;
typedef struct Fixture{MarvelAttackBoxSelectorMethod method;MarvelCombatPredicateMethod slot,ko_slot;int32_t index,type;MarvelAttackBoxRecordField selected;bool authored,ko,dead,thrown,hand,use_body,null_box,null_record;unsigned n,fail,field_reads;char trace[48];}Fixture;
static Fixture fresh(void){Fixture f={0};f.method=MARVEL_ATTACK_BOX_CHARACTER_SELECTOR;f.slot=MARVEL_COMBAT_CHARACTER_CURRENT_DAMAGE;f.ko_slot=MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO;f.index=5;f.authored=true;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelArmorCharacter*a,MarvelAttackBoxSelectorMethod m,int32_t i){Fixture*f=c;assert(a==&actor&&m==f->method&&i==f->index);return step(f,'Q');}
#define GET(name,field,ch) static bool name(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,ch))return false;*v=f->field;return true;}
GET(authored,authored,'C') GET(ko,ko,'O') GET(dead,dead,'D') GET(thrown,thrown,'X') GET(hand,hand,'H') GET(use_body,use_body,'E')
static bool resolve(void*c,MarvelArmorCharacter*a,MarvelCombatPredicateMethod*m){Fixture*f=c;assert(a==&actor);if(!step(f,'R'))return false;*m=f->slot;return true;}
static bool combat_qualify(void*c,MarvelArmorCharacter*a,MarvelCombatPredicateMethod m){Fixture*f=c;assert(a==&actor&&m==f->slot);return step(f,'A');}
static bool ko_resolve(void*c,MarvelArmorCharacter*a,MarvelCombatPredicateMethod*m){Fixture*f=c;assert(a==&actor);if(!step(f,'K'))return false;*m=f->ko_slot;return true;}
static bool box_info(void*c,MarvelArmorCharacter*a,int32_t i,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a==&actor&&i==f->index);if(!step(f,'B'))return false;*v=f->null_box?0:box;return true;}
static bool box_type(void*c,MarvelOriginalAnimatorRef b,int32_t*v){Fixture*f=c;assert(b==box);if(!step(f,'T'))return false;*v=f->type;return true;}
static bool field(void*c,MarvelArmorCharacter*a,MarvelAttackBoxRecordField k,MarvelDamageRecord**v){Fixture*f=c;assert(a==&actor&&(unsigned)k<3u);if(!step(f,'F'))return false;f->selected=k;++f->field_reads;*v=f->null_record?NULL:&records[k];return true;}
static const MarvelAttackBoxSelectorOps ops={qualify,authored,resolve,box_info,box_type,field,use_body};
static const MarvelCombatPredicateOps combat={.qualify_actor=combat_qualify,.resolve_virtual_damage_during_ko=ko_resolve,.is_thrown_by_opponent=thrown,.is_hand_attacking=hand};
static const MarvelGrabOps shared={.virtual_in_ko=ko,.is_dead=dead};
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
#define ATTACK (&records[MARVEL_ATTACK_BOX_RECORD_ATTACK])
#define GRAB (&records[MARVEL_ATTACK_BOX_RECORD_GRAB_DETECTION])
#define BODY (&records[MARVEL_ATTACK_BOX_RECORD_BODY])
#define FULL "QCRAODBTF"
static void check(Fixture*f,const char*t,MarvelDamageRecordStatus want,MarvelDamageRecord*expected){MarvelDamageRecord*out=&sentinel;MarvelDamageRecordStatus r=marvel_original_character_attack_box_damage_info(&ops,&combat,&shared,f,&actor,f->method,f->index,&out);if(r!=want||strcmp(t,f->trace)||out!=expected)fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace)&&out==expected);++cases;}
int main(void){Fixture f=fresh();check(&f,FULL,DONE,ATTACK);f=fresh();f.type=8;check(&f,FULL,DONE,BODY);f=fresh();f.type=16;check(&f,FULL,DONE,GRAB);f=fresh();f.type=24;check(&f,FULL,DONE,ATTACK);f=fresh();f.type=2;f.index=-1;check(&f,FULL,DONE,ATTACK);f=fresh();f.null_record=true;check(&f,FULL,DONE,NULL);f=fresh();f.authored=false;check(&f,"QC",DONE,NULL);f=fresh();f.slot=(MarvelCombatPredicateMethod)0;check(&f,"QCR",INC,&sentinel);f=fresh();f.ko=true;check(&f,"QCRAOKX",DONE,NULL);f=fresh();f.ko=f.thrown=true;check(&f,"QCRAOKXBTF",DONE,ATTACK);f=fresh();f.slot=MARVEL_COMBAT_BREAKABLE_CURRENT_DAMAGE;check(&f,"QCRABTF",DONE,ATTACK);f=fresh();f.slot=MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE;check(&f,"QCRAH",DONE,NULL);f=fresh();f.slot=MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE;f.hand=true;check(&f,"QCRAHBTF",DONE,ATTACK);f=fresh();f.null_box=true;check(&f,"QCRAODB",INC,&sentinel);
 f=fresh();f.method=MARVEL_ATTACK_BOX_ENEMY_SELECTOR;check(&f,"QOCRAODBTF",DONE,ATTACK);f=fresh();f.method=MARVEL_ATTACK_BOX_ENEMY_SELECTOR;f.ko=f.use_body=true;f.authored=false;check(&f,"QOEF",DONE,BODY);f=fresh();f.method=MARVEL_ATTACK_BOX_ENEMY_SELECTOR;f.ko=f.use_body=f.null_record=true;check(&f,"QOEF",DONE,NULL);f=fresh();f.method=MARVEL_ATTACK_BOX_ENEMY_SELECTOR;f.ko=true;check(&f,"QOECRAOKX",DONE,NULL);
 {const char*t=FULL;char p[48];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh();f.fail=i;check(&f,p,i==1?NS:INC,&sentinel);}}
 {const char*t="QOEF";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh();f.method=MARVEL_ATTACK_BOX_ENEMY_SELECTOR;f.ko=f.use_body=true;f.fail=i;check(&f,p,i==1?NS:INC,&sentinel);}}
 printf("PASS %u original attack-box retained record selection cases\n",cases);return 0;}
