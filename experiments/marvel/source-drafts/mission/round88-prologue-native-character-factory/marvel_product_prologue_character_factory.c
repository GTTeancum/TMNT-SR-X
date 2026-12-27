#include "marvel_product_prologue_character_factory.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelProloguePhysicalCharacter,native)==0&&offsetof(Enemy,c)==0&&offsetof(Breakable,c)==0&&offsetof(Character,obj)==0,"actual native physical carrier");
static bool fault(MarvelProloguePhysicalCharacter*c){if(c){c->failed=true;if(c->factory&&c->factory->ops){c->factory->failed=true;c->factory->ops->fault(c->factory->ops->ctx,c);}}return false;}
static const char*class_name(MarvelCookedStageType t,ObjectKind*k){
 switch(t){
 case MARVEL_COOKED_STAGE_ENEMY:*k=OBJ_ENEMY;return "Enemy";
 case MARVEL_COOKED_STAGE_ENEMY_RUSHER:*k=OBJ_ENEMY;return "EnemyRusher";
 case MARVEL_COOKED_STAGE_TROOPER_SHIELD:*k=OBJ_ENEMY;return "TrooperShield";
 case MARVEL_COOKED_STAGE_ENEMY_GRABBER:*k=OBJ_ENEMY;return "EnemyGrabber";
 case MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER:*k=OBJ_BREAKABLE;return "BreakableSpawner";
 case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:*k=OBJ_BREAKABLE;return "CosmicCubeBreakable";
 default:return NULL;
 }
}
static bool factory_live(const MarvelPrologueCharacterFactory*f){
 return f&&f->prepared&&!f->failed&&f->layer&&f->layer->prepared&&!f->layer->failed&&f->ops->owns_factory(f->ops->ctx,f,f->layer);
}
static bool emitting(const MarvelPrologueCharacterFactory*f,const MarvelStage01TypedActor*a){
 return factory_live(f)&&f->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&f->layer->constructing_row==a&&f->layer->emitted<f->layer->catalog->object_count&&a==f->layer->catalog->objects+f->layer->emitted;
}
static bool physical(const MarvelProloguePhysicalCharacter*c){
 if(!c||c->failed||!factory_live(c->factory)||!c->constructed||!c->data||!c->typed||c->typed!=c->data->typed||c->data->character!=c||!c->data->member||!c->data->incarnation)return false;
 const Character*b=&c->native.common;
 return b->obj.name==c->name&&b->className==c->class_name&&b->cvt&&b->cls==c->input.effective_class&&c->input.fields==&c->wire.source&&c->input.animated==&c->animated&&
 (!c->appended||(b->obj.index>=0&&b->obj.index<b->scene->objectCount&&b->scene->objects[b->obj.index]==&b->obj&&b->scene==c->factory->layer->scene&&c->base.bound&&c->base.character==b));
}
bool marvel_product_prologue_character_virtual(MarvelProloguePhysicalCharacter*c,MarvelProloguePhysicalVisit v,float dt,SceneObject*sender,int msg,const void*p){
 if(!physical(c)||!c->appended||!c->factory->ops->owns_source(c->factory->ops->ctx,c,v))return fault(c);
 /* Actual original virtual owner calls common Actor2d base directly at
    its source position. This dispatcher does not reorder or duplicate it. */
 return c->factory->ops->virtual_visit(c->factory->ops->ctx,c,v,dt,sender,msg,p)||fault(c);
}
static void visit(SceneObject*o,Scene*s,MarvelProloguePhysicalVisit v,float dt,SceneObject*sender,int msg,const void*p){
 MarvelProloguePhysicalCharacter*c=(MarvelProloguePhysicalCharacter*)o;
 if(!c||!c->factory||c->factory->layer->scene!=s){fault(c);return;}
 (void)marvel_product_prologue_character_virtual(c,v,dt,sender,msg,p);
}
#define V(fn,phase) static void fn(SceneObject*o,Scene*s){visit(o,s,phase,0,NULL,0,NULL);}
#define T(fn,phase) static void fn(SceneObject*o,Scene*s,float dt){visit(o,s,phase,dt,NULL,0,NULL);}
V(reset,MARVEL_PROLOGUE_PHYSICAL_RESET) V(postreset,MARVEL_PROLOGUE_PHYSICAL_POST_RESET)
V(pre,MARVEL_PROLOGUE_PHYSICAL_PRETICK) T(tick,MARVEL_PROLOGUE_PHYSICAL_TICK)
T(freeze,MARVEL_PROLOGUE_PHYSICAL_FREEZE) T(post,MARVEL_PROLOGUE_PHYSICAL_POSTTICK)
V(visibility,MARVEL_PROLOGUE_PHYSICAL_VISIBILITY) V(lose,MARVEL_PROLOGUE_PHYSICAL_LOSE_FOCUS)
V(regain,MARVEL_PROLOGUE_PHYSICAL_REGAIN_FOCUS) V(postregain,MARVEL_PROLOGUE_PHYSICAL_POST_REGAIN_FOCUS) V(links,MARVEL_PROLOGUE_PHYSICAL_ADD_LINKS)
static void message(SceneObject*o,Scene*s,SceneObject*sender,int m,const void*p){visit(o,s,MARVEL_PROLOGUE_PHYSICAL_MESSAGE,0,sender,m,p);}
static const ObjectVT source_vt={.reset=reset,.postReset=postreset,.preTick=pre,.tick=tick,.tickFreezeFrame=freeze,.postTick=post,.updateVisibility=visibility,.message=message,.loseFocus=lose,.regainFocus=regain,.postRegainFocus=postregain,.addMessageLinks=links};
#undef V
#undef T
static const MarvelCookedRoleField*field(const void*x,size_t i){return ((const MarvelCookedRoleField*)x)+i;}
static bool same_bytes(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool source_animator(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,MarvelCookedBytes key){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
 return f&&f->kind==MARVEL_ROLE_STRING&&f->width==1&&f->value.text[0].size&&same_bytes(f->value.text[0],key);
}
bool marvel_product_prologue_character_factory_prepare(MarvelPrologueCharacterFactory*f,const MarvelPrologueCharacterFactoryOps*o,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData**wrappers,size_t cap){
 if(!f||!o||!l||!l->prepared||!wrappers||cap<l->catalog->object_count||!o->owns_factory||!o->retain_identity||!o->construct_source||!o->owns_source||!o->virtual_visit||!o->prepare_distinct||!o->fault)return false;
 for(size_t k=0;k<cap;k++)if(wrappers[k])return false;
 *f=(MarvelPrologueCharacterFactory){.ops=o,.layer=l,.wrappers=wrappers,.wrapper_capacity=cap,.prepared=true};return factory_live(f);
}
bool marvel_product_prologue_factory_construct_data(MarvelPrologueCharacterFactory*f,const MarvelStage01TypedActor*a,const void**out){
 if(!out||!emitting(f,a)||f->layer->emitted>=f->wrapper_capacity||f->wrappers[f->layer->emitted])return false;
 MarvelProloguePhysicalData*d=calloc(1,sizeof *d);
 if(!d)return false;
 *d=(MarvelProloguePhysicalData){.typed=a,.game_object_template="",.scene_owner="",.saveable=true};
 if(!f->ops->retain_identity(f->ops->ctx,f,a,&d->member,&d->incarnation)||!d->member||!d->incarnation){free(d);return false;}
 f->wrappers[f->layer->emitted]=d;*out=d;return true;
}
bool marvel_product_prologue_factory_read_character(MarvelPrologueCharacterFactory*f,const MarvelStage01TypedActor*a,const void*data,MarvelPrologueLayerItem*out){
 if(!out||!emitting(f,a)||!data||data!=f->wrappers[f->layer->emitted]||a->is_texture)return false;
 ObjectKind kind;const char*cn=class_name(a->type,&kind);
 if(!cn)return false;
 MarvelProloguePhysicalData*d=f->wrappers[f->layer->emitted];
 const MarvelStage01TypedCatalog*catalog=f->layer->catalog;
 if(d->typed!=a||d->character||d->game_object||a->first_field>catalog->field_count||a->field_count>catalog->field_count-a->first_field||!a->common.name.data||!a->common.name.size||memchr(a->common.name.data,0,a->common.name.size))return false;
 MarvelProloguePhysicalCharacter*c=sceneObjectsAlloc(1,sizeof *c);
 if(!c)return false;
 c->factory=f;c->data=d;c->typed=a;c->class_name=cn;d->character=c;
 c->name=malloc(a->common.name.size+1);
 if(!c->name)return fault(c);
 memcpy(c->name,a->common.name.data,a->common.name.size);c->name[a->common.name.size]=0;
 const MarvelStage01CommonCharacterFields fields={catalog->fields+a->first_field,field,a->field_count};
 if(!marvel_stage01_project_wire_charclass(&fields,&c->wire))return fault(c);
 Character*b=&c->native.common;CharClass*cls=kind==OBJ_ENEMY?&c->native.enemy.cls:&c->native.breakable.cls;
 b->obj=(SceneObject){.vt=&source_vt,.kind=kind,.name=c->name,.index=-1,.startActive=a->common.starts_active,.active=a->common.starts_active,.pos={a->common.x,a->common.y,a->common.z},.initialPos={a->common.x,a->common.y,a->common.z}};
 b->cls=cls;b->className=cn; /* source SetScene occurs later in actual registry pass */
 c->input=(MarvelStage01NativeCommonActorInput){.animated=&c->animated,.fields=&c->wire.source,.effective_class=cls};c->animated.prefix=a->common;
 MarvelStage01NativeCharClassInputs effective={0};
 if(!f->ops->construct_source(f->ops->ctx,c,&effective)||!b->cvt||!c->common_ops||!c->input.class_owner||c->input.class_owner!=effective.extras.original_class_owner||
 !marvel_stage01_complete_common_charclass(&c->wire,&effective,cls)||c->animated.source_descriptor!=a||!c->animated.source_generation||!c->animated.source_lease||!c->animated.anim_data||!source_animator(catalog,a,c->animated.animator_key)||c->animated.allocation_generation!=d->incarnation||memcmp(c->animated.prefix.id.identity,a->common.id.identity,16)||
 b->obj.vt!=&source_vt||b->obj.initialized||b->scene||b->obj.index!=-1||b->obj.kind!=kind||b->cls!=cls||b->obj.name!=c->name)return fault(c);
 c->constructed=true;
 bool distinct=a->type==MARVEL_COOKED_STAGE_ENEMY_GRABBER||a->type==MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER;
 if(distinct&&(!f->ops->prepare_distinct(f->ops->ctx,c,&c->distinct)||!c->distinct.prepared||c->distinct.body!=&b->obj||c->distinct.typed!=a))return fault(c);
 if(!physical(c)||!f->ops->owns_source(f->ops->ctx,c,MARVEL_PROLOGUE_PHYSICAL_CTOR))return fault(c);
 *out=(MarvelPrologueLayerItem){.data=d,.body=&b->obj,.typed=a,.distinct=distinct?&c->distinct:NULL,.member=d->member,.incarnation=d->incarnation,.saveable=true};return true;
}
bool marvel_product_prologue_factory_owns_character(const MarvelPrologueCharacterFactory*f,const MarvelPrologueLayerItem*i){
 if(!factory_live(f)||!i||!i->data||!i->typed)return false;
 const MarvelProloguePhysicalData*d=i->data;const MarvelProloguePhysicalCharacter*c=d->character;
 return d->typed==i->typed&&d->member==i->member&&d->incarnation==i->incarnation&&i->saveable&&!i->pool_object&&c&&c->factory==f&&physical(c)&&i->body==&c->native.common.obj&&i->body->vt==&source_vt;
}
bool marvel_product_prologue_factory_set_game_object(MarvelPrologueCharacterFactory*f,const MarvelPrologueLayerItem*i){
 if(!marvel_product_prologue_factory_owns_character(f,i)||!emitting(f,i->typed))return false;
 MarvelProloguePhysicalData*d=(MarvelProloguePhysicalData*)i->data;
 if(d->game_object)return false;
 d->game_object=i->body;return true;
}
bool marvel_product_prologue_factory_set_empty_template(MarvelPrologueCharacterFactory*f,const MarvelPrologueLayerItem*i){
 if(!marvel_product_prologue_factory_owns_character(f,i)||!emitting(f,i->typed))return false;
 MarvelProloguePhysicalData*d=(MarvelProloguePhysicalData*)i->data;
 if(d->game_object!=i->body||d->game_object_template[0])return false;
 d->game_object_template="";return true;
}
bool marvel_product_prologue_factory_append_character(MarvelPrologueCharacterFactory*f,const MarvelPrologueLayerItem*i){
 if(!marvel_product_prologue_factory_owns_character(f,i)||!emitting(f,i->typed))return false;
 MarvelProloguePhysicalData*d=(MarvelProloguePhysicalData*)i->data;MarvelProloguePhysicalCharacter*c=d->character;Scene*s=f->layer->scene;Character*b=&c->native.common;
 if(c->appended||d->game_object!=i->body||s->started||s->objectCount>=SCENE_MAX_OBJECTS||s->levelCount>=SCENE_MAX_OBJECTS||!f->ops->owns_source(f->ops->ctx,c,MARVEL_PROLOGUE_PHYSICAL_APPEND))return false;
 int n=s->objectCount,l=s->levelCount;sceneAdd(s,&b->obj);
 /* Character.scene is the port carrier pointer, source SetScene and
    actual registry insertion still happen at #13169 separate source pass. */
 b->scene=s;
 if(s->objectCount!=n+1||s->levelCount!=l+1||s->objects[n]!=&b->obj||s->level[l]!=&b->obj)return fault(c);
 c->appended=true; /* real physical membership already present before common bind */
 if(!marvel_stage01_common_actor_bind(&c->base,b,&c->input,c->common_ops))return fault(c);
 return physical(c)||fault(c);
}
bool marvel_product_prologue_factory_read_item(const MarvelPrologueCharacterFactory*f,size_t k,MarvelPrologueLayerItem*out){
 if(!out||!factory_live(f)||k>=f->wrapper_capacity)return false;
 const MarvelProloguePhysicalData*d=f->wrappers[k];if(!d||!d->game_object||!d->character||!d->character->appended)return false;
 MarvelProloguePhysicalCharacter*c=d->character;
 MarvelPrologueLayerItem i={.data=d,.body=d->game_object,.typed=d->typed,.distinct=c->distinct.prepared?&c->distinct:NULL,.member=d->member,.incarnation=d->incarnation,.saveable=d->saveable,.pool_object=d->pool_object};
 if(!marvel_product_prologue_factory_owns_character(f,&i))return false;
 *out=i;return true;
}
#endif
