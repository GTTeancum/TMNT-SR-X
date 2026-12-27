#include "marvel_stage01_product_stage_info_owner.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelStage01ProductStageInfoOwner*o){if(o)o->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool entrance_type(const MarvelStage01TypedActor*a)
{return a&&!a->is_texture&&(a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE||a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT);}
static bool stage_live(const MarvelStage01ProductStageInfoOwner*o,const MarvelStage01RoomOwner*r)
{
 const MarvelStage01ProductStageContextOwner*s=o?o->stage:NULL;
 const MarvelNYStoryStartup*y=s?s->story:NULL;
 return o&&o->prepared&&!o->failed&&s&&s->prepared&&!s->failed&&o->globals&&o->globals->constructed&&!o->globals->failed&&
   o->globals->data==s->global&&s->global->current_stage&&s->global->story==y&&y&&y->context&&y->ticket&&
   s->context==y->context&&s->ticket==y->ticket&&s->contexts&&s->contexts->live&&!s->contexts->failed&&
   marvel_ny_native_context_owns(s->contexts,MARVEL_NY_STORY_STAGE,y->ticket,y->context)&&
   r==&s->session->room&&r&&r->plan&&r->plan->original==&y->world_content&&r->scene&&r->scene_id&&r->room_generation&&
   !r->failed&&r->phase>=MARVEL_STAGE01_ROOM_FACTORY_BOUND&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED;
}
static bool actual(const MarvelStage01ProductStageInfoOwner*o,const MarvelStage01RoomOwner*r)
{
 return stage_live(o,r)&&o->attached&&o->room==r&&o->bound_scene==r->scene&&o->room_info_id&&
   o->stage_data==o->stage->global->current_stage&&o->room_generation==r->room_generation&&o->native_scene_id==r->scene_id&&
   o->stage_context==o->stage->context&&o->ticket==o->stage->ticket&&o->entries&&o->capacity&&o->count<=o->entrance_visits&&o->entrance_visits<=o->capacity;
}
bool marvel_stage01_product_stage_info_prepare(MarvelStage01ProductStageInfoOwner*o,MarvelStage01ProductStageContextOwner*s,MarvelProductGlobalServices*g,const MarvelStage01ProductStageInfoOps*h)
{
 if(!o||o->prepared||!s||!s->prepared||!g||!g->constructed||g->failed||g->data!=s->global||
    !h||!h->ctx||!h->owns_actual_attach||!h->owns_actual_scene_info_visit||!h->owns_actual_register_first||!h->owns_actual_open_scene)return false;
 *o=(MarvelStage01ProductStageInfoOwner){.source=h,.stage=s,.globals=g,.last_ordinal=SIZE_MAX,.prepared=true};return true;
}
bool marvel_stage01_product_stage_info_attach(MarvelStage01ProductStageInfoOwner*o,MarvelStage01RoomOwner*r)
{
 if(!stage_live(o,r)||o->attached||!o->stage->entering||o->stage->room_attached||r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||
    r->receipt_count!=412||r->plan->catalog->object_count!=417||!marvel_cooked_string_equals(o->stage->story->room,"Level\\Scene2d\\Level01\\Level01")||
    !o->source->owns_actual_attach(o->source->ctx,o->stage,r))return fail(o);
 size_t cap=0;for(size_t i=0;i<r->plan->catalog->object_count;++i)if(entrance_type(r->plan->catalog->objects+i))++cap;
 if(!cap||cap>r->receipt_count)return fail(o);
 MarvelStage01ProductEntrance*rows=calloc(cap,sizeof *rows);if(!rows)return fail(o);
 if(!marvel_product_global_services_identity_begin(o->globals)){free(rows);return fail(o);}
 bool have=*o->globals->serial!=UINT64_MAX;if(have)o->room_info_id=++*o->globals->serial;
 if(!marvel_product_global_services_identity_end(o->globals)||!have){free(rows);return fail(o);}
 /* Original StageRoom ctor #10796 allocates Entrances, base SceneInfo ctor
    no further fields. Scene2d.set_SceneInfo #13070 stores exact source
    object. StageRoom.Scene property is a distinct backing field; source
    Stage.Init does not assign it, so do NOT conflate it with our binding. */
 o->room=r;o->bound_scene=r->scene;o->stage_data=o->stage->global->current_stage;o->room_generation=r->room_generation;
 o->stage_context=o->stage->context;o->ticket=o->stage->ticket;o->native_scene_id=r->scene_id;
 o->entries=rows;o->capacity=cap;o->attached=true;return actual(o,r)||fail(o);
}
static bool prove(const MarvelStage01ProductStageInfoOwner*o,const MarvelStage01RoomOwner*r,size_t ordinal,const SceneObject*b,MarvelSceneIdentity id,MarvelCookedBytes name,MarvelStage01ProductEntrance*out)
{
 if(!actual(o,r)||!out||!b||!id||ordinal>=r->plan->catalog->object_count||!name.data||!name.size)return false;
 const MarvelStage01TypedActor*a=r->plan->catalog->objects+ordinal;uint64_t inc=0;size_t found=0;
 if(!entrance_type(a)||!same(name,a->common.name)||!sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,b,&inc)||!inc)return false;
 for(size_t i=0;i<r->receipt_count;++i){const MarvelStage01ActorJoin*j=r->plan->joins+i;
    if(j->source_ordinal!=ordinal)continue;
    SceneObject*current=NULL;
    if(j->emitted_index!=i||j->native_kind!=b->kind||r->storage.receipts[i].actor_id!=id||
       !marvel_scene_identity_resolve(&r->identities,id,&current)||current!=b)return false;
    ++found;
 }
 if(found!=1)return false;
 *out=(MarvelStage01ProductEntrance){a,(SceneObject*)b,id,a->common.name,ordinal,inc};return true;
}
static bool same_entry(const MarvelStage01ProductEntrance*a,const MarvelStage01ProductEntrance*b)
{return a->source==b->source&&a->body==b->body&&a->member==b->member&&a->ordinal==b->ordinal&&a->incarnation==b->incarnation&&same(a->name,b->name);}
bool marvel_stage01_product_stage_info_register_entrance(void*u,MarvelStage01RoomOwner*r,size_t ordinal,SceneObject*b,MarvelSceneIdentity id,MarvelCookedBytes name,bool first)
{
 MarvelStage01ProductStageInfoOwner*o=u;MarvelStage01ProductEntrance q={0};
 if(!actual(o,r)||o->registered_first||r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||o->entrance_visits>=o->capacity||
    first!=(o->entrance_visits==0)||o->stage->room_attached||o->last_ordinal<=ordinal||!prove(o,r,ordinal,b,id,name,&q))return fail(o);
 /* Original Stage.Init #10668 reverse source-list enumeration and
    Entrances[Name]=object. DefaultEntrance is first actual occurrence.
    Later duplicate name replaces dictionary value, never default pointer. */
 for(size_t i=(o->last_ordinal==SIZE_MAX?r->plan->catalog->object_count:o->last_ordinal);i-->ordinal+1;)
    if(entrance_type(r->plan->catalog->objects+i))return fail(o);
 if(!o->count||!o->default_entrance.body)o->default_entrance=q;
 size_t at=0;for(;at<o->count;++at)if(same(o->entries[at].name,q.name))break;
 if(at==o->count){if(o->count==o->capacity)return fail(o);++o->count;}
 o->entries[at]=q;o->last_entrance=q;o->last_ordinal=ordinal;++o->entrance_visits;return true;
}
bool marvel_stage01_product_stage_info_verify_entrance(void*u,const MarvelStage01RoomOwner*r,size_t ordinal,const SceneObject*b,MarvelSceneIdentity id,MarvelCookedBytes name,bool first)
{
 MarvelStage01ProductStageInfoOwner*o=u;MarvelStage01ProductEntrance q={0};
 if(!actual(o,r)||!o->entrance_visits||first!=(o->entrance_visits==1)||!prove(o,r,ordinal,b,id,name,&q)||!same_entry(&q,&o->last_entrance))return false;
 if(first&&!same_entry(&q,&o->default_entrance))return false;
 for(size_t i=0;i<o->count;++i)if(same(o->entries[i].name,q.name))return same_entry(&o->entries[i],&q);
 return false;
}
bool marvel_stage01_product_stage_info_visit(MarvelStage01ProductStageInfoOwner*o,MarvelStage01RoomOwner*r,MarvelStage01ProductSceneInfoVisit v,unsigned count)
{
 if(!actual(o,r)||o->entrance_visits!=o->capacity||!o->stage->room_attached||!count||
    !o->source->owns_actual_scene_info_visit(o->source->ctx,r,v,count))return fail(o);
 /* Original StageRoom.Reset/Init -> literal inherited SceneInfo method;
    Regain/Lose inherited literal returns. These are real visits of
    retained source object, not assumptions from absent native VTs. */
 switch(v){
 case MARVEL_SOURCE_SCENE_INFO_RESET:
   if(count!=o->resets+1||count>2||(count==1?o->inits!=0:o->inits!=1)||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)return fail(o);
   ++o->resets;break;
 case MARVEL_SOURCE_SCENE_INFO_INIT:
   if(count!=1||o->inits||o->resets!=1||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)return fail(o);
   ++o->inits;break;
 case MARVEL_SOURCE_SCENE_INFO_LOSE_FOCUS:
   if(count!=o->lose_focus+1||count>3||!o->registered_first||o->inits!=1||o->resets!=(count==1?1u:2u))return fail(o);
   ++o->lose_focus;break;
 case MARVEL_SOURCE_SCENE_INFO_REGAIN_FOCUS:
   if(count!=1||o->regain_focus||!o->registered_first||o->lose_focus!=3||o->resets!=2)return fail(o);
   ++o->regain_focus;break;
 default:return fail(o);}
 return true;
}
bool marvel_stage01_product_stage_info_register_first(MarvelStage01ProductStageInfoOwner*o,MarvelStage01RoomOwner*r)
{
 if(!actual(o,r)||o->registered_first||r->phase!=MARVEL_STAGE01_ROOM_READY||o->inits!=1||o->resets!=1||
    o->entrance_visits!=o->capacity||!o->default_entrance.body||!o->stage->room_attached||
    !o->source->owns_actual_register_first(o->source->ctx,o->stage,r)||!o->source->owns_actual_open_scene(o->source->ctx,r))return fail(o);
 /* Original Stage.Init after Scene.Init: StageRoom.ScenePath=source
    path, _roomsByPaths[path]=same info; SceneID=(byte)_scenes.Count,
    first source list append. This owner has exactly first Scene. */
 o->scene_path=o->stage->story->room;o->source_scene_id=0;o->registered_first=true;return true;
}
bool marvel_stage01_product_stage_info_owns_attached(const MarvelStage01ProductStageInfoOwner*o,const MarvelStage01RoomOwner*r)
{return actual(o,r)&&o->stage->room_attached&&o->entrance_visits==o->capacity;}
bool marvel_stage01_product_stage_info_owns_registered(const MarvelStage01ProductStageInfoOwner*o,const MarvelStage01RoomOwner*r)
{return actual(o,r)&&o->registered_first&&o->inits==1&&o->resets>=1&&!o->source_scene_id&&o->entrance_visits==o->capacity&&
 same(o->scene_path,o->stage->story->room)&&o->source->owns_actual_open_scene(o->source->ctx,r);}
