#include "marvel_original_freeze_readiness.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelArmorCharacter{int opaque;};struct MarvelOriginalFreezable{int opaque;};struct MarvelFreezeDamageCreatorReference{int opaque;};
static MarvelArmorCharacter actor;static MarvelOriginalFreezable freezables[2];static MarvelFreezeDamageCreatorReference creator;static unsigned cases;
typedef struct Fixture{MarvelFreezeReadinessMethod method;MarvelOriginalFreezable *refs[2];float timer;bool just,red,has_creator,ko;uint32_t weakness;unsigned n,fail,field_reads;char trace[32];}Fixture;
static Fixture fresh(MarvelFreezeReadinessMethod m){Fixture f={0};f.method=m;f.refs[0]=&freezables[0];f.refs[1]=&freezables[1];return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qual_freezable(void*c,MarvelOriginalFreezable*fz,MarvelFreezeReadinessMethod m){Fixture*f=c;assert(fz==&freezables[0]&&m==f->method);return step(f,'Q');}
static bool qual_actor(void*c,MarvelArmorCharacter*a,MarvelFreezeReadinessMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'A');}
static bool field(void*c,MarvelArmorCharacter*a,MarvelOriginalFreezable**v){Fixture*f=c;assert(a==&actor&&f->field_reads<2);if(!step(f,'F'))return false;*v=f->refs[f->field_reads++];return true;}
static bool timer(void*c,MarvelOriginalFreezable*fz,float*v){Fixture*f=c;assert(fz==&freezables[0]);if(!step(f,'T'))return false;*v=f->timer;return true;}
static bool just(void*c,MarvelOriginalFreezable*fz,bool*v){Fixture*f=c;assert(fz==(f->method==MARVEL_FREEZABLE_JUST_STARTED?&freezables[0]:&freezables[1]));if(!step(f,'J'))return false;*v=f->just;return true;}
static bool red(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,'R'))return false;*v=f->red;return true;}
static bool creator_field(void*c,MarvelArmorCharacter*a,MarvelFreezeReadinessMethod m,const MarvelFreezeDamageCreatorReference**v){Fixture*f=c;assert(a==&actor&&m==f->method&&(m==MARVEL_FREEZE_RUSHER_CAN_HIT||m==MARVEL_FREEZE_TROOPER_SHIELD_CAN_HIT));if(!step(f,'C'))return false;*v=f->has_creator?&creator:NULL;return true;}
static bool ko(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,'K'))return false;*v=f->ko;return true;}
static bool weakness(void*c,MarvelArmorCharacter*a,uint32_t*v){Fixture*f=c;assert(a==&actor);if(!step(f,'W'))return false;*v=f->weakness;return true;}
static const MarvelFreezeReadinessOps ops={qual_freezable,qual_actor,field,timer,just,red,creator_field,ko,weakness};
#define U MARVEL_FREEZE_UNAVAILABLE
#define F MARVEL_FREEZE_FALSE
#define T MARVEL_FREEZE_TRUE
#define FR MARVEL_FREEZABLE_IS_FROZEN
#define JS MARVEL_FREEZABLE_JUST_STARTED
#define CF MARVEL_FREEZE_CHARACTER_IS_FROZEN
#define CH MARVEL_FREEZE_CHARACTER_CAN_HIT
#define QU MARVEL_FREEZE_QUEEN_CAN_HIT
#define BR MARVEL_FREEZE_BREAKABLE_CAN_HIT
#define RU MARVEL_FREEZE_RUSHER_CAN_HIT
#define TR MARVEL_FREEZE_TROOPER_SHIELD_CAN_HIT
#define CW MARVEL_FREEZE_CHARACTER_WEAK_FIRE
#define EW MARVEL_FREEZE_ENEMY_WEAK_FIRE
static void check(Fixture*f,const char*t,MarvelFreezeReadinessResult want){MarvelFreezeReadinessResult r=(f->method==FR||f->method==JS)?marvel_original_freezable_readiness(&ops,f,&freezables[0],f->method):marvel_original_character_freeze_readiness(&ops,f,&actor,f->method);if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
#define CHECK(t,r) check(&f,t,r)
int main(void){Fixture f=fresh(FR);CHECK("QT",F);f=fresh(FR);f.timer=1;CHECK("QT",T);f=fresh(FR);f.timer=-1;CHECK("QT",F);f=fresh(FR);f.timer=NAN;CHECK("QT",F);f=fresh(FR);f.timer=INFINITY;CHECK("QT",T);f=fresh(JS);f.just=true;CHECK("QJ",T);f=fresh(JS);f.timer=1;CHECK("QJ",F);
 f=fresh(CF);f.timer=1;CHECK("AFT",T);f=fresh(CF);f.refs[0]=NULL;CHECK("AF",U);f=fresh(CH);CHECK("AFT",T);f=fresh(CH);f.timer=1;CHECK("AFTFJ",F);f=fresh(CH);f.timer=1;f.just=true;CHECK("AFTFJ",T);f=fresh(CH);f.timer=1;f.refs[1]=NULL;CHECK("AFTF",U);
 f=fresh(QU);CHECK("AFT",T);f=fresh(QU);f.timer=1;CHECK("AFTFJR",F);f=fresh(QU);f.timer=1;f.red=true;CHECK("AFTFJR",T);f=fresh(BR);f.refs[0]=NULL;CHECK("A",T);
 f=fresh(RU);CHECK("AFT",T);f=fresh(RU);f.timer=1;CHECK("AFTFJC",F);f=fresh(RU);f.timer=1;f.has_creator=true;CHECK("AFTFJCK",F);f=fresh(RU);f.timer=1;f.has_creator=f.ko=true;CHECK("AFTFJCK",T);f=fresh(TR);f.timer=1;f.has_creator=f.ko=true;CHECK("AFTFJCK",T);f=fresh(TR);f.timer=1;f.just=true;CHECK("AFTFJ",T);
 f=fresh(CW);CHECK("A",F);f=fresh(EW);f.weakness=4;CHECK("AW",T);f=fresh(EW);f.weakness=8;CHECK("AW",F);f=fresh(EW);f.weakness=0x80000004u;CHECK("AW",T);
 {const char*t="AFTFJCK";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(RU);f.timer=1;f.has_creator=f.ko=true;f.fail=i;CHECK(p,U);}}
 printf("PASS %u original Freezable readiness cases\n",cases);return 0;}
