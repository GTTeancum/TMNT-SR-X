#ifndef MARVEL_ORIGINAL_BEATEMUP_CAMERA_RESET_H
#define MARVEL_ORIGINAL_BEATEMUP_CAMERA_RESET_H
#include "marvel_original_camera_reset_lifecycle.h"
#include "marvel_original_scene_type_cache.h"
#include "marvel_original_camera_composition.h"
typedef enum MarvelOriginalBeatResetField {
    MBR_CURRENT_CUTSCENE, MBR_WAYPOINTS, MBR_SEQUENCER, MBR_CAMBLOCKS, MBR_CAMERA_BLOCK
} MarvelOriginalBeatResetField;
typedef enum MarvelOriginalBeatResetType {
    MBR_TYPE_WAYPOINT_CONTAINER_20, MBR_TYPE_SEQUENCER_43, MBR_TYPE_CAMBLOCK_16, MBR_TYPE_PLAYER_SPAWN_12
} MarvelOriginalBeatResetType;
typedef struct MarvelOriginalBeatResetOps {
    void *ctx;
    bool (*owns)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_ref)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatResetField,MarvelOriginalRepresentativeRef *);
    bool (*set_ref)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatResetField,MarvelOriginalRepresentativeRef);
    bool (*cutscene_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*game_object_start_active)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*wave_info_start_active)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*takeover)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*moves_on_start)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_initial_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*set_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*set_path_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_line_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_line_segment)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*set_previous_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual generic method specializations MethodSpec IDs in original
       IL. Bind actual type handle and retained Scene cache dictionary. */
    bool (*bind_scene_cache)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatResetType,MarvelOriginalSceneCacheRef *,MarvelOriginalRepresentativeRef *,const MarvelOriginalSceneTypeCacheOps **);
    bool (*first_or_default)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*cast_instance)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatResetType,MarvelOriginalRepresentativeRef *);
    bool (*new_camblock_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*new_discarded_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*enumerate)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*add_block)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*trigger_point)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_waves)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*setup_starting_cutscene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Actual cached delegate #11147 (left.PathPosRatio then right and
       System.Single.CompareTo), and real List.Sort; no invented order. */
    bool (*get_sort_delegate)(void *,MarvelOriginalRepresentativeRef *);
    bool (*new_sort_delegate)(void *,MarvelOriginalRepresentativeRef *);
    bool (*set_sort_delegate)(void *,MarvelOriginalRepresentativeRef);
    bool (*sort_blocks)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*sequencer_blocks)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_position2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*base_set_position2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*set_initial_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*set_dest_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*vector2_add)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_divide)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*get_scene_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_group_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_group_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*vector2_subtract)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*forced_spawn_position)(void *,MarvelOriginalScreenVec3 *);
    bool (*vector3_zero)(void *,MarvelOriginalScreenVec3 *);
    bool (*vector3_inequality)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3,bool *);
    bool (*get_scene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_scene_id)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*to_vector2)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec2 *);
    bool (*snap_closest_waypoint)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*camera_path_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*block_path_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*toggle_end_block)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_debug_disabled)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*remove_at)(void *,MarvelOriginalRepresentativeRef,int32_t);
} MarvelOriginalBeatResetOps;
#define MBR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns(o->ctx,camera))
#define MBR_GET(field,r) (MBR_CALL(get_ref,camera,field,&r)&&marvel_original_representative_nullable(r))
#define MBR_VALID(r) marvel_original_representative_valid(r)
static inline bool mbr_type_list(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,MarvelOriginalBeatResetType t,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef scene={0},handle={0};MarvelOriginalSceneCacheRef r={0};
    const MarvelOriginalSceneTypeCacheOps *cache=NULL;
    return MBR_CALL(get_active_scene,&scene)&&MBR_VALID(scene)&&MBR_CALL(bind_scene_cache,scene,t,&r,&handle,&cache)&&
        r.scene.object==scene.object&&r.scene.lifetime==scene.lifetime&&cache&&cache->ctx==o->ctx&&
        marvel_original_scene_get_objects_of_type(&r,cache,handle,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&o->owns(o->ctx,camera);
}
static inline bool mbr_first(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,MarvelOriginalBeatResetType t,MarvelOriginalBeatResetField field)
{
    MarvelOriginalRepresentativeRef list={0},first={0},cast={0};
    return mbr_type_list(camera,o,t,&list)&&MBR_CALL(first_or_default,list,&first)&&marvel_original_representative_nullable(first)&&
      MBR_CALL(cast_instance,first,t,&cast)&&marvel_original_representative_nullable(cast)&&
      cast.object==first.object&&cast.lifetime==first.lifetime&&MBR_CALL(set_ref,camera,field,cast);
}
static inline bool mbr_set_initial_dest(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,MarvelOriginalScreenVec2 p)
{
    MarvelOriginalScreenVec3 actual;
    return MBR_CALL(base_set_position2d,camera,p)&&MBR_CALL(get_position,camera,&actual)&&MBR_CALL(set_initial_position,camera,actual)&&
        MBR_CALL(get_position,camera,&actual)&&MBR_CALL(set_dest_position,camera,actual);
}
static inline bool mbr_blocks(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,MarvelOriginalRepresentativeRef source)
{
    MarvelOriginalRepresentativeRef en={0},block={0},cast={0},list={0},waves={0},wave={0};
    if(!MBR_CALL(enumerate,source,&en)||!MBR_VALID(en))return false;
    bool more,ok=true,active;int32_t trigger,n;
    for(;;){
        if(!MBR_CALL(move_next,en,&more)){ok=false;break;} if(!more)break;
        if(!MBR_CALL(current,en,&block)||!MBR_VALID(block)||!MBR_CALL(cast_instance,block,MBR_TYPE_CAMBLOCK_16,&cast)||
           cast.object!=block.object||cast.lifetime!=block.lifetime||!MBR_GET(MBR_CAMBLOCKS,list)||!MBR_VALID(list)||
           !MBR_CALL(add_block,list,cast)||!MBR_CALL(trigger_point,cast,&trigger)){ok=false;break;}
        if(trigger!=2)continue;
        if(!MBR_CALL(get_waves,cast,&waves)||!MBR_VALID(waves)||!MBR_CALL(count,waves,&n)||n<0){ok=false;break;} if(!n)continue;
        if(!MBR_CALL(get_waves,cast,&waves)||!MBR_VALID(waves)||!MBR_CALL(item,waves,0,&wave)||!MBR_VALID(wave)||
           !MBR_CALL(wave_info_start_active,wave,&active)||(active&&!MBR_CALL(setup_starting_cutscene,camera,cast))){ok=false;break;}
    }
    bool disposed=MBR_CALL(dispose,en);return ok&&disposed;
}
static inline bool mbr_spawn_sum(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,MarvelOriginalRepresentativeRef list,MarvelOriginalScreenVec2 *sum)
{
    MarvelOriginalRepresentativeRef en={0},actor={0};MarvelOriginalScreenVec2 p;
    if(!MBR_CALL(vector2_zero,sum)||!MBR_CALL(enumerate,list,&en)||!MBR_VALID(en))return false;
    bool more,ok=true;
    for(;;){
        if(!MBR_CALL(move_next,en,&more)){ok=false;break;}if(!more)break;
        if(!MBR_CALL(current,en,&actor)||!MBR_VALID(actor)||!MBR_CALL(get_position2d,actor,&p)||!MBR_CALL(vector2_add,*sum,p,sum)){ok=false;break;}
    }
    bool disposed=MBR_CALL(dispose,en);return ok&&disposed;
}
/* #4112 full derived Reset. Calls previously recovered common bodies;
 * no scene/cutscene/camera provider manufactured here. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_reset(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatResetOps *o,const MarvelOriginalCameraResetOps *base,
    MarvelOriginalCameraComposition *composition)
{
    if(!o||!o->owns||!MBR_VALID(camera)||!o->owns(o->ctx,camera)||!base||base->ctx!=o->ctx)
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef cut={0},actor={0},waypoints={0},seq={0},source={0},blocks={0},discard={0},delegate={0},first={0},scene={0},list={0},block={0};
    MarvelOriginalScreenVec3 position,forced,zero3;MarvelOriginalScreenVec2 zero,p;
    bool b;int32_t n,id;
    if(!MBR_GET(MBR_CURRENT_CUTSCENE,cut))goto incomplete;
    if(cut.object){
        if(!MBR_GET(MBR_CURRENT_CUTSCENE,cut)||!MBR_VALID(cut)||!MBR_CALL(cutscene_game_object,cut,&actor)||!MBR_VALID(actor)||
           !MBR_CALL(game_object_start_active,actor,&b))goto incomplete;
        if(!b&&!MBR_CALL(set_ref,camera,MBR_CURRENT_CUTSCENE,(MarvelOriginalRepresentativeRef){0}))goto incomplete;
    }
    if(!MBR_CALL(get_initial_position,camera,&position)||!MBR_GET(MBR_CURRENT_CUTSCENE,cut))goto incomplete;
    if(cut.object){
        if(!MBR_GET(MBR_CURRENT_CUTSCENE,cut)||!MBR_VALID(cut)||!MBR_CALL(takeover,cut,&b))goto incomplete;
        if(b&&(!MBR_GET(MBR_CURRENT_CUTSCENE,cut)||!MBR_VALID(cut)||!MBR_CALL(moves_on_start,cut,&b)||
            (b&&!MBR_CALL(get_position,camera,&position))))goto incomplete;
    }
    if(marvel_original_camera_reset_base(camera,base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns(o->ctx,camera)||
        !MBR_CALL(set_position,camera,position)||!MBR_CALL(set_path_ratio,camera,0.0f)||!MBR_CALL(set_line_ratio,camera,-1.0f)||
        !MBR_CALL(set_line_segment,camera,0)||!MBR_CALL(vector2_zero,&zero)||!MBR_CALL(set_previous_path,camera,zero)||
        !mbr_first(camera,o,MBR_TYPE_WAYPOINT_CONTAINER_20,MBR_WAYPOINTS)||!mbr_first(camera,o,MBR_TYPE_SEQUENCER_43,MBR_SEQUENCER)||
        !mbr_type_list(camera,o,MBR_TYPE_CAMBLOCK_16,&source)||!MBR_CALL(new_camblock_list,&blocks)||!MBR_VALID(blocks)||
        !MBR_CALL(set_ref,camera,MBR_CAMBLOCKS,blocks)||!MBR_CALL(new_discarded_list,&discard)||!MBR_VALID(discard)||
        !mbr_blocks(camera,o,source)||!MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||
        !MBR_CALL(get_sort_delegate,&delegate)||!marvel_original_representative_nullable(delegate))goto incomplete;
    if(!delegate.object&&(!MBR_CALL(new_sort_delegate,&delegate)||!MBR_VALID(delegate)||!MBR_CALL(set_sort_delegate,delegate)))goto incomplete;
    if(!MBR_CALL(sort_blocks,blocks,delegate)||!MBR_GET(MBR_WAYPOINTS,waypoints))goto incomplete;
    if(!waypoints.object){
        if(!MBR_GET(MBR_SEQUENCER,seq))goto incomplete;
        if(seq.object){
            if(!MBR_GET(MBR_SEQUENCER,seq)||!MBR_VALID(seq)||!MBR_CALL(sequencer_blocks,seq,&list)||!MBR_VALID(list)||
                !MBR_CALL(first_or_default,list,&first)||!marvel_original_representative_nullable(first))goto incomplete;
            if(first.object&&(!MBR_CALL(get_position2d,first,&p)||!mbr_set_initial_dest(camera,o,p)))goto incomplete;
        }
    }else{
        if(!composition||composition!=(void *)o->ctx||
           !marvel_original_camera_composition_body(composition,camera,MARVEL_ORIGINAL_CAMERA_TAKEOVER_4096)||
           marvel_original_beatemup_camera_movement_taken_over(camera,&composition->takeover,&b)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !marvel_original_camera_composition_body(composition,camera,MARVEL_ORIGINAL_CAMERA_TAKEOVER_4096)||
           !o->owns(o->ctx,camera))goto incomplete;
        if(!b){
            if(!mbr_type_list(camera,o,MBR_TYPE_PLAYER_SPAWN_12,&list)||!MBR_CALL(count,list,&n)||n<0)goto incomplete;
            if(n>0){
                MarvelOriginalScreenVec2 sum,half,offset,group,closest;float zoom,ratio=0.0f;
                if(!mbr_spawn_sum(camera,o,list,&sum)||!MBR_CALL(get_size,camera,&half)||!MBR_CALL(get_zoom,camera,&zoom)||
                    !MBR_CALL(vector2_divide,half,zoom,&half)||!MBR_CALL(vector2_divide,half,2.0f,&half)||
                    !MBR_CALL(get_active_scene,&scene)||!MBR_VALID(scene)||!MBR_CALL(get_scene_offset,scene,&offset))goto incomplete;
                half.x-=offset.x;
                if(!MBR_CALL(set_force_reset,camera,true)||!MBR_CALL(count,list,&n)||n<0||
                   !MBR_CALL(vector2_divide,sum,(float)n,&group)||!MBR_CALL(set_group_position,camera,group)||
                   !MBR_CALL(get_group_position,camera,&group)||!MBR_CALL(vector2_zero,&zero)||
                   !marvel_original_camera_composition_closest(composition,camera,group,1,&ratio,zero,0.0f,false,&closest)||
                   !o->owns(o->ctx,camera)||!MBR_CALL(vector2_subtract,closest,half,&p)||!mbr_set_initial_dest(camera,o,p))goto incomplete;
            }
        }
    }
    if(!MBR_CALL(forced_spawn_position,&forced)||!MBR_CALL(vector3_zero,&zero3)||!MBR_CALL(vector3_inequality,forced,zero3,&b))goto incomplete;
    if(b){
        if(!MBR_CALL(get_scene,camera,&scene)||!MBR_VALID(scene)||!MBR_CALL(get_scene_id,scene,&id))goto incomplete;
        if(id==0){
            if(!MBR_GET(MBR_WAYPOINTS,waypoints))goto incomplete;
            if(waypoints.object){
                if(!MBR_CALL(forced_spawn_position,&forced)||!MBR_CALL(to_vector2,forced,&p)||!MBR_CALL(snap_closest_waypoint,camera,p)||
                   !MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||!MBR_CALL(count,blocks,&n)||n<0)goto incomplete;
                for(int32_t i=n-1;i>=0;--i){
                    float camera_ratio,block_ratio;
                    if(!MBR_CALL(camera_path_ratio,camera,&camera_ratio)||!MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||
                       !MBR_CALL(item,blocks,i,&block)||!MBR_VALID(block)||!MBR_CALL(block_path_ratio,block,&block_ratio))goto incomplete;
                    if(camera_ratio>block_ratio){
                        if(!MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||!MBR_CALL(item,blocks,i,&block)||!MBR_VALID(block)||
                           !MBR_CALL(toggle_end_block,block,true)||!MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||
                           !MBR_CALL(item,blocks,i,&block)||!MBR_VALID(block)||!MBR_CALL(set_debug_disabled,block,true)||
                           !MBR_GET(MBR_CAMBLOCKS,blocks)||!MBR_VALID(blocks)||!MBR_CALL(remove_at,blocks,i))goto incomplete;
                    }
                }
            }
        }
    }
    if(!MBR_CALL(set_ref,camera,MBR_CAMERA_BLOCK,(MarvelOriginalRepresentativeRef){0}))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MBR_CALL
#undef MBR_GET
#undef MBR_VALID
#endif
