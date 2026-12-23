#ifndef MARVEL_STAGE01_NATIVE_STATIC_ART_DRAW_H
#define MARVEL_STAGE01_NATIVE_STATIC_ART_DRAW_H
#include "marvel_stage01_native_stage_preflight.h"

typedef struct {
    uint32_t camera_source_ordinal,route_source_ordinal,source_priority_count;
    uint32_t original_static_count,excluded_live_animations;
    float authored_camera_x,authored_camera_y,first_route_x,first_route_y;
    float logical_w,logical_h;
    uint32_t seed_frame_nonclear_pixels,seed_frame_checksum,route_frame_nonclear_pixels,route_frame_checksum;
    bool source_matched,graphics_initialized,seed_frame_drawn,route_frame_drawn;
    C3D_RenderTarget *target; /* actual retained native diagnostic target */
} MarvelStage01StaticArtDrawProof;

/* Direct real native Stage art-only diagnostic. Requires already accepted
 * source Scene catalog and actual parsed native Stage/sheet residency.
 * Never creates a Scene, Level, actor, HUD or guessed animation; explicitly
 * excludes Stage anim rows owned by live original Basic actors. First
 * frame uses authored pre-lifecycle camera seed; second uses exactly the
 * first authored world route point as an art diagnostic viewpoint, not
 * claimed source current camera or playing stage. Current framebuffer is
 * left at that second real guest frame for inspection. */
bool marvel_stage01_draw_native_static_art(
    MarvelStage01StaticArtDrawProof *,const MarvelStage01NativeStagePreflight *,
    const MarvelStage01TypedCatalog *,MarvelCookedBytes decoded_original_priorities);
#endif
