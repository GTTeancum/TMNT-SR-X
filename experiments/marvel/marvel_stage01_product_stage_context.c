#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_product_collision_session.h"
#include <string.h>
static bool fail(MarvelStage01ProductStageContextOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductStageContextOwner*o,const MarvelNYStoryStartup*s,MarvelStage01Id id)
{
    return o&&o->prepared&&!o->failed&&o->story==s&&s&&s->ops&&s->ops->product_stage==&o->ops&&
       o->global&&marvel_stage01_product_global_ready(o->global)&&o->global->story==s&&o->global->stage_catalog.story==s&&
       o->contexts&&o->contexts->live&&!o->contexts->failed&&o->contexts->story==s&&id&&s->ticket&&
       marvel_ny_native_context_owns(o->contexts,MARVEL_NY_STORY_STAGE,s->ticket,id)&&
       o->source->owns_actual_stage_context(o->source->ctx,o->contexts,s,id);
}
static bool owns_entry(void*u,const MarvelNYStoryStartup*s,MarvelStage01Id id)
{
    MarvelStage01ProductStageContextOwner*o=u;
    return live(o,s,id)&&o->contexts->ticking&&!o->contexts->pending&&!o->entering&&!o->context&&!o->ticket&&
       s->phase==MARVEL_NY_STORY_WAIT_STAGE&&!s->context&&o->global->current_stage&&
       o->global->current_stage->handle==s->native_stage;
}
static bool step(MarvelStage01ProductStageContextOwner*o,MarvelStage01Step p)
{
    if(!live(o,o->story,o->context)||!o->entering||
       !o->source->source_stage_step(o->source->ctx,p,o->story,&o->session->room)||
       !o->source->verify_source_stage_step(o->source->ctx,p,o->story,&o->session->room))return fail(o);
    ++o->stage_steps;return true;
}
static bool enter(void*u,MarvelNYStoryStartup*s,MarvelStage01Id id)
{
    MarvelStage01ProductStageContextOwner*o=u;
    if(!live(o,s,id)||o->entering||o->context||s->context!=id||!o->contexts->ticking||s->phase!=MARVEL_NY_STORY_WAIT_STAGE||
       !marvel_stage_data_entered_original_stage(&o->global->stage_catalog,id))return fail(o);
    o->context=id;o->ticket=s->ticket;o->entering=true;
    if(!step(o,MARVEL_NY_STAGE_CONTEXT_INIT)||!step(o,MARVEL_NY_UNLOAD_SCENE))return fail(o);
    /* Actual original Stage.Load reads exact typed Scene and its derived
       Playfield through original source callbacks; retained room plan is
       constructed by this real adoption, not class diagnostic state. */
    s->content_failure=(MarvelStage01ContentFailure){0};
    if(!marvel_cooked_string_equals(s->room,"Level\\Scene2d\\Level01\\Level01")||marvel_stage01_load_native_content(&s->ops->files,&s->ops->scene_defs,&s->ops->field_defs,&s->buffers->native,
       &s->world_content,&s->content_failure)!=MARVEL_NY_CONTENT_OK||
       !s->ops->adopt_loaded_room(s->ops->ctx,s->native_stage,s->room,&s->world_content))return fail(o);
    if(!o->session->configured||o->session->launch!=o->launch||o->launch->room!=&o->session->room||
       o->session->room.phase!=MARVEL_STAGE01_ROOM_EMPTY||o->session->room.plan->original!=&s->world_content||
       o->launch->global!=o->global||o->launch->contexts!=o->contexts||!o->session->collision)return fail(o);
    C3D_RenderTarget*t=NULL;GameStory*actual=NULL;
    if(!o->source->read_actual_story_carrier(o->source->ctx,s,&t,&actual)||!t||!actual||actual->intro||
       actual->stage!=o->global->current_stage->occurrence.row.index||
       !marvel_stage01_product_story_launch_mount(o->launch,t,actual)||!o->focused||!o->room_attached||
       !o->scene_init_done||s->phase!=MARVEL_NY_STORY_FOCUSED)return fail(o);
    o->entering=false;o->mounted=true;return true;
}
static bool authored(const MarvelStage01RoomOwner*r,size_t ordinal,SceneObject**out,MarvelSceneIdentity*id)
{
    if(!r||!r->plan||!out||!id||ordinal>=r->plan->catalog->object_count||r->plan->catalog->objects[ordinal].is_texture)return false;
    size_t found=0;*id=0;*out=NULL;
    for(size_t i=0;i<r->receipt_count;++i){
        const MarvelStage01ActorJoin*j=r->plan->joins+i;if(j->source_ordinal!=ordinal)continue;
        if(j->emitted_index!=i||!r->storage.receipts[i].actor_id||
           !marvel_scene_identity_resolve(&r->identities,r->storage.receipts[i].actor_id,out)||!*out||(*out)->kind!=j->native_kind)return false;
        *id=r->storage.receipts[i].actor_id;++found;
    }
    return found==1;
}
bool marvel_stage01_product_stage_attach_room(MarvelStage01ProductStageContextOwner*o,MarvelStage01RoomOwner*r)
{
    if(!o||!live(o,o->story,o->context)||!o->entering||o->room_attached||r!=&o->session->room||
       r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||r->receipt_count!=412||r->plan->catalog->object_count!=417||
       r->plan->original!=&o->story->world_content||!step(o,MARVEL_NY_ATTACH_ROOM_INFO))return fail(o);
    for(size_t i=417;i-->0;){
        const MarvelStage01TypedActor*a=r->plan->catalog->objects+i;
        if(a->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT&&a->type!=MARVEL_COOKED_STAGE_ROOM_ENTRANCE)continue;
        SceneObject*b=NULL;MarvelSceneIdentity id=0;const bool first=o->entrances==0;
        if(!authored(r,i,&b,&id)||!a->common.name.data||!a->common.name.size||
           !o->source->register_actual_entrance(o->source->ctx,r,i,b,id,a->common.name,first)||
           !o->source->verify_actual_entrance(o->source->ctx,r,i,b,id,a->common.name,first))return fail(o);
        ++o->entrances;
    }
    if(!o->entrances)return fail(o);o->room_attached=true;return true;
}
static bool add(MarvelStage01ProductStageContextOwner*o,MarvelStage01ProductFocusRef x)
{
    if(o->focus_count==o->focus_capacity)return false;
    for(size_t i=0;i<o->focus_count;++i){
        const MarvelStage01ProductFocusRef*y=o->focus_rows+i;
        if((x.body&&y->body==x.body)||(x.texture&&y->texture&&x.source==y->source)||
           (x.overlay&&y->overlay&&x.native_overlay==y->native_overlay))return false;
    }
    o->focus_rows[o->focus_count++]=x;return true;
}
static bool physical_ref(MarvelStage01ProductStageContextOwner*o,SceneObject*b,MarvelStage01ProductFocusRef*x)
{
    MarvelStage01RoomOwner*r=&o->session->room;uint64_t life=0;
    if(!b||!b->initialized||!sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,b,&life)||!life)return false;
    *x=(MarvelStage01ProductFocusRef){.body=b,.incarnation=life,.room_generation=r->room_generation,.source_ordinal=SIZE_MAX};
    return true;
}
static bool snapshot(MarvelStage01ProductStageContextOwner*o)
{
    MarvelStage01RoomOwner*r=&o->session->room;Scene*s=r->scene;MarvelStage01ProductFocusRef overlays[2]={{0}};
    if(!s||!marvel_stage01_source_registry_ready(o->registry)||!o->source->read_original_overlays(o->source->ctx,r,overlays))return false;
    memset(o->focus_rows,0,o->focus_count*sizeof *o->focus_rows);o->focus_count=0;size_t logical_overlays=0;
    for(size_t i=0;i<2;++i){
        const MarvelStage01ProductFocusRef*x=overlays+i;
        /* Original Playfield inserts foreground then background. A source
           logical ColorOverlay owns the real Scene overlay native field;
           do not introduce a dummy native SceneObject for that carrier. */
        const void*expected=i==0?(const void*)&s->foregroundOverlay:(const void*)&s->backgroundOverlay;
        if(!x->overlay||x->texture||x->dynamic||x->source||x->native_overlay!=expected||!x->overlay_allocation||
           x->source_ordinal!=SIZE_MAX||x->room_generation!=r->room_generation||!o->source->owns_overlay(o->source->ctx,r,x))return false;
        if(x->body){
            MarvelStage01ProductFocusRef y;
            if(!physical_ref(o,x->body,&y)||y.incarnation!=x->incarnation)return false;
        }else{if(x->incarnation||x->member)return false;++logical_overlays;}
        if(!add(o,*x))return false;
    }
    for(size_t i=0;i<417;++i){
        const MarvelStage01TypedActor*a=r->plan->catalog->objects+i;
        if(a->is_texture){
            if(!o->registry->owns_static_texture(o->registry->texture_ctx,r,i,a))return false;
            const MarvelStage01ProductFocusRef x={.source=a,.source_ordinal=i,.texture=true,.room_generation=r->room_generation};
            if(!add(o,x))return false;continue;
        }
        SceneObject*b=NULL;MarvelSceneIdentity id=0;MarvelStage01ProductFocusRef x;const MarvelStage01SourceRegistryRow*v=NULL;
        if(!authored(r,i,&b,&id)||!physical_ref(o,b,&x)||!marvel_stage01_source_registry_find_body(o->registry,b,&v)||
           !v||v->source!=a||v->member_id!=id||v->pending||v->external||v->pooled)return false;
        x.source=a;x.source_ordinal=i;x.member=id;if(!add(o,x))return false;
    }
    /* Original dynamic appended physical source rows follow the authored
       logical list. Their actual native append order is retained; never
       confuse separately inserted overlays with runtime source births. */
    for(int i=0;i<s->objectCount;++i){
        SceneObject*b=s->objects[i];bool seen=false;
        for(size_t j=0;j<o->focus_count;++j)if(o->focus_rows[j].body==b){seen=true;break;}
        if(seen)continue;
        MarvelStage01ProductFocusRef x;const MarvelStage01SourceRegistryRow*v=NULL;
        if(!physical_ref(o,b,&x)||!marvel_stage01_source_registry_find_body(o->registry,b,&v)||!v||!v->member_id||v->pending||
           !(v->external||v->pooled)||!o->source->owns_dynamic(o->source->ctx,r,b,x.incarnation))return false;
        x.dynamic=true;x.source=v->source;x.member=v->member_id;if(!add(o,x))return false;
    }
    return o->focus_count==(size_t)s->objectCount+5+logical_overlays&&o->focus_count>=419;
}
static bool current_ref(MarvelStage01ProductStageContextOwner*o,const MarvelStage01ProductFocusRef*x)
{
    MarvelStage01RoomOwner*r=&o->session->room;
    if(x->room_generation!=r->room_generation)return false;
    if(x->texture)return x->source_ordinal<417&&x->source==r->plan->catalog->objects+x->source_ordinal&&x->source->is_texture&&
       o->registry->owns_static_texture(o->registry->texture_ctx,r,x->source_ordinal,x->source);
    if(x->overlay){
        if(!x->native_overlay||!x->overlay_allocation||!o->source->owns_overlay(o->source->ctx,r,x))return false;
        if(!x->body)return !x->incarnation&&!x->member;
        MarvelStage01ProductFocusRef now;return physical_ref(o,x->body,&now)&&now.incarnation==x->incarnation;
    }
    MarvelStage01ProductFocusRef now;SceneObject*b=NULL;
    if(!physical_ref(o,x->body,&now)||now.incarnation!=x->incarnation)return false;
    if(!marvel_scene_identity_resolve(&r->identities,x->member,&b)||b!=x->body)return false;
    if(x->dynamic)return o->source->owns_dynamic(o->source->ctx,r,b,x->incarnation);
    const MarvelStage01SourceRegistryRow*v=NULL;
    return x->source_ordinal<417&&x->source==r->plan->catalog->objects+x->source_ordinal&&
       marvel_stage01_source_registry_find_body(o->registry,b,&v)&&v&&v->source==x->source&&v->member_id==x->member;
}
static bool focus_pass(MarvelStage01ProductStageContextOwner*o,MarvelStage01ProductFocusVisit p,size_t*out)
{
    MarvelStage01RoomOwner*r=&o->session->room;
    if(!o->focus_in_progress||!snapshot(o)||*out)return false;const int count=r->scene->objectCount;
    for(size_t i=o->focus_count;i-->0;){
        const MarvelStage01ProductFocusRef*x=o->focus_rows+i;
        if(!current_ref(o,x)||!o->source->focus_visit(o->source->ctx,r,x,p)||
           !o->source->verify_focus_visit(o->source->ctx,r,x,p)||r->scene->objectCount!=count||!current_ref(o,x))return false;
        ++*out;
    }
    return *out==o->focus_count;
}
static bool id_for(MarvelStage01ProductStageContextOwner*o,size_t ordinal,MarvelSceneIdentity*id)
{
    SceneObject*b=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    return authored(&o->session->room,ordinal,&b,id)&&b->initialized&&
       marvel_stage01_source_registry_find_body(o->registry,b,&r)&&r&&r->member_id==*id&&r->source==o->session->room.plan->catalog->objects+ordinal;
}
static bool owns_init(void*u,const MarvelNYStoryStartup*s,MarvelStage01Id id,const MarvelStage01Boot*b)
{
    MarvelStage01ProductStageContextOwner*o=u;
    return live(o,s,id)&&o->entering&&o->room_attached&&o->scene_init_done&&b==&o->receipt&&b->native_initialized&&!b->focused&&
       o->session->room.phase==MARVEL_STAGE01_ROOM_READY&&o->session->lifecycle_done&&o->session->collision->reset_done;
}
static bool owns_focus(void*u,const MarvelNYStoryStartup*s,MarvelStage01Id id)
{
    MarvelStage01ProductStageContextOwner*o=u;
    return live(o,s,id)&&o->entering&&o->scene_init_done&&o->focused&&!o->focus_in_progress&&
       o->repeated_reset.actual_complete&&o->regain_visits>=419&&o->post_regain_visits>=419&&o->session->room.phase==MARVEL_STAGE01_ROOM_READY;
}
bool marvel_stage01_product_stage_owns_repeat(void*u,const MarvelStage01RoomOwner*r,unsigned visit)
{
    MarvelStage01ProductStageContextOwner*o=u;
    return visit==2&&o&&live(o,o->story,o->context)&&o->entering&&o->contexts->ticking&&o->room_attached&&
       o->scene_init_done&&o->repeat_in_progress&&!o->focused&&!o->focus_in_progress&&r==&o->session->room&&
       r->selection.original_story_handoff&&r->scene_id&&r->original_scene_reset_visits==1&&
       (r->phase==MARVEL_STAGE01_ROOM_READY||r->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED);
}
bool marvel_stage01_product_stage_finish_scene(MarvelStage01ProductStageContextOwner*o,MarvelStage01RoomOwner*r)
{
    if(!o||!live(o,o->story,o->context)||!o->entering||!o->room_attached||o->scene_init_done||r!=&o->session->room||
       r->phase!=MARVEL_STAGE01_ROOM_READY||!o->session->lifecycle_done||!o->session->collision->reset_done||
       !id_for(o,14,&o->receipt.intro)||!id_for(o,62,&o->receipt.city)||!id_for(o,15,&o->receipt.camera)||
       !id_for(o,16,&o->receipt.waypoint)||!id_for(o,74,&o->receipt.room_intro)||!id_for(o,124,&o->receipt.first_cast_target)||
       !step(o,MARVEL_NY_SCENE_LATCH_CAMERAS_INFO_INIT)||!step(o,MARVEL_NY_REGISTER_FIRST_ROOM)||!step(o,MARVEL_NY_LOSE_FOCUS))return fail(o);
    o->scene_init_done=true;o->receipt.native_initialized=true;
    if(!marvel_ny_story_product_stage_init_complete(o->story,o->context,&o->receipt)||
       !step(o,MARVEL_NY_STAGE_RESET_PREAMBLE)||!step(o,MARVEL_NY_SWITCH_ACTIVE_NO_FOCUS))return fail(o);
    /* Original Stage.Reset IL actually calls Scene.Context.Reset again.
       Before source LoseFocus, independently enforce complete real repeat
       lifecycle and registry generation on the same physical scene. */
    uint64_t previous=o->registry->generation;const size_t original_dynamic=o->registry->count>=417?o->registry->count-417:SIZE_MAX;
    if(original_dynamic==SIZE_MAX||!o->session->repeat_source)return fail(o);
    o->repeat_in_progress=true;
    bool repeated=marvel_stage01_product_room_session_repeat_context_reset(o->session,r,&o->repeated_reset);
    o->repeat_in_progress=false;
    if(!repeated||
       !o->repeated_reset.actual_complete||o->repeated_reset.room_generation!=r->room_generation||
       o->repeated_reset.previous_registry_generation!=previous||o->repeated_reset.registry_generation==previous||
       o->repeated_reset.registry_generation!=o->registry->generation||o->repeated_reset.set_scene_visits<419+original_dynamic||
       o->repeated_reset.authored_resets!=417||o->repeated_reset.authored_postresets!=417||
       o->repeated_reset.overlay_resets!=2||o->repeated_reset.overlay_postresets!=2||
       o->repeated_reset.transient_unspawns+o->repeated_reset.transient_uninits<original_dynamic||
       o->repeated_reset.visibility_visits<419||o->repeated_reset.original_collision_reset_visits<2||
       !marvel_stage01_product_room_session_verify_repeat(o->session,r,&o->repeated_reset)||
       !step(o,MARVEL_NY_LOSE_FOCUS)||!step(o,MARVEL_NY_SWITCH_ACTIVE_NO_FOCUS)||
       !step(o,MARVEL_NY_REGAIN_FOCUS_PREFIX))return fail(o);
    o->focus_in_progress=true;
    if(!focus_pass(o,MARVEL_STAGE_FOCUS_REGAIN,&o->regain_visits)||
       !focus_pass(o,MARVEL_STAGE_FOCUS_POST_REGAIN,&o->post_regain_visits)||
       !step(o,MARVEL_NY_REGAIN_FOCUS_TAIL)||!step(o,MARVEL_NY_STAGE_RESET_TAIL))return fail(o);
    o->focus_in_progress=false;o->focused=true;
    return marvel_ny_story_product_stage_focus_complete(o->story,o->context)||fail(o);
}
bool marvel_stage01_product_stage_reached_entry(MarvelStage01ProductStageContextOwner*o,MarvelStage01Id ticket,MarvelStage01Id context)
{
    return o&&o->prepared&&o->story&&ticket==o->story->ticket&&ticket==o->contexts->entered_ticket&&
       marvel_ny_story_product_stage_enter(o->story,context);
}
bool marvel_stage01_product_stage_context_prepare(MarvelStage01ProductStageContextOwner*o,MarvelStage01ProductGlobalData*g,
    MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,MarvelStage01ProductRoomSession*r,MarvelStage01ProductStoryLaunchOwner*l,
    MarvelStage01SourceRegistry*registry,const MarvelStage01ProductStageSourceOps*h,MarvelStage01ProductFocusRef*rows,size_t cap)
{
    if(!o||o->prepared||!g||!c||!s||!r||!l||!registry||!h||!h->ctx||!h->owns_actual_stage_context||
       !h->source_stage_step||!h->verify_source_stage_step||!h->register_actual_entrance||!h->verify_actual_entrance||
       !h->read_original_overlays||!h->owns_overlay||!h->owns_dynamic||!h->focus_visit||!h->verify_focus_visit||
       !h->read_actual_story_carrier||!rows||cap<432)return false;
    *o=(MarvelStage01ProductStageContextOwner){.global=g,.contexts=c,.story=s,.session=r,.launch=l,.registry=registry,.source=h,
       .focus_rows=rows,.focus_capacity=cap,.prepared=true};
    o->ops=(MarvelNYProductStageOps){o,owns_entry,enter,owns_init,owns_focus};return true;
}
