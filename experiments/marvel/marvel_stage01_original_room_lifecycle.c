#include "marvel_stage01_original_room_lifecycle.h"
static bool fail(MarvelStage01OriginalRoomLifecycle *l)
{ if(l)l->failed=true;return false; }
static bool live(const MarvelStage01OriginalRoomLifecycle *l)
{
    return l&&!l->failed&&l->room&&l->factory&&l->factory->room==l->room&&
        l->room->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&l->room->scene&&
        l->room->receipt_count==412&&!l->room->membership.fault&&l->ops&&
        l->ops->owns_context(l->ops->ctx,l->room);
}
static bool phase(MarvelStage01OriginalRoomLifecycle *l,MarvelStage01RoomSourcePhase phase)
{
    if(!live(l)||l->source_phase_count!=(size_t)phase||!l->ops->phase(l->ops->ctx,l->room,phase)||!live(l))return fail(l);
    ++l->source_phase_count;return true;
}
static bool row_visit(MarvelStage01OriginalRoomLifecycle *l,size_t ordinal,MarvelStage01SourceActorVisit visit)
{
    if(!live(l)||ordinal>=l->room->plan->catalog->object_count)return fail(l);
    MarvelStage01RoomOwner *r=l->room;
    const MarvelStage01TypedActor *a=r->plan->catalog->objects+ordinal;
    if(a->is_texture)return l->ops->texture_visit(l->ops->ctx,r,ordinal,a,visit)||fail(l);
    size_t i=0;
    while(i<r->plan->join_count&&r->plan->joins[i].source_ordinal!=ordinal)++i;
    if(i==r->plan->join_count)return fail(l);
    const MarvelStage01ActorJoin *j=r->plan->joins+i;
    const MarvelStage01ActorReceipt *receipt=r->storage.receipts+i;
    SceneObject *o=NULL;
    if(!receipt->actor_id||!marvel_scene_identity_resolve(&r->identities,receipt->actor_id,&o)||!o||
       !marvel_stage01_room_verify_actor_join(r,r->scene,i,receipt->admitted_row,o))return fail(l);
    bool native_vt_reached=false;
    if(!l->ops->qualify_actor_visit(l->ops->ctx,r,j,o,visit,&native_vt_reached))return fail(l);
    if(visit==MARVEL_SOURCE_ACTOR_INIT){
        /* Actual GameObjectLayer.Init skips only already initialized
         * source objects; qualifier verifies their actual prior source
         * initialization, not a native flag alone. */
        if(l->factory->slots[i].cls!=MARVEL_FACTORY_OTHER){
            if(o->initialized||!marvel_stage01_live_factory_init_actor(l->factory,receipt->actor_id))return fail(l);
        }else{
            if(!l->ops->other_init(l->ops->ctx,r,j,o,receipt->actor_id))return fail(l);
            if(o->kind==OBJ_CUTSCENE&&!marvel_stage01_room_resolve_cinematic(r,receipt->actor_id))return fail(l);
        }
        if(!o->initialized)return fail(l);
    }else if(native_vt_reached){
        if(!o->initialized||!o->vt)return fail(l);
        if(visit==MARVEL_SOURCE_ACTOR_RESET){if(!o->vt->reset)return fail(l);o->vt->reset(o,r->scene);}
        else if(visit==MARVEL_SOURCE_ACTOR_POSTRESET){if(!o->vt->postReset)return fail(l);o->vt->postReset(o,r->scene);}
        else if(visit==MARVEL_SOURCE_ACTOR_VISIBILITY){if(!o->vt->updateVisibility)return fail(l);o->vt->updateVisibility(o,r->scene);}
        else return fail(l);
    }else if((visit==MARVEL_SOURCE_ACTOR_RESET&&o->vt&&o->vt->reset)||
             (visit==MARVEL_SOURCE_ACTOR_POSTRESET&&o->vt&&o->vt->postReset)){
        /* A reached actual source implementation cannot be skipped. */
        return fail(l);
    }
    return (live(l)&&l->ops->verify_actor_visit(l->ops->ctx,r,j,o,visit))||fail(l);
}
static bool rows(MarvelStage01OriginalRoomLifecycle *l,MarvelStage01SourceActorVisit visit,size_t *count)
{
    const size_t n=l->room->plan->catalog->object_count;
    const bool reverse=visit==MARVEL_SOURCE_ACTOR_RESET||visit==MARVEL_SOURCE_ACTOR_POSTRESET;
    if(n!=417||*count)return fail(l);
    for(size_t i=0;i<n;++i){if(!row_visit(l,reverse?n-1-i:i,visit))return fail(l);++*count;}
    return true;
}
bool marvel_stage01_original_room_lifecycle_run(MarvelStage01OriginalRoomLifecycle *l,MarvelStage01RoomOwner *r,
    MarvelStage01LiveFactoryOwner *f,const MarvelStage01OriginalRoomLifecycleOps *o)
{
    if(!l||l->begun||l->failed||!r||!f||!f->configured||f->room!=r||!o||!o->ctx||!o->owns_context||
       !o->phase||!o->texture_visit||!o->other_init||!o->qualify_actor_visit||!o->verify_actor_visit)return false;
    l->room=r;l->factory=f;l->ops=o;l->begun=true;
#define P(x) if(!phase(l,MARVEL_ROOM_##x))return fail(l)
    P(INIT_OPEN_ACTIVE_CONTEXT);P(INIT_FLATTEN_OWNED_ALREADY_COOKED);P(INIT_HUD_RENDER_TARGETS);
    P(INIT_CONTEXT);P(INIT_COLLISION_MANAGER);P(INIT_GLOBAL_POOL_MANAGER);P(INIT_PLAYFIELD_AND_REGISTRY);
    P(INIT_BIND_ALL_SOURCE_SCENE);P(INIT_PLAYFIELD_PRE_GO_LAYER);P(INIT_GO_LAYER_BASE_AND_OVERLAYS);
    if(!rows(l,MARVEL_SOURCE_ACTOR_INIT,&l->init_count))return fail(l);
    P(INIT_PLAYFIELD_POST_GO_LAYER);P(INIT_HUD);P(INIT_MINIMAP_AND_DEVICE);P(INIT_BASE_CONTEXT_RESET);
    P(INIT_CAMERAS_AND_SCENE_INFO);
    /* Original source removes difficulty/type2 or mode/type4 groups only
     * after original Init. Actual Stage01 source contains neither. Refuse
     * changed source rather than retaining filtered actors accidentally. */
    for(size_t i=0;i<r->plan->catalog->group_count;++i)
        if(r->plan->catalog->groups[i].type==2||r->plan->catalog->groups[i].type==4)return fail(l);
    P(INIT_DIFFICULTY_MODE_FILTER);
    P(RESET_SCENE_FLAGS_AND_CACHE);P(RESET_PLAYER_INFO);P(RESET_SPAWNER_POLICY);
    P(RESET_BASE_CONTEXT_AND_PLAYERS);P(RESET_ACTIVE_SCENE_AND_REGISTRY);P(RESET_BIND_ALL_SOURCE_SCENE);
    P(RESET_GROUP_INFO_AND_HUD);P(RESET_START_GAME_IF_REQUIRED);P(RESET_PLAYFIELD_PRE_GO_LAYER);
    P(RESET_GO_LAYER_BASE_AND_REMOVE_TRANSIENTS);
    /* Source inserted overlays at indices 0/1; their virtual Reset and
     * PostReset must be visited by their base/layer owner at the original
     * tail of each reverse pass, not as stock authored source rows. */
    if(!rows(l,MARVEL_SOURCE_ACTOR_RESET,&l->reset_count))return fail(l);
    P(RESET_GO_LAYER_RESET_OVERLAYS);
    if(!rows(l,MARVEL_SOURCE_ACTOR_POSTRESET,&l->postreset_count))return fail(l);
    P(RESET_GO_LAYER_POSTRESET_OVERLAYS);P(RESET_GO_LAYER_VISIBILITY_OVERLAYS);
    if(!rows(l,MARVEL_SOURCE_ACTOR_VISIBILITY,&l->visibility_count))return fail(l);
    P(RESET_PLAYFIELD_POST_GO_LAYER);P(RESET_DAMAGE_DISPLAY_AND_COLLISIONS);P(RESET_SOUND_AND_SPEED);
    P(RESET_SHADER_AMBIENT_AND_AUDIO);P(RESET_SCENE_INFO_AND_GAME_INFO);P(RESET_SPAWN_PLAYERS);
    P(RESET_FORCE_CAMERA_POSITION);P(RESET_UPDATE_CAMERAS_AND_STARTED);P(RESET_HUD_POSTRESET);
#undef P
    if(!r->scene->started||!live(l)||!marvel_stage01_live_factory_ready(f))return fail(l);
    l->done=true;return true;
}
