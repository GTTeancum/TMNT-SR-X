#include "marvel_stage01_product_story_launch_owner.h"
#include <string.h>
static bool fail(MarvelStage01ProductStoryLaunchOwner*o){if(o)o->failed=true;return false;}
static bool same_span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool globals(const MarvelStage01ProductStoryLaunchOwner*o)
{
    return o&&o->prepared&&!o->failed&&!o->released&&o->global&&marvel_stage01_product_global_ready(o->global)&&
       o->contexts&&o->contexts->live&&!o->contexts->failed&&o->contexts->story==o->global->story&&o->global->story&&
       o->global->stage_catalog.story==o->global->story&&o->attack&&marvel_native_attack_owner_still_live(o->attack)&&
       o->attack->source_generation==o->global->generation&&same_span(o->attack->settings_source,o->global->game_source);
}
static bool selection(MarvelStage01ProductStoryLaunchOwner*o,MarvelStageDataLiveSelection*out,const MarvelSourcePlayer**participant)
{
    if(!globals(o)||!out||!participant||!marvel_stage_data_read_live_selection(&o->global->stage_catalog,out)||
       !out->original_story_handoff||!marvel_ny_native_context_owns(o->contexts,MARVEL_NY_STORY_STAGE,out->stage_ticket,out->stage_context))return false;
    const MarvelNYStoryStartup*s=o->global->story;MarvelSourcePlayerManager*m=&o->global->players;
    const MarvelSourcePlayer*p=marvel_source_player(m,s->seat);
    bool ready=false,accepted=false;
    if(!p||!p->live||!p->local||!p->controller||!p->save||!m->id||m->class_empty_only||!m->count||
       !marvel_source_save_read_ready(&o->global->save,p->save,&ready,&accepted)||!accepted||
       !o->source->owns_confirmed_player_selection(o->source->ctx,s,m,p))return false;
    /* Read actual source legal flag only. SaveReady was reached in
       original normal frontend; pending later save request need not be
       fabricated complete, and is not a substitute for user consent. */
    (void)ready;
    for(size_t i=0;i<m->count;++i){
        const MarvelSourcePlayer*x=m->rows+i;
        if(!x->live||!x->id||!x->controller||!x->save||x->hero_limit!=2)return false;
        for(size_t h=0;h<x->hero_limit;++h)if(!x->heroes[h].id||!marvel_source_player_character(m,x,(unsigned)h))return false;
    }
    *participant=p;return true;
}
static bool same_view(const GameRunProductLaunchView*a,const GameRunProductLaunchView*b)
{
    return a&&b&&a->attacks.attacks==b->attacks.attacks&&a->attacks.count==b->attacks.count&&
       a->stage_data==b->stage_data&&a->catalog_generation==b->catalog_generation&&a->context==b->context&&a->ticket==b->ticket&&
       a->participant==b->participant&&a->attack_generation==b->attack_generation&&a->settings_generation==b->settings_generation&&
       a->difficulty==b->difficulty&&a->authored_stage_index==b->authored_stage_index;
}
static bool acquire(void*u,const GameStory*story,GameRunProductLaunchView*out)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;MarvelStageDataLiveSelection v;const MarvelSourcePlayer*p=NULL;
    if(!o||o->acquired||!story||story->intro||!out||!selection(o,&v,&p))return fail(o);
    const MarvelStageDataObject*stage=marvel_stage_data_catalog_at(&o->global->stage_catalog,o->global->stage_catalog.selected_ordinal);
    if(!stage||stage!=o->global->current_stage||stage->handle!=v.stage_data||stage->occurrence.row.index!=story->stage||story->stage!=1||
       o->global->story->story_difficulty<0||o->global->story->story_difficulty>2)return fail(o);
    GameRunProductLaunchView a={.stage_data=v.stage_data,.catalog_generation=v.catalog_generation,.context=v.stage_context,.ticket=v.stage_ticket,
       .participant=p->id,.settings_generation=o->global->generation,.difficulty=o->global->story->story_difficulty,.authored_stage_index=story->stage};
    if(!marvel_stage01_product_attack_attach(&o->global->stage_catalog,o->attack,&a))return fail(o);
    o->actual_story=story;o->actual=a;o->acquired=true;*out=a;return true;
}
static bool still(void*u,const GameRunProductLaunchView*v)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;MarvelStageDataLiveSelection now;const MarvelSourcePlayer*p=NULL;
    return o&&o->acquired&&!o->failed&&!o->released&&same_view(v,&o->actual)&&selection(o,&now,&p)&&
       p->id==v->participant&&now.stage_data==v->stage_data&&now.catalog_generation==v->catalog_generation&&
       now.stage_context==v->context&&now.stage_ticket==v->ticket&&o->actual_story&&!o->actual_story->intro&&
       o->actual_story->stage==v->authored_stage_index&&o->global->story->story_difficulty==v->difficulty&&
       marvel_stage01_product_attack_still_owned(&o->global->stage_catalog,o->attack,v)&&
       (!o->session_prepared||o->source->owns_original_graphics_audio_controller(o->source->ctx,v));
}
static bool qualify_room_selection(void*u,const void*r,const GameRunProductLaunchView*v)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    return still(o,v)&&r==o->room&&marvel_stage01_product_story_join(&o->global->stage_catalog,o->room,v);
}
static bool prepare_session(void*u,C3D_RenderTarget*t,const GameRunProductLaunchView*v)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    if(!still(o,v)||o->session_prepared||!t||!o->source->prepare_original_session(o->source->ctx,t,v)||
       !o->source->owns_original_graphics_audio_controller(o->source->ctx,v))return fail(o);
    o->session_prepared=true;return true;
}
static bool profile_equal(const MarvelProductLevelView*a,const MarvelProductLevelView*b)
{return a&&b&&a->header==b->header&&a->trailer==b->trailer&&a->sections==b->sections&&a->sources==b->sources&&
    a->joins==b->joins&&a->settings==b->settings&&a->attack_pools==b->attack_pools;}
