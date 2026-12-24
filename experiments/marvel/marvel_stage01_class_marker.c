#include "marvel_stage01_class_marker.h"
bool marvel_stage01_class_player0spawn(const MarvelStage01ClassLocalScope*s,MarvelStage01NativeCutsceneNode**out,MarvelSceneIdentity*id)
{
    if(!s||!out||!id||!s->prepared||!s->reset_active||!marvel_stage01_source_registry_class_ready(&s->registry))return false;
    const MarvelStage01TypedCatalog*c=s->proof->plan.catalog;
    if(c->object_count!=417)return false;
    const MarvelStage01TypedActor*a=c->objects+124;
    if(a->type!=MARVEL_COOKED_STAGE_CUTSCENE_NODE||!marvel_cooked_string_equals(a->common.name,"Player0Spawn"))return false;
    SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_read(&s->registry,a->common.id,&body)||!body||body->kind!=OBJ_MARVEL_CUTSCENE_NODE||!body->initialized||
       !marvel_stage01_source_registry_find_body(&s->registry,body,&r)||!r||r->source!=a||r->external||r->pooled||!r->member_id)return false;
    MarvelStage01NativeCutsceneNode*node=(MarvelStage01NativeCutsceneNode*)body;
    if(!marvel_stage01_native_cutscene_node_member(node,s->proof->room.scene,&s->proof->room.identities,r->member_id))return false;
    *out=node;*id=r->member_id;return true;
}
