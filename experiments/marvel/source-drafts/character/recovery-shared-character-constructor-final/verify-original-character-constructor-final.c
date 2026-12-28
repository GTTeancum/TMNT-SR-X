#include "marvel_original_character_constructor_final.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatedObjectCall A;
typedef struct F{char trace[20];unsigned n;bool prior,bad_base;}F;
static bool st(F*f,char k){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=k;return true;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return a->object==1&&a->source_visit==10&&first==0x3b9&&last==0x400&&st(f,'Q');}
static bool prebase(void*c,const A*a){F*f=c;(void)a;return st(f,'P')&&f->prior;}
static bool base_visit(void*c,const A*a,A*v){F*f=c;*v=(A){f->bad_base?2:a->object,11};return st(f,'V');}
static bool reject_base(void*c,const A*a,unsigned m){F*f=c;assert(a->object==1&&a->source_visit==11&&m==9027);return st(f,'A')&&false;}
static MarvelCharacterConstructorFinalResult final_run(F*f){
 const MarvelOriginalCharacterCtorSetterOps s={0};const MarvelCharacterMinHPOps h={.common=&s};
 const MarvelOriginalActor2dLifecycleOps life={.ctx=f};const MarvelOriginalActorConstructorOps actor={.ctx=f,.life=&life,.owns_body=reject_base};
 const MarvelOriginalActorCollisionBoxOps collision={.actor=&actor};const MarvelStatusListCtorOps status={0};
 const MarvelCharacterConstructorFinalOps o={.base=&actor,.collision=&collision,.health=&h,.status=&status,.owns_phase=phase,.completed_prebase=prebase,.base_ctor_visit=base_visit};const A a={1,10};return marvel_original_character_constructor_final(&o,f,&a);}
int main(void){
 F f={0};assert(final_run(&f)==MARVEL_CHARACTER_CTOR_NOT_STARTED&&!strcmp(f.trace,"QP"));
 f=(F){.prior=true,.bad_base=true};assert(final_run(&f)==MARVEL_CHARACTER_CTOR_INCOMPLETE&&!strcmp(f.trace,"QPV"));
 f=(F){.prior=true};assert(final_run(&f)==MARVEL_CHARACTER_CTOR_INCOMPLETE&&!strcmp(f.trace,"QPVA"));
 puts("PASS 3 original Character ctor final source gates (actual base refusal; no complete ctor)");return 0;
}
