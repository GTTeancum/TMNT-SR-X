#include "marvel_product_prologue_distinct_actor.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
static bool fail(MarvelProductPrologueDistinctActor*o){if(o)o->failed=true;return false;}
static bool enemy(const MarvelProductPrologueDistinctActor*o){return o->typed->type==MARVEL_COOKED_STAGE_ENEMY_GRABBER;}
static bool physical(const MarvelProductPrologueDistinctActor*o){
 if(!o||!o->prepared||o->failed||!o->ops||!o->catalog||!o->catalog->accepted_scene.data||
 !o->catalog->objects||o->source_ordinal>=o->catalog->object_count||o->typed!=o->catalog->objects+o->source_ordinal||
 !o->actual_stage_owner||!o->scene||!o->body||!o->vt||o->body->vt!=o->vt||
 !o->context||!o->stage_ticket||!o->scene_id||!o->member||!o->incarnation||
 o->body->pooled||o->body->transient||
 (o->typed->type!=MARVEL_COOKED_STAGE_ENEMY_GRABBER&&o->typed->type!=MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER)||
 o->body->kind!=(enemy(o)?OBJ_ENEMY:OBJ_BREAKABLE))return false;
 return o->ops->owns_real_scene(o->ops->ctx,o)&&o->ops->owns_distinct_constructor(o->ops->ctx,o)&&o->ops->owns_distinct_dispatch(o->ops->ctx,o);
}
static bool member(const MarvelProductPrologueDistinctActor*o){
 return physical(o)&&o->body->index>=0&&o->body->index<o->scene->objectCount&&
 o->scene->objects[o->body->index]==o->body&&o->ops->owns_actual_registry_member(o->ops->ctx,o);
}
static bool begin(MarvelProductPrologueDistinctActor*o,MarvelPrologueDistinctVisit p,unsigned round){
 if(!member(o)||o->phase)return false;o->phase=p;
 if(!o->ops->owns_actual_layer_visit(o->ops->ctx,o,p,round)){o->phase=0;return false;}return true;
}
static bool finish(MarvelProductPrologueDistinctActor*o,bool ok){o->phase=0;return ok||fail(o);}
bool marvel_product_prologue_distinct_prepare(MarvelProductPrologueDistinctActor*o,const MarvelProductPrologueDistinctOps*h,
 const MarvelStage01TypedCatalog*c,size_t row,const void*stage,Scene*s,SceneObject*b,uint64_t ctx,uint64_t ticket,uint64_t sid,uint64_t id,uint64_t incarnation){
 if(!o||o->prepared||!h||!h->ctx||!h->owns_real_scene||!h->owns_distinct_constructor||!h->owns_distinct_dispatch||
 !h->owns_actual_layer_visit||!h->owns_actual_registry_member||!h->enemy_init||!h->enemy_reset||!h->inherited_post_reset||
 !c||!c->objects||row>=c->object_count||!b||b->initialized)return false;
 MarvelProductPrologueDistinctActor q={.ops=h,.catalog=c,.typed=c->objects+row,.source_ordinal=row,
 .actual_stage_owner=stage,.scene=s,.body=b,.vt=b->vt,.context=ctx,.stage_ticket=ticket,.scene_id=sid,.member=id,.incarnation=incarnation,.prepared=true,.phase=MARVEL_PROLOGUE_DISTINCT_CONSTRUCTED};
 if(!physical(&q)||!h->owns_actual_layer_visit(h->ctx,&q,q.phase,0))return false;
 q.phase=0;*o=q;return true;
}
bool marvel_product_prologue_distinct_attach_enemy(MarvelProductPrologueDistinctActor*o,MarvelProductEnemyGrabberSource*g,const MarvelProductEnemyGrabberOps*h){
 if(!o||o->attached||!g||!h||!begin(o,MARVEL_PROLOGUE_DISTINCT_ATTACH,0))return false;
 bool ok=enemy(o)&&!o->body->initialized&&marvel_product_enemy_grabber_source_prepare(g,h,o->catalog,o->source_ordinal,o->body,o->context,o->scene_id,o->member,o->incarnation);
 if(ok){o->grabber=g;o->attached=true;}return finish(o,ok);
}
static const MarvelCookedRoleField*field(const MarvelProductPrologueDistinctActor*o,const char*n,MarvelCookedRoleValueKind k,size_t w){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(o->catalog,o->typed,"BreakableSpawner",n);
 return f&&f->kind==k&&f->width==w?f:NULL;
}
bool marvel_product_prologue_distinct_attach_spawner(MarvelProductPrologueDistinctActor*o,MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnerOps*h,
 MarvelBreakableSpawnRef*a,size_t ac,uint8_t(*g)[16],size_t gc,MarvelBreakableSpawnRef*c,size_t cc){
 if(!o||o->attached||!s||!h||!begin(o,MARVEL_PROLOGUE_DISTINCT_ATTACH,0))return false;
 if(enemy(o)||o->body->initialized)return finish(o,false);
 const MarvelCookedRoleField*d=field(o,"DelayBetweenSpawns",MARVEL_ROLE_F32,2),*i=field(o,"InitialSpawnDelay",MARVEL_ROLE_F32,1),
 *m=field(o,"MaxActiveSpawns",MARVEL_ROLE_I32,1),*v=field(o,"NeedsToBeFullyVisibleOnScreen",MARVEL_ROLE_BOOL,1),
 *all=field(o,"SpawnAllOnce",MARVEL_ROLE_BOOL,1);
 if(!d||!i||!m||!v||!all)return finish(o,false);
 MarvelBreakableSpawnSettings cfg={.initial_delay=i->value.floatv[0],.delay_min=d->value.floatv[0],.delay_max=d->value.floatv[1],
 .max_active=m->value.intv[0],.spawn_all_once=all->value.flag,.fully_visible=v->value.flag};
 MarvelBreakableSpawnRef self={.object=o->body,.scene=o->scene_id,.member=o->member,.incarnation=o->incarnation};
 memcpy(self.guid,o->typed->common.id.identity,16);
 bool ok=marvel_breakable_spawner_prepare(s,h,self,cfg,a,ac,g,gc,c,cc);
 if(ok){o->spawner=s;o->attached=true;}return finish(o,ok);
}
bool marvel_product_prologue_distinct_init(MarvelProductPrologueDistinctActor*o){
 if(!o||!o->attached||o->initialized||o->body->initialized||!begin(o,MARVEL_PROLOGUE_DISTINCT_INIT,0))return false;
 bool ok=enemy(o)?o->grabber&&o->ops->enemy_init(o->ops->ctx,o):o->spawner&&marvel_breakable_spawner_init(o->spawner);
 if(ok)ok=o->body->initialized&&member(o);
 if(ok)o->initialized=true;return finish(o,ok);
}
bool marvel_product_prologue_distinct_reset(MarvelProductPrologueDistinctActor*o,unsigned round){
 if(!o||!o->initialized||!o->body->initialized||!round||round!=o->resets+1||o->post_resets!=o->resets||
 !begin(o,MARVEL_PROLOGUE_DISTINCT_RESET,round))return false;
 bool ok=enemy(o)?o->grabber&&o->ops->enemy_reset(o->ops->ctx,o):o->spawner&&marvel_breakable_spawner_reset(o->spawner);
 if(ok)ok=member(o);if(ok)o->resets=round;return finish(o,ok);
}
bool marvel_product_prologue_distinct_post_reset(MarvelProductPrologueDistinctActor*o,unsigned round){
 if(!o||!o->initialized||!round||round!=o->resets||o->post_resets+1!=round||
 !begin(o,MARVEL_PROLOGUE_DISTINCT_POST_RESET,round))return false;
 /* Both concrete source types inherit the original base PostReset. */
 bool ok=o->ops->inherited_post_reset(o->ops->ctx,o)&&member(o);
 if(ok)o->post_resets=round;return finish(o,ok);
}
#endif
