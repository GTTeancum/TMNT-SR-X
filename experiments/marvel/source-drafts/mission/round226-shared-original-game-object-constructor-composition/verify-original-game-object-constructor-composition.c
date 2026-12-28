#include "marvel_original_game_object_constructor_composition.h"
#include <assert.h>
#include <stdio.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[8];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
typedef struct F{bool phase_allowed;unsigned phases,receipts,ctor_admissions,setter_admissions;}F;
static bool phase(void*p,const MarvelOriginalGameObjectCtorRef*r,MarvelOriginalGameObjectCtorCompositionPhase ph)
{F*f=p;assert(mgocc_same(r->object,R(0))&&mgocc_same(r->occurrence,R(1)));assert(ph<=MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE);++f->phases;return f->phase_allowed;}
static bool receipt_denied(void*p,const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalGameObjectCtorReturnReceipt*s)
{F*f=p;++f->receipts;assert(marvel_original_game_object_ctor_return_structure_matches(r,d,s));return false;}
/* No valid runtime provider in this fixture. In particular we never
 * allow actual constructor/actor lifecycle callbacks or source return. */
static bool ctor_denied(void*p,const MarvelOriginalGameObjectCtorRef*r)
{F*f=p;(void)r;++f->ctor_admissions;return false;}
static bool disposed_denied(void*p,const MarvelOriginalGameObjectDisposedRef*r)
{F*f=p;(void)r;++f->setter_admissions;return false;}
static bool nested_denied(void*p,const MarvelOriginalGameObjectCtorBoundary*b,const MarvelOriginalGameObjectDisposedRef*r)
{(void)p;(void)b;(void)r;assert(0&&"not an actual setter dispatch");return false;}
int main(void){
 F f={.phase_allowed=true};
 MarvelOriginalGameObjectCtorRef r={R(0),R(1)};MarvelOriginalGameObjectDisposedRef d={R(0),R(2)};
 MarvelOriginalGameObjectCtorBoundary b={r,9330,0xf3,9358,true};
 MarvelOriginalGameObjectCtorReturnReceipt s={r,d,9330,0xf8,9358,0xf3,true,true};
 MarvelOriginalGameObjectCtorOps p={.ctx=&f,.owns_constructor=ctor_denied};
 MarvelOriginalGameObjectDisposedOps setter={.ctx=&f,.owns_setter=disposed_denied};
 MarvelOriginalGameObjectCtorDisposedOps tail={&f,nested_denied,&setter};
 MarvelOriginalGameObjectCtorCompositionOps o={&f,phase,receipt_denied,&p,&tail};
 T(mgocc_contexts(&r,&o));T(mgocc_prefix_matches(&r,&b));T(mgocc_nested_matches(&r,&d));
 T(marvel_original_game_object_ctor_return_structure_matches(&r,&d,&s));
 T(!marvel_original_game_object_ctor_return_receipt_qualifies(&r,&d,&o,&s)&&f.receipts==1);
 /* All otherwise structurally valid fixture receipts are denied actual
  * source authority; never pass one as an observed runtime success. */
 MarvelOriginalGameObjectCtorReturnReceipt x=s;
 x.actual.object=R(3);T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));x=s;x.actual.occurrence.lifetime++;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.nested_disposed.object=R(3);T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.nested_disposed.actual_setter_occurrence.lifetime++;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.original_ctor_method++;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.original_ret_il--;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.original_setter_method++;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.original_setter_call_il++;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.actual_setter_returned=false;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 x=s;x.actual_constructor_returned=false;T(!marvel_original_game_object_ctor_return_structure_matches(&r,&d,&x));
 MarvelOriginalGameObjectDisposedRef bad=d;bad.actual_setter_occurrence=r.occurrence;T(!mgocc_nested_matches(&r,&bad));
 bad=d;bad.object=R(3);T(!mgocc_nested_matches(&r,&bad));bad=d;bad.actual_setter_occurrence.lifetime=0;T(!mgocc_nested_matches(&r,&bad));
 MarvelOriginalGameObjectCtorBoundary wrong=b;wrong.method++;T(!mgocc_prefix_matches(&r,&wrong));
 wrong=b;wrong.call_il++;T(!mgocc_prefix_matches(&r,&wrong));wrong=b;wrong.callee++;T(!mgocc_prefix_matches(&r,&wrong));
 wrong=b;wrong.disposed=false;T(!mgocc_prefix_matches(&r,&wrong));wrong=b;wrong.actual.occurrence.lifetime++;T(!mgocc_prefix_matches(&r,&wrong));
 p.ctx=NULL;T(!mgocc_contexts(&r,&o));p.ctx=&f;setter.ctx=NULL;T(!mgocc_contexts(&r,&o));setter.ctx=&f;
 o.owns_actual_constructor_return=NULL;T(!mgocc_contexts(&r,&o));o.owns_actual_constructor_return=receipt_denied;
 tail.owns_actual_ctor_setter=NULL;T(!mgocc_contexts(&r,&o));tail.owns_actual_ctor_setter=nested_denied;
 f.phase_allowed=false;T(!marvel_original_game_object_ctor_return_receipt_qualifies(&r,&d,&o,&s)&&f.receipts==1);
 MarvelOriginalGameObjectCtorComposition c={0};
 T(marvel_original_game_object_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&!c.begun&&!f.ctor_admissions);
 f.phase_allowed=true;T(marvel_original_game_object_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&c.begun&&f.ctor_admissions==1);
 T(marvel_original_game_object_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.ctor_admissions==1);
 T(marvel_original_game_object_ctor_resume_disposed(&c,&d)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&!f.setter_admissions);
 T(marvel_original_game_object_ctor_observe_return(&c,&s)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.receipts==1);
 /* Pure admission/failure structural records only, no actual call. */
 c=(MarvelOriginalGameObjectCtorComposition){.same=r,.prefix_boundary=b,.ops=&o,.phase=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED,.begun=true};
 bad=d;bad.actual_setter_occurrence=r.occurrence;
 T(marvel_original_game_object_ctor_resume_disposed(&c,&bad)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&!f.setter_admissions);
 c.prefix_boundary.call_il++;T(marvel_original_game_object_ctor_resume_disposed(&c,&d)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&!f.setter_admissions);c.prefix_boundary.call_il--;
 T(marvel_original_game_object_ctor_resume_disposed(&c,&d)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.setter_admissions==1&&c.phase==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE);
 T(marvel_original_game_object_ctor_resume_disposed(&c,&d)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.setter_admissions==1);
 /* Positive structure, explicitly denied actual receipt: no source
  * return may be observed from this fixture. */
 c=(MarvelOriginalGameObjectCtorComposition){.same=r,.prefix_boundary=b,.nested=d,.ops=&o,.phase=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN,.begun=true};
 T(marvel_original_game_object_ctor_observe_return(&c,&s)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.receipts==2&&c.phase==MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN);
 c.prefix_boundary.callee++;T(marvel_original_game_object_ctor_observe_return(&c,&s)==MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE&&f.receipts==2);
 printf("PASS %u original GameObject2d ctor composition structural checks\n",checks);
}
