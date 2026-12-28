#include "marvel_original_character_attack_antic_end.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    unsigned n,fail,cases,reads,impulses;
    char trace[64];
    bool null_first,ground,bypass,stationary,stationary_move,flipped,vertical;
    MarvelOriginalAttackImpulse first,second;
} T;
#define SIG void *v,const MarvelOriginalCharacterStartCall *c
static bool hit(T *t,const MarvelOriginalCharacterStartCall *c,char id)
{
    assert(c->actor==31 && c->source_visit==72);
    assert(t->n<sizeof(t->trace)-1);
    t->trace[t->n++]=id;
    return t->n!=t->fail;
}
#define CB(name,id) static bool name(SIG){return hit(v,c,id);}
CB(owns,'O') CB(vertical_apply,'V')
static bool phase(SIG,int32_t p){assert(p==2);return hit(v,c,'P');}
static bool row(SIG,MarvelOriginalCharacterStartRef *r){T*t=v;*r=(t->null_first && !t->reads)?0:100+t->reads; t->reads++;return hit(t,c,'R');}
static bool typed(SIG,MarvelOriginalCharacterStartRef r){T*t=v;assert(r==99+t->reads);return hit(t,c,'T');}
#define B(name,id,field) static bool name(SIG,bool *b){T*t=v;*b=t->field;return hit(t,c,id);}
B(ground,'G',ground) B(stationary,'S',stationary) B(flipped,'F',flipped)
#define BR(name,id,field) static bool name(SIG,MarvelOriginalCharacterStartRef r,bool *b){T*t=v;assert(r==99+t->reads);*b=t->field;return hit(t,c,id);}
BR(bypass,'B',bypass) BR(stationary_move,'M',stationary_move) BR(vertical,'D',vertical)
static bool impulse(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalAttackImpulse *i)
{T*t=v;assert(r==99+t->reads);*i=t->impulses++?t->second:t->first;return hit(t,c,'I');}
static bool init(SIG,MarvelOriginalAttackImpulse i,MarvelOriginalCharacterStartVec3 d)
{T*t=v;assert(i.speed==t->second.speed && i.deceleration==t->second.deceleration);
assert(d.x==(t->flipped?-1.f:1.f) && d.y==0.f && d.z==0.f);
assert(!!signbit(d.y)==t->flipped && !!signbit(d.z)==t->flipped);return hit(t,c,'N');}
static bool apply(SIG,MarvelOriginalCharacterStartRef r){assert(!r);return hit(v,c,'A');}
static bool run(T*t)
{
    const MarvelOriginalCharacterStartCall c={31,72};
    MarvelOriginalCharacterStartAttackOps s={.ctx=t,.owns_typed_melee_attack=typed,
        .set_current_attack_phase=phase,.apply_attack_vertical_movement=vertical_apply};
    MarvelOriginalCharacterUpdateAttackOps u={.ctx=t,.shared=&s,.current_attack=row};
    MarvelOriginalAttackAnticEndOps o={.ctx=t,.update=&u,.owns_antic_end_body=owns,
        .is_on_ground=ground,.bypass_ground_check=bypass,.horizontal_displacement=impulse,
        .is_stationary=stationary,.displacement_when_stationary=stationary_move,
        .horizontal_flipped=flipped,.initialize_pushback=init,.apply_pushback=apply,
        .vertical_movement_delivery=vertical};
    return marvel_original_character_attack_antic_end(&o,&c);
}
static unsigned cases;
static void check(T t,const char *expected)
{
    assert(run(&t));assert(!strcmp(t.trace,expected));cases++;
}
int main(void)
{
    check((T){.null_first=true},"OPR");
    check((T){0},"OPRGRTBRTD");
    check((T){.vertical=true},"OPRGRTBRTDV");
    check((T){.ground=true},"OPRGRTIRTD");
    check((T){.bypass=true},"OPRGRTBRTIRTD");
    check((T){.ground=true,.first={1,0},.stationary=true},"OPRGRTISRTMRTD");
    check((T){.ground=true,.first={0,1},.second={2,3}},"OPRGRTISRTIFNARTD");
    check((T){.ground=true,.first={NAN,0},.second={2,3},.flipped=true},"OPRGRTISRTIFNARTD");
    const T full={.bypass=true,.stationary=true,.stationary_move=true,.first={1,0},
        .second={8,7},.vertical=true,.flipped=true};
    const char *trace="OPRGRTBRTISRTMRTIFNARTDV";
    check(full,trace);
    for(unsigned n=1;n<=strlen(trace);n++){
        T t=full;t.fail=n;assert(!run(&t));assert(t.n==n && !strncmp(t.trace,trace,n));cases++;
    }
    assert(marvel_original_impulse_is_empty((MarvelOriginalAttackImpulse){0,-0.f}));cases++;
    assert(!marvel_original_impulse_is_empty((MarvelOriginalAttackImpulse){0,NAN}));cases++;
    assert(!marvel_original_impulse_is_empty((MarvelOriginalAttackImpulse){NAN,0}));cases++;
    assert(!marvel_original_impulse_is_empty((MarvelOriginalAttackImpulse){INFINITY,0}));cases++;
    assert(!marvel_original_character_attack_antic_end(NULL,NULL));cases++;
    printf("PASS %u original shared attack antic end host cases\n",cases);
}
