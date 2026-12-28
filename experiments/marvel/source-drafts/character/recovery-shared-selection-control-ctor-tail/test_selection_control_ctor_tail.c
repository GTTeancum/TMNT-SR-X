#include "marvel_original_selection_control_ctor_tail.h"
#define main canonical_indexed_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main
static const int sound2=42;
typedef struct T {F f;char trace[80];unsigned n,fail,ids,sounds,flags,icalls;MarvelOriginalAnimationIDCall current;} T;
static void tr(T*t,char ch){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=ch;t->trace[t->n]=0;}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==33&&m==15327);tr(t,'X');return true;}
static bool prior(void*x,const MarvelOriginalAnimatedObjectCall*a){T*t=x;assert(a->object==33&&a->source_visit==9);tr(t,'P');return t->fail!=1;}
static bool emptyid(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimId f,MarvelOriginalAnimationIDRef*r){T*t=x;(void)a;tr(t,'e');*r=777+(unsigned)f;return true;}
static bool na(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimId f,MarvelOriginalAnimationIDCall*r){T*t=x;(void)a;tr(t,(char)('a'+f));*r=(MarvelOriginalAnimationIDCall){100+f,200+f};if(t->fail==2&&f==1)r->id=100;t->current=*r;return true;}
static bool qualifies(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimId f,const MarvelOriginalAnimationIDCall*r){T*t=x;(void)a;(void)f;return r->id==t->current.id&&r->source_visit==t->current.source_visit;}
static bool aidown(void*x,const MarvelOriginalAnimationIDCall*a,unsigned m){T*t=x;assert(a->id==t->current.id&&a->source_visit==t->current.source_visit);assert(m==17050||m==16778||m==9157);++t->icalls;return true;}
static bool idx(void*x,const MarvelOriginalAnimationIDCall*a,int32_t n){T*t=x;assert(a->id==t->current.id&&n==-1);++t->icalls;return true;}
static bool gen(void*x,const MarvelOriginalAnimationIDCall*a,bool named,MarvelOriginalAnimationIDRef v){T*t=x;assert(a->id==t->current.id&&named&&v==777+a->id-100);++t->icalls;return t->fail!=3;}
static bool sa(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimId f,MarvelOriginalAnimationIDRef r){T*t=x;(void)a;assert(r==100+(unsigned)f);tr(t,(char)('A'+f));++t->ids;return true;}
static bool flag(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorFlag f,bool b){T*t=x;(void)a;assert(b);tr(t,(char)('Q'+f));++t->flags;return true;}
static bool vec(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorOffset f,float u,float v,MarvelOriginalVector2*out){T*t=x;(void)a;static const float xs[]={0,-13,-13,70},ys[]={16,-8,-8,-5};assert(u==xs[f]&&v==ys[f]);tr(t,'v');*out=(MarvelOriginalVector2){u,v};return true;}
static bool sv(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorOffset f,MarvelOriginalVector2 v){T*t=x;(void)a;(void)v;tr(t,(char)('0'+f));return !(t->fail==4&&f==1);}
static bool ns(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorSound f,MarvelOriginalRepresentativeRef*r){T*t=x;(void)a;tr(t,(char)('m'+f));*r=R(f==0||t->fail==5?&id_obj:&sound2);return true;}
static bool qs(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorSound f,MarvelOriginalRepresentativeRef r){(void)x;(void)a;return r.object==(f==0?&id_obj:&sound2);}
static bool ss(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorSound f,MarvelOriginalRepresentativeRef r){T*t=x;(void)a;assert(r.object==(f==0?&id_obj:&sound2));tr(t,(char)('M'+f));++t->sounds;return true;}
static bool soundown(void*x,MarvelOriginalRepresentativeRef r,MarvelOriginalIndexedCtorClass k,bool named){return owns_collection(x,r)&&k==MARVEL_ORIGINAL_INDEXED_CTOR_SOUND&&!named;}
int main(void){T t={.f={.indexed=true}};MarvelOriginalCollectionIdEmptyOps getter={.ctx=&t.f,.owns_collection_id=owns_collection,.read_id_value=typed_get};MarvelOriginalCollectionStringOps c=ops;c.setter.collection.ctx=&t.f;c.setter.collection.get_default_value=default_value;c.owns_indexed_id=owns_indexed;c.owns_network_channel_id=owns_network;c.owns_cosmic_cube_id=owns_cosmic;c.write_index=index_write;c.write_channel=channel_write;c.base_object_ctor=object_ctor;c.indexed_getter=&getter;c.source_string_inequality=inequality;MarvelOriginalIndexedCtorEntryOps indexed={&c,soundown};MarvelOriginalAnimationIDOps fields={.ctx=&t,.store_anim_index=idx};MarvelOriginalAnimationIDConstructorOps ids={.ctx=&t,.fields=&fields,.owns_body=aidown,.generic_collection_string_ctor=gen};MarvelSelectionControlCtorTailOps o={.animation_id=&ids,.indexed=&indexed,.owns_body=own,.completed_prefix=prior,.interned_empty=emptyid,.new_animation_id=na,.owns_new_animation_id=qualifies,.store_animation_id=sa,.store_flag=flag,.vector_ctor=vec,.store_offset=sv,.new_sound_id=ns,.owns_new_sound_id=qs,.store_sound_id=ss};MarvelOriginalAnimatedObjectCall a={33,9};unsigned cases=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++cases;}while(0)
CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.ids==4&&t.icalls==20&&t.flags==3&&t.sounds==1&&t.f.writes==1,"XPeaAebBQecCedDRSv0v1v2v3mMn");
t=(T){.f={.indexed=true},.fail=1};CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.ids==0,"XP");
t=(T){.f={.indexed=true},.fail=2};CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.ids==1,"XPeaAeb");
t=(T){.f={.indexed=true},.fail=3};CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.ids==0,"XPea");
t=(T){.f={.indexed=true},.fail=4};CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.sounds==0,"XPeaAebBQecCedDRSv0v1");
t=(T){.f={.indexed=true},.fail=5};CK(!marvel_original_selection_control_ctor_tail(&o,&t,&a)&&t.sounds==1,"XPeaAebBQecCedDRSv0v1v2v3mMn");
t=(T){.f={.indexed=true}};CK(!marvel_original_selection_control_ctor_prebase(&o,&t,&a)&&t.ids==0,"X");
printf("PASS %u SelectionMenuControl prebase-tail bounded source checks\n",cases);return 0;}
