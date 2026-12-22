#ifndef MARVEL_CHARACTER_LIST_PRIORITY_ORDER_H
#define MARVEL_CHARACTER_LIST_PRIORITY_ORDER_H

#include <stdint.h>

typedef enum {
    MARVEL_CHARACTER_PRIORITY_LESS = -1,
    MARVEL_CHARACTER_PRIORITY_EQUAL = 0,
    MARVEL_CHARACTER_PRIORITY_GREATER = 1
} MarvelCharacterPriorityRelation;

/* Ordering relation only for one genuine CharacterManager comparison.
   Both operands are actual typed CharacterInfo.ListPriority byte
   observations. Equality has no secondary key, and says nothing about
   which of the two tied records precedes the other in the real catalog.
   Do not infer sort stability, CLR-specific return magnitude, missing
   operands, or a final catalog ordinal from this relation. */
static inline MarvelCharacterPriorityRelation marvel_compare_character_list_priority(
    uint8_t left, uint8_t right)
{
    if (left < right)
        return MARVEL_CHARACTER_PRIORITY_LESS;
    if (left > right)
        return MARVEL_CHARACTER_PRIORITY_GREATER;
    return MARVEL_CHARACTER_PRIORITY_EQUAL;
}

#endif
