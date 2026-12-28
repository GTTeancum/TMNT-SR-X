#ifndef MARVEL_ORIGINAL_CAMERA_RESET_SUCCESSORS_H
#define MARVEL_ORIGINAL_CAMERA_RESET_SUCCESSORS_H
#include "marvel_original_camera_composition.h"
#include "marvel_original_scene_group_lookup.h"
#include "marvel_original_camblock_end.h"
typedef struct MarvelOriginalStartingCutsceneOps {
    void *ctx;
    bool (*owns)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_waves)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*wave_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_group_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_actual_group_id)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalGroupIdLookupOps **,const MarvelOriginalCollectionIdEmptyOps **);
    bool (*get_members)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_keys)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*enumerate_keys)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*current_guid)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalWaveMemberGuid *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_registry)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*resolve_guid)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalWaveMemberGuid,MarvelOriginalRepresentativeRef *);
    /* Actual isinst CutscenePlayer, not role/name. Source nullable result. */
    bool (*as_cutscene_player)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Authored source gameplay flag setter on actual typed receiver. */
    bool (*set_can_start_without_authority)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalStartingCutsceneOps;
#define MSCUT_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns(o->ctx,camera))
#define MS_VALID(r) marvel_original_representative_valid(r)
/* Original #4114. Does not start, resolve, or authorize a real cutscene
 * outside the supplied qualified original provider. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_setup_starting_cutscene(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalStartingCutsceneOps *o,MarvelOriginalRepresentativeRef block)
{
    if(!o||!o->owns||!MS_VALID(camera)||!MS_VALID(block)||!o->owns(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef waves={0},wave={0},id={0},group={0},members={0},keys={0},en={0};
    const MarvelOriginalGroupIdLookupOps *g=NULL;const MarvelOriginalCollectionIdEmptyOps *e=NULL;
    if(!MSCUT_CALL(get_waves,block,&waves)||!MS_VALID(waves)||!MSCUT_CALL(wave_item,waves,0,&wave)||!MS_VALID(wave)||
       !MSCUT_CALL(get_group_id,wave,&id)||!MS_VALID(id)||!MSCUT_CALL(bind_actual_group_id,id,&g,&e)||!g||!e||
       g->scene.shared.ctx!=o->ctx||e->ctx!=o->ctx||
       marvel_original_group_id_get_group_composed(id,g,e,&group)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!group.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSCUT_CALL(get_members,group,&members)||!MS_VALID(members)||!MSCUT_CALL(get_keys,members,&keys)||!MS_VALID(keys)||
       !MSCUT_CALL(enumerate_keys,keys,&en)||!MS_VALID(en))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool more,ok=true;
    for(;;){
        if(!MSCUT_CALL(move_next,en,&more)){ok=false;break;}if(!more)break;
        MarvelOriginalWaveMemberGuid guid;MarvelOriginalRepresentativeRef scene={0},registry={0},actual={0},cast={0};
        if(!MSCUT_CALL(current_guid,en,&guid)||!MSCUT_CALL(get_active_scene,&scene)||!MS_VALID(scene)||
           !MSCUT_CALL(get_registry,scene,&registry)||!MS_VALID(registry)||!MSCUT_CALL(resolve_guid,registry,guid,&actual)||
           !marvel_original_representative_nullable(actual)||!MSCUT_CALL(as_cutscene_player,actual,&cast)||
           !marvel_original_representative_nullable(cast)||(cast.object&&(cast.object!=actual.object||cast.lifetime!=actual.lifetime))||
           (cast.object&&!MSCUT_CALL(set_can_start_without_authority,cast,true))){ok=false;break;}
    }
    bool disposed=MSCUT_CALL(dispose,en);
    return ok&&disposed?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSCUT_CALL
typedef struct MarvelOriginalCameraSnapWaypointOps {
    void *ctx;
    bool (*owns)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_waypoints)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_current_cutscene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_takeover_camera)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_moves_camera_on_start)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_line_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_path_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_path_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_pos_at_ratio)(void *,MarvelOriginalRepresentativeRef,float,MarvelOriginalScreenVec2 *);
    bool (*set_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_divide)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*get_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*vector2_multiply)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_subtract)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*base_set_position2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*set_dest_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*get_segment_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*segment_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_line_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*segment_start_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*set_line_segment)(void *,MarvelOriginalRepresentativeRef,int32_t);
} MarvelOriginalCameraSnapWaypointOps;
#define MSW_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns(o->ctx,camera))
static inline bool msw_segments(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraSnapWaypointOps *o,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef wp={0};
    return MSW_CALL(get_waypoints,camera,&wp)&&MS_VALID(wp)&&MSW_CALL(get_segment_info,wp,out)&&MS_VALID(*out);
}
/* #4116 original no-waypoint/cutscene return, then same official source
 * #4131 mode1 and virtual #12955, using actual same-owner R185 bodies. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_snap_to_closest_waypoint(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraSnapWaypointOps *o,MarvelOriginalCameraComposition *composition,MarvelOriginalScreenVec2 requested)
{
    if(!o||!o->owns||!MS_VALID(camera)||!o->owns(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef wp={0},cut={0},segments={0},segment={0};
    if(!MSW_CALL(get_waypoints,camera,&wp)||!marvel_original_representative_nullable(wp))goto incomplete;
    if(!wp.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSW_CALL(get_current_cutscene,camera,&cut)||!marvel_original_representative_nullable(cut))goto incomplete;
    if(cut.object){
        bool takeover,moves;
        if(!MSW_CALL(get_current_cutscene,camera,&cut)||!MS_VALID(cut)||!MSW_CALL(get_takeover_camera,cut,&takeover))goto incomplete;
        if(takeover){
            if(!MSW_CALL(get_current_cutscene,camera,&cut)||!MS_VALID(cut)||!MSW_CALL(get_moves_camera_on_start,cut,&moves))goto incomplete;
            if(moves)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        }
    }
    MarvelOriginalScreenVec2 zero,ignored,p,size;MarvelOriginalScreenVec3 position;float ratio=0.0f,current,zoom;
    if(!MSW_CALL(vector2_zero,&zero)||!composition||composition!=(void *)o->ctx||
       !marvel_original_camera_composition_closest(composition,camera,requested,1,&ratio,zero,0.0f,false,&ignored)||!o->owns(o->ctx,camera))goto incomplete;
    if(ratio==-FLT_MAX)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSW_CALL(set_force_reset,camera,true)||!MSW_CALL(set_line_ratio,camera,ratio)||!MSW_CALL(set_path_ratio,camera,ratio)||
       !MSW_CALL(get_waypoints,camera,&wp)||!MS_VALID(wp)||!MSW_CALL(get_path_ratio,camera,&current)||
       !MSW_CALL(get_pos_at_ratio,wp,current,&p)||!MSW_CALL(set_pos_on_path,camera,p)||!MSW_CALL(get_size,camera,&size)||
       !MSW_CALL(get_zoom,camera,&zoom)||!MSW_CALL(vector2_divide,size,zoom,&size)||!MSW_CALL(get_pos_on_path,camera,&p)||
       !MSW_CALL(vector2_multiply,size,0.5f,&size)||!MSW_CALL(vector2_subtract,p,size,&p)||!MSW_CALL(base_set_position2d,camera,p)||
       !MSW_CALL(get_position,camera,&position)||!MSW_CALL(set_dest_position,camera,position)||
       !marvel_original_camera_composition_group(composition,camera,0.0f,true)||!o->owns(o->ctx,camera))goto incomplete;
    int32_t n;
    if(!msw_segments(camera,o,&segments)||!MSW_CALL(segment_count,segments,&n)||n<0)goto incomplete;
    for(int32_t i=n-1;i>=0;--i){
        float line,start;
        if(!MSW_CALL(get_line_ratio,camera,&line)||!msw_segments(camera,o,&segments)||
           !MSW_CALL(segment_item,segments,i,&segment)||!MS_VALID(segment)||!MSW_CALL(segment_start_ratio,segment,&start))goto incomplete;
        if(line>=start){
            if(!MSW_CALL(set_line_segment,camera,i))goto incomplete;
            break;
        }
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSW_CALL
#undef MS_VALID
#endif
