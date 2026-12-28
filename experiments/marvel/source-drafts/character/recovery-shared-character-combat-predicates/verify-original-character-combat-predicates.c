#include "marvel_original_character_combat_predicates.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelCombatObject{int opaque;};struct MarvelArmorCharacter{int opaque;};struct MarvelCombatAttackIdentifier{int opaque;};
static MarvelCombatObject object;static MarvelArmorCharacter actor;static MarvelCombatAttackIdentifier identifier;static unsigned cases;
typedef struct Fixture{MarvelCombatPredicateMethod method,ko_method;MarvelCombatObject *object;bool character,breakable,can_grab,can_be_grabbed,can_knockdown,ko,dead,empty,null_id,thrown,hand;unsigned n,fail;char trace[32];}Fixture;
static Fixture fresh(MarvelCombatPredicateMethod m){Fixture f={0};f.method=m;f.ko_method=MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO;f.object=&object;f.character=f.can_grab=f.can_be_grabbed=f.can_knockdown=true;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qual_static(void*c,MarvelCombatObject*a,MarvelCombatPredicateMethod m){Fixture*f=c;assert(a==f->object&&m==f->method);return step(f,'Q');}
static bool qual_actor(void*c,MarvelArmorCharacter*a,MarvelCombatPredicateMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'A');}
static bool as_character(void*c,MarvelCombatObject*a,MarvelArmorCharacter**v){Fixture*f=c;assert(a==f->object);if(!step(f,'C'))return false;*v=a&&f->character?&actor:NULL;return true;}
static bool as_breakable(void*c,MarvelCombatObject*a,bool*v){Fixture*f=c;assert(a==f->object);if(!step(f,'X'))return false;*v=a&&f->breakable;return true;}
#define GET(name,field,ch) static bool name(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,ch))return false;*v=f->field;return true;}
GET(grab,can_grab,'G') GET(grabbable,can_be_grabbed,'B') GET(knockdown,can_knockdown,'K') GET(ko,ko,'O') GET(dead,dead,'D') GET(thrown,thrown,'T') GET(hand,hand,'H')
static bool resolve(void*c,MarvelArmorCharacter*a,MarvelCombatPredicateMethod*v){Fixture*f=c;assert(a==&actor);if(!step(f,'R'))return false;*v=f->ko_method;return true;}
static bool attack_ref(void*c,MarvelArmorCharacter*a,const MarvelCombatAttackIdentifier**v){Fixture*f=c;assert(a==&actor);if(!step(f,'E'))return false;*v=f->null_id?NULL:&identifier;return true;}
static bool is_empty(void*c,const MarvelCombatAttackIdentifier*a,bool*v){Fixture*f=c;assert(a==&identifier);if(!step(f,'M'))return false;*v=f->empty;return true;}
static const MarvelCombatPredicateOps ops={qual_static,qual_actor,as_character,as_breakable,knockdown,resolve,attack_ref,is_empty,thrown,hand};
static const MarvelGrabOps shared={.can_grab=grab,.can_be_grabbed=grabbable,.virtual_in_ko=ko,.is_dead=dead};
#define U MARVEL_GRAB_UNAVAILABLE
#define F MARVEL_GRAB_FALSE
#define T MARVEL_GRAB_TRUE
#define SG MARVEL_COMBAT_STATIC_CAN_GRAB
#define SB MARVEL_COMBAT_STATIC_CAN_BE_GRABBED
#define SK MARVEL_COMBAT_STATIC_CAN_BE_KNOCKDOWN
#define CH MARVEL_COMBAT_CHARACTER_CURRENT_DAMAGE
#define BK MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO
#define EK MARVEL_COMBAT_ENEMY_DAMAGE_DURING_KO
#define EX MARVEL_COMBAT_ENEMY_CAN_EXPLODE_ON_DEATH
#define BR MARVEL_COMBAT_BREAKABLE_CURRENT_DAMAGE
#define MH MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE
static void check(Fixture*f,const char*t,MarvelGrabResult r,MarvelGrabResult want){if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
#define STATIC(t,r) check(&f,t,marvel_original_character_static_combat_predicate(&ops,&shared,&f,f.object,f.method),r)
#define ACTOR(t,r) check(&f,t,marvel_original_character_damage_readiness(&ops,&shared,&f,&actor,f.method),r)
int main(void){Fixture f=fresh(SG);STATIC("QCGX",T);f=fresh(SG);f.can_grab=false;STATIC("QCG",F);f=fresh(SG);f.breakable=true;STATIC("QCGX",F);f=fresh(SG);f.object=NULL;STATIC("QCX",T);f=fresh(SG);f.character=false;STATIC("QCX",T);f=fresh(SB);STATIC("QCBX",T);f=fresh(SB);f.can_be_grabbed=false;STATIC("QCB",F);f=fresh(SK);STATIC("QCKX",T);f=fresh(SK);f.can_knockdown=false;STATIC("QCK",F);
 f=fresh(CH);ACTOR("AOD",T);f=fresh(CH);f.ko=true;ACTOR("AORT",F);f=fresh(CH);f.ko=true;f.thrown=true;ACTOR("AORT",T);f=fresh(CH);f.dead=true;ACTOR("AODRT",F);f=fresh(CH);f.ko=true;f.ko_method=EK;ACTOR("AOREM",T);f=fresh(CH);f.ko=true;f.ko_method=EK;f.empty=true;ACTOR("AOREMT",F);f=fresh(CH);f.ko=true;f.ko_method=EK;f.empty=true;f.thrown=true;ACTOR("AOREMT",T);f=fresh(CH);f.ko=true;f.ko_method=(MarvelCombatPredicateMethod)0;ACTOR("AOR",U);f=fresh(CH);f.ko=true;f.ko_method=EK;f.null_id=true;ACTOR("AORE",U);
 f=fresh(BK);ACTOR("A",F);f=fresh(EK);ACTOR("AEM",T);f=fresh(EK);f.empty=true;ACTOR("AEM",F);f=fresh(EX);ACTOR("AEM",T);f=fresh(BR);ACTOR("A",T);f=fresh(MH);ACTOR("AH",F);f=fresh(MH);f.hand=true;ACTOR("AH",T);
 {const char*t="QCGX";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(SG);f.fail=i;STATIC(p,U);}}
 {const char*t="AODREMT";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(CH);f.dead=true;f.ko_method=EK;f.empty=true;f.fail=i;ACTOR(p,U);}}
 printf("PASS %u original Character static/combat predicate cases\n",cases);return 0;}
