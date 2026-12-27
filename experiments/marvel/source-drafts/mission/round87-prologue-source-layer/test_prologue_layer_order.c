/* Host callback-order fixture only; no native constructor, actor behavior,
 * registered context, stage selection or gameplay is executed. */
#include "marvel_product_prologue_layer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CAP 80
typedef struct Fixture {
 MarvelProductPrologueLayer layer;
 Scene scene;
 MarvelPrologueLayerItem items[CAP];
 SceneObject body[CAP];
 MarvelProductPrologueDistinctActor distinct[CAP];
 int wrapper[CAP],token;
 size_t count,ct,read,set,templ,app,reg,init,reset,post,visible,removed;
 unsigned phase;
 bool deny_distinct;
} Fixture;
static const ObjectVT test_vt={0};
static bool gate(void*x,const MarvelProductPrologueLayer*l,MarvelPrologueLayerVisit v,unsigned r){Fixture*f=x;return l==&f->layer&&f->phase==(unsigned)v&&(v==MARVEL_PROLOGUE_LAYER_RESET?r==1:!r);}
static bool owns(void*x,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;size_t k=i->member-1;return k<CAP&&i->incarnation==1&&i->data==&f->wrapper[k]&&i->body==&f->body[k];}
static bool count(void*x,const MarvelProductPrologueLayer*l,size_t*n){(void)l;*n=((Fixture*)x)->count;return true;}
static bool readitem(void*x,const MarvelProductPrologueLayer*l,size_t k,MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;if(k>=f->count)return false;*i=f->items[k];return true;}
static bool ctor(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void**p){Fixture*f=x;size_t k=f->ct;assert(l->constructing_row==a&&k==f->count&&k==f->app&&k<CAP);*p=&f->wrapper[k];++f->ct;return true;}
static bool readbody(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*p,MarvelPrologueLayerItem*i){Fixture*f=x;size_t k=f->read;assert(k+1==f->ct&&p==&f->wrapper[k]&&l->constructing_row==a);f->body[k].vt=&test_vt;*i=(MarvelPrologueLayerItem){.data=p,.body=&f->body[k],.typed=a,.member=k+1,.incarnation=1,.saveable=true};++f->read;return true;}
static bool normal(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*p,MarvelPrologueLayerItem*i){assert(a->type!=MARVEL_COOKED_STAGE_ENEMY_GRABBER&&a->type!=MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER);return readbody(x,l,a,p,i);}
static bool precise(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*p,MarvelPrologueLayerItem*i,MarvelCookedStageType t){Fixture*f=x;assert(a->type==t);if(f->deny_distinct)return false;if(!readbody(x,l,a,p,i))return false;size_t k=i->member-1;
 i->distinct=&f->distinct[k];*i->distinct=(MarvelProductPrologueDistinctActor){.typed=a,.body=i->body,.scene=l->scene,.actual_stage_owner=l->stage_owner,.context=l->context,.stage_ticket=l->stage_ticket,.scene_id=l->scene_id,.source_ordinal=k,.member=i->member,.incarnation=1,.prepared=true};
 assert(marvel_product_prologue_layer_owns_distinct_visit(l,i->distinct,MARVEL_PROLOGUE_DISTINCT_CONSTRUCTED,0));return true;}
