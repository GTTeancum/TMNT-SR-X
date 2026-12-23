#ifndef MARVEL_STAGE01_NATIVE_CHARCLASS_H
#define MARVEL_STAGE01_NATIVE_CHARCLASS_H

#include "marvel_stage01_body_template_input.h"
#include "cooked_game_settings.h"
#include "character.h"

/* Native Character carrier consumes several fields not serialized by the
 * original Marvel body reader. Their actual effective source constructor,
 * virtual getter or GameSettings/CharacterInfo values MUST be obtained
 * by the original class owner; no stock Player.fillClass defaults.
 * Fields belonging to native-only subsystems are permitted only after
 * source owner attests the exact equivalent disabled/absent semantics.
 * The actual typed class dispatch must own any non-equivalent behavior. */
typedef struct MarvelStage01NativeCharClassExtras {
    uint64_t original_class_owner;
    bool own_gravity, can_grab, ignore_auto_scroll_without_vehicle;
    int32_t juggle_hit_limit;
    float hit_spark_wall_offset_z;
    float grab_reach[2], grab_zone[2], height;
    uint8_t vehicle_starting_type;
    MarvelCookedBytes vehicle_run_start, vehicle_run, vehicle_run_to_idle;
} MarvelStage01NativeCharClassExtras;

typedef struct MarvelStage01NativeCharClassInputs {
    const MarvelCookedStage01Globals *globals;
    uint64_t game_settings_owner;
    MarvelStage01NativeCharClassExtras extras;
} MarvelStage01NativeCharClassInputs;

/* Actual source-native class qualification (outside this projection):
 * verify retained current original GameSettings, exact complete typed
 * body, effective class-specific getter/constructor operands and the
 * native carrier's consumed semantics. The globals' gravity values are
 * the scoped ordinary Character starting/default gravity inputs; a
 * reached class override belongs to the actual class dispatch. */
typedef struct MarvelStage01NativeCharClassProof {
    void *ctx;
    bool (*owns_effective_class_inputs)(void *, const MarvelStage01BodyLease *,
                                         const MarvelStage01NativeCharClassInputs *);
} MarvelStage01NativeCharClassProof;

/* Native common CharClass values from actual serialized role fields
 * and independently retained original effective GameSettings/extras.
 * No asset/Player allocation, scene membership, health roster, physics
 * or fallback class. On error caller output unchanged. */
bool marvel_stage01_native_charclass_project(const MarvelStage01BodyInput *,
    const MarvelStage01NativeCharClassInputs *, CharClass *);
bool marvel_stage01_native_charclass_from_live_source(const MarvelStage01BodyLease *,
    const MarvelStage01NativeCharClassInputs *,const MarvelStage01NativeCharClassProof *,
    CharClass *);
#endif
