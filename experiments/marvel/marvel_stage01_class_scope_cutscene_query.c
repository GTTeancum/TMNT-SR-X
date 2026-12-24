#include "marvel_stage01_class_scope_cutscene_query.h"
/* #13226 type-query enumerates the actual GameObject2dList. This diagnostic
 * is explicitly the complete assembled class-local list, NOT complete Level01. */
bool marvel_stage01_class_scope_cutscene_query(void*ctx,MarvelStage01DetachedBody*b)
{
 MarvelStage01ClassScopeCutsceneQuery*q=ctx;const MarvelStage01ClassLocalScope*s=q?q->scope:NULL;
 const MarvelStage01SourceRegistry*r=s?&s->registry:NULL;
 const MarvelStage01ClassAdmissionProof*p=s?s->proof:NULL;MarvelStage01DetachedBody*actual=NULL;
 if(!q||!q->bodies||!b||!s||!s->prepared||s->failed||!s->init_active||!s->reset_active||
  !p||p->failed||!p->prepared||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||p->room.scene_id||
  !p->room.scene||p->room.scene->started||p->room.scene->nativeMembership!=&p->room.membership||p->room.membership.fault||
  !s->common||!marvel_stage01_product_common_class_scene_live(s->common)||
  !r||r->class_proof!=p||r->room!=&p->room||!marvel_stage01_source_registry_class_ready(r)||
  !marvel_stage01_source_registry_active_scene(r,p->room.scene)||
  !marvel_stage01_native_materialized_body(q->bodies,&b->player,&actual)||actual!=b||b->player.c.scene!=p->room.scene)return false;
 Scene*scene=p->room.scene;size_t count=0,registered=0,authored=0,physical=0;
 SceneObject*lock=NULL;MarvelSceneIdentity lock_id=0;
 for(size_t i=0;i<p->plan.catalog->object_count;++i)if(p->plan.catalog->objects[i].type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)++authored;
 if(authored!=30)return false;
 for(int i=0;i<scene->objectCount;++i){
  SceneObject*o=scene->objects[i];const MarvelStage01SourceRegistryRow*v=NULL;
  if(!o||!marvel_stage01_source_registry_find_body(r,o,&v)||!v||v->texture||v->pending||!v->member_id)return false;
  for(int j=0;j<i;++j)if(scene->objects[j]==o)return false;
  ++physical;
  if(v->source&&v->source->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER&&o->kind!=OBJ_CUTSCENE)return false;
  if(o->kind!=OBJ_CUTSCENE)continue;
  if(!v->source||v->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||v->external||v->pooled)return false;
  ++count;CutscenePlayer*cp=(CutscenePlayer*)o;
  if(cp->scene!=scene||!cp->data||!o->initialized||!cp->authoredDriver||cutscenePlayerAuthoredFailed(cp)||
     cp->authoredResolveCount!=1)return false;
  if(!lock&&o->active&&cutscenePlayerIsPlaying(cp)&&cp->data->canSendCutsceneLock){lock=o;lock_id=v->member_id;}
 }
 for(size_t i=0;i<r->count;++i){const MarvelStage01SourceRegistryRow*v=r->rows+i;
  if(v->texture)continue;
  if(v->pending){if(v->body!=&b->player.c.obj||v->body->kind==OBJ_CUTSCENE)return false;continue;}
  if(!v->body||!v->member_id)return false;
  bool found=false;for(int j=0;j<scene->objectCount;++j)if(scene->objects[j]==v->body){found=true;break;}
  if(!found)return false;
  ++registered;
 }
 if(registered!=physical||count>authored)return false;
 q->original_controller_count=authored;q->scope_controller_count=count;q->scope_native_objects=physical;q->registry_generation=r->generation;q->queried=true;
 b->source_current_cutscene=lock_id;b->player.currentCutscene=lock;
 return true;
}
