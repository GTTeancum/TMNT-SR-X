#include "marvel_stage01_enemy_initial_state.h"
#include <string.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool text(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static const MarvelCookedRoleField* wavefield(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,size_t i,const char*name)
{
    const MarvelCookedRoleField*out=NULL;
    for(size_t j=0;j<a->field_count;++j){
        const MarvelCookedRoleField*f=c->fields+a->first_field+j;
        if(f->depth!=1||!f->list[0]||strcmp(f->list[0],"Waves")||f->index[0]!=i||strcmp(f->owner,"WaveInfo")||strcmp(f->name,name))continue;
        if(out)return NULL;
        out=f;
    }
    return out;
}
static bool actor_type(MarvelCookedStageType t)
{return t==MARVEL_COOKED_STAGE_ENEMY||t==MARVEL_COOKED_STAGE_ENEMY_RUSHER||t==MARVEL_COOKED_STAGE_TROOPER_SHIELD||t==MARVEL_COOKED_STAGE_BEETLE;}
bool marvel_stage01_enemy_initial_state_source(const MarvelStage01TypedCatalog*c,size_t ordinal,MarvelStage01EnemyInitialState*out)
{
    if(!c||!out||ordinal>=c->object_count||!c->accepted_scene.data||!c->objects||!c->groups||!c->members)return false;
    const MarvelStage01TypedActor*a=c->objects+ordinal;
    if(!actor_type(a->type))return false;
    const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnerHandle");
    if(!sp||sp->kind!=MARVEL_ROLE_GUID||sp->width!=1||marvel_stage01_typed_scalar(c,a,"Enemy","SpawnSequence"))return false;
    MarvelStage01EnemyInitialState v={.actor=a,.actor_ordinal=ordinal,.spawner_handle=sp->value.guid[0],
       .camblock_ordinal=SIZE_MAX,.wave_ordinal=SIZE_MAX,.group_ordinal=SIZE_MAX,.spawn_legacy_empty=true};
    if(!eq(v.spawner_handle,(MarvelCookedGuid){0})){
        v.spawner_source=marvel_stage01_typed_actor(c,v.spawner_handle);
        v.spawner_resolves=v.spawner_source&&v.spawner_source->type==MARVEL_COOKED_STAGE_ANIMATED_SPAWNER;
    }
    for(size_t i=0;i<c->object_count&&!v.camblock_source;++i){
        const MarvelStage01TypedActor*b=c->objects+i;
        if(b->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)continue;
        const MarvelCookedRoleField*n=marvel_stage01_typed_scalar(c,b,"CameraBlockTrigger","Waves");
        if(!n||n->kind!=MARVEL_ROLE_LIST_COUNT)return false;
        for(size_t w=0;w<n->value.count&&!v.camblock_source;++w){
            const MarvelCookedRoleField*g=wavefield(c,b,w,"Group"),*active=wavefield(c,b,w,"StartActive");
            if(!g||g->kind!=MARVEL_ROLE_STRING||g->width!=1||!active||active->kind!=MARVEL_ROLE_BOOL||active->width!=1)return false;
            size_t gi=0;
            for(;gi<c->group_count;++gi)if(text(c->groups[gi].name,g->value.text[0]))break;
            if(gi==c->group_count){
                /* Original GroupID.GetGroup may be null and source code
                 * assumes non-null. Refuse if this branch is reached,
                 * rather than claim a different authoritative wave. */
                return false;
            }
            const MarvelStage01TypedGroup*group=c->groups+gi;
            if(group->first_member>c->member_count||group->member_count>c->member_count-group->first_member)return false;
            for(size_t k=0;k<group->member_count;++k)if(eq(c->members[group->first_member+k],a->common.id)){
                v.camblock_source=b;v.camblock_ordinal=i;v.wave_ordinal=w;v.group_ordinal=gi;
                v.group=group;v.wave_start_active=active;break;
            }
        }
    }
    /* Enemy.InitState's exact original legacy-ID check. Actual cooked
     * Enemy lacks serialized legacy ID; SetupSpawnSequence migrates/clears
     * it if nonempty. The actual ordered new SpawnSequences list does not
     * replace that source operand even if a native player is present. */
    if(!v.spawner_resolves&&!v.camblock_source)v.source_initial_state=v.spawn_legacy_empty?7:2;
    else if(!v.spawner_resolves&&v.wave_start_active&&v.wave_start_active->value.flag)v.source_initial_state=1;
    else v.source_initial_state=0;
    *out=v;return true;
}
bool marvel_stage01_enemy_initial_state_live(const MarvelStage01SourceRegistry*r,MarvelStage01LiveFactoryOwner*f,
    const MarvelStage01LiveCharacter*a,MarvelStage01EnemyInitialState*out,MarvelStage01LiveSpawner**spawner,SceneObject**camblock)
{
    if(!r||!f||!a||!out||!spawner||!camblock||a->pool_allocated||a->room!=r->room||f->room!=a->room||
        !marvel_stage01_source_registry_active_scene(r,a->scene)||
        !marvel_stage01_live_character_matches(a,&a->native.common.obj))return false;
    MarvelStage01EnemyInitialState v;
    if(!marvel_stage01_enemy_initial_state_source(a->room->plan->catalog,a->join->source_ordinal,&v)||v.actor!=a->source)return false;
    const MarvelStage01SourceRegistryRow*reg=NULL;
    if(!marvel_stage01_source_registry_find_body(r,&a->native.common.obj,&reg)||reg->source!=a->source)return false;
    SceneObject*sp=NULL,*cb=NULL;MarvelStage01LiveSpawner*owner=NULL;
    if(!eq(v.spawner_handle,(MarvelCookedGuid){0})){
        if(!marvel_stage01_source_registry_read(r,v.spawner_handle,&sp))return false;
        if(v.spawner_resolves){
            if(!sp||sp->kind!=OBJ_MARVEL_ENEMY_SPAWNER)return false;
            for(size_t i=0;i<f->spawner_count;++i)if(&f->spawners[i].obj==sp){owner=f->spawners+i;break;}
            /* Original Enemy stores its own spawner reference; multiple
             * authored enemies can reference one same spawner. Spawner.Setup
             * changes its source owner on each actual reverse Reset. Initial
             * state must use the retained actual Spawner reference, not
             * require this Enemy to remain the spawner current owner. */
            if(!owner||!marvel_stage01_live_spawner_matches(owner,sp)||!owner->enemy||
               !marvel_stage01_live_character_matches(owner->enemy,&owner->enemy->native.common.obj)||
               !marvel_stage01_enemy_spawner_source_owner(a->room->plan->catalog,owner->enemy->join->source_ordinal,&owner->source))return false;
        }else if(sp&&sp->kind==OBJ_MARVEL_ENEMY_SPAWNER)return false;
    }
    if(v.camblock_source){
        if(!marvel_stage01_source_registry_read(r,v.camblock_source->common.id,&cb)||!cb||cb->kind!=OBJ_CAMBLOCK||
           !marvel_stage01_source_registry_find_body(r,cb,&reg)||reg->source!=v.camblock_source)return false;
    }
    *out=v;*spawner=owner;*camblock=cb;return true;
}
