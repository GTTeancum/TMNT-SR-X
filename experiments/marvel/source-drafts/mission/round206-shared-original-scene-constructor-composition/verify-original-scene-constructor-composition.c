#include "marvel_original_scene_constructor_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[10];bool own,deny_phase,deny_receipt,swap_id,null_name;
 unsigned phase_checks,receipt_checks,new_ids,stores,bases,sets,used,fail;Ref backing;
 char trace[20];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool context_owns(void*v,const MarvelOriginalContextConstructorRef*r){F*f=v;return f->own&&eq(r->context,ref(f,0))&&eq(r->actual_constructor_occurrence,ref(f,1));}
static bool new_id(void*v,Ref*out){F*f=v;if(!visit(f,'N'))return false;*out=ref(f,2);f->new_ids++;return true;}
static bool store(void*v,Ref r,Ref id){F*f=v;assert(eq(r,ref(f,0))&&eq(id,ref(f,2))&&!f->bases);if(!visit(f,'S'))return false;f->backing=id;f->stores++;return true;}
static bool base(void*v,Ref r){F*f=v;assert(eq(r,ref(f,0))&&f->stores==1);if(!visit(f,'B'))return false;f->bases++;if(f->swap_id)f->backing=ref(f,3);return true;}
static bool field(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,0))&&f->bases==1);*out=f->backing;return visit(f,'F');}
static bool type(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,0)));*out=ref(f,4);return visit(f,'T');}
static bool name(void*v,Ref t,Ref*out){F*f=v;assert(eq(t,ref(f,4)));*out=f->null_name?(Ref){0}:ref(f,5);return visit(f,'M');}
static bool set_id(void*v,Ref id,Ref n){F*f=v;assert(eq(id,f->backing)&&eq(n,f->null_name?(Ref){0}:ref(f,5)));if(!visit(f,'I'))return false;f->sets++;return true;}
static MarvelOriginalRepresentativeResult context(F*f){
 MarvelOriginalContextConstructorOps o={f,context_owns,new_id,store,base,field,type,name,set_id};MarvelOriginalContextConstructorRef r={ref(f,0),ref(f,1)};
 return marvel_original_context_construct(&r,&o);
}
static unsigned check_context(F seed){
 F f=seed;assert(context(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"NSBFTMI")&&f.new_ids==1&&f.stores==1&&f.bases==1&&f.sets==1);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(context(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i&&!x.sets);n++;}
 return n;
}
static bool phase(void*v,const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*q,MarvelOriginalSceneCtorCompositionPhase p){F*f=v;assert(eq(r->scene,ref(f,0))&&q->scene==&f->id[0]&&p==MARVEL_ORIGINAL_CTOR_COMPOSE_AWAIT_ACTUAL_RETURN);f->phase_checks++;return !f->deny_phase;}
static bool receipt(void*v,const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*q,const MarvelOriginalSceneCtorReturnReceipt*s){F*f=v;assert(eq(r->actual_constructor_occurrence,ref(f,1))&&q->ready_backing==&f->id[2]&&s->actual_ready_backing==q->ready_backing);f->receipt_checks++;return !f->deny_receipt;}
int main(void){
 unsigned n=check_context((F){.own=true})+check_context((F){.own=true,.swap_id=true,.null_name=true});
 F f={.own=true};MarvelOriginalSceneConstructorRef r={ref(&f,0),ref(&f,1)};MarvelOriginalSceneReadyRef q={&f.id[0],&f.id[2],1};
 MarvelOriginalSceneCtorCompositionOps o={.ctx=&f,.owns_phase=phase,.owns_actual_constructor_return=receipt};
 MarvelOriginalSceneCtorReturnReceipt s={.scene=r.scene,.actual_constructor_occurrence=r.actual_constructor_occurrence,.actual_ready_backing=q.ready_backing,.original_ctor_method=13022,.original_return_il=0x01af,.source_returned=true};
 /* Structural receipt only. Never sent into observe_return or actual
  * constructor composition. No simulated complete source ctor. */
 assert(marvel_original_scene_ctor_return_receipt_qualifies(&r,&q,&o,&s)&&f.phase_checks==1&&f.receipt_checks==1&&!f.used);n++;
#define BAD(change) do{MarvelOriginalSceneCtorReturnReceipt x=s;change;unsigned p=f.phase_checks,a=f.receipt_checks;assert(!marvel_original_scene_ctor_return_receipt_qualifies(&r,&q,&o,&x)&&f.phase_checks==p&&f.receipt_checks==a);n++;}while(0)
 BAD(x.scene.lifetime++);BAD(x.actual_constructor_occurrence=ref(&f,3));BAD(x.actual_constructor_occurrence.lifetime++);BAD(x.actual_ready_backing=&f.id[3]);BAD(x.original_ctor_method=13169);BAD(x.original_return_il=0x0192);BAD(x.source_returned=false);
#undef BAD
 f.deny_phase=true;assert(!marvel_original_scene_ctor_return_receipt_qualifies(&r,&q,&o,&s)&&f.phase_checks==2&&f.receipt_checks==1);n++;
 f.deny_phase=false;f.deny_receipt=true;assert(!marvel_original_scene_ctor_return_receipt_qualifies(&r,&q,&o,&s)&&f.phase_checks==3&&f.receipt_checks==2);n++;
 MarvelOriginalSceneCtorComposition c={0};MarvelOriginalSceneReadyOwner ready={0};
 assert(marvel_original_scene_ctor_composition_begin(&c,&r,&q,&ready,&o)==MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE&&!c.begun&&!f.used);n++;
 assert(marvel_original_scene_ctor_composition_observe_return(&c,&s)==MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE&&!c.begun&&!f.used);n++;
 MarvelOriginalSceneConstructorOps pre={.ctx=&f};MarvelOriginalSceneHudTypeOps hud={.ctx=&f};MarvelOriginalSceneReadyOps ro={.ctx=&f};MarvelOriginalSceneConstructorTailOps tail={.ctx=&f};
 o.prefix=&pre;o.hud=&hud;o.ready_ops=&ro;o.tail=&tail;assert(mscc_contexts(&r,&q,&o));n++;
 ro.ctx=&f.id[3];assert(!mscc_contexts(&r,&q,&o));n++;
 ro.ctx=&f;q.lifetime++;assert(!mscc_contexts(&r,&q,&o));n++;
 printf("PASS %u original Context logical ctor and Scene ctor receipt/context cases (no full Scene ctor return)\n",n);
}
