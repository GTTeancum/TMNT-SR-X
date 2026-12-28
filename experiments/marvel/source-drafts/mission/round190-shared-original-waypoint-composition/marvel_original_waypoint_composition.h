#ifndef MARVEL_ORIGINAL_WAYPOINT_COMPOSITION_H
#define MARVEL_ORIGINAL_WAYPOINT_COMPOSITION_H
#include "marvel_original_camera_reset_successors.h"
#include "marvel_original_waypoint_position_ratio.h"
/* First member preserves the R185 same provider address. No retained
 * camera, waypoint, line, or segment data is copied. */
typedef enum MarvelOriginalWaypointMethodBody {
    MARVEL_ORIGINAL_WAYPOINT_POS_AT_RATIO_17235,
    MARVEL_ORIGINAL_WAYPOINT_LINE_DRAG_4129,
    MARVEL_ORIGINAL_WAYPOINT_SNAP_4116
} MarvelOriginalWaypointMethodBody;
typedef struct MarvelOriginalWaypointComposition {
    MarvelOriginalCameraComposition camera;
    MarvelOriginalWaypointPositionRatioOps waypoint;
    MarvelOriginalCameraLineDragOps line;
    MarvelOriginalCameraSnapWaypointOps snap;
    bool (*owns_body)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalWaypointMethodBody);
    bool (*owns_waypoint_container)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_line_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_snap_camera)(void *,MarvelOriginalRepresentativeRef);
    bool bound;
} MarvelOriginalWaypointComposition;
static inline bool mwc_body(MarvelOriginalWaypointComposition *c,MarvelOriginalRepresentativeRef camera,
    MarvelOriginalRepresentativeRef receiver,MarvelOriginalWaypointMethodBody body)
{
    return c&&c->bound&&c->camera.bound&&c->owns_body&&marvel_original_representative_valid(camera)&&
      marvel_original_representative_valid(receiver)&&c->camera.actual.object==camera.object&&
      c->camera.actual.lifetime==camera.lifetime&&c->owns_body(c,camera,receiver,body);
}
static inline bool mwc_waypoint_owned(void *ctx,MarvelOriginalRepresentativeRef waypoint)
{
    MarvelOriginalWaypointComposition *c=ctx;
    return c&&mwc_body(c,c->camera.actual,waypoint,MARVEL_ORIGINAL_WAYPOINT_POS_AT_RATIO_17235)&&
      c->owns_waypoint_container&&c->owns_waypoint_container(ctx,waypoint);
}
static inline bool mwc_line_owned(void *ctx,MarvelOriginalRepresentativeRef camera)
{
    MarvelOriginalWaypointComposition *c=ctx;
    return mwc_body(c,camera,camera,MARVEL_ORIGINAL_WAYPOINT_LINE_DRAG_4129)&&
      c->owns_line_camera&&c->owns_line_camera(ctx,camera);
}
static inline bool mwc_snap_owned(void *ctx,MarvelOriginalRepresentativeRef camera)
{
    MarvelOriginalWaypointComposition *c=ctx;
    return mwc_body(c,camera,camera,MARVEL_ORIGINAL_WAYPOINT_SNAP_4116)&&
      c->owns_snap_camera&&c->owns_snap_camera(ctx,camera);
}
/* All three original call sites enter the same shared source method on
 * the actual receiver they obtained; never re-resolve/copy waypoint. */
static inline bool marvel_original_waypoint_composition_pos_at_ratio(void *ctx,
    MarvelOriginalRepresentativeRef waypoint,float ratio,MarvelOriginalScreenVec2 *out)
{
    MarvelOriginalWaypointComposition *c=ctx;
    MarvelOriginalScreenVec2 result;
    if(!out||!mwc_waypoint_owned(ctx,waypoint)||
       marvel_original_waypoint_get_pos_at_ratio(waypoint,&c->waypoint,ratio,&result)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mwc_waypoint_owned(ctx,waypoint))return false;
    *out=result;return true;
}
static inline bool mwc_bind_line(void *ctx,MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps **out)
{
    MarvelOriginalWaypointComposition *c=ctx;
    if(!out||!mwc_line_owned(ctx,camera))return false;
    *out=&c->line;return true;
}
/* Explicit opt-in compile-time source binding; actual R185 provider
 * already qualified and bound. Keep original callback owner guards.
 * No live authority or state installed by this source draft. */
static inline bool marvel_original_waypoint_composition_bind(MarvelOriginalWaypointComposition *c,
    bool (*owns_body)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalWaypointMethodBody),
    const MarvelOriginalWaypointPositionRatioOps *waypoint,const MarvelOriginalCameraLineDragOps *line,
    const MarvelOriginalCameraSnapWaypointOps *snap)
{
    if(!c||c->bound||!c->camera.bound||!owns_body||!waypoint||waypoint->ctx!=c||!waypoint->owns_waypoint_container||
       !line||line->ctx!=c||!line->owns_camera||!snap||snap->ctx!=c||!snap->owns||
       c->camera.target.ctx!=c||c->camera.closest.entry.ctx!=c)return false;
    c->owns_body=owns_body;c->waypoint=*waypoint;c->line=*line;c->snap=*snap;
    c->owns_waypoint_container=waypoint->owns_waypoint_container;c->waypoint.owns_waypoint_container=mwc_waypoint_owned;
    c->owns_line_camera=line->owns_camera;c->line.owns_camera=mwc_line_owned;
    c->owns_snap_camera=snap->owns;c->snap.owns=mwc_snap_owned;
    c->camera.target.waypoint_pos_at_ratio=marvel_original_waypoint_composition_pos_at_ratio;
    c->camera.closest.entry.bind_line_drag=mwc_bind_line;
    c->line.get_pos_at_ratio=marvel_original_waypoint_composition_pos_at_ratio;
    c->snap.get_pos_at_ratio=marvel_original_waypoint_composition_pos_at_ratio;
    c->bound=true;return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_waypoint_composition_snap(MarvelOriginalWaypointComposition *c,
    MarvelOriginalRepresentativeRef camera,MarvelOriginalScreenVec2 requested)
{
    if(!mwc_snap_owned(c,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return marvel_original_beatemup_snap_to_closest_waypoint(camera,&c->snap,&c->camera,requested)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
      mwc_snap_owned(c,camera)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#endif
