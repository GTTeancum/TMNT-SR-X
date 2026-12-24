#ifndef MARVEL_STAGE01_CLASS_CINEMATIC_RUNTIME_H
#define MARVEL_STAGE01_CLASS_CINEMATIC_RUNTIME_H
#include "marvel_stage01_class_cinematic_assets.h"
#include "marvel_level01_class_basic_owner.h"
#include "marvel_stage01_native_intro_casts.h"
#include "marvel_stage01_plain_role_base.h"
#include "marvel_stage01_source_players.h"
typedef struct MarvelStage01ClassCinematicRuntime MarvelStage01ClassCinematicRuntime;
typedef struct MarvelStage01ClassCinematicRuntimeHooks {
    void *ctx;
    /* Actual concrete source Beetle actor owner (only two source casts),
     * not a generic Enemy/stock proxy. Required only when reached. */
    bool (*read_actual_beetle)(void *,const SceneObject *,MarvelStage01LiveCharacter **);
    bool (*publish_actual_character_rgba)(void *,MarvelStage01NativeCommonActor *,const uint8_t[4]);
    /* Actual original empty/current PlayerManager singleton. This narrow
     * class scope admits no selected or spawned player during CP lifecycle;
     * required only if actual original PlayerCast is visited. */
    bool (*owns_actual_empty_players)(void *,const MarvelSourcePlayerManager *);
} MarvelStage01ClassCinematicRuntimeHooks;
typedef struct MarvelStage01ClassCinematicRunState {
    MarvelStage01ClassCinematicRuntime *runtime;
    MarvelStage01ClassCinematicEntry *entry;
    MarvelStage01PlainRoleBase base;
    MarvelNYCutFadeFX fade;
    MarvelStage01IntroNativeCastRecord *casts;
    size_t cast_count,cast_capacity;
    float render_offset[2],client_failsafe;
    MarvelNYCutPlayerPhase previous;
    bool step_playing,bound,retired,failed;
} MarvelStage01ClassCinematicRunState;
struct MarvelStage01ClassCinematicRuntime {
    MarvelStage01ClassLocalScope *scope;
    MarvelStage01ClassCinematicAssets *assets;
    MarvelLevel01ClassBasicOwner *basics;
    MarvelSourcePlayerManager *players;
    const MarvelStage01ClassCinematicRuntimeHooks *hooks;
    MarvelStage01ClassCinematicOps ops;
    MarvelStage01ClassCinematicRunState states[30];
    MarvelStage01IntroNativeCastRecord casts[140];
    uint64_t *serial;
    Vec3 forced_spawn_position; /* actual source class scope Scene2d .cctor #13252 initializes Zero */
    bool prepared,failed;
};
/* Actual original class Reset-only runtime using real source Basic
 * native owner and explicit scope; all gameplay action leaves absent
 * (never called in class reset-only program). No EULA/selection required. */
bool marvel_stage01_class_cinematic_runtime_prepare(MarvelStage01ClassCinematicRuntime *,
    MarvelStage01ClassLocalScope *,MarvelStage01ClassCinematicAssets *,MarvelLevel01ClassBasicOwner *,
    MarvelSourcePlayerManager *,const MarvelStage01ClassCinematicRuntimeHooks *,uint64_t *serial);
#endif
