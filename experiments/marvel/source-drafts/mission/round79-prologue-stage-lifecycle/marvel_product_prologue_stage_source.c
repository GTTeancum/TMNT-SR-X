#include "marvel_product_prologue_stage_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static const char stage_type[]="Paris.Engine.Stages.Stage, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static const char scene_path[]="Level\\Scene2d\\LevelPrologue\\LevelPrologue";
static bool same(const MarvelPrologueStageScene*a,const MarvelPrologueStageScene*b){
 return a->source_scene&&a->source_scene==b->source_scene&&a->native_scene&&a->native_scene==b->native_scene&&a->room&&a->room==b->room&&
 a->scene_object&&a->scene_object==b->scene_object&&a->room_object&&a->room_object==b->room_object;
}
static bool fail(MarvelProductPrologueStageSource*o){if(o)o->failed=true;return false;}
static bool root(const MarvelProductPrologueStageSource*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->request&&o->request->prepared&&o->request->requested&&!o->request->failed&&
 o->registry&&o->registry->prepared&&!o->registry->main_only&&o->registry==&o->request->binding->registry&&o->info&&
 o->info->kind==MARVEL_NY_NATIVE_PROLOGUE_STAGE&&o->info->context&&o->info->ticket==o->request->ticket&&
 marvel_cooked_string_equals(o->info->path,stage_type)&&o->data&&o->request->entry->stage==o->data&&
 o->request->entry->story->store->globals->data->current_stage==o->data&&marvel_cooked_string_equals(o->scene_path,scene_path);
}
static bool phase(MarvelProductPrologueStageSource*o,MarvelPrologueStagePhase p){
 if(!root(o)||o->phase||o->uninitialized)return false;o->phase=p;
 if(!o->ops->owns_actual_phase(o->ops->ctx,o,p)){o->phase=0;return false;}return true;
}
static bool finish(MarvelProductPrologueStageSource*o,bool ok){o->phase=0;return ok||fail(o);}
#define OP(x) o->ops->x
#define U o->ops->ctx
bool marvel_product_prologue_stage_construct(MarvelProductPrologueStageSource*o,const MarvelProductPrologueStageRequest*q,const MarvelProductPostbootRegistry*r,const MarvelProductPostbootInfo*i,const MarvelProductPrologueStageOps*h){
 if(!o||o->prepared||!q||!q->entry||!q->entry->stage||!r||!i||!h||!h->ctx||
 !marvel_product_postboot_registry_owns_info(r,i,2)||i->kind!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||
 !h->owns_actual_phase||!h->ctor_source_fields||!h->ctor_rooms_map||!h->ctor_scenes_list||!h->ctor_base_context||
 !h->base_init||!h->read_current_stage||!h->clear_rooms_map||!h->clear_scenes_list||!h->unload_source_scene||!h->load_source_scene||
 !h->construct_stage_room||!h->attach_scene_info||!h->read_source_scene_object_count||!h->read_source_scene_object||!h->read_entrance_count||
 !h->read_default_entrance||!h->set_default_entrance||!h->store_entrance||!h->scene_init||!h->set_room_path||!h->store_room||
 !h->read_scene_count||!h->set_scene_id||!h->append_scene||!h->scene_lose_focus||!h->base_reset||!h->before_reset_stage||
 !h->clear_reset_fields||!h->read_scene||!h->switch_scene||!h->read_forced_spawn||!h->set_forced_spawn||!h->scene_reset||
 !h->read_skip_generic_intro||!h->read_is_host||!h->set_played_intro||!h->set_presence||!h->base_lose_focus||!h->read_active_scene||
 !h->base_fade_in||!h->read_override_music||!h->play_override_music||!h->clear_override_music||!h->scene_play_music||
 !h->base_uninit||!h->scene_uninit||!h->clear_open_scenes||!h->stop_music||!h->uninit_stage||!h->request_stats_save)return false;
 const MarvelStageDataObject*d=q->entry->stage;MarvelCookedBytes path={0};
 const MarvelProductStageDataRuntimeRow*row=marvel_product_stage_data_runtime_find(q->entry->story->store->runtime,d);
 if(!row||!row->is_prologue||row->init_visits!=2||d->occurrence.row.room_count!=1||
 !marvel_cooked_stage_room_at(&d->occurrence.row,0,&path)||!marvel_cooked_string_equals(path,scene_path))return false;
 *o=(MarvelProductPrologueStageSource){.ops=h,.request=q,.registry=r,.info=i,.data=d,.scene_path=path,.prepared=true};
 if(!phase(o,MARVEL_PROLOGUE_STAGE_CONSTRUCT))return fail(o);
 /* #10667 delay .5, override music empty, new map/list before base. */
 const MarvelCookedBytes empty={(const uint8_t*)"",0};
 bool ok=OP(ctor_source_fields)(U,.5f,empty)&&OP(ctor_rooms_map)(U,&o->map)&&o->map&&
 OP(ctor_scenes_list)(U,&o->list)&&o->list&&o->list!=o->map&&
 OP(ctor_base_context)(U,&o->context)&&o->context&&o->context!=o->map&&o->context!=o->list;
 if(ok)o->constructed=true;return finish(o,ok);
}
bool marvel_product_prologue_stage_init(MarvelProductPrologueStageSource*o){
 if(!root(o)||!o->constructed||o->initialized||!phase(o,MARVEL_PROLOGUE_STAGE_INIT))return fail(o);
 const MarvelStageDataObject*d=NULL;size_t count=0;
 /* #10668 actual separate GameInfo getter, same stored StageData, clear
    dictionary/list, actual one nonempty StageData.ScenePaths entry. */
 if(!OP(base_init)(U,o->context)||!OP(read_current_stage)(U,&d)||d!=o->data||
 !OP(clear_rooms_map)(U,o->map)||!OP(clear_scenes_list)(U,o->list)||
 !OP(unload_source_scene)(U,o->scene_path)||!OP(load_source_scene)(U,o->scene_path,&o->scene)||
 !o->scene.source_scene||!o->scene.native_scene||!o->scene.scene_object||o->scene.room||o->scene.room_object)return finish(o,false);
 const MarvelPrologueStageScene original=o->scene;
 if(!OP(construct_stage_room)(U,&o->scene)||!o->scene.room||!o->scene.room_object||o->scene.room_object==o->scene.scene_object||
 o->scene.source_scene!=original.source_scene||o->scene.native_scene!=original.native_scene||o->scene.scene_object!=original.scene_object||
 !OP(attach_scene_info)(U,&o->scene)||!OP(read_source_scene_object_count)(U,&o->scene,&count))return finish(o,false);
 /* Source actual reverse physical GameObject2dList traversal, original
    RoomEntrance OR PlayerSpawnPoint predicate, default entrance if empty
    or previous default null, dictionary SetItem(name, actual object). */
 for(size_t n=count;n-->0;){
    MarvelPrologueStageEntrance e={0};
    if(!OP(read_source_scene_object)(U,&o->scene,n,&e))return finish(o,false);
    ++o->object_visits;
    if(!e.room_entrance&&!e.player_spawn_point)continue;
    if(!e.object||!e.id)return finish(o,false);
    size_t entrances=0;const void*def=NULL;
    if(!OP(read_entrance_count)(U,&o->scene,&entrances)||
       (entrances&&!OP(read_default_entrance)(U,&o->scene,&def)))return finish(o,false);
    if((!entrances||!def)&&!OP(set_default_entrance)(U,&o->scene,&e))return finish(o,false);
    if(!OP(store_entrance)(U,&o->scene,&e))return finish(o,false);
    ++o->entrance_visits;
 }
 if(!OP(scene_init)(U,&o->scene)||!OP(set_room_path)(U,&o->scene,o->scene_path)||
 !OP(store_room)(U,o->map,o->scene_path,&o->scene)||!OP(read_scene_count)(U,o->list,&count)||count||
 !OP(set_scene_id)(U,&o->scene,0)||!OP(append_scene)(U,o->list,&o->scene)||!OP(scene_lose_focus)(U,&o->scene))return finish(o,false);
 o->initialized=true;return finish(o,true);
}
bool marvel_product_prologue_stage_reset(MarvelProductPrologueStageSource*o){
 if(!root(o)||!o->initialized||o->reset||!phase(o,MARVEL_PROLOGUE_STAGE_RESET))return fail(o);
 MarvelPrologueStageScene first={0},current={0};float forced[3];bool skip=false,host=false;size_t count=0;
 /* #10671: source Base.Reset, actual derived GameInfo.OnBeforeResetStage
    first (authored Prologue scripted roster belongs there), then fields.
    First actual scene index0, enumerate same one source scene. */
 if(!OP(base_reset)(U,o->context)||!OP(before_reset_stage)(U,o->data)||!OP(clear_reset_fields)(U)||
 !OP(read_scene)(U,o->list,0,&first)||!same(&first,&o->scene)||!OP(read_scene_count)(U,o->list,&count)||count!=1||
 !OP(read_scene)(U,o->list,0,&current)||!same(&first,&current)||
 !OP(switch_scene)(U,&current,false)||!OP(read_forced_spawn)(U,forced)||
 !OP(scene_reset)(U,&current)||!OP(scene_lose_focus)(U,&current)||!OP(set_forced_spawn)(U,forced)||
 !OP(switch_scene)(U,&first,true)||!OP(read_skip_generic_intro)(U,o->data,&skip)||
 (!skip&&!OP(read_is_host)(U,&host))||!OP(set_played_intro)(U,skip||!host)||
 !OP(set_presence)(U,1,o->data->occurrence.row.index,0.f))return finish(o,false);
 o->reset=true;return finish(o,true);
}
bool marvel_product_prologue_stage_lose_focus(MarvelProductPrologueStageSource*o){
 if(!root(o)||!o->initialized||!phase(o,MARVEL_PROLOGUE_STAGE_LOSE_FOCUS))return fail(o);
 bool active=false;MarvelPrologueStageScene s={0},next={0};
 /* Original #10670 distinct Active getter twice in nonnull branch. */
 return finish(o,OP(base_lose_focus)(U,o->context)&&OP(read_active_scene)(U,&active,&s)&&
 (!active||(same(&s,&o->scene)&&OP(read_active_scene)(U,&active,&next)&&active&&same(&s,&next)&&OP(scene_lose_focus)(U,&next))));
}
bool marvel_product_prologue_stage_fade_in(MarvelProductPrologueStageSource*o){
 if(!root(o)||!o->reset||!phase(o,MARVEL_PROLOGUE_STAGE_FADE_IN))return fail(o);
 MarvelCookedBytes music={0};bool loop=false,active=false;MarvelPrologueStageScene s={0},next={0};
 if(!OP(base_fade_in)(U,o->context)||!OP(read_override_music)(U,&music,&loop))return finish(o,false);
 if(music.size)return finish(o,music.data&&OP(play_override_music)(U,music,loop,false,1.f)&&OP(clear_override_music)(U));
 return finish(o,OP(read_active_scene)(U,&active,&s)&&(!active||(same(&s,&o->scene)&&OP(read_active_scene)(U,&active,&next)&&
 active&&same(&s,&next)&&OP(scene_play_music)(U,&next,false))));
}
bool marvel_product_prologue_stage_uninit(MarvelProductPrologueStageSource*o){
 if(!root(o)||!o->initialized||!phase(o,MARVEL_PROLOGUE_STAGE_UNINIT))return fail(o);
 MarvelPrologueStageScene s={0};size_t count=0;
 /* #10669 exact one-scene lifetime, then actual process ClearOpenScenes,
    source Audio StopMusic, GameInfo.UninitStage, required source
    SaveSystem.RequestSave<StatsAchievementsSave> visit only, presence. */
 bool ok=OP(base_uninit)(U,o->context)&&OP(read_scene_count)(U,o->list,&count)&&count==1&&
 OP(read_scene)(U,o->list,0,&s)&&same(&s,&o->scene)&&OP(switch_scene)(U,&s,false)&&OP(scene_uninit)(U,&s)&&
 OP(clear_rooms_map)(U,o->map)&&OP(clear_scenes_list)(U,o->list)&&OP(clear_open_scenes)(U)&&OP(stop_music)(U,1.5f)&&
 OP(uninit_stage)(U)&&OP(request_stats_save)(U)&&OP(set_presence)(U,4,0,-1.f);
 if(ok)o->uninitialized=true;return finish(o,ok);
}
#undef OP
#undef U
#endif
