#include "marvel_original_player_init_tail.h"
#pragma GCC diagnostic push
/* Renaming original main removes its special implicit return rule. It is
 * retained solely to reuse frozen opaque constructor fixtures, never called. */
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main original_r201_test_main
#include "../recovery-r201-shared-combat-ring-constructor/test_combat_ring_constructor.c"
#undef main
#pragma GCC diagnostic pop
typedef struct Outer {T r;char trace[128];unsigned n,fail;bool editor,prior_missing,missing_trail,null_hud,null_button,null_attack;MarvelOriginalAnimatorRef hud,button,thrown;} Outer;
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
static bool outer_step(Outer*t,char c){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define U(c) (assert(a->object==20&&a->source_visit==21),outer_step(v,c))
static bool tailown(A,unsigned m){assert(m==9592||m==893);return U(m==9592?'O':'R');}
static bool prior(A){Outer*t=v;return U('P')&&!t->prior_missing;}
static bool same(A,MOJumpActor**p){*p=&owner;return U('a');}
static bool newring(A,MOCombatRing**r){*r=&ring;return U('n');}
static bool claimring(A,MOCombatRing*r,MOJumpActor*p,const MOOriginalCombatRingConstructorOps*o,const MORingConstructorOccurrence**out){assert(r==&ring&&p==&owner&&o);*out=&q;return U('q');}
static bool storering(A,MOCombatRing*r){Outer*t=v;assert(r==&ring&&t->r.added==10&&t->r.fields==10&&t->r.tokens==5);return U('S');}
static bool cm(A,MarvelOriginalAnimatorRef*out){*out=30;return U('C');}
static bool edit(A,MarvelOriginalAnimatorRef r,bool*out){Outer*t=v;assert(r==30);*out=t->editor;return U('e');}
static bool trail(A,MarvelOriginalAnimatorRef*out){*out=31;return U('t');}
static bool anim(A,MarvelOriginalAnimatorRef*out){*out=32;return U('A');}
static bool animvisit(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorCall*out){assert(r==32);*out=(MarvelOriginalAnimatorCall){r,33};return U('V');}
static bool animdata(void*v,const MarvelOriginalAnimatorCall*c,MarvelOriginalAnimatorRef*out){assert(c->animator==32&&c->source_visit==33);*out=34;return outer_step(v,'d');}
static bool indexed(A,MarvelOriginalAnimatorRef r,bool*out){assert(r==34);*out=true;return U('i');}
static bool trailinit(A,MarvelOriginalAnimatorRef r,bool b){Outer*t=v;assert(r==31&&b);return U('T')&&!t->missing_trail;}
static bool literal(A,MarvelOriginalPlayerInitTailLiteral l,MarvelOriginalAnimatorRef*out){*out=40+l;return U('L');}
static bool loadmenu(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef p,bool f,bool g,MarvelOriginalAnimatorRef*out){Outer*t=v;assert(r==30&&p==40&&f&&!g);*out=t->null_hud?0:50;return U('l');}
static bool storehud(A,MarvelOriginalAnimatorRef r){Outer*t=v;t->hud=r;return U('H');}
static bool hudget(A,MarvelOriginalAnimatorRef*out){Outer*t=v;*out=t->hud;return U('h');}
static bool menuget(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef n,MarvelOriginalAnimatorRef*out){Outer*t=v;assert(r==50&&n==41);*out=t->null_button?0:51;return U('g');}
static bool castbutton(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){*out=r;return U('b');}
static bool storebutton(A,MarvelOriginalAnimatorRef r){Outer*t=v;t->button=r;return U('B');}
static bool menuinit(A,MarvelOriginalAnimatorRef r){assert(r==50);return U('I');}
static bool menureset(A,MarvelOriginalAnimatorRef r){assert(r==50);return U('r');}
static bool attacklist(A,MarvelOriginalAnimatorRef*out){*out=60;return U('k');}
static bool attackvisit(A,MarvelOriginalAnimatorRef r,MOAttackLookupCall*out){assert(r==60);*out=(MOAttackLookupCall){r,61};return U('v');}
#define LQ void*v,const MOAttackLookupCall*c
#define X(ch) (assert(c->list==60&&c->source_visit==61),outer_step(v,ch))
static bool ownslookup(LQ,MarvelOriginalStandardAttackRef n){assert(n==42);return X('o');}
static bool closure(LQ,MarvelOriginalStandardAttackRef*out){*out=62;return X('c');}
static bool capture(void*v,MarvelOriginalStandardAttackRef r,MarvelOriginalStandardAttackRef n){assert(r==62&&n==42);return outer_step(v,'x');}
static bool items(LQ,MarvelOriginalStandardAttackRef*out){*out=63;return X('j');}
static bool predicate(LQ,MarvelOriginalStandardAttackRef r,unsigned m,MarvelOriginalStandardAttackRef*out){assert(r==62&&m==11059);*out=64;return X('p');}
static bool find(LQ,MarvelOriginalStandardAttackRef r,MarvelOriginalStandardAttackRef p,const MOOriginalAttackLookupOps*o,MarvelOriginalStandardAttackRef*out){Outer*t=v;assert(r==63&&p==64&&o);*out=t->null_attack?0:65;return X('f');}
static bool attackinit(LQ,MarvelOriginalStandardAttackRef r){assert(r==65);return X('u');}
static bool castattack(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){*out=r;return U('y');}
static bool storeattack(A,MarvelOriginalAnimatorRef r){Outer*t=v;t->thrown=r;return U('s');}
static bool tailrun(Outer*t){
    T*rt=&t->r;rt->mode=1;
    MOOriginalCombatAddSlotOps add={rt,ownadd,slotsfield,slotid,writeslot};
    MOOriginalCombatReallocateOps re={rt,ownre,holdersfield,clearholders,cooldownfield,clearcooldowns,settings,tokens,gameinfo,difficulty,writetokens,readtokens,newholders,writeholders,capholders,newcooldowns,writecooldowns,capcooldowns};
    MOOriginalCombatRingConstructorOps o={rt,&add,&re,owns,newslots,storeslots,objectctor,storeowner,settings,attackoffset,waitoffset,vec,mul,newattack,newwait,claimadd,storefield,attacks,gameinfo,difficulty,storemax,claimre};
    MarvelOriginalAnimatorQueryOps aq={.ctx=t,.animation_data=animdata};
    MOOriginalAttackLookupOps al={.ctx=t,.owns_lookup=ownslookup,.new_display_class=closure,.store_captured_name=capture,.items=items,.new_predicate=predicate,.list_find=find,.attack_init_virtual=attackinit};
    MarvelOriginalPlayerInitTailOps x={t,&o,&aq,&al,tailown,prior,same,newring,claimring,storering,cm,edit,trail,anim,animvisit,indexed,trailinit,literal,loadmenu,storehud,hudget,menuget,castbutton,storebutton,menuinit,menureset,attacklist,attackvisit,castattack,storeattack};
    return marvel_original_player_init_tail(&x,&(MarvelOriginalAnimatedObjectCall){20,21});
}
int main(void){
    unsigned cases=0;Outer t={.editor=true};assert(tailrun(&t)&&!strcmp(t.trace,"OPanqSCeR")&&t.r.fields==10);++cases;
    t=(Outer){0};assert(tailrun(&t)&&t.hud==50&&t.button==51&&t.thrown==65);const char *expected="OPanqSCetAVdiTCLlHhLgbBhIhrkLvocxjpfuysR";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(Outer){.fail=i};assert(!tailrun(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(Outer){.prior_missing=true};assert(!tailrun(&t)&&!strcmp(t.trace,"OP")&&!t.r.n);++cases;
    t=(Outer){.missing_trail=true};assert(!tailrun(&t)&&t.trace[t.n-1]=='T'&&!t.hud);++cases;
    t=(Outer){.null_hud=true};assert(!tailrun(&t)&&t.trace[t.n-1]=='L'&&!t.hud);++cases;
    t=(Outer){.null_button=true,.null_attack=true};assert(tailrun(&t)&&!t.button&&!t.thrown&&!strchr(t.trace,'u'));++cases;
    t=(Outer){.r={.fail=20}};assert(!tailrun(&t)&&!strcmp(t.trace,"OPanq")&&!t.hud);++cases;
    printf("PASS %u original Player.Init tail composition cases\n",cases);
}
