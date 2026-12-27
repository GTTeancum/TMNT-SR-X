#include "marvel_product_prologue_layer.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
static bool fail(MarvelProductPrologueLayer*l){if(l){l->failed=true;l->current_item=NULL;l->distinct_visit=0;l->constructing_row=NULL;}return false;}
static bool active(MarvelProductPrologueLayer*l,MarvelPrologueLayerVisit v,unsigned r){
 if(!l||!l->prepared||l->failed||l->phase)return false;
 if(l->diagnostic&& (v!=MARVEL_PROLOGUE_LAYER_EMIT||r||l->stage_owner||l->stage_ticket||l->scene_id||
    !marvel_prologue_scene_content_owns_read(l->diagnostic_content,l->diagnostic_scene_object,l->catalog->accepted_scene)))return false;
 return l->ops->owns_visit(l->ops->ctx,l,v,r);
}
static bool same(const MarvelPrologueLayerItem*a,const MarvelPrologueLayerItem*b){
 return a->data==b->data&&a->body==b->body&&a->member==b->member&&a->incarnation==b->incarnation&&a->typed==b->typed&&a->distinct==b->distinct&&a->saveable==b->saveable&&a->pool_object==b->pool_object;
}
static bool distinct(const MarvelStage01TypedActor*a){
 return a&&(a->type==MARVEL_COOKED_STAGE_ENEMY_GRABBER||a->type==MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER);
}
static bool owns(MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i,bool physically_appended){
 if(!i->data||!i->body||!i->body->vt||!i->member||!i->incarnation||
 !l->ops->owns_item(l->ops->ctx,l,i))return false;
 if(physically_appended&&(i->body->index<0||i->body->index>=l->scene->objectCount||l->scene->objects[i->body->index]!=i->body))return false;
 if(i->typed){
  bool found=false;
  for(size_t k=0;k<l->catalog->object_count;++k)if(i->typed==l->catalog->objects+k){found=true;break;}
  if(!found||!i->saveable||i->pool_object||!l->ops->owns_concrete_class(l->ops->ctx,l,i))return false;
  if(distinct(i->typed)){
   if(physically_appended&&(!i->distinct||!i->distinct->prepared||i->distinct->body!=i->body||i->distinct->typed!=i->typed||i->distinct->member!=i->member||i->distinct->incarnation!=i->incarnation||i->distinct->scene!=l->scene||i->distinct->context!=l->context||i->distinct->stage_ticket!=l->stage_ticket||i->distinct->scene_id!=l->scene_id))return false;
  }else if(i->distinct)return false;
 }
 return true;
}
static bool item(MarvelProductPrologueLayer*l,size_t index,MarvelPrologueLayerItem*i){
 return l->ops->read_item(l->ops->ctx,l,index,i)&&owns(l,i,true);
}
static bool count(MarvelProductPrologueLayer*l,size_t*n){
 return l->ops->read_count(l->ops->ctx,l,n)&&*n<=SCENE_MAX_OBJECTS;
}
bool marvel_product_prologue_layer_prepare(MarvelProductPrologueLayer*l,const MarvelProductPrologueLayerOps*o,const MarvelStage01TypedCatalog*c,const MarvelCookedSceneData*s,const void*stage,const void*list,Scene*scene,uint64_t context,uint64_t ticket,uint64_t sid){
 if(!l||!o||!c||!s||!stage||!list||!scene||!context||!ticket||!sid||!c->accepted_scene.data||!c->accepted_scene.size||
 !c->objects||c->object_count!=s->row_count||c->object_count>c->object_capacity||!c->object_count||c->group_count!=s->group_count||c->staged||
 !o->owns_visit||!o->owns_concrete_class||!o->owns_item||!o->read_count||!o->read_item||!o->construct_data||!o->read_concrete||!o->read_enemy_grabber||!o->read_breakable_spawner||!o->set_game_object||!o->set_empty_template||!o->append_data||!o->read_actual_scene_tail||
 (!!o->begin_actual_registry_list!=!!o->end_actual_registry_list)||!o->clear_registry||!o->set_scene||!o->attach_distinct||!o->owns_registered_item||!o->base_init||!o->virtual_init||!o->base_reset||!o->clear_names_and_collision_bounds||!o->virtual_unspawn||!o->virtual_uninit||!o->remove_at||!o->virtual_reset||!o->virtual_post_reset||!o->read_needs_visibility||!o->update_visibility)return false;
 *l=(MarvelProductPrologueLayer){.ops=o,.catalog=c,.source_scene=s,.stage_owner=stage,.scene_list=list,.scene=scene,.context=context,.stage_ticket=ticket,.scene_id=sid,.prepared=true};
 return true;
}
bool marvel_product_prologue_layer_prepare_diagnostic(MarvelProductPrologueLayer*l,const MarvelProductPrologueLayerOps*o,const MarvelStage01TypedCatalog*c,const MarvelCookedSceneData*s,const MarvelPrologueSceneContentLoad*d,const void*object,const void*list,Scene*scene){
 if(!l||l->prepared||!o||!c||!s||!d||!object||!list||!scene||!d->current.context||
    !marvel_prologue_scene_content_owns_read(d,object,c->accepted_scene)||c->object_count!=s->row_count||c->object_count!=67||c->group_count!=s->group_count||c->staged||
    !o->owns_visit||!o->owns_concrete_class||!o->owns_item||!o->read_count||!o->read_item||!o->construct_data||!o->read_concrete||!o->set_game_object||!o->set_empty_template||!o->append_data||!o->read_actual_scene_tail)return false;
 *l=(MarvelProductPrologueLayer){.ops=o,.catalog=c,.source_scene=s,.scene_list=list,.scene=scene,.context=d->current.context,.diagnostic_content=d,.diagnostic_scene_object=object,.prepared=true,.diagnostic=true};
 return true;
}
bool marvel_product_prologue_layer_emit(MarvelProductPrologueLayer*l){
 size_t n;
 if(!active(l,MARVEL_PROLOGUE_LAYER_EMIT,0)||l->serialized||l->emitted||!count(l,&n)||n)return false;
 const MarvelProductPrologueLayerOps*o=l->ops;void*x=o->ctx;l->phase=MARVEL_PROLOGUE_LAYER_EMIT;
 for(size_t k=0;k<l->catalog->object_count;++k){
  const MarvelStage01TypedActor*a=l->catalog->objects+k;const void*data=NULL;MarvelPrologueLayerItem i={0},j={0};
  l->constructing_row=a;
  if(!o->construct_data(x,l,a,&data)||!data)return fail(l);
  bool ok=a->type==MARVEL_COOKED_STAGE_ENEMY_GRABBER?(o->read_enemy_grabber&&o->read_enemy_grabber(x,l,a,data,&i)):a->type==MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER?(o->read_breakable_spawner&&o->read_breakable_spawner(x,l,a,data,&i)):o->read_concrete(x,l,a,data,&i);
  if(!ok||i.data!=data||i.typed!=a||!owns(l,&i,false)||!o->set_game_object(x,l,&i)||!o->set_empty_template(x,l,&i)||!o->append_data(x,l,&i)||!count(l,&n)||n!=k+1||!item(l,k,&j)||!same(&i,&j))return fail(l);
  for(size_t prior=0;prior<k;++prior){MarvelPrologueLayerItem old;
   if(!item(l,prior,&old)||old.data==j.data||old.body==j.body||old.member==j.member)return fail(l);
  }
  l->constructing_row=NULL;++l->emitted;
 }
 if(!o->read_actual_scene_tail(x,l))return fail(l);
 l->phase=0;l->serialized=true;return true;
}
bool marvel_product_prologue_layer_bind_gameobject_layer(MarvelProductPrologueLayer*l,const void*layer){
 if(!layer||!active(l,MARVEL_PROLOGUE_LAYER_REGISTER,0)||!l->serialized||l->registered||l->gameobject_layer)return false;
 l->gameobject_layer=layer;return true;
}
static bool scoped_distinct(MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i,size_t index,MarvelPrologueDistinctVisit v,unsigned r){
 if(!i->distinct||l->current_item||l->distinct_visit)return false;
 l->current_item=i;l->current_index=index;l->distinct_visit=v;
 bool ok=v==MARVEL_PROLOGUE_DISTINCT_ATTACH?l->ops->attach_distinct(l->ops->ctx,l,i):
 v==MARVEL_PROLOGUE_DISTINCT_INIT?marvel_product_prologue_distinct_init(i->distinct):
 v==MARVEL_PROLOGUE_DISTINCT_RESET?marvel_product_prologue_distinct_reset(i->distinct,r):
 v==MARVEL_PROLOGUE_DISTINCT_POST_RESET?marvel_product_prologue_distinct_post_reset(i->distinct,r):false;
 l->current_item=NULL;l->distinct_visit=0;return ok;
}
bool marvel_product_prologue_layer_owns_distinct_visit(const MarvelProductPrologueLayer*l,const MarvelProductPrologueDistinctActor*a,MarvelPrologueDistinctVisit v,unsigned r){
 if(l&&l->diagnostic)return false;
 if(l&&a&&v==MARVEL_PROLOGUE_DISTINCT_CONSTRUCTED)
  return l->prepared&&!l->failed&&l->phase==MARVEL_PROLOGUE_LAYER_EMIT&&!r&&l->constructing_row&&a->typed==l->constructing_row&&a->scene==l->scene&&a->context==l->context&&a->stage_ticket==l->stage_ticket&&a->scene_id==l->scene_id&&a->actual_stage_owner==l->stage_owner&&a->source_ordinal==l->emitted&&l->ops->owns_visit(l->ops->ctx,l,l->phase,r);
 return l&&a&&l->prepared&&!l->failed&&l->current_item&&l->current_item->distinct==a&&l->distinct_visit==v&&a->scene==l->scene&&a->context==l->context&&a->stage_ticket==l->stage_ticket&&a->scene_id==l->scene_id&&
 ((v==MARVEL_PROLOGUE_DISTINCT_ATTACH&&l->phase==MARVEL_PROLOGUE_LAYER_REGISTER&&!r)||
 (v==MARVEL_PROLOGUE_DISTINCT_INIT&&l->phase==MARVEL_PROLOGUE_LAYER_INIT&&!r)||
 ((v==MARVEL_PROLOGUE_DISTINCT_RESET||v==MARVEL_PROLOGUE_DISTINCT_POST_RESET)&&l->phase==MARVEL_PROLOGUE_LAYER_RESET&&r==l->reset_round+1))&&
 l->ops->owns_visit(l->ops->ctx,l,l->phase,r);
}
bool marvel_product_prologue_layer_register(MarvelProductPrologueLayer*l){
 size_t n;
 if(!active(l,MARVEL_PROLOGUE_LAYER_REGISTER,0)||!l->serialized||!l->gameobject_layer||l->registered||!count(l,&n)||n!=l->emitted)return false;
 const MarvelProductPrologueLayerOps*o=l->ops;void*x=o->ctx;l->phase=MARVEL_PROLOGUE_LAYER_REGISTER;
 if(!o->clear_registry(x,l))return fail(l);
 if(o->begin_actual_registry_list&&!o->begin_actual_registry_list(x,l))return fail(l);
 bool registered=true;
 for(size_t k=0;k<n;++k){MarvelPrologueLayerItem i;
  if(!item(l,k,&i)||i.typed!=l->catalog->objects+k||!o->set_scene(x,l,&i)||!o->owns_registered_item(x,l,&i)){registered=false;break;}
 }
 if(o->end_actual_registry_list&&!o->end_actual_registry_list(x,l))registered=false;
 if(!registered)return fail(l);
 /* Port binding only, after complete source registry pass; no extra source virtual call. */
 for(size_t k=0;k<n;++k){MarvelPrologueLayerItem i;
  if(!item(l,k,&i)||!o->owns_registered_item(x,l,&i))return fail(l);
  if(i.distinct&&(!scoped_distinct(l,&i,k,MARVEL_PROLOGUE_DISTINCT_ATTACH,0)||!i.distinct->attached))return fail(l);
 }
 l->phase=0;l->registered=true;return true;
}
bool marvel_product_prologue_gameobject_layer_init(MarvelProductPrologueLayer*l){
 if(!active(l,MARVEL_PROLOGUE_LAYER_INIT,0)||!l->registered||l->initialized)return false;
 const MarvelProductPrologueLayerOps*o=l->ops;void*x=o->ctx;l->phase=MARVEL_PROLOGUE_LAYER_INIT;
 if(!o->base_init(x,l))return fail(l);
 for(size_t k=0;;++k){size_t n;MarvelPrologueLayerItem i;
  if(!count(l,&n))return fail(l);
  if(k>=n)break;
  if(!item(l,k,&i)||!o->owns_registered_item(x,l,&i))return fail(l);
  if(!i.body->initialized&&(!(i.distinct?scoped_distinct(l,&i,k,MARVEL_PROLOGUE_DISTINCT_INIT,0):o->virtual_init(x,l,&i))||!i.body->initialized))return fail(l);
 }
 l->phase=0;l->initialized=true;return true;
}
bool marvel_product_prologue_gameobject_layer_reset(MarvelProductPrologueLayer*l,unsigned round){
 size_t n;
 if(!round||!active(l,MARVEL_PROLOGUE_LAYER_RESET,round)||!l->initialized||round!=l->reset_round+1)return false;
 const MarvelProductPrologueLayerOps*o=l->ops;void*x=o->ctx;l->phase=MARVEL_PROLOGUE_LAYER_RESET;
 if(!o->base_reset(x,l)||!o->clear_names_and_collision_bounds(x,l)||!count(l,&n))return fail(l);
 for(size_t k=n;k>0;){--k;MarvelPrologueLayerItem i;
  if(!item(l,k,&i))return fail(l);
  if(!i.saveable){
   if(i.pool_object){if(!o->virtual_unspawn(x,l,&i))return fail(l);}
   else if(!o->virtual_uninit(x,l,&i))return fail(l);
   /* Original #16435 RemoveAt follows both branches. Callback must preserve
      source wrapper list identity even if native Unspawn already detached body. */
   if(!o->remove_at(x,l,k,&i))return fail(l);
  }
 }
 if(!count(l,&n))return fail(l);
 for(size_t k=n;k>0;){--k;MarvelPrologueLayerItem i;
  if(!item(l,k,&i))return fail(l);
  if(i.saveable&&(!o->set_scene(x,l,&i)||!o->owns_registered_item(x,l,&i)||!(i.distinct?scoped_distinct(l,&i,k,MARVEL_PROLOGUE_DISTINCT_RESET,round):o->virtual_reset(x,l,&i))))return fail(l);
 }
 if(!count(l,&n))return fail(l);
 for(size_t k=n;k>0;){--k;MarvelPrologueLayerItem i;
  if(!item(l,k,&i))return fail(l);
  if(i.saveable&&!(i.distinct?scoped_distinct(l,&i,k,MARVEL_PROLOGUE_DISTINCT_POST_RESET,round):o->virtual_post_reset(x,l,&i)))return fail(l);
 }
 if(!count(l,&n))return fail(l);
 for(size_t k=0;k<n;++k){MarvelPrologueLayerItem i;bool need;
  if(!item(l,k,&i)||!o->read_needs_visibility(x,l,&i,&need)||(need&&!o->update_visibility(x,l,&i)))return fail(l);
 }
 l->phase=0;l->reset_round=round;return true;
}
#endif
