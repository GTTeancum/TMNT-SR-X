#include "marvel_original_color_overlay_base_composition.h"
#include <assert.h>
#include <stdio.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[8];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
typedef struct F{bool allow_phase,allow_base_call,allow_padding;unsigned padding,base_admissions,receipt_denials,actual_calls;}F;
static F reset(void){F f={.allow_phase=true,.allow_base_call=true,.allow_padding=true};return f;}
static bool owner(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->allow_phase&&mgocc_same(r,R(0));}
static bool padding(void*p,MarvelOriginalRepresentativeRef r,int32_t n){F*f=p;assert(mgocc_same(r,R(0))&&n==32);++f->padding;return f->allow_padding;}
static bool derived_phase(void*p,const MarvelOriginalColorOverlayCtorRef*r,MarvelOriginalColorOverlayCompositionPhase ph){F*f=p;assert(mgocc_same(r->overlay,R(0))&&mgocc_same(r->occurrence,R(1))&&ph<=MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);return f->allow_phase;}
static bool actual_base_call(void*p,const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayBaseCall*b){F*f=p;assert(marvel_original_color_overlay_base_call_matches(r,b));++f->actual_calls;return f->allow_base_call;}
static bool derived_denied(void*p,const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayReturnReceipt*s){(void)p;(void)r;(void)s;assert(0&&"no derived source return fixture");return false;}
static bool base_phase(void*p,const MarvelOriginalGameObjectCtorRef*r,MarvelOriginalGameObjectCtorCompositionPhase ph){(void)p;assert(mgocc_same(r->object,R(0))&&mgocc_same(r->occurrence,R(2))&&ph<=MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE);return true;}
static bool base_denied(void*p,const MarvelOriginalGameObjectCtorRef*r){F*f=p;(void)r;++f->base_admissions;return false;}
static bool setter_denied(void*p,const MarvelOriginalGameObjectDisposedRef*r){(void)p;(void)r;assert(0&&"no actual setter source call");return false;}
static bool ctor_setter_denied(void*p,const MarvelOriginalGameObjectCtorBoundary*b,const MarvelOriginalGameObjectDisposedRef*r){(void)p;(void)b;(void)r;assert(0&&"no actual setter receipt");return false;}
static bool base_receipt_denied(void*p,const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalGameObjectCtorReturnReceipt*s){F*f=p;assert(marvel_original_game_object_ctor_return_structure_matches(r,d,s));++f->receipt_denials;return false;}
int main(void){
 F f=reset();MarvelOriginalColorOverlayCtorRef r={R(0),R(1)};
 MarvelOriginalColorOverlayBaseCall b={r,{R(0),R(2)},17653,9,9330};
 MarvelOriginalGameObjectDisposedRef d={R(0),R(3)};
 MarvelOriginalGameObjectCtorReturnReceipt base_return={b.base,d,9330,0xf8,9358,0xf3,true,true};
 MarvelOriginalColorOverlayReturnReceipt ret={r,base_return,17653,9,0xe,true};
 MarvelOriginalColorOverlayCtorOps prefix={&f,owner,padding,NULL};
 MarvelOriginalGameObjectCtorOps p={.ctx=&f,.owns_constructor=base_denied};
 MarvelOriginalGameObjectDisposedOps setter={.ctx=&f,.owns_setter=setter_denied};
 MarvelOriginalGameObjectCtorDisposedOps tail={&f,ctor_setter_denied,&setter};
 MarvelOriginalGameObjectCtorCompositionOps base={&f,base_phase,base_receipt_denied,&p,&tail};
 MarvelOriginalColorOverlayCompositionOps o={&f,derived_phase,actual_base_call,derived_denied,&prefix,&base};

 T(moco2_contexts(&r,&o));T(marvel_original_color_overlay_base_call_matches(&r,&b));T(marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&ret));
 MarvelOriginalColorOverlayBaseCall bad=b;bad.derived_method++;T(!marvel_original_color_overlay_base_call_matches(&r,&bad));bad=b;bad.call_il++;T(!marvel_original_color_overlay_base_call_matches(&r,&bad));
 bad=b;bad.base_method++;T(!marvel_original_color_overlay_base_call_matches(&r,&bad));bad=b;bad.actual.occurrence.lifetime++;T(!marvel_original_color_overlay_base_call_matches(&r,&bad));
 bad=b;bad.base.object=R(4);T(!marvel_original_color_overlay_base_call_matches(&r,&bad));bad=b;bad.base.occurrence=r.occurrence;T(!marvel_original_color_overlay_base_call_matches(&r,&bad));
 MarvelOriginalColorOverlayReturnReceipt wrong=ret;wrong.original_derived_method++;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));
 wrong=ret;wrong.original_base_call_il++;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));wrong=ret;wrong.original_derived_ret_il++;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));
 wrong=ret;wrong.source_returned=false;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));wrong=ret;wrong.actual.occurrence.lifetime++;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));
 wrong=ret;wrong.base_return.actual_constructor_returned=false;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));wrong=ret;wrong.base_return.nested_disposed.actual_setter_occurrence.lifetime++;T(!marvel_original_color_overlay_return_structure_matches(&r,&b,&d,&wrong));
 prefix.ctx=NULL;T(!moco2_contexts(&r,&o));prefix.ctx=&f;base.ctx=NULL;T(!moco2_contexts(&r,&o));base.ctx=&f;
 MarvelOriginalColorOverlayComposition c={0};f.allow_phase=false;
 T(marvel_original_color_overlay_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&!f.padding&&!c.begun);
 f.allow_phase=true;f.allow_padding=false;T(marvel_original_color_overlay_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&f.padding==1&&c.begun);
 f=reset();c=(MarvelOriginalColorOverlayComposition){0};
 T(marvel_original_color_overlay_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL&&f.padding==1&&!f.base_admissions);
 T(marvel_original_color_overlay_ctor_begin(&c,&r,&o)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&f.padding==1);
 bad=b;bad.call_il++;T(marvel_original_color_overlay_ctor_begin_base(&c,&bad)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&!f.base_admissions);
 f.allow_base_call=false;T(marvel_original_color_overlay_ctor_begin_base(&c,&b)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&!f.base_admissions);
 f.allow_base_call=true;T(marvel_original_color_overlay_ctor_begin_base(&c,&b)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&f.base_admissions==1&&c.phase==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);
 T(marvel_original_color_overlay_ctor_begin_base(&c,&b)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&f.base_admissions==1);
 T(marvel_original_color_overlay_ctor_resume_base_disposed(&c,&d)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);
 T(marvel_original_color_overlay_ctor_observe_base_return(&c,&base_return)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&!f.receipt_denials);
 T(marvel_original_color_overlay_ctor_observe_return(&c,&ret)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);
 /* Pure admission/failure fixture records, never observed actual result. */
 c=(MarvelOriginalColorOverlayComposition){.same=r,.call=b,.ops=&o,.begun=true,.phase=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN};
 c.base=(MarvelOriginalGameObjectCtorComposition){.same=b.base,.prefix_boundary={b.base,9330,0xf3,9358,true},.nested=d,.ops=&base,.phase=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN,.begun=true};
 T(moco2_base_state_matches(&c));
 c.base.same.occurrence.lifetime++;T(!moco2_base_state_matches(&c));T(marvel_original_color_overlay_ctor_observe_base_return(&c,&base_return)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&!f.receipt_denials);c.base.same=b.base;
 T(marvel_original_color_overlay_ctor_observe_base_return(&c,&base_return)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE&&f.receipt_denials==1&&c.phase==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);
 T(marvel_original_color_overlay_ctor_observe_return(&c,&ret)==MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE);
 printf("PASS %u original ColorOverlay shared base composition structural checks\n",checks);
}