static bool grab(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*p,MarvelPrologueLayerItem*i){return precise(x,l,a,p,i,MARVEL_COOKED_STAGE_ENEMY_GRABBER);}
static bool spawn(void*x,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*p,MarvelPrologueLayerItem*i){return precise(x,l,a,p,i,MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER);}
static bool set(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(i->member==f->read&&f->set+1==f->read);++f->set;return true;}
static bool templ(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(i->member==f->set&&f->templ+1==f->set);++f->templ;return true;}
static bool app(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(i->member==f->templ&&f->app+1==f->templ);size_t k=f->count++;f->items[k]=*i;i->body->index=(int)k;f->scene.objects[k]=i->body;f->scene.objectCount=(int)f->count;++f->app;return true;}
static bool tail(void*x,MarvelProductPrologueLayer*l){Fixture*f=x;return f->count==l->catalog->object_count;}
static bool simple(void*x,MarvelProductPrologueLayer*l){(void)x;(void)l;return true;}
static bool setscene(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;if(l->phase==MARVEL_PROLOGUE_LAYER_REGISTER){assert(i->member==++f->reg);}else{assert(i->member==f->app-f->reset);}return true;}
static bool registered(void*x,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){(void)x;(void)l;return i->member!=0;}
static bool attach(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;assert(f->reg==f->app&&marvel_product_prologue_layer_owns_distinct_visit(l,i->distinct,MARVEL_PROLOGUE_DISTINCT_ATTACH,0));i->distinct->attached=true;return true;}
static bool vi(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(i->member==++f->init);i->body->initialized=true;return true;}
static bool vr(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(i->member==f->app-f->reset++);return true;}
static bool vp(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(f->reset==f->app&&i->member==f->app-f->post++);return true;}
static bool rem(void*x,MarvelProductPrologueLayer*l,size_t k,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;assert(k+1==f->count&&i->data==f->items[k].data);--f->count;--f->scene.objectCount;++f->removed;return true;}
static bool un(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){(void)x;(void)l;return !i->saveable;}
static bool needs(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i,bool*v){Fixture*f=x;(void)l;assert(f->post==f->app);*v=true;return i->member==f->visible+1;}
static bool vis(void*x,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){Fixture*f=x;(void)l;return i->member==++f->visible;}
/* Unlinked leaf stubs only for orchestration fixture; actual R86 compiled separately. */
static Fixture *fixture;
bool marvel_product_prologue_distinct_init(MarvelProductPrologueDistinctActor*a){Fixture*f=fixture;assert(marvel_product_prologue_layer_owns_distinct_visit(&f->layer,a,MARVEL_PROLOGUE_DISTINCT_INIT,0));return vi(f,&f->layer,&f->items[a->member-1]);}
bool marvel_product_prologue_distinct_reset(MarvelProductPrologueDistinctActor*a,unsigned r){Fixture*f=fixture;assert(marvel_product_prologue_layer_owns_distinct_visit(&f->layer,a,MARVEL_PROLOGUE_DISTINCT_RESET,r));return vr(f,&f->layer,&f->items[a->member-1]);}
bool marvel_product_prologue_distinct_post_reset(MarvelProductPrologueDistinctActor*a,unsigned r){Fixture*f=fixture;assert(marvel_product_prologue_layer_owns_distinct_visit(&f->layer,a,MARVEL_PROLOGUE_DISTINCT_POST_RESET,r));return vp(f,&f->layer,&f->items[a->member-1]);}
static const MarvelProductPrologueLayerOps base={.owns_visit=gate,.owns_concrete_class=owns,.owns_item=owns,.read_count=count,.read_item=readitem,.construct_data=ctor,.read_concrete=normal,.read_enemy_grabber=grab,.read_breakable_spawner=spawn,.set_game_object=set,.set_empty_template=templ,.append_data=app,.read_actual_scene_tail=tail,.clear_registry=simple,.set_scene=setscene,.attach_distinct=attach,.owns_registered_item=registered,.base_init=simple,.virtual_init=vi,.base_reset=simple,.clear_names_and_collision_bounds=simple,.virtual_unspawn=un,.virtual_uninit=un,.remove_at=rem,.virtual_reset=vr,.virtual_post_reset=vp,.read_needs_visibility=needs,.update_visibility=vis};
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 Fixture*t=calloc(1,sizeof *t);assert(t);fixture=t;MarvelProductPrologueLayerOps o=base;o.ctx=t;
 assert(marvel_product_prologue_layer_prepare(&t->layer,&o,&c,&s,&t->token,&t->items,&t->scene,7,8,9));assert(!marvel_product_prologue_layer_emit(&t->layer));t->phase=MARVEL_PROLOGUE_LAYER_EMIT;
 assert(marvel_product_prologue_layer_emit(&t->layer)&&t->app==67);assert(!marvel_product_prologue_layer_register(&t->layer));
 t->phase=MARVEL_PROLOGUE_LAYER_REGISTER;assert(!marvel_product_prologue_layer_register(&t->layer));assert(marvel_product_prologue_layer_bind_gameobject_layer(&t->layer,&t->token));assert(marvel_product_prologue_layer_register(&t->layer));assert(!marvel_product_prologue_layer_register(&t->layer));
 t->phase=MARVEL_PROLOGUE_LAYER_INIT;assert(marvel_product_prologue_gameobject_layer_init(&t->layer)&&t->init==67);assert(!marvel_product_prologue_gameobject_layer_init(&t->layer));
 /* Two extra runtime-only wrapper fixtures exercise pooled/nonpooled removal, not authored additions. */
 for(size_t k=67;k<69;++k){t->body[k].vt=&test_vt;t->body[k].index=(int)k;t->items[k]=(MarvelPrologueLayerItem){.data=&t->wrapper[k],.body=&t->body[k],.member=k+1,.incarnation=1,.pool_object=k==67};t->scene.objects[k]=&t->body[k];}
 t->count=69;t->scene.objectCount=69;t->phase=MARVEL_PROLOGUE_LAYER_RESET;assert(!marvel_product_prologue_gameobject_layer_reset(&t->layer,2));assert(marvel_product_prologue_gameobject_layer_reset(&t->layer,1)&&t->removed==2&&t->reset==67&&t->post==67&&t->visible==67);
 printf("actual typed 67-row source order: ctor/read/set/template/append/register/init and reverse reset/post, forward visibility; 2 runtime-only removal fixtures PASS\n");
 memset(t,0,sizeof *t);t->deny_distinct=true;t->phase=MARVEL_PROLOGUE_LAYER_EMIT;assert(marvel_product_prologue_layer_prepare(&t->layer,&o,&c,&s,&t->token,&t->items,&t->scene,7,8,9));assert(!marvel_product_prologue_layer_emit(&t->layer)&&t->layer.failed&&t->app==42&&t->ct==43);puts("actual distinct row42 unavailable: fail closed before append, no fallback PASS");
 free(t);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
