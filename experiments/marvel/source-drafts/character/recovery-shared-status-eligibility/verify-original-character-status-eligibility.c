#include "marvel_original_character_status_eligibility.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelStatusCharacter { int opaque; };
struct MarvelStatusEffect { int opaque; };
static MarvelStatusCharacter actor;
static MarvelStatusEffect effect;
static unsigned cases;
typedef struct Fixture {
    MarvelStatusEligibilityMethod method;
    bool ko,hurt,armor,cutscene;
    uint32_t resist;
    int32_t hp,type;
    const MarvelStatusEffect *e;
    unsigned n,fail;
    char trace[16];
} Fixture;
static Fixture fresh(MarvelStatusEligibilityMethod m) { Fixture f={0}; f.method=m; f.hurt=true; f.e=&effect; f.type=-123; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelStatusCharacter *a,MarvelStatusEligibilityMethod m) { Fixture *f=c; assert(a==&actor&&m==f->method); return step(f,'Q'); }
#define BOOL_GET(name,field,ch) static bool name(void *c,MarvelStatusCharacter *a,bool *v) { Fixture *f=c; assert(a==&actor); if(!step(f,ch)) return false; *v=f->field; return true; }
BOOL_GET(ko,ko,'K')
BOOL_GET(hurt,hurt,'H')
BOOL_GET(armor,armor,'A')
static bool resist(void *c,MarvelStatusCharacter *a,uint32_t *v) { Fixture *f=c; assert(a==&actor); if(!step(f,'R')) return false; *v=f->resist; return true; }
static bool hp(void *c,MarvelStatusCharacter *a,int32_t *v) { Fixture *f=c; assert(a==&actor); if(!step(f,'P')) return false; *v=f->hp; return true; }
static bool state(void *c,MarvelStatusCharacter *a,int32_t n,bool *v) { Fixture *f=c; assert(a==&actor&&n==1); if(!step(f,'S')) return false; *v=f->cutscene; return true; }
static bool type(void *c,const MarvelStatusEffect *e,int32_t *v) { Fixture *f=c; assert(e==&effect&&e==f->e); if(!step(f,'T')) return false; *v=f->type; return true; }
static const MarvelStatusEligibilityOps ops={qualify,ko,hurt,armor,resist,hp,state,type};
#define U MARVEL_STATUS_ELIGIBILITY_UNAVAILABLE
#define F MARVEL_STATUS_ELIGIBILITY_FALSE
#define T MARVEL_STATUS_ELIGIBILITY_TRUE
#define CS MARVEL_STATUS_CHARACTER_SONIC
#define CC MARVEL_STATUS_CHARACTER_COSMIC
#define CU MARVEL_STATUS_CHARACTER_UPDATE
#define ES MARVEL_STATUS_ENEMY_SONIC
#define EC MARVEL_STATUS_ENEMY_COSMIC
#define BS MARVEL_STATUS_BOSS_SONIC
#define PU MARVEL_STATUS_PLAYER_UPDATE
static void check(Fixture *f,const MarvelStatusEligibilityOps *o,const char *trace,MarvelStatusEligibilityResult expected) { MarvelStatusEligibilityResult r=marvel_original_character_status_eligibility(o,f,&actor,f->method,f->e); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(trace,r) check(&f,&ops,trace,r)
int main(void) {
    Fixture f=fresh(CS); CHECK("QK",T);
    f=fresh(CS); f.ko=true; CHECK("QK",F);
    f=fresh(CC); CHECK("QKH",T);
    f=fresh(CC); f.ko=true; CHECK("QK",F);
    f=fresh(CC); f.hurt=false; CHECK("QKH",F);
    f=fresh(ES); CHECK("QKAR",T);
    f=fresh(ES); f.ko=true; CHECK("QK",F);
    f=fresh(ES); f.armor=true; CHECK("QKA",F);
    f=fresh(ES); f.resist=8; CHECK("QKAR",F);
    f=fresh(ES); f.resist=16; CHECK("QKAR",T);
    f=fresh(ES); f.resist=0x80000000u; CHECK("QKAR",T);
    f=fresh(EC); CHECK("QKHR",T);
    f=fresh(EC); f.ko=true; CHECK("QK",F);
    f=fresh(EC); f.hurt=false; CHECK("QKH",F);
    f=fresh(EC); f.resist=16; CHECK("QKHR",F);
    f=fresh(EC); f.resist=8; CHECK("QKHR",T);
    f=fresh(BS); CHECK("QKARP",T);
    f=fresh(BS); f.hp=-1; CHECK("QKARP",T);
    f=fresh(BS); f.hp=1; CHECK("QKARP",F);
    f=fresh(BS); f.armor=true; CHECK("QKA",F);
    f=fresh(BS); f.resist=8; CHECK("QKAR",F);
    f=fresh(CU); CHECK("QKT",T);
    f=fresh(CU); f.ko=true; f.e=NULL; CHECK("QK",F);
    f=fresh(CU); f.e=NULL; CHECK("QK",U);
    f=fresh(PU); CHECK("QSKT",T);
    f=fresh(PU); f.cutscene=true; f.e=NULL; CHECK("QS",F);
    f=fresh(PU); f.ko=true; f.e=NULL; CHECK("QSK",F);
    f=fresh(PU); f.e=NULL; CHECK("QSK",U);
    f=fresh((MarvelStatusEligibilityMethod)0); CHECK("Q",U);
    { MarvelStatusEligibilityOps missing=ops; missing.enemy_elemental_resistance=NULL;
      f=fresh(ES); f.armor=true; check(&f,&missing,"QKA",F);
      f=fresh(ES); check(&f,&missing,"QKA",U); }
    { struct { MarvelStatusEligibilityMethod m; const char *t; } paths[]={{BS,"QKARP"},{EC,"QKHR"},{PU,"QSKT"}};
      unsigned j,i; char prefix[16]; for(j=0;j<sizeof paths/sizeof paths[0];++j) for(i=1;i<=strlen(paths[j].t);++i) { memcpy(prefix,paths[j].t,i); prefix[i]=0; f=fresh(paths[j].m); f.fail=i; CHECK(prefix,U); } }
    printf("PASS %u original Character status eligibility cases\n",cases); assert(cases==44); return 0;
}
