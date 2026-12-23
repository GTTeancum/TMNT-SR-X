#ifndef MARVEL_STAGE01_NATIVE_GAMEPLAY_ROLES_H
#define MARVEL_STAGE01_NATIVE_GAMEPLAY_ROLES_H
#include "marvel_stage01_native_level_writer.h"
#include "marvel_stage01_native_common_character.h"
/* Exact original typed placed metadata, NOT stock LvlBreakable/LvlPickup/
 * LvlParticleFX payloads or runtime owners. Real reached typed factory
 * MUST bind actual Breakable/Picker/ParticleFX native storage and its
 * source-specific lifecycle instead of stock default reconstruction. */
typedef struct MarvelStage01GameplayRoleSource {
    size_t ordinal;
    MarvelCookedGuid guid;
    MarvelCookedStageType type;
    const MarvelCookedRoleField *fields;
    size_t field_count;
    MarvelCookedBytes animator,idle,collect,blob,sound,source_particle;
    Rect body_box,zone;
    float particle_delay,particle_limit,limit;
    bool particle_autoscroll;
    MarvelStage01WireCharClass character;
} MarvelStage01GameplayRoleSource;
bool marvel_stage01_gameplay_role_source(const MarvelStage01TypedCatalog *,size_t,MarvelStage01GameplayRoleSource *);
bool marvel_stage01_emit_native_gameplay_role(MarvelStage01PlacedWriter *,size_t);
#endif
