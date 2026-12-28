#include "marvel_original_damage_state.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateActor { int opaque; };
struct MarvelDamageStateTaker { int opaque; };
struct MarvelDamageStateHealthStat { int opaque; };
static MarvelDamageStateActor actor;
static MarvelDamageStateTaker takers[3];
static MarvelDamageStateHealthStat stats[3];
static unsigned cases;
typedef struct Fixture {
    bool direct, null_taker, null_stat, can_hurt, invulnerable, visible, state2, state3;
    MarvelDamageStateActorMethod am;
    MarvelDamageStateTakerMethod tm;
    MarvelDamageStateFieldOwner owner;
    int32_t hp;
    float timer;
    unsigned n,fail;
    char trace[16];
} Fixture;
static Fixture fresh(MarvelDamageStateActorMethod m,MarvelDamageStateFieldOwner o) { Fixture f={0}; f.am=m; f.owner=o; f.hp=1; f.can_hurt=true; f.visible=true; return f; }
static Fixture direct(MarvelDamageStateTakerMethod m) { Fixture f=fresh(MARVEL_DAMAGE_CHARACTER_DEAD,MARVEL_DAMAGE_FIELD_CHARACTER); f.direct=true; f.tm=m; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify_actor(void *c,MarvelDamageStateActor *a,MarvelDamageStateActorMethod m) { Fixture *f=c; assert(a==&actor&&!f->direct&&m==f->am); return step(f,'A'); }
static bool qualify_taker(void *c,MarvelDamageStateTaker *a,MarvelDamageStateTakerMethod m) { Fixture *f=c; assert(a==&takers[f->owner]&&f->direct&&m==f->tm); return step(f,'Q'); }
static bool taker(void *c,MarvelDamageStateActor *a,MarvelDamageStateFieldOwner o,MarvelDamageStateTaker **v) { Fixture *f=c; assert(a==&actor&&o==f->owner); if(!step(f,"CHS"[o])) return false; *v=f->null_taker?NULL:&takers[o]; return true; }
static bool stat(void *c,MarvelDamageStateTaker *t,const MarvelDamageStateHealthStat **v) { Fixture *f=c; assert(t==&takers[f->owner]); if(!step(f,'L')) return false; *v=f->null_stat?NULL:&stats[f->owner]; return true; }
static bool hp(void *c,const MarvelDamageStateHealthStat *h,int32_t *v) { Fixture *f=c; assert(h==&stats[f->owner]); if(!step(f,'P')) return false; *v=f->hp; return true; }
#define TGET(name,field,ch) static bool name(void *c,MarvelDamageStateTaker *t,bool *v) { Fixture *f=c; assert(t==&takers[f->owner]); if(!step(f,ch)) return false; *v=f->field; return true; }
TGET(hurt,can_hurt,'B')
TGET(invulnerable,invulnerable,'I')
static bool timer(void *c,MarvelDamageStateTaker *t,float *v) { Fixture *f=c; assert(t==&takers[f->owner]); if(!step(f,'T')) return false; *v=f->timer; return true; }
static bool visible(void *c,MarvelDamageStateActor *a,bool *v) { Fixture *f=c; assert(a==&actor); if(!step(f,'V')) return false; *v=f->visible; return true; }
static bool state(void *c,MarvelDamageStateActor *a,int32_t n,bool *v) { Fixture *f=c; assert(a==&actor&&(n==2||n==3)); if(!step(f,n==2?'2':'3')) return false; *v=n==2?f->state2:f->state3; return true; }
static const MarvelDamageStateOps ops={qualify_actor,qualify_taker,taker,stat,hp,hurt,invulnerable,timer,visible,state};
#define C MARVEL_DAMAGE_FIELD_CHARACTER
#define H MARVEL_DAMAGE_FIELD_HAZARD
#define S MARVEL_DAMAGE_FIELD_STATUE
#define U MARVEL_DAMAGE_STATE_UNAVAILABLE
#define F MARVEL_DAMAGE_STATE_FALSE
#define T MARVEL_DAMAGE_STATE_TRUE
static void check(Fixture *f,const MarvelDamageStateOps *o,const char *trace,MarvelDamageStateResult expected) { MarvelDamageStateResult r=f->direct?marvel_original_damage_taker_state(o,f,&takers[f->owner],f->tm):marvel_original_damage_actor_state(o,f,&actor,f->am); if(r!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)expected); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(trace,r) check(&f,&ops,trace,r)
int main(void) {
    Fixture f=direct(MARVEL_DAMAGE_TAKER_DEAD); CHECK("QLP",F);
    f=direct(MARVEL_DAMAGE_TAKER_DEAD); f.hp=0; CHECK("QLP",T);
    f=direct(MARVEL_DAMAGE_TAKER_DEAD); f.hp=INT32_MIN; CHECK("QLP",T);
    f=direct(MARVEL_DAMAGE_TAKER_DEAD); f.null_stat=true; CHECK("QL",U);
    f=direct(MARVEL_DAMAGE_TAKER_CAN_BE_HURT); f.hp=0; CHECK("QB",T);
    f=direct(MARVEL_DAMAGE_TAKER_CAN_BE_HURT); f.can_hurt=false; CHECK("QB",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE); f.timer=1.0f; CHECK("QI",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE); f.invulnerable=true; CHECK("QI",T);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); CHECK("QT",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); f.timer=1.0f; CHECK("QT",T);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); f.timer=-0.0f; CHECK("QT",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); f.timer=-1.0f; CHECK("QT",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); f.timer=NAN; CHECK("QT",F);
    f=direct(MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER); f.timer=INFINITY; CHECK("QT",T);
    f=fresh(MARVEL_DAMAGE_CHARACTER_DEAD,C); CHECK("ACLP",F);
    f=fresh(MARVEL_DAMAGE_CHARACTER_KO,C); f.hp=0; CHECK("ACLP",T);
    f=fresh(MARVEL_DAMAGE_CHARACTER_INVULNERABLE,C); f.invulnerable=true; CHECK("ACI",T);
    f=fresh(MARVEL_DAMAGE_CHARACTER_CAN_BE_HURT,C); f.hp=0; CHECK("ACB",T);
    f=fresh(MARVEL_DAMAGE_PLAYER_CAN_BE_HURT,C); f.can_hurt=false; CHECK("ACB",F);
    f=fresh(MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C); CHECK("ACBV",T);
    f=fresh(MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C); f.visible=false; CHECK("ACBV",F);
    f=fresh(MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C); f.can_hurt=false; CHECK("ACB",F);
    f=fresh(MARVEL_DAMAGE_HAZARD_DEAD,H); f.hp=-1; CHECK("AHLP",T);
    f=fresh(MARVEL_DAMAGE_HAZARD_INVULNERABLE,H); CHECK("AHI",F);
    f=fresh(MARVEL_DAMAGE_HAZARD_CAN_BE_HURT,H); CHECK("AHB",T);
    f=fresh(MARVEL_DAMAGE_STATUE_DEAD,S); CHECK("ASLP",F);
    f=fresh(MARVEL_DAMAGE_STATUE_DEAD,S); f.hp=0; CHECK("ASLP",T);
    f=fresh(MARVEL_DAMAGE_STATUE_CAN_BE_HURT,S); f.can_hurt=false; CHECK("ASB",F);
    f=fresh(MARVEL_DAMAGE_STATUE_INVULNERABLE,S); f.state2=true; f.null_taker=true; CHECK("A2",T);
    f=fresh(MARVEL_DAMAGE_STATUE_INVULNERABLE,S); f.state3=true; CHECK("A23",T);
    f=fresh(MARVEL_DAMAGE_STATUE_INVULNERABLE,S); f.invulnerable=true; CHECK("A23",F);
    f=fresh(MARVEL_DAMAGE_CHARACTER_CAN_BE_HURT,C); f.null_taker=true; CHECK("AC",U);
    f=fresh(MARVEL_DAMAGE_CHARACTER_KO,C); f.null_stat=true; CHECK("ACL",U);
    f=fresh((MarvelDamageStateActorMethod)0,C); CHECK("A",U);
    f=direct((MarvelDamageStateTakerMethod)0); CHECK("Q",U);
    { MarvelDamageStateOps missing=ops; missing.virtual_visible_on_screen=NULL; f=fresh(MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C); f.can_hurt=false; check(&f,&missing,"ACB",F); f=fresh(MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C); check(&f,&missing,"ACB",U); }
    { struct { MarvelDamageStateActorMethod m; MarvelDamageStateFieldOwner o; const char *trace; } paths[]={{MARVEL_DAMAGE_CHARACTER_DEAD,C,"ACLP"},{MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT,C,"ACBV"},{MARVEL_DAMAGE_STATUE_INVULNERABLE,S,"A23"},{MARVEL_DAMAGE_HAZARD_INVULNERABLE,H,"AHI"}}; unsigned i,j; char prefix[16];
      for(j=0;j<sizeof paths/sizeof paths[0];++j) for(i=1;i<=strlen(paths[j].trace);++i) { memcpy(prefix,paths[j].trace,i); prefix[i]=0; f=fresh(paths[j].m,paths[j].o); f.fail=i; CHECK(prefix,U); } }
    { const char *t="QLP"; unsigned i; char prefix[16]; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=direct(MARVEL_DAMAGE_TAKER_DEAD); f.fail=i; CHECK(prefix,U); } }
    printf("PASS %u original retained damage-state query cases\n",cases); return 0;
}
