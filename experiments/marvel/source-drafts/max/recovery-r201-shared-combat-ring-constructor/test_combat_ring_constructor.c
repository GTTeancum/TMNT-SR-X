#include "marvel_original_combat_ring_constructor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOCombatRing {int dummy;};struct MOCombatRingSlot {int32_t id;};
struct MOCombatRingSlots {int dummy;};struct MOCombatTokenHolders {int dummy;};struct MOCombatTokenCooldowns {int dummy;};
struct MOCombatGameInfo {int dummy;};struct MOJumpActor {int dummy;};struct MOJumpSettings {int dummy;};
struct MORingConstructorOccurrence {int dummy;};struct MORingAddSlotOccurrence {int dummy;};struct MORingReallocateOccurrence {int dummy;};
static MOCombatRing ring;static MOCombatRingSlot slots[10];static MOCombatRingSlots ar,wrongar;static MOCombatTokenHolders holders;static MOCombatTokenCooldowns cooldowns;
static MOCombatGameInfo gi;static MOJumpActor owner;static MOJumpSettings gs;
static MORingConstructorOccurrence q;static MORingAddSlotOccurrence addq;static MORingReallocateOccurrence rq;
typedef struct T{char trace[256];unsigned n,fail,settings,created,added,fields;bool wrong_array,alias;int32_t max,tokens,mode;MOCombatTokenHolders*h;MOCombatTokenCooldowns*c;} T;
static bool step(T*t,char c){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define H(c) step(v,c)
#define R void*v,MOCombatRing*r
#define RR assert(r==&ring)
static bool owns(R,const MORingConstructorOccurrence*p,MOJumpActor*a){RR;assert(p==&q&&a==&owner);return H('O');}
static bool newslots(R,int32_t n,MOCombatRingSlots**out){RR;assert(n==10);*out=&ar;return H('A');}
static bool storeslots(R,MOCombatRingSlots*a){RR;assert(a==&ar);return H('a');}
static bool objectctor(R){RR;return H('B');}
static bool storeowner(R,MOJumpActor*a){RR;assert(a==&owner);return H('P');}
static bool settings(void*v,MOJumpSettings**out){T*t=v;++t->settings;*out=&gs;return H('G');}
static bool attackoffset(void*v,MOJumpSettings*s,MORingAttackOffset k,float*out){T*t=v;assert(s==&gs&&(unsigned)k==t->created/2);*out=10.f+(float)k;return H('o');}
static bool waitoffset(void*v,MOJumpSettings*s,MOJumpVec2*out){assert(s==&gs);*out=(MOJumpVec2){2.f,3.f};return H('w');}
static bool vec(void*v,float x,float y,MOJumpVec2*out){T*t=v;unsigned i=t->created-6;assert(i<4&&x==(i%2?1.f:-1.f)&&y==(i>=2?1.f:-1.f));*out=(MOJumpVec2){x,y};return H('v');}
static bool mul(void*v,MOJumpVec2 a,MOJumpVec2 b,MOJumpVec2*out){assert(a.x==2.f&&a.y==3.f);*out=(MOJumpVec2){a.x*b.x,a.y*b.y};return H('m');}
static bool newattack(R,int32_t pri,float dir,int32_t id,float off,int32_t layer,MOCombatRingSlot**out){
    T*t=v;RR;assert(pri==0&&(unsigned)id==t->created&&dir==(id%2?1.f:-1.f)&&off==10.f+(float)(id/2)&&layer==(1<<(id/2)));slots[id].id=id;
    ++t->created;*out=t->alias&&id==1?&slots[0]:&slots[id];return H('C');}
static bool newwait(R,int32_t pri,MOJumpVec2 pos,int32_t id,int32_t layer,MOCombatRingSlot**out){
    T*t=v;RR;const int ids[]={6,8,7,9};unsigned i=t->created-6;
    assert(i<4&&pri==2&&id==ids[i]&&layer==1&&pos.x==(i%2?2.f:-2.f)&&pos.y==(i>=2?3.f:-3.f));++t->created;slots[id].id=id;*out=&slots[id];return H('W');}
static bool claimadd(R,const MORingConstructorOccurrence*p,MORingSlotKind k,MOCombatRingSlot*s,const MORingAddSlotOccurrence**out){T*t=v;RR;assert(p==&q&&s&&k==(t->created<=6?MO_RING_ATTACK_SLOT:MO_RING_WAIT_SLOT));*out=&addq;return H('Q');}
static bool ownadd(R,const MORingAddSlotOccurrence*p,MORingSlotKind k,MOCombatRingSlot*s){RR;assert(p==&addq&&s&&(k==MO_RING_ATTACK_SLOT||k==MO_RING_WAIT_SLOT));return H('q');}
static bool slotsfield(R,MOCombatRingSlots**out){T*t=v;RR;*out=t->wrong_array?&wrongar:&ar;return H('f');}
static bool slotid(void*v,MOCombatRingSlot*s,int32_t*out){*out=s->id;return H('i');}
static bool writeslot(void*v,MOCombatRingSlots*a,int32_t i,MOCombatRingSlot*s){T*t=v;assert(a==&ar&&s==&slots[i]);++t->added;return H('s');}
static bool storefield(R,MORingSlotField f,MOCombatRingSlot*s){T*t=v;RR;const int ids[]={0,1,2,3,4,5,6,8,7,9};assert((unsigned)f==t->fields&&s==&slots[ids[t->fields++]]);return H('S');}
static bool attacks(void*v,MOJumpSettings*s,MOOriginalDifficultyInt*out){assert(s==&gs);*out=(MOOriginalDifficultyInt){2,4,6};return H('D');}
static bool gameinfo(void*v,MOCombatGameInfo**out){*out=&gi;return H('g');}
static bool difficulty(void*v,MOCombatGameInfo*g,int32_t*out){T*t=v;assert(g==&gi);*out=t->mode;return H('d');}
static bool storemax(R,int32_t n){T*t=v;RR;t->max=n;return H('M');}
static bool claimre(R,const MORingConstructorOccurrence*p,const MOOriginalCombatReallocateOps*o,const MORingReallocateOccurrence**out){RR;assert(p==&q&&o);*out=&rq;return H('E');}
static bool ownre(R,const MORingReallocateOccurrence*p){RR;assert(p==&rq);return H('e');}
static bool holdersfield(R,MOCombatTokenHolders**out){T*t=v;RR;*out=t->h;return H('h');}
static bool clearholders(void*v,MOCombatTokenHolders*h){assert(h==&holders);return H('H');}
static bool cooldownfield(R,MOCombatTokenCooldowns**out){T*t=v;RR;*out=t->c;return H('c');}
static bool clearcooldowns(void*v,MOCombatTokenCooldowns*c){assert(c==&cooldowns);return H('C');}
static bool tokens(void*v,MOJumpSettings*s,MOOriginalDifficultyInt*out){assert(s==&gs);*out=(MOOriginalDifficultyInt){3,5,7};return H('T');}
static bool writetokens(R,int32_t n){T*t=v;RR;t->tokens=n;return H('t');}
static bool readtokens(R,int32_t*n){T*t=v;RR;*n=t->tokens;return H('r');}
static bool newholders(void*v,MOCombatTokenHolders**out){*out=&holders;return H('N');}
static bool writeholders(R,MOCombatTokenHolders*h){T*t=v;RR;t->h=h;return H('n');}
static bool capholders(void*v,MOCombatTokenHolders*h,int32_t n){T*t=v;assert(h==&holders&&n==t->tokens);return H('K');}
static bool newcooldowns(void*v,MOCombatTokenCooldowns**out){*out=&cooldowns;return H('U');}
static bool writecooldowns(R,MOCombatTokenCooldowns*c){T*t=v;RR;t->c=c;return H('u');}
static bool capcooldowns(void*v,MOCombatTokenCooldowns*c,int32_t n){T*t=v;assert(c==&cooldowns&&n==t->tokens);return H('k');}
static bool run(T*t){
    MOOriginalCombatAddSlotOps add={t,ownadd,slotsfield,slotid,writeslot};
    MOOriginalCombatReallocateOps re={t,ownre,holdersfield,clearholders,cooldownfield,clearcooldowns,settings,tokens,gameinfo,difficulty,writetokens,readtokens,newholders,writeholders,capholders,newcooldowns,writecooldowns,capcooldowns};
    MOOriginalCombatRingConstructorOps o={t,&add,&re,owns,newslots,storeslots,objectctor,storeowner,settings,attackoffset,waitoffset,vec,mul,newattack,newwait,claimadd,storefield,attacks,gameinfo,difficulty,storemax,claimre};
    return marvel_original_combat_ring_constructor(&o,&ring,&q,&owner);
}
int main(void){
    unsigned cases=0; T t={.mode=1};assert(run(&t)&&t.max==4&&t.tokens==5&&t.settings==12&&t.created==10&&t.fields==10&&t.added==10);
    const char *expected="OAaBPGoCQqfisSGoCQqfisSGoCQqfisSGoCQqfisSGoCQqfisSGoCQqfisSGwvmWQqfisSGwvmWQqfisSGwvmWQqfisSGwvmWQqfisSGDgdMEehcGTgdthNnhrKcUucrk";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.mode=1,.fail=i};assert(!run(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.mode=0};assert(run(&t)&&t.max==2&&t.tokens==3);++cases;
    t=(T){.mode=2};assert(run(&t)&&t.max==6&&t.tokens==7);++cases;
    t=(T){.mode=99};assert(run(&t)&&t.max==0&&t.tokens==0);++cases;
    t=(T){.wrong_array=true};assert(!run(&t)&&t.added==0);++cases;
    t=(T){.alias=true};assert(!run(&t)&&t.created==2&&t.added==1);++cases;
    t=(T){0}; MOOriginalCombatAddSlotOps a={&t,ownadd,slotsfield,slotid,writeslot};
    MOCombatRingSlot *result=0; slots[7].id=7;
    assert(marvel_original_combat_ring_add_slot(&a,&ring,&addq,MO_RING_WAIT_SLOT,&slots[7],&result)&&result==&slots[7]&&!strcmp(t.trace,"qfis"));++cases;
    t=(T){0};result=&slots[7];assert(!marvel_original_combat_ring_add_slot(&a,&ring,&addq,(MORingSlotKind)99,&slots[7],&result)&&!result&&!t.n);++cases;
    printf("PASS %u original CombatRing constructor and generic AddSlot cases\n",cases);
}
