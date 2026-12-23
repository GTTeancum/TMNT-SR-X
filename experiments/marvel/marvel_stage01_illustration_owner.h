#ifndef MARVEL_STAGE01_ILLUSTRATION_OWNER_H
#define MARVEL_STAGE01_ILLUSTRATION_OWNER_H
#include "cooked_stage01_cinematic_bridge.h"
#include "marvel_stage01_native_frontend_presenter.h"
/* Genuine non-room CutsceneContext animation casts, one native Animator per
 * original occurrence, exact source player driver and actual context owner. */
typedef struct MarvelStage01IllustrationCast {
    const MarvelCookedCutsceneCast *source;
    MarvelStage01Id identity;
    MarvelFrontendAnimLease lease;
    Animator animator;
    float position[3],alpha;
    uint8_t rgba[4];
    bool visible,flip,live;
} MarvelStage01IllustrationCast;
typedef struct MarvelStage01IllustrationOps {
    void *ctx;
    const MarvelFrontendPresenterOps *art;
    bool (*owns_selected_source)(void *,MarvelStage01Id context,MarvelStage01Id actor,MarvelCookedBytes key,MarvelCookedBytes bytes);
    bool (*owns_actual_context)(void *,MarvelStage01Id context,MarvelStage01Id actor);
    /* Original actual CutscenePlayer flags, Scene.Active is genuinely null.
     * Common native base and message, sound and renderer providers remain
     * mandatory; never infer audio initialization or skip submission. */
    bool (*read_mode)(void *,MarvelStage01Id,MarvelNYCutPlayerView *);
    bool (*base_reset)(void *,MarvelStage01Id,bool *active,bool *start_active);
    bool (*base_tick)(void *,MarvelStage01Id,float);
    bool (*start_effects)(void *,MarvelStage01Id,bool can_send_lock);
    bool (*stop_effects)(void *,MarvelStage01Id,bool send_unlock);
    bool (*sound_info)(void *,MarvelCookedBytes,bool *,int32_t *);
    bool (*sound_request)(void *,MarvelCookedBytes);
    bool (*loop_sound_request)(void *,int32_t);
    bool (*sound_playing)(void *,MarvelCookedBytes,bool *);
    bool (*music_request)(void *,MarvelCookedBytes,bool);
    bool (*music_playing)(void *,bool *);
    /* Source CutscenePlayer.Render background/priority and source
     * Animator2d.Render transform. Actual owner draws native cast view. */
    bool (*draw_background)(void *,MarvelStage01Id,const uint8_t[4]);
    bool (*draw_cast)(void *,MarvelStage01Id,const MarvelStage01IllustrationCast *);
    bool (*draw_fade)(void *,MarvelStage01Id,const MarvelNYCutFadeFX *);
} MarvelStage01IllustrationOps;
typedef struct MarvelStage01IllustrationOwner {
    const MarvelStage01IllustrationOps *ops;
    MarvelStage01Id context,actor;
    uint64_t *serial;
    MarvelNYCutProgram program;
    MarvelNYCutCast cast_source[6];
    MarvelNYCutChapter chapters[1];
    MarvelNYCutAction actions[35];
    MarvelStage01IllustrationCast cast[6];
    MarvelNYCutOps inner;
    MarvelNYCutPlayerOps outer;
    MarvelNYCutPlayerBridge bridge;
    MarvelNYCutFadeFX fade;
    MarvelNYCutPlayerPhase phase;
    float time,failsafe;
    uint8_t background[4];
    bool active,start_active,cut_lock,force_sync,ready,reset,failed;
} MarvelStage01IllustrationOwner;
bool marvel_stage01_illustration_init(MarvelStage01IllustrationOwner*,const MarvelStage01IllustrationOps*,
    uint64_t*serial,MarvelStage01Id context,MarvelStage01Id actor,MarvelCookedBytes key,MarvelCookedBytes payload);
/* Reached real CutsceneContext.Reset after actual menu/dialog Reset,
 * source explicitly writes Active=true afterwards. */
bool marvel_stage01_illustration_reset(MarvelStage01IllustrationOwner*);
bool marvel_stage01_illustration_tick(MarvelStage01IllustrationOwner*,float);
bool marvel_stage01_illustration_draw(MarvelStage01IllustrationOwner*);
bool marvel_stage01_illustration_view(const MarvelStage01IllustrationOwner*,bool hold_triggered,MarvelNYStoryIllustrationView*);
#endif