bool marvel_stage01_product_stage_info_find_scene(const MarvelStage01ProductStageInfoOwner*o,MarvelCookedBytes path,Scene**out)
{if(!out||!o||!marvel_stage01_product_stage_info_owns_registered(o,o->room)||!same(path,o->scene_path))return false;*out=o->bound_scene;return true;}
bool marvel_stage01_product_stage_info_entrance(const MarvelStage01ProductStageInfoOwner*o,MarvelCookedBytes name,bool fallback,bool*found,MarvelStage01ProductEntrance*out)
{
 if(!found||!out||!o||!marvel_stage01_product_stage_info_owns_registered(o,o->room))return false;
 const MarvelStage01ProductEntrance*q=NULL;
 if(name.size){for(size_t i=0;i<o->count;++i)if(same(name,o->entries[i].name)){q=o->entries+i;break;}}
 if(!q&&fallback)q=&o->default_entrance;
 *found=q!=NULL;if(!q){memset(out,0,sizeof *out);return true;}
 const MarvelStage01SourceRegistryRow*row=NULL;MarvelStage01ProductEntrance actual_entry={0};
 if(!prove(o,o->room,q->ordinal,q->body,q->member,q->name,&actual_entry)||!same_entry(q,&actual_entry)||
    !q->body->initialized||!marvel_stage01_source_registry_find_body(o->stage->registry,q->body,&row)||!row||
    row->source!=q->source||row->member_id!=q->member||row->external||row->pooled||row->pending)return false;
 *out=*q;return true;
}

bool marvel_stage01_product_stage_info_resolve_open(void*u,const MarvelStage01RoomOwner*r,Scene**out)
{
    const MarvelStage01ProductStageInfoOwner*o=u;
    if(!out||!marvel_stage01_product_stage_info_owns_registered(o,r)||o->room!=r||o->bound_scene!=r->scene)return false;
    *out=o->bound_scene;return true; /* original FindOpenScene #13199 */
}
