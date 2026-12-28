#include "marvel_original_character_reset_null_grab.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[128];unsigned n,fail,reads,instigator_reads,info_reads;bool prior_missing,local,wrong_target,wrong_player,flag;MarvelOriginalAnimatorRef target,instigator,player,info;}T;
static bool hit(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
static bool owns(A,unsigned m){assert(m==5379);return H('O');}
static bool prior(A){T*t=v;return H('P')&&!t->prior_missing;}
static bool ownsnull(A){return H('N');}
static bool target(A,MarvelOriginalAnimatorRef*r){T*t=v;*r=t->wrong_target&&t->reads++?99:t->target;return H('t');}
static bool assertion(A,bool value){assert(value);return H('A');}
static bool instigator(A,MarvelOriginalAnimatorRef target,MarvelOriginalAnimatorRef*out){T*t=v;assert(target==t->target);++t->instigator_reads;*out=t->instigator;return H('i');}
static bool player(A,MarvelOriginalAnimatorRef in,MarvelOriginalAnimatorRef*out){T*t=v;assert(in==t->instigator);*out=t->wrong_player?99:t->player;return H('p');}
static bool info(A,MarvelOriginalAnimatorRef in,MarvelOriginalAnimatorRef*out){T*t=v;assert(in==t->player);++t->info_reads;*out=t->info;return H('I');}
static bool local(A,MarvelOriginalAnimatorRef info,bool*out){T*t=v;assert(info==t->info);*out=t->local;return H('l');}
static bool force_sync(A,bool b){T*t=v;assert(b);t->flag=b;return H('F');}
static bool set_instigator(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef in){T*t=v;assert(r==t->target&&!in);t->instigator=in;return H('s');}
static bool clear_target(A,MarvelOriginalAnimatorRef r){T*t=v;assert(!r);t->target=r;return H('c');}
static bool impulse(A,MarvelOriginalThrownNullableField f){assert(f<=MARVEL_RESET_THROWN_DEPTH_IMPULSE);return H((char)('0'+f));}
static bool bounce(A){return H('b');}
static bool ref(A,MarvelOriginalCharacterResetGrabRefField f,MarvelOriginalAnimatorRef r){assert(!r&&f<=MARVEL_RESET_BURNING_FX);return H((char)('a'+f));}
static bool boolean(A,MarvelOriginalCharacterResetGrabBoolField f,bool b){assert(f<=MARVEL_RESET_WAS_STATE_INTERRUPTED&&b==(f==MARVEL_RESET_CAN_BE_MOVED_BY_CLIENT_ATTACK));return H((char)('W'+f));}
static bool run(T*t,bool phase)
{
    MarvelOriginalCharacterNullGrabOps g={t,ownsnull,target,assertion,instigator,player,info,local,force_sync,set_instigator,clear_target};
    MarvelOriginalCharacterResetNullGrabOps o={t,&g,owns,prior,impulse,bounce,ref,boolean};
    MarvelOriginalAnimatedObjectCall a={10,11};
    return phase?marvel_original_character_reset_null_grab(&o,&a):marvel_original_character_set_grab_target_null(&g,&a);
}
int main(void){
    unsigned cases=0;
    T t={.target=20,.instigator=30,.player=30,.info=40,.local=true};
    assert(run(&t,true)&&!t.target&&!t.instigator&&t.flag&&t.instigator_reads==2&&t.info_reads==2);
    const char *expected="OP012babcNttAttitipIIlFtstcdeWXfYZghi";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.target=20,.instigator=30,.player=30,.info=40,.local=true,.fail=i};assert(!run(&t,true)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){0};assert(run(&t,false)&&!strcmp(t.trace,"NtAtt"));++cases;
    t=(T){.target=20};assert(run(&t,false)&&!t.target&&!t.flag&&!strcmp(t.trace,"NttAttitc"));++cases;
    t=(T){.target=20,.instigator=30};assert(run(&t,false)&&!t.target&&!t.instigator&&!t.flag&&!strcmp(t.trace,"NttAttitiptstc"));++cases;
    t=(T){.target=20,.instigator=30,.player=30};assert(run(&t,false)&&!t.target&&!t.flag&&!strcmp(t.trace,"NttAttitipItstc"));++cases;
    t=(T){.target=20,.instigator=30,.player=30,.info=40};assert(run(&t,false)&&!t.target&&!t.flag&&!strcmp(t.trace,"NttAttitipIIltstc"));++cases;
    t=(T){.target=20,.wrong_target=true};assert(!run(&t,false)&&!strcmp(t.trace,"Ntt"));++cases;
    t=(T){.target=20,.instigator=30,.wrong_player=true};assert(!run(&t,false)&&!strcmp(t.trace,"NttAttitip"));++cases;
    t=(T){.prior_missing=true};assert(!run(&t,true)&&!strcmp(t.trace,"OP"));++cases;
    printf("PASS %u original Character.Reset retained null-grab cases\n",cases);
}
