#ifndef MARVEL_STAGE01_CHARACTER_INFO_H
#define MARVEL_STAGE01_CHARACTER_INFO_H
#include "cooked_stage01_character_info.h"
#include "marvel_stage01_body_template_input.h"

/* Retain every original typed field, not just ActorTemplate. Storage and
 * immutable original CharacterInfo source must outlive the global owner. */
typedef struct MarvelStage01CharacterInfo {
    uint64_t character_info,content_owner;
    MarvelCookedBytes source,internal_name,actor_template,animator;
    const MarvelCookedRoleField *fields;
    size_t count;
} MarvelStage01CharacterInfo;

bool marvel_stage01_character_info_decode(MarvelCookedBytes,uint64_t actual_character_info,
    uint64_t content_owner,MarvelCookedRoleField *staging,size_t capacity,MarvelStage01CharacterInfo *);
/* Two complete typed passes over the same actual retained immutable source.
 * Allocate exactly its genuine visited field count (bounded by caller limit),
 * no capacity-size retained array. Caller owns returned storage; output
 * and storage pointer unchanged on parse/allocation failure. */
bool marvel_stage01_character_info_decode_owned(MarvelCookedBytes,uint64_t actual_character_info,
    uint64_t content_owner,size_t field_limit,MarvelCookedRoleField **storage,MarvelStage01CharacterInfo *);

const MarvelCookedRoleField *marvel_stage01_character_info_field(const MarvelStage01CharacterInfo *,
    const char *field);
const MarvelCookedRoleField *marvel_stage01_character_info_attack_item(
    const MarvelStage01CharacterInfo *,const char *list,size_t ordinal);

/* Must be actual global retained CharacterInfo owner and selected live HeroInfo
 * joins, not decoded file/catalog order. Exact source path and animator
 * independently match the body’s retained descriptor. */
typedef struct MarvelStage01CharacterInfoOwner {
    void *ctx;
    bool (*owns_loaded_character_info)(void *,const MarvelStage01CharacterInfo *);
    bool (*owns_selected_character_info)(void *,uint64_t participant,uint64_t hero_info,
        const MarvelStage01CharacterInfo *);
} MarvelStage01CharacterInfoOwner;
bool marvel_stage01_character_info_matches_body(const MarvelStage01CharacterInfo *,
    const MarvelStage01CharacterInfoOwner *,uint64_t participant,uint64_t hero_info,
    const MarvelStage01BodyLease *);
#endif
