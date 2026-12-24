#ifndef MARVEL_LEVEL01_SCOPED_BASIC_DRAW_H
#define MARVEL_LEVEL01_SCOPED_BASIC_DRAW_H
#include "marvel_level01_original_draw_owner.h"
#include "viewers.h"
#include "marvel_level01_actual_camera_frame.h"
typedef struct {
    void*ctx;
    /* Actual source class Init/Reset/PostReset and genuine reached
     * ShadowRenderer.PostTick (where needed), exact source actor receipt.
     * No fake full RoomOwner/published session. */
    bool (*owns_initialized_source_basic)(void*,const Scene*,const BasicAnim*,const MarvelStage01BasicReceipt*);
    /* Current actual non-Basic native source class. For example original
     * newly spawned Newspaper particle actor with no emitter/particles
     * has genuine zero rows. Never hide an active source actor by default. */
    bool (*collect_actual_other)(void*,const Scene*,const SceneObject*,StageActor*,size_t,size_t*);
    /* Optional actual source Hero SpawnObject membership. Only its real
     * qualified current source draw row can pass the joint frame test. */
    const SceneObject *required_actual_hero;
    /* Choose a proved authored route viewpoint where actual eligible
     * source Enemy rows can be seen; compare with those rows excluded. */
    bool compare_actual_enemies;
    const MarvelLevel01ClassRendererLease*source_camera_renderer;
    const SceneObject*actual_attached_hero;
    bool present_source_camera_raw;
} MarvelLevel01ScopedBasicDrawOps;
typedef struct {
    uint32_t physical_basics,active_basics,drawn_basics,blob_rows,flat_rows,other_rows;
    uint32_t source_route_ordinal,route_viewpoint_index,route_intersecting_basics,route_segment_index;
    float route_segment_t;
    float route_center_x,route_center_y;
    uint32_t static_checksum,live_checksum,live_nonclear,without_hero_checksum;
    bool source_class_frame,drawn,live_changed,joint_hero_requested,joint_hero_changed,route_derived_segment;
    uint32_t physical_enemies,active_enemies,drawn_enemies,route_intersecting_enemies,without_enemies_checksum;
    bool enemy_comparison,enemy_pixels_changed;
    /* Raw source world readback, NEVER normal composed camera/Intro.
     * Keep actual source fader untouched, including authored Reset black. */
    uint8_t original_fader_state,original_fader_color[4];
    float original_fader_intensity;
    bool raw_world_before_fader,fader_unchanged;
    MarvelLevel01ActualCameraFrame actual_camera;
} MarvelLevel01ScopedBasicDrawRecord;
/* Real native class visual proof using already-bound actual Basic actors
 * from same original Scene after true source lifecycle. Uses exact adopted
 * Stage art and actual authored route vertex with most genuine current visible upright Basic
 * piece intersections as scoped diagnostic
 * viewpoint (NOT true current camera/room). Leaves actual native frame.
 * Never sets Scene/Stage production published flags, never creates fake
 * actor/Stage or draws duplicate native Stage animations. */
bool marvel_level01_scoped_basic_draw(MarvelLevel01ScopedBasicDrawRecord*,MarvelLevel01OriginalDrawOwner*,
    const LvlObject*actual_native_rows,size_t row_count,const MarvelLevel01ScopedBasicDrawOps*,
    C3D_RenderTarget*,StageActor*,size_t draw_capacity);
#endif
