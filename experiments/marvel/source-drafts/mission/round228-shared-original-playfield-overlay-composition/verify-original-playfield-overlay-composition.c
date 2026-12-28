#include "marvel_original_playfield_overlay_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[16];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[32];size_t n,fail;bool own,call_allowed;unsigned child_calls,receipt_denials;}F;
static F reset(void){F f={.own=true,.call_allowed=true};return f;}
static bool step(F*f,char c){f->trace[f->n++]=c;return f->n!=f->fail;}
static bool ownpf(void*p,const MarvelOriginalPlayfieldCtorRef*r){return ((F*)p)->own&&eq(r->playfield,R(0))&&eq(r->occurrence,R(1));}
static bool ownrender(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(4));}
static bool ownchild(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&(eq(r,R(6))||eq(r,R(7)));}
#define NEW(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(id);return step(p,code);}
NEW(layers,'l',2) NEW(tilesets,'t',3) NEW(items,'i',5)
#define WRITE(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,R(id)));return step(p,code);}
WRITE(wlayers,'L',2) WRITE(wtilesets,'T',3) WRITE(wrender,'R',4)
static bool renderitems(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(4))&&eq(v,R(5)));return step(p,'I');}
static bool renderbase(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(4)));return step(p,'o');}
static MarvelOriginalRenderListCtorOps render;
static bool newrender(void*p,MarvelOriginalRepresentativeRef*out,const MarvelOriginalRenderListCtorOps**ops){*out=R(4);*ops=&render;return step(p,'r');}
static bool padding(void*p,MarvelOriginalRepresentativeRef r,int32_t n){assert(ownchild(p,r)&&n==32);return step(p,'p');}
static bool pfphase(void*p,const MarvelOriginalPlayfieldCtorRef*r,MarvelOriginalPlayfieldOverlayPhase ph){assert(ph<=MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE);return ownpf(p,r);}
static bool childcall(void*p,const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldOverlayCall*b){F*f=p;++f->child_calls;return ownpf(p,r)&&f->call_allowed&&marvel_original_playfield_overlay_call_matches(r,b,b->child_newobj_il==0x48);}
static bool childreturn_denied(void*p,const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldOverlayCall*b,const MarvelOriginalColorOverlayReturnReceipt*s){F*f=p;(void)r;(void)b;(void)s;++f->receipt_denials;return false;}
/* No actual child/base/return admitted by these fixture providers. */
static bool childphase(void*p,const MarvelOriginalColorOverlayCtorRef*r,MarvelOriginalColorOverlayCompositionPhase ph){(void)ph;return ownchild(p,r->overlay);}
static bool basecall_denied(void*p,const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayBaseCall*b){(void)p;(void)r;(void)b;return false;}
static bool derivedreturn_denied(void*p,const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayReturnReceipt*s){(void)p;(void)r;(void)s;return false;}
static bool basephase_denied(void*p,const MarvelOriginalGameObjectCtorRef*r,MarvelOriginalGameObjectCtorCompositionPhase ph){(void)p;(void)r;(void)ph;return false;}
static bool basereturn_denied(void*p,const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalGameObjectCtorReturnReceipt*s){(void)p;(void)r;(void)d;(void)s;return false;}
int main(void){
 F f=reset();MarvelOriginalPlayfieldCtorRef r={R(0),R(1)};
 MarvelOriginalPlayfieldOverlayCall bg={r,{R(6),R(8)},16502,0x22,17653},fg={r,{R(7),R(9)},16502,0x48,17653};
 render=(MarvelOriginalRenderListCtorOps){&f,ownrender,items,renderitems,renderbase};
 MarvelOriginalPlayfieldCtorOps source={.ctx=&f,.owns_constructor=ownpf,.new_layer_list=layers,.write_layer_list=wlayers,.new_tilesets_list=tilesets,.write_tilesets_list=wtilesets,.new_render_list_receiver=newrender,.write_render_list=wrender};
 MarvelOriginalColorOverlayCtorOps prefix={&f,ownchild,padding,NULL};
 MarvelOriginalGameObjectCtorCompositionOps base={.ctx=&f,.owns_phase=basephase_denied,.owns_actual_constructor_return=basereturn_denied};
 MarvelOriginalColorOverlayCompositionOps child={&f,childphase,basecall_denied,derivedreturn_denied,&prefix,&base};
 MarvelOriginalPlayfieldOverlayCompositionOps ops={&f,pfphase,childcall,childreturn_denied,&source,&child};
 T(mopfoc_contexts(&r,&ops));
 T(marvel_original_playfield_overlay_call_matches(&r,&bg,false));T(marvel_original_playfield_overlay_call_matches(&r,&fg,true));
 T(!marvel_original_playfield_overlay_call_matches(&r,&bg,true));T(!marvel_original_playfield_overlay_call_matches(&r,&fg,false));
 MarvelOriginalPlayfieldOverlayCall bad=bg;bad.actual.occurrence.lifetime++;T(!marvel_original_playfield_overlay_call_matches(&r,&bad,false));bad=bg;bad.parent_method++;T(!marvel_original_playfield_overlay_call_matches(&r,&bad,false));bad=bg;bad.child_method++;T(!marvel_original_playfield_overlay_call_matches(&r,&bad,false));bad=bg;bad.child.overlay=r.playfield;T(!marvel_original_playfield_overlay_call_matches(&r,&bad,false));bad=bg;bad.child.occurrence=r.occurrence;T(!marvel_original_playfield_overlay_call_matches(&r,&bad,false));
 MarvelOriginalPlayfieldOverlayComposition c={0};T(marvel_original_playfield_overlay_ctor_begin(&c,&r,&ops,true)==MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND&&!strcmp(f.trace,"lLtTriIoR")&&!f.child_calls);
 T(marvel_original_playfield_overlay_ctor_begin(&c,&r,&ops,true)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&!strcmp(f.trace,"lLtTriIoR"));
 T(marvel_original_playfield_overlay_ctor_begin_child(&c,&fg)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&!f.child_calls);
 f.call_allowed=false;T(marvel_original_playfield_overlay_ctor_begin_child(&c,&bg)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&f.child_calls==1&&!strcmp(f.trace,"lLtTriIoR"));
 f.call_allowed=true;T(marvel_original_playfield_overlay_ctor_begin_child(&c,&bg)==MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND_RETURN&&!strcmp(f.trace,"lLtTriIoRp"));
 T(c.child.phase==MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL&&mopfoc_child_matches(&c));
 T(marvel_original_playfield_overlay_ctor_finish_child(&c,NULL)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&!f.receipt_denials&&!strcmp(f.trace,"lLtTriIoRp"));
 /* Structural fixture receipt only. No independent parent actual
  * return authority. Do not observe any fake child/base success. */
 MarvelOriginalGameObjectCtorRef br={R(6),R(10)};
 MarvelOriginalGameObjectDisposedRef dr={R(6),R(11)};
 c.child.call=(MarvelOriginalColorOverlayBaseCall){bg.child,br,17653,9,9330};c.child.base.nested=dr;
 MarvelOriginalColorOverlayReturnReceipt receipt={bg.child,{br,dr,9330,0xf8,9358,0xf3,true,true},17653,9,0xe,true};
 T(marvel_original_color_overlay_return_structure_matches(&bg.child,&c.child.call,&dr,&receipt));
 T(marvel_original_playfield_overlay_ctor_finish_child(&c,&receipt)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&f.receipt_denials==1&&!strcmp(f.trace,"lLtTriIoRp"));
 c.child.same.occurrence.lifetime++;T(!mopfoc_child_matches(&c));T(marvel_original_playfield_overlay_ctor_finish_child(&c,&receipt)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&f.receipt_denials==1);
 /* Distinct source allocation eligibility is a pure structural guard,
  * not proof that either real child has returned. */
 c.background=bg;c.background_finished=true;T(mopfoc_distinct_after_background(&c,&fg));bad=fg;bad.child.overlay=bg.child.overlay;T(!mopfoc_distinct_after_background(&c,&bad));bad=fg;bad.child.occurrence=bg.child.occurrence;T(!mopfoc_distinct_after_background(&c,&bad));
 for(size_t i=1;i<=9;i++){f=reset();f.fail=i;c=(MarvelOriginalPlayfieldOverlayComposition){0};T(marvel_original_playfield_overlay_ctor_begin(&c,&r,&ops,false)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&f.n==i&&!f.child_calls);}
 f=reset();source.ctx=NULL;c=(MarvelOriginalPlayfieldOverlayComposition){0};T(marvel_original_playfield_overlay_ctor_begin(&c,&r,&ops,false)==MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE&&!f.n);source.ctx=&f;
 printf("PASS %u original Playfield overlay child composition structural checks\n",checks);
}
