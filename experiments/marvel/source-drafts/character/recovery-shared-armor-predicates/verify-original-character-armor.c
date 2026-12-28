#include "marvel_original_character_armor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelArmorCharacter { int opaque; };
struct MarvelArmorAttackStats { int opaque; };
static MarvelArmorCharacter actor;
static MarvelArmorAttackStats attack;
static unsigned cases;
typedef struct Fixture {
    MarvelArmorMethod method;
    bool is_player,has_attack,attack_armor,permanent,armor,no_ko,active,grudge,block,active_player,state,dropped;
    int32_t phase,hp;
    float timer;
    char trace[32]; unsigned n,fail;
} Fixture;
static Fixture fresh(MarvelArmorMethod m) { Fixture f={0}; f.method=m; f.active_player=true; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelArmorCharacter *a,MarvelArmorMethod m) { Fixture *f=c; assert(a==&actor&&m==f->method); return step(f,'Q'); }
#define BGET(name,field,ch) static bool name(void *c,MarvelArmorCharacter *a,bool *v) { Fixture *f=c; assert(a==&actor); if(!step(f,ch)) return false; *v=f->field; return true; }
BGET(is_player,is_player,'I')
BGET(permanent,permanent,'M')
BGET(armor,armor,'H')
BGET(no_ko,no_ko,'N')
BGET(active,active,'V')
BGET(grudge,grudge,'G')
BGET(block,block,'B')
BGET(active_player,active_player,'L')
BGET(dropped,dropped,'D')
static bool phase(void *c,MarvelArmorCharacter *a,int32_t *v) { Fixture *f=c; assert(a==&actor); if(!step(f,'P')) return false; *v=f->phase; return true; }
static bool current_attack(void *c,MarvelArmorCharacter *a,const MarvelArmorAttackStats **v) { Fixture *f=c; assert(a==&actor); if(!step(f,'A')) return false; *v=f->has_attack?&attack:NULL; return true; }
static bool attack_armor(void *c,const MarvelArmorAttackStats *a,bool *v) { Fixture *f=c; assert(a==&attack&&f->has_attack); if(!step(f,'X')) return false; *v=f->attack_armor; return true; }
static bool hp(void *c,MarvelArmorCharacter *a,int32_t *v) { Fixture *f=c; assert(a==&actor); if(!step(f,'R')) return false; *v=f->hp; return true; }
static bool state(void *c,MarvelArmorCharacter *a,int32_t n,bool *v) { Fixture *f=c; assert(a==&actor&&((f->method==MARVEL_ARMOR_VENOM_BOSS_CURRENT&&n==6)||(f->method==MARVEL_ARMOR_TASKMASTER_CURRENT&&n==33))); if(!step(f,'S')) return false; *v=f->state; return true; }
static bool timer(void *c,MarvelArmorCharacter *a,float *v) { Fixture *f=c; assert(a==&actor&&f->method==MARVEL_ARMOR_TASKMASTER_CURRENT); if(!step(f,'T')) return false; *v=f->timer; return true; }
static const MarvelArmorOps ops={qualify,phase,is_player,current_attack,attack_armor,permanent,armor,no_ko,hp,active,grudge,block,active_player,state,dropped,timer};
#define U MARVEL_ARMOR_UNAVAILABLE
#define F MARVEL_ARMOR_FALSE
#define T MARVEL_ARMOR_TRUE
#define CAN MARVEL_ARMOR_CHARACTER_CAN
#define BASE MARVEL_ARMOR_CHARACTER_CURRENT
#define ENEMY MARVEL_ARMOR_ENEMY_CURRENT
#define PLAYER MARVEL_ARMOR_PLAYER_CURRENT
#define VENOM MARVEL_ARMOR_VENOM_BOSS_CURRENT
#define TASK MARVEL_ARMOR_TASKMASTER_CURRENT
static void check(Fixture *f,const MarvelArmorOps *o,const char *trace,MarvelArmorResult expected) { MarvelArmorResult r=marvel_original_character_armor(o,f,&actor,f->method); if(r!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)expected); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(trace,r) check(&f,&ops,trace,r)
int main(void) {
    Fixture f=fresh(CAN); CHECK("QP",T);
    f=fresh(CAN); f.phase=3; f.is_player=true; CHECK("QPI",F);
    f=fresh(CAN); f.phase=3; CHECK("QPI",T);
    f=fresh(BASE); CHECK("QPAMHNR",F);
    f=fresh(BASE); f.has_attack=true; CHECK("QPAXMHNR",F);
    f=fresh(BASE); f.has_attack=f.attack_armor=true; CHECK("QPAXMHNRV",F);
    f=fresh(BASE); f.has_attack=f.attack_armor=f.active=true; CHECK("QPAXMHNRV",T);
    f=fresh(BASE); f.permanent=true; CHECK("QPAMRV",F);
    f=fresh(BASE); f.permanent=f.active=true; CHECK("QPAMRV",T);
    f=fresh(BASE); f.permanent=true; f.hp=1; CHECK("QPAMRV",T);
    f=fresh(BASE); f.armor=f.active=true; CHECK("QPAMHRV",T);
    f=fresh(BASE); f.no_ko=f.active=true; CHECK("QPAMHNRV",T);
    f=fresh(BASE); f.hp=1; CHECK("QPAMHNR",T);
    f=fresh(BASE); f.hp=-1; CHECK("QPAMHNR",F);
    f=fresh(BASE); f.phase=3; f.is_player=f.has_attack=f.attack_armor=f.active=true; CHECK("QPIMHNR",F);
    f=fresh(BASE); f.phase=3; f.has_attack=f.attack_armor=f.active=true; CHECK("QPIAXMHNRV",T);
    f=fresh(ENEMY); CHECK("QPAMHNRGB",F);
    f=fresh(ENEMY); f.grudge=true; CHECK("QPAMHNRG",T);
    f=fresh(ENEMY); f.block=true; CHECK("QPAMHNRGB",T);
    f=fresh(ENEMY); f.hp=1; CHECK("QPAMHNR",T);
    f=fresh(PLAYER); CHECK("QPAMHNRL",F);
    f=fresh(PLAYER); f.active_player=false; CHECK("QPAMHNRL",T);
    f=fresh(PLAYER); f.hp=1; CHECK("QPAMHNR",T);
    f=fresh(VENOM); f.state=true; CHECK("QS",T);
    f=fresh(VENOM); CHECK("QSPAMHNRGB",F);
    f=fresh(TASK); CHECK("QDSPAMHNRGB",F);
    f=fresh(TASK); f.dropped=true; CHECK("QDT",T);
    f=fresh(TASK); f.dropped=true; f.timer=-INFINITY; CHECK("QDT",T);
    f=fresh(TASK); f.dropped=true; f.timer=NAN; CHECK("QDTSPAMHNRGB",F);
    f=fresh(TASK); f.dropped=true; f.timer=1.0f; f.state=true; CHECK("QDTS",T);
    f=fresh(TASK); f.state=true; CHECK("QDS",T);
    f=fresh((MarvelArmorMethod)0); CHECK("Q",U);
    { MarvelArmorOps missing=ops; missing.attack_armor_active=NULL; f=fresh(BASE); f.hp=1; check(&f,&missing,"QPAMHNR",T); f=fresh(BASE); f.hp=1; f.permanent=true; check(&f,&missing,"QPAMR",U); }
    { const char *t="QPIAXMHNRV"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(BASE); f.phase=3; f.has_attack=f.attack_armor=true; f.fail=i; CHECK(prefix,U); } }
    { const char *t="QDTSPAMHNRGB"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(TASK); f.dropped=true; f.timer=NAN; f.fail=i; CHECK(prefix,U); } }
    { const char *t="QPAMHNRL"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(PLAYER); f.fail=i; CHECK(prefix,U); } }
    printf("PASS %u original Character armor predicate cases\n",cases); return 0;
}