static bool stamp(const MarvelProductLevelView*v,MarvelProductSourceKind k,MarvelCookedBytes b)
{return b.data&&b.size&&marvel_product_level_match_source_stamp(v,k,b.data,b.size);}
bool marvel_stage01_product_story_launch_level(MarvelStage01ProductStoryLaunchOwner*o,const MarvelStage01RoomOwner*r,const void*bytes,size_t n)
{
    MarvelProductLevelView v;const MarvelLevelStageAdmission*a=r&&r->plan?r->plan->admission:NULL;
    if(!o||!still(o,&o->actual)||r!=o->room||!a||a->admitted!=bytes||a->admitted_size!=n||
       !marvel_product_level_profile_parse(bytes,n,&v)||v.trailer->metadata_only!=1||!r->plan->original||
       !a->expected_rooms||a->expected_room_count!=1||!r->plan->catalog||r->plan->join_count!=412||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_ENGINE_SETTINGS,o->global->engine_source)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_GAME_SETTINGS,o->global->game_source)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_STAGE_DATA,o->global->stage_catalog.source)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_SCENE,r->plan->original->scene_bytes)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_PLAYFIELD,r->plan->original->playfield_bytes)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_PRIORITIES,o->priorities)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_ATTACK_LIST,o->attack->catalog.source)||
       !stamp(&v,MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,(MarvelCookedBytes){a->expected_rooms[0].bytes,a->expected_rooms[0].size}))return fail(o);
    for(size_t i=0;i<412;++i){
        const MarvelStage01ActorJoin*j=r->plan->joins+i;const MarvelProductActorJoin*k=v.joins+i;
        if(j->source_ordinal>=417||j->source_ordinal!=k->source_ordinal||j->emitted_index!=k->emitted_index||
           j->packed_kind!=(int32_t)k->packed_kind||j->packed_data!=k->packed_data||j->native_kind!=(ObjectKind)k->native_kind||
           memcmp(j->source_guid.identity,k->guid,16))return fail(o);
    }
    return true;
}
static bool runtime_sections(MarvelStage01ProductStoryLaunchOwner*o,const MarvelProductLevelView*v)
{
    if(!o||!still(o,&o->actual)||!v||!v->trailer||v->trailer->section_count!=MARVEL_TABLE_COUNT)return false;
    size_t native=0,external=0,empty=0;
    for(size_t i=0;i<MARVEL_TABLE_COUNT;++i){
        const MarvelProductSectionDisposition*s=v->sections+i;
        if(s->table!=i)return false;
        if(s->mode==MARVEL_SECTION_NATIVE)++native;
        else if(s->mode==MARVEL_SECTION_SOURCE_OWNER)++external;
        else if(s->mode==MARVEL_SECTION_NO_LOCAL_ROWS)++empty;
        else return false;
        /* No positive result from the metadata mode itself. Genuine
           original runtime subsystem authority for every exact row/table. */
        if(!o->source->owns_runtime_section(o->source->ctx,o->room,v,s))return false;
    }
    if(native!=12||external!=20||empty!=13)return false;
    o->section_visits=MARVEL_TABLE_COUNT;return true;
}
static bool qualify_metadata(void*u,const GameRunProductLaunchView*launch,const void*bytes,size_t extent,const struct MarvelProductLevelView*actual)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;MarvelProductLevelView v;
    if(!still(o,launch)||!o->session_prepared||o->profile_owned||
       !marvel_stage01_product_story_launch_level(o,o->room,bytes,extent)||
       !marvel_product_level_profile_parse(bytes,extent,&v)||!profile_equal(&v,actual)||!runtime_sections(o,&v))return fail(o);
    o->profile=v;o->profile_owned=true;return true;
}
static bool settings_source(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    return globals(o)&&gen==o->global->generation&&same_span(e,o->global->engine_source)&&same_span(g,o->global->game_source);
}
static bool read_profile(void*u,const void*b,size_t n,MarvelProductLevelView*out)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    return o&&o->profile_owned&&o->room->plan->admission->admitted==b&&o->room->plan->admission->admitted_size==n&&
       marvel_product_level_profile_parse(b,n,out)&&profile_equal(&o->profile,out);
}
static bool owns_sections(void*u,const MarvelProductLevelView*v)
{MarvelStage01ProductStoryLaunchOwner*o=u;return o&&o->profile_owned&&profile_equal(&o->profile,v)&&runtime_sections(o,v);}
static bool reached(void*u,const MarvelProductCombinedSettings*s)
{MarvelStage01ProductStoryLaunchOwner*o=u;return globals(o)&&o->source->owns_reached_settings_consumers(o->source->ctx,s);}
static bool read_settings(void*u,const GameRunProductLaunchView*v,const void*b,size_t n,const LvlSettings**out)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    return (still(o,v)&&o->profile_owned&&marvel_stage01_product_settings_attach(&o->settings,&o->global->stage_catalog,
       &o->settings_ops,v,b,n,out))||fail(o);
}
static bool camera_seed(void*u,const GameRunProductLaunchView*v,const void*s,size_t bytes,float*x,float*y)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    return still(o,v)&&o->settings.admitted&&marvel_stage01_product_camera_seed(&o->global->stage_catalog,o->room,v,s,bytes,x,y);
}
static bool bind_players(void*u,const GameRunProductLaunchView*v,void*l,Scene*s)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    if(!still(o,v)||o->bound_participants||o->room->phase!=MARVEL_STAGE01_ROOM_READY||l!=o->room->native_level||s!=o->room->scene||
       !o->source->bind_original_participants(o->source->ctx,v,l,s))return fail(o);
    o->bound_participants=true;return true;
}
static bool run_session(void*u,C3D_RenderTarget*t,const GameRunProductLaunchView*v,void*l,Scene*s,GameStory*story)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;
    if(!still(o,v)||!o->bound_participants||o->running||story!=o->actual_story||!t||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||
       l!=o->room->native_level||s!=o->room->scene||!s->started)return fail(o);
    o->running=true;bool result=o->source->run_original_session(o->source->ctx,t,v,l,s,story);o->running=false;return result;
}
static void release(void*u,GameRunProductLaunchView*v)
{
    MarvelStage01ProductStoryLaunchOwner*o=u;if(!o||o->released)return;
    /* Native caller has revoked room and disposed actual Level/Scene.
       Caller still owns the original global resource/session lease. */
    if(o->session_prepared)o->source->release_original_session(o->source->ctx,&o->actual);
    marvel_stage01_product_settings_retire(&o->settings);o->released=true;o->acquired=false;o->profile_owned=false;
    o->actual_story=NULL;o->actual=(GameRunProductLaunchView){0};o->profile=(MarvelProductLevelView){0};
    if(v)*v=(GameRunProductLaunchView){0};
}
bool marvel_stage01_product_story_launch_prepare(MarvelStage01ProductStoryLaunchOwner*o,MarvelStage01ProductGlobalData*g,
    MarvelNYNativeContextOwner*c,MarvelNativeAttackOwner*a,MarvelStage01RoomOwner*r,MarvelCookedBytes priorities,const MarvelStage01ProductStoryLaunchHooks*h)
{
    if(!o||o->prepared||!g||!c||!a||!r||!priorities.data||!priorities.size||!h||!h->ctx||
       !h->owns_confirmed_player_selection||!h->owns_original_graphics_audio_controller||!h->prepare_original_session||
       !h->owns_runtime_section||!h->owns_reached_settings_consumers||!h->bind_original_participants||
       !h->run_original_session||!h->release_original_session)return false;
    *o=(MarvelStage01ProductStoryLaunchOwner){.global=g,.contexts=c,.attack=a,.room=r,.source=h,.priorities=priorities,.prepared=true};
    o->settings_ops=(MarvelStage01ProductSettingsOps){.ctx=o,.owns_global_source=settings_source,.read_admitted_runtime_profile=read_profile,
       .owns_runtime_dispositions=owns_sections,.owns_reached_consumers=reached};
    o->ops=(GameRunProductSessionOps){.ctx=o,.acquire_original_launch=acquire,.still_owns_launch=still,
       .qualify_room_selection=qualify_room_selection,.prepare_original_session=prepare_session,.read_original_common_settings=read_settings,
       .qualify_runtime_metadata=qualify_metadata,.read_original_camera_seed=camera_seed,.bind_original_participants=bind_players,
       .run_original_session=run_session,.release_original_launch=release};
    return globals(o)||fail(o);
}
const GameRunProductSessionOps*marvel_stage01_product_story_launch_ops(const MarvelStage01ProductStoryLaunchOwner*o)
{return o&&o->prepared&&!o->failed&&!o->released?&o->ops:NULL;}
bool marvel_stage01_product_story_launch_selection(MarvelStage01ProductStoryLaunchOwner*o,MarvelStage01SelectionVisit*out)
{return o&&still(o,&o->actual)&&marvel_stage01_product_story_selection(&o->global->stage_catalog,out);}
bool marvel_stage01_product_story_launch_ready(MarvelStage01ProductStoryLaunchOwner*o,const MarvelStage01SelectionVisit*v)
{return o&&v&&still(o,&o->actual)&&v->original_story_handoff&&v->stage_data==o->actual.stage_data&&v->catalog_generation==o->actual.catalog_generation;}
bool marvel_stage01_product_story_launch_run(MarvelStage01ProductStoryLaunchOwner*o,C3D_RenderTarget*t,GameStory*s)
{
    MarvelStageDataLiveSelection v;const MarvelSourcePlayer*p=NULL;
    if(!o||!s||s->intro||!t||!selection(o,&v,&p)||o->acquired||o->room->phase!=MARVEL_STAGE01_ROOM_EMPTY)return false;
    return gameRunProductWithLevelAdmission(t,s,marvel_stage01_room_admit_level,o->room,marvel_stage01_room_hooks(),&o->ops);
}

