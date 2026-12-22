#ifndef MARVEL_PARTICIPANT_SELECTED_CHARACTER_WRITE_H
#define MARVEL_PARTICIPANT_SELECTED_CHARACTER_WRITE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_SELECTED_CHARACTER_WRITE_UNAVAILABLE,
    MARVEL_SELECTED_CHARACTER_WRITE_INCOMPLETE,
    MARVEL_SELECTED_CHARACTER_WRITE_FORWARDED
} MarvelSelectedCharacterWriteResult;

typedef struct {
    void *ctx;
    /* Original retained Heroes[index] access for this participant.
       Keep the actual returned GamePlayerHeroInfo live through its setter. */
    bool (*read_original_fixed_hero)(void *, MarvelHeroIdentity participant,
                                     uint32_t fixed_index, MarvelHeroIdentity *);
    /* Original CharacterIndex property on this record. Preserve its
       authored lookup, ammo and HP behavior; do not assign a raw field. */
    bool (*write_original_character_index)(void *, MarvelHeroIdentity hero,
                                            int32_t character_index);
} MarvelSelectedCharacterWriteOps;

/* One actual Set_SelectedCharacter or Set_SelectedSecondaryCharacter
   visit, on an already retained genuine participant. The caller supplies
   the real CharacterIndex operand from that property call unchanged.
   Primary is fixed Heroes[0], secondary fixed Heroes[1], irrespective of
   CurrentHeroIndex or any Scene body. No roster or index validation
   substitution, replacement record, combined Continue or reselection.
   FORWARDED only means the setter returned; it does not prove a used slot.
   Failure after an attempted provider must not be replayed. */
static inline MarvelSelectedCharacterWriteResult marvel_participant_write_selected_character(
    const MarvelSelectedCharacterWriteOps *ops, MarvelHeroIdentity participant,
    bool secondary_property, int32_t original_character_index)
{
    if (!ops || !participant || !ops->read_original_fixed_hero ||
        !ops->write_original_character_index)
        return MARVEL_SELECTED_CHARACTER_WRITE_UNAVAILABLE;

    MarvelHeroIdentity hero = 0;
    const uint32_t fixed_index = secondary_property ? 1u : 0u;
    if (!ops->read_original_fixed_hero(ops->ctx, participant, fixed_index, &hero) || !hero)
        return MARVEL_SELECTED_CHARACTER_WRITE_INCOMPLETE;

    return ops->write_original_character_index(ops->ctx, hero, original_character_index)
        ? MARVEL_SELECTED_CHARACTER_WRITE_FORWARDED : MARVEL_SELECTED_CHARACTER_WRITE_INCOMPLETE;
}

#endif
