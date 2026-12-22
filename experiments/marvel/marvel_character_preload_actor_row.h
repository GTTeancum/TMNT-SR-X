#ifndef MARVEL_CHARACTER_PRELOAD_ACTOR_ROW_H
#define MARVEL_CHARACTER_PRELOAD_ACTOR_ROW_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_PRELOAD_ROW_UNAVAILABLE,
    MARVEL_CHARACTER_PRELOAD_ROW_INCOMPLETE,
    MARVEL_CHARACTER_PRELOAD_ROW_REQUESTED
} MarvelCharacterPreloadRowResult;

typedef struct {
    void *ctx;
    /* Actual original row's ActorTemplate operand and live
       EngineSettings.MaxPlayers. Preserve original operand evaluation
       and obtain a real borrowed template argument, not a loaded actor. */
    bool (*observe_original_preload_operands)(void *, MarvelHeroIdentity manager,
                                               MarvelHeroIdentity character_info,
                                               MarvelHeroIdentity *actor_template,
                                               int32_t *engine_max_players);
    /* Original positive-row preload operation with its other actual
       operands and genuine pool/content owner, not a new allocator. */
    bool (*request_original_row_preload)(void *, MarvelHeroIdentity manager,
                                         MarvelHeroIdentity character_info,
                                         MarvelHeroIdentity actor_template,
                                         int32_t engine_max_players);
} MarvelCharacterPreloadRowOps;

/* One actual already-admitted positive CharacterManager.PreloadActors
   row, with real retained authored template and positive engine player
   count. No claim about empty templates/zero limits, source traversal,
   or pool success. Never use HeroLimit, current occupied seats or a
   derived asset path. Keep actual manager/row/template alive. An attempted
   operand or preload failure is incomplete and must not be replayed. */
static inline MarvelCharacterPreloadRowResult marvel_character_preload_original_row(
    const MarvelCharacterPreloadRowOps *ops, MarvelHeroIdentity manager,
    MarvelHeroIdentity character_info)
{
    if (!ops || !manager || !character_info || !ops->observe_original_preload_operands ||
        !ops->request_original_row_preload)
        return MARVEL_CHARACTER_PRELOAD_ROW_UNAVAILABLE;

    MarvelHeroIdentity actor_template = 0;
    int32_t engine_max_players = 0;
    if (!ops->observe_original_preload_operands(ops->ctx, manager, character_info,
                                                 &actor_template, &engine_max_players) ||
        !actor_template || engine_max_players <= 0)
        return MARVEL_CHARACTER_PRELOAD_ROW_INCOMPLETE;

    return ops->request_original_row_preload(ops->ctx, manager, character_info,
                                              actor_template, engine_max_players)
        ? MARVEL_CHARACTER_PRELOAD_ROW_REQUESTED : MARVEL_CHARACTER_PRELOAD_ROW_INCOMPLETE;
}

#endif