bool marvel_stage01_product_story_launch_mount(MarvelStage01ProductStoryLaunchOwner*o,C3D_RenderTarget*t,GameStory*s)
{
    MarvelStageDataLiveSelection v;const MarvelSourcePlayer*p=NULL;
    if(!o||!s||s->intro||!t||!selection(o,&v,&p)||o->acquired||o->mounted||
       !o->source->owns_original_loading_transition||!o->source->retire_original_context_before_native||
       o->room->phase!=MARVEL_STAGE01_ROOM_EMPTY)return false;
    const bool ok=gameProductMountOriginalWithLevelAdmission(t,s,marvel_stage01_room_admit_level,o->room,marvel_stage01_room_hooks(),&o->ops);
    if(!ok)return fail(o);
    o->mounted=true;
    GameRunProductMountedView m;
    if(!marvel_stage01_product_story_launch_read_mount(o,&m)){gameProductRetireOriginalMount(&o->ops);o->mounted=false;return fail(o);}
    return true;
}
bool marvel_stage01_product_story_launch_read_mount(MarvelStage01ProductStoryLaunchOwner*o,GameRunProductMountedView*out)
{
    if(!o||!out||!o->mounted||o->running||!o->bound_participants||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||
       !still(o,&o->actual)||!gameProductReadOriginalMount(&o->ops,out)||!same_view(out->launch,&o->actual)||
       out->story!=o->actual_story||out->scene!=o->room->scene||out->native_level!=o->room->native_level||!out->target)return false;
    return true;
}
bool marvel_stage01_product_story_launch_loading(MarvelStage01ProductStoryLaunchOwner*o,bool actual_loading)
{
    GameRunProductMountedView m;
    if(!marvel_stage01_product_story_launch_read_mount(o,&m)||!o->source->owns_original_loading_transition||
       !o->source->owns_original_loading_transition(o->source->ctx,m.launch,actual_loading)||
       !gameProductSetOriginalContextLoading(m.target,m.launch,m.native_level,m.scene,actual_loading))return fail(o);
    if(!actual_loading)o->loading_completed=true;
    return true;
}
bool marvel_stage01_product_story_launch_retire_mount(MarvelStage01ProductStoryLaunchOwner*o)
{
    if(!o||!o->mounted||o->released||o->running||!o->source||!o->source->retire_original_context_before_native||
       !o->source->retire_original_context_before_native(o->source->ctx,&o->actual))return false;
    if(!gameProductRetireOriginalMount(&o->ops))return fail(o);
    o->mounted=false;return o->released;
}
