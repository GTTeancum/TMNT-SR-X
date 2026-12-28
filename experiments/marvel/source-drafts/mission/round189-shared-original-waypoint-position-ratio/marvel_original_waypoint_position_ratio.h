#ifndef MARVEL_ORIGINAL_WAYPOINT_POSITION_RATIO_H
#define MARVEL_ORIGINAL_WAYPOINT_POSITION_RATIO_H
#include "marvel_original_scene_screen_visibility.h"
#include "marvel_source_input_action_value.h"
/* Same original WaypointContainer, Waypoints List and segment metadata
 * already required by R181/R182/R183/R188. Receiver is WaypointContainer
 * itself, not a camera-specific or copied path adapter. */
typedef struct MarvelOriginalWaypointPositionRatioOps {
    void *ctx;
    bool (*owns_waypoint_container)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_waypoint_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*waypoint_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*waypoint_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*waypoint_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_segment_info_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*segment_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*segment_start)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_end)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_length)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_direction)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*vector2_multiply_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_add)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
} MarvelOriginalWaypointPositionRatioOps;
#define MWPR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_waypoint_container(o->ctx,waypoints))
#define MWPR_VALID(r) marvel_original_representative_valid(r)
/* Original ParisEngine #17235, exact inclusive ordered segment tests,
 * original fresh reads, original common Clamp, no alternative math.
 * Output changes only on complete source return. */
static inline MarvelOriginalRepresentativeResult marvel_original_waypoint_get_pos_at_ratio(
    MarvelOriginalRepresentativeRef waypoints,const MarvelOriginalWaypointPositionRatioOps *o,float requested,MarvelOriginalScreenVec2 *out)
{
    if(!o||!o->owns_waypoint_container||!out||!MWPR_VALID(waypoints)||!o->owns_waypoint_container(o->ctx,waypoints))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    float ratio=marvel_source_paris_clamp_single(requested,0.0f,1.0f);
    for(int32_t index=0;;++index){
        MarvelOriginalRepresentativeRef list={0},segments={0},segment={0},waypoint={0};
        int32_t count;float start,end,length;
        if(!MWPR_CALL(get_waypoint_list,waypoints,&list)||!MWPR_VALID(list)||
           !MWPR_CALL(waypoint_count,list,&count)||count<0)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(index>=count-1)break;
        if(!MWPR_CALL(get_segment_info_field,waypoints,&segments)||!MWPR_VALID(segments)||
           !MWPR_CALL(segment_item,segments,index,&segment)||!MWPR_VALID(segment)||
           !MWPR_CALL(segment_start,segment,&start))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!(ratio>=start))continue;
        if(!MWPR_CALL(segment_end,segment,&end))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!(ratio<=end))continue;
        /* Original reads Start, End, Start again; first-match boundary
         * and even zero-length denominator retain source behavior. */
        if(!MWPR_CALL(segment_start,segment,&start))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        float offset=ratio-start;
        if(!MWPR_CALL(segment_end,segment,&end)||!MWPR_CALL(segment_start,segment,&start))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        float denominator=end-start;
        float relative=offset/denominator;
        if(!MWPR_CALL(segment_length,segment,&length))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        float distance=relative*length;
        MarvelOriginalScreenVec2 direction,delta,position,result;
        if(!MWPR_CALL(segment_direction,segment,&direction)||!MWPR_CALL(vector2_multiply_scalar,direction,distance,&delta)||
           !MWPR_CALL(get_waypoint_list,waypoints,&list)||!MWPR_VALID(list)||
           !MWPR_CALL(waypoint_item,list,index,&waypoint)||!MWPR_VALID(waypoint)||
           !MWPR_CALL(waypoint_position,waypoint,&position)||!MWPR_CALL(vector2_add,delta,position,&result))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    MarvelOriginalScreenVec2 zero;
    if(!MWPR_CALL(vector2_zero,&zero))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=zero;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MWPR_CALL
#undef MWPR_VALID
#endif
