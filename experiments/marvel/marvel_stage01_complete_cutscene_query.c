#include "marvel_stage01_complete_cutscene_query.h"
#include <string.h>
static bool base(const MarvelStage01CompleteCutsceneQuery*q)
{
 const MarvelStage01RoomOwner*r=q?q->room:NULL;
 return r&&!r->failed&&r->scene&&r->plan&&r->plan->catalog&&!r->plan->catalog->staged&&
  r->plan->catalog->accepted_scene.data&&r->plan->catalog->accepted_scene.size&&
  r->plan->catalog->object_count==417&&r->plan->join_count==412&&r->storage.receipts&&r->storage.receipt_capacity>=412&&
  r->scene->nativeMembership==&r->membership&&!r->membership.fault&&q->owns_actual_active_scene&&q->owns_actual_controller&&q->owns_actual_active_scene(q->ctx,r);
}
static bool row(const MarvelStage01CompleteCutsceneQuery*q,size_t i,CutscenePlayer**out)
{
 const MarvelStage01RoomOwner*r=q->room;const MarvelStage01ActorJoin*j=r->plan->joins+i;
 const MarvelStage01ActorReceipt*receipt=r->storage.receipts+i;SceneObject*o=NULL;
 if(j->source_ordinal>=r->plan->catalog->object_count||j->emitted_index!=i||j->native_kind!=OBJ_CUTSCENE||!receipt->actor_id||
   !receipt->admitted_row||j->packed_kind!=LVL_OBJ_CUTSCENE_PLAYER||
   !marvel_scene_identity_resolve(&r->identities,receipt->actor_id,&o)||!o||o->kind!=OBJ_CUTSCENE||
   !q->owns_actual_controller(q->ctx,r,i,(const CutscenePlayer*)o))return false;
 const MarvelStage01TypedActor*a=r->plan->catalog->objects+j->source_ordinal;CutscenePlayer*cp=(CutscenePlayer*)o;
 if(a->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||memcmp(a->common.id.identity,j->source_guid.identity,16)||
    !o->name||!marvel_cooked_string_equals(a->common.name,o->name)||cp->scene!=r->scene||!cp->data||
    !cp->authoredDriver||cutscenePlayerAuthoredFailed(cp)||!o->initialized||cp->authoredResolveCount!=1)return false;
 *out=cp;return true;
}
bool marvel_stage01_complete_cutscene_query_members(const MarvelStage01CompleteCutsceneQuery*q)
{
 if(!base(q))return false;
 const MarvelStage01RoomOwner*r=q->room;size_t source_count=0,join_count=0;
 for(size_t i=0;i<r->plan->catalog->object_count;++i)if(r->plan->catalog->objects[i].type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)++source_count;
 if(source_count!=30)return false;
 CutscenePlayer*controllers[30];bool seen[417]={0};
 for(size_t i=0;i<r->plan->join_count;++i)if(r->plan->joins[i].native_kind==OBJ_CUTSCENE){
  if(join_count>=source_count||!row(q,i,controllers+join_count))return false;
  size_t ord=r->plan->joins[i].source_ordinal;if(seen[ord])return false;seen[ord]=true;
  for(size_t k=0;k<join_count;++k)if(controllers[k]==controllers[join_count])return false;
  ++join_count;
 }
 if(join_count!=source_count)return false;
 size_t native_count=0;
 for(int i=0;i<r->scene->objectCount;++i){const SceneObject*o=r->scene->objects[i];if(!o)return false;
  if(o->kind!=OBJ_CUTSCENE)continue;
  if(native_count>=join_count||&controllers[native_count]->proxy.obj!=o)return false;
  ++native_count;
 }
 return native_count==source_count;
}
bool marvel_stage01_complete_cutscene_query(void*ctx,MarvelStage01DetachedBody*b)
{
 MarvelStage01CompleteCutsceneQuery*q=ctx;MarvelStage01DetachedBody*actual=NULL;
 if(!q||!b||!q->bodies||!marvel_stage01_native_materialized_body(q->bodies,&b->player,&actual)||actual!=b||
   !marvel_stage01_complete_cutscene_query_members(q)||b->player.c.scene!=q->room->scene)return false;
 for(int i=0;i<q->room->scene->objectCount;++i){
  SceneObject*o=q->room->scene->objects[i];if(o->kind!=OBJ_CUTSCENE)continue;
  CutscenePlayer*cp=(CutscenePlayer*)o;
  /* #9700 outer ICutsceneController.CanSendCutsceneLock, not inner Reset copy. */
  if(o->active&&cutscenePlayerIsPlaying(cp)&&cp->data->canSendCutsceneLock){
   for(size_t j=0;j<q->room->plan->join_count;++j)if(q->room->plan->joins[j].native_kind==OBJ_CUTSCENE){
    CutscenePlayer*read=NULL;if(!row(q,j,&read))return false;if(read==cp){
     b->source_current_cutscene=q->room->storage.receipts[j].actor_id;b->player.currentCutscene=o;return true;}
   }
   return false;
  }
 }
 b->source_current_cutscene=0;b->player.currentCutscene=NULL;return true;
}
