#ifndef MARVEL_STAGE01_NATIVE_COMMON_CHARACTER_H
#define MARVEL_STAGE01_NATIVE_COMMON_CHARACTER_H
#include "marvel_stage01_native_charclass.h"
#include "marvel_stage01_enemy_input.h"
#include "cooked_stage01_catalog.h"

/* Common serialized fields shared by true hero/enemy/breakable source
 * classes; not a selected hero nor native enemy behavior. Input callers
 * must retain original accepted occurrence and independent class owner. */
typedef struct MarvelStage01CommonCharacterFields {
    const void *ctx;
    const MarvelCookedRoleField *(*read)(const void *,size_t);
    size_t count;
} MarvelStage01CommonCharacterFields;
typedef struct MarvelStage01WireCharClass {
    CharClass serialized; /* only source-serialized members valid */
    MarvelStage01CommonCharacterFields source;
    bool accepted;
} MarvelStage01WireCharClass;
/* Exact wire-only projection; do not construct native bodies with it. */
bool marvel_stage01_project_wire_charclass(const MarvelStage01CommonCharacterFields *,MarvelStage01WireCharClass *);
bool marvel_stage01_project_enemy_wire_charclass(const MarvelStage01EnemyInput *,MarvelStage01WireCharClass *);
bool marvel_stage01_project_catalog_wire_charclass(const MarvelStage01TypedCatalog *,size_t,MarvelStage01WireCharClass *);
/* Add actual independently source-proven effective globals/virtual
 * values. This is still projection; live lease/effective input owner
 * verification stays at the reached hero/enemy materializer. Unlike the
 * hero-specific wrapper generic Character may authentically CanGrab=false. */
bool marvel_stage01_complete_common_charclass(const MarvelStage01WireCharClass *,
    const MarvelStage01NativeCharClassInputs *,CharClass *);
#endif
