#include "marvel_original_character_grab_predicates.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelArmorCharacter{int opaque;};struct MarvelArmorAttackStats{int opaque;};struct MarvelGrabReference{int opaque;};struct MarvelGrabFSM{int opaque;};
static MarvelArmorCharacter actor;static MarvelArmorAttackStats attacks[3];static MarvelGrabReference instigator;static MarvelGrabFSM fsm;static unsigned cases;
typedef struct Fixture{MarvelGrabMethod method;bool active,grabbable,can_grab,ground,jump,hurt,knockdown,thrown,ko,invulnerable,attack_invincible,attack_no_grab,held,hela_state,spinning,vulnerable,dropped,protected,out_of_ground,active_player,null_fsm,special,recovery,dead;float timer;const MarvelArmorAttackStats *attack_reads[3];unsigned n,fail,attack_n;char trace[64];}Fixture;
static Fixture fresh(MarvelGrabMethod m){Fixture f={0};f.method=m;f.active=f.grabbable=f.can_grab=f.ground=f.out_of_ground=f.active_player=true;return f;}
static void all_attacks(Fixture*f){f->attack_reads[0]=&attacks[0];f->attack_reads[1]=&attacks[1];f->attack_reads[2]=&attacks[2];}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelArmorCharacter*a,MarvelGrabMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'Q');}
#define GET(name,field,ch) static bool name(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,ch))return false;*v=f->field;return true;}
GET(active,active,'A') GET(grabbable,grabbable,'B') GET(can_grab,can_grab,'C') GET(ground,ground,'G') GET(jump,jump,'J') GET(hurt,hurt,'H') GET(knockdown,knockdown,'K') GET(thrown,thrown,'T') GET(ko,ko,'O') GET(invulnerable,invulnerable,'I') GET(spinning,spinning,'L') GET(vulnerable,vulnerable,'W') GET(protected,protected,'P') GET(out_of_ground,out_of_ground,'U') GET(dropped,dropped,'D') GET(active_player,active_player,'Y') GET(recovery,recovery,'r') GET(dead,dead,'d')
static bool current_attack(void*c,MarvelArmorCharacter*a,const MarvelArmorAttackStats**v){Fixture*f=c;assert(a==&actor&&f->attack_n<3);if(!step(f,'X'))return false;*v=f->attack_reads[f->attack_n++];return true;}
static bool attack_invincible(void*c,const MarvelArmorAttackStats*a,bool*v){Fixture*f=c;assert(a==&attacks[1]);if(!step(f,'V'))return false;*v=f->attack_invincible;return true;}
static bool attack_no_grab(void*c,const MarvelArmorAttackStats*a,bool*v){Fixture*f=c;assert(a==&attacks[2]);if(!step(f,'N'))return false;*v=f->attack_no_grab;return true;}
static bool grab_instigator(void*c,MarvelArmorCharacter*a,const MarvelGrabReference**v){Fixture*f=c;assert(a==&actor);if(!step(f,'R'))return false;*v=f->held?&instigator:NULL;return true;}
static bool hela_state(void*c,MarvelArmorCharacter*a,int32_t n,bool*v){Fixture*f=c;assert(a==&actor&&n==35);if(!step(f,'S'))return false;*v=f->hela_state;return true;}
static bool timer(void*c,MarvelArmorCharacter*a,float*v){Fixture*f=c;assert(a==&actor);if(!step(f,'M'))return false;*v=f->timer;return true;}
static bool player_fsm(void*c,MarvelArmorCharacter*a,MarvelGrabFSM**v){Fixture*f=c;assert(a==&actor);if(!step(f,'f'))return false;*v=f->null_fsm?NULL:&fsm;return true;}
static bool special_state(void*c,MarvelArmorCharacter*a,int32_t*v){Fixture*f=c;assert(a==&actor);if(!step(f,'s'))return false;*v=123;return true;}
static bool in_special(void*c,MarvelGrabFSM*a,int32_t state,bool*v){Fixture*f=c;assert(a==&fsm&&state==123);if(!step(f,'z'))return false;*v=f->special;return true;}
static const MarvelGrabOps ops={qualify,active,grabbable,can_grab,ground,jump,hurt,knockdown,thrown,ko,invulnerable,attack_invincible,attack_no_grab,grab_instigator,spinning,vulnerable,protected,out_of_ground,player_fsm,special_state,in_special,recovery,dead};
static const MarvelArmorOps common={.current_attack=current_attack,.fsm_is_in_state=hela_state,.taskmaster_has_dropped_shield=dropped,.taskmaster_recover_shield_armor_timer=timer,.virtual_is_active_player=active_player};
#define U MARVEL_GRAB_UNAVAILABLE
#define F MARVEL_GRAB_FALSE
#define T MARVEL_GRAB_TRUE
#define CH MARVEL_GRAB_CHARACTER_BE_GRABBED
#define CAN MARVEL_GRAB_CHARACTER_CAN_GRAB
#define HE MARVEL_GRAB_HELA_BE_GRABBED
#define KL MARVEL_GRAB_KLAW_BE_GRABBED
#define TA MARVEL_GRAB_TASKMASTER_BE_GRABBED
#define WO MARVEL_GRAB_WORM_BE_GRABBED
#define PL MARVEL_GRAB_PLAYER_BE_GRABBED
#define BASE "QABGOIXR"
#define ATTACK "QABGOIXXVXNR"
#define PLAYER "QABGOIXRYfszrd"
static void check(Fixture*f,const char*t,MarvelGrabResult want){MarvelGrabResult r=marvel_original_character_grab_predicate(&ops,&common,f,&actor,f->method);if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
#define CHECK(t,r) check(&f,t,r)
int main(void){Fixture f=fresh(CH);CHECK(BASE,T);f=fresh(CH);f.active=false;CHECK("QA",F);f=fresh(CH);f.grabbable=false;CHECK("QAB",F);f=fresh(CH);f.ground=false;CHECK("QABGJHKT",F);f=fresh(CH);f.ground=false;f.jump=true;CHECK("QABGJOIXR",T);f=fresh(CH);f.ground=false;f.hurt=true;CHECK("QABGJHOIXR",T);f=fresh(CH);f.ground=false;f.knockdown=true;CHECK("QABGJHKOIXR",T);f=fresh(CH);f.ground=false;f.thrown=true;CHECK("QABGJHKTOIXR",T);f=fresh(CH);f.ko=true;CHECK("QABGO",F);f=fresh(CH);f.invulnerable=true;CHECK("QABGOI",F);f=fresh(CH);all_attacks(&f);CHECK(ATTACK,T);f=fresh(CH);all_attacks(&f);f.attack_invincible=true;CHECK("QABGOIXXV",F);f=fresh(CH);all_attacks(&f);f.attack_no_grab=true;CHECK("QABGOIXXVXN",F);f=fresh(CH);f.held=true;CHECK(BASE,F);f=fresh(CH);all_attacks(&f);f.attack_reads[1]=NULL;CHECK("QABGOIXX",U);f=fresh(CH);all_attacks(&f);f.attack_reads[2]=NULL;CHECK("QABGOIXXVX",U);
 f=fresh(CAN);CHECK("QC",T);f=fresh(CAN);f.can_grab=false;CHECK("QC",F);
 f=fresh(HE);CHECK("QABGOIXRS",T);f=fresh(HE);f.hela_state=true;CHECK("QABGOIXRSL",F);f=fresh(HE);f.hela_state=f.spinning=true;CHECK("QABGOIXRSL",T);
 f=fresh(KL);CHECK("QABGOIXRW",F);f=fresh(KL);f.vulnerable=true;CHECK("QABGOIXRW",T);
 f=fresh(TA);f.dropped=true;CHECK("QDM",F);f=fresh(TA);f.dropped=true;f.timer=NAN;f.active=false;CHECK("QDMP",T);f=fresh(TA);f.protected=true;CHECK("QDPABGOIXR",T);f=fresh(TA);f.protected=true;f.active=false;CHECK("QDPA",F);
 f=fresh(WO);CHECK("QABUOIX",T);f=fresh(WO);f.out_of_ground=false;CHECK("QABU",F);f=fresh(WO);all_attacks(&f);f.attack_no_grab=f.held=true;CHECK("QABUOIXXV",T);f=fresh(WO);all_attacks(&f);f.attack_invincible=true;CHECK("QABUOIXXV",F);
 f=fresh(PL);CHECK(PLAYER,T);f=fresh(PL);f.active_player=false;CHECK("QABGOIXRY",F);f=fresh(PL);f.null_fsm=true;CHECK("QABGOIXRYfs",U);f=fresh(PL);f.special=true;CHECK("QABGOIXRYfsz",F);f=fresh(PL);f.recovery=true;CHECK("QABGOIXRYfszr",F);f=fresh(PL);f.dead=true;CHECK(PLAYER,F);
 {const char*t=ATTACK;char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(CH);all_attacks(&f);f.fail=i;CHECK(p,U);}}
 {const char*t=PLAYER;char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(PL);f.fail=i;CHECK(p,U);}}
 printf("PASS %u original Character grab predicate cases\n",cases);return 0;}
