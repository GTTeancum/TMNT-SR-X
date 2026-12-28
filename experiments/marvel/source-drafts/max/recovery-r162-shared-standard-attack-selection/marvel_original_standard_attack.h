#ifndef MARVEL_ORIGINAL_STANDARD_ATTACK_H
#define MARVEL_ORIGINAL_STANDARD_ATTACK_H

#include <stdbool.h>
#include <stdint.h>

/* Original Player virtual source methods, not a decoded character or
 * authored attack index. Only these positively sourced resolutions are
 * admitted. The actual method owner supplies the retained resolved slot. */
enum {
    MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE=9660,
    MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE=9662,
    MARVEL_SOURCE_METHOD_STANDARD_ATTACK_HAMMER=9097,
    MARVEL_SOURCE_METHOD_STANDARD_COUNT_HAMMER=9098
};
typedef uint64_t MarvelOriginalStandardAttackRef;
typedef struct MarvelOriginalStandardAttackCall {
    MarvelOriginalStandardAttackRef actor, fixed_hero, character_info;
    uint64_t source_visit;
} MarvelOriginalStandardAttackCall;
typedef enum MarvelOriginalStandardAttackList {
    MARVEL_ORIGINAL_STANDARD_COMBO, /* actual Player._attacks */
    MARVEL_ORIGINAL_HAMMER_COMBO    /* actual derived _hammerCombo */
} MarvelOriginalStandardAttackList;
typedef struct MarvelOriginalStandardAttackOps {
    void *ctx;
    /* Actual same Player allocation, fixed HeroInfo/CharacterInfo and
     * reached method call. Every callback must preserve this lease. */
    bool (*owns_call)(void *,const MarvelOriginalStandardAttackCall *);
    /* Actual source virtual method resolution (one-based MethodDef row),
     * not inferred from actor name, equipment flag or source template. */
    bool (*resolve_method)(void *,const MarvelOriginalStandardAttackCall *,unsigned declared,unsigned *resolved);
    /* Same actual retained derived projectile references; null is a real
     * result. No projectile behavior is owned/created by these methods. */
    bool (*hammer_projectile)(void *,const MarvelOriginalStandardAttackCall *,MarvelOriginalStandardAttackRef *);
    bool (*special_projectile)(void *,const MarvelOriginalStandardAttackCall *,MarvelOriginalStandardAttackRef *);
    /* Same actual typed per-actor List<PlayerAttackStats> backing field,
     * nullable. No global AttackList search or newly assembled list. */
    bool (*read_list)(void *,const MarvelOriginalStandardAttackCall *,MarvelOriginalStandardAttackList,MarvelOriginalStandardAttackRef *);
    bool (*list_count)(void *,const MarvelOriginalStandardAttackCall *,MarvelOriginalStandardAttackRef,int32_t *);
    /* Actual retained typed element at the requested source index, including
     * a genuine null list element. Nonzero result MUST qualify the same
     * source-owned PlayerAttackStats row, not a fabricated/native stock row.
     * Callback performs checked access and rejects invalid/nonowned index. */
    bool (*player_attack_item)(void *,const MarvelOriginalStandardAttackCall *,MarvelOriginalStandardAttackRef,int32_t,MarvelOriginalStandardAttackRef *);
} MarvelOriginalStandardAttackOps;

/* Source signed step is the actual method argument; the caller must
 * provide that value (e.g. actor's reached _currentAttackStep). C false
 * means unavailable/failed/unsupported original occurrence, not a source
 * null or zero. C true with *attack==0 is the genuine source null result.
 * The count method independently resolves and visits its own source
 * virtual slot, even if the preceding attack lookup used the same list. */
bool marvel_original_player_get_standard_attack(const MarvelOriginalStandardAttackOps *,
    const MarvelOriginalStandardAttackCall *,int32_t step,MarvelOriginalStandardAttackRef *attack);
bool marvel_original_player_get_standard_attack_count(const MarvelOriginalStandardAttackOps *,
    const MarvelOriginalStandardAttackCall *,int32_t *count);

#endif
