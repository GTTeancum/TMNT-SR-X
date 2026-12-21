#ifndef MARVEL_INPUT_ACTION_CATALOG_H
#define MARVEL_INPUT_ACTION_CATALOG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Tokens are existing identities, not indexes, name hashes, or native
 * pointer casts. Zero represents a known null reference. */
typedef struct { uint64_t value; } MarvelInputActionObject;
typedef struct { uint64_t value; } MarvelInputSetObject;
typedef struct { uint64_t value; } MarvelInputNameObject;

typedef struct {
    MarvelInputActionObject action;
    MarvelInputNameObject live_name;
} MarvelInputActionRow;

typedef struct {
    MarvelInputSetObject set;
    const MarvelInputActionRow *actions;
    size_t action_count;
} MarvelInputSetRow;

typedef struct {
    const MarvelInputSetRow *sets;
    size_t set_count;
} MarvelInputActionCatalog;

/* Use the original name comparison for the admitted catalog and locale.
 * A missing comparison is not an observed nonmatch. Null and empty string
 * are distinct. Keep both input names and the row view valid until return. */
typedef bool (*MarvelInputNameEqual)(void *, MarvelInputNameObject,
                                     MarvelInputNameObject, bool *equal);

/* Both visits borrow the real ordered sets and ordinary action lists from
 * the owning registry. Admitted set/action objects are nonnull; a null row
 * is unsupported, not a miss. No re-entry or mutation during a visit.
 * The name comparer is needed only for an actually visited action row.
 * Success with zero is a known absent result; failure leaves out unchanged.
 * Direction actions are stored separately and are not covered here. */
bool marvel_input_catalog_find_action(const MarvelInputActionCatalog *,
    MarvelInputNameObject id, MarvelInputNameEqual, void *, MarvelInputActionObject *);
bool marvel_input_catalog_find_action_owner(const MarvelInputActionCatalog *,
    MarvelInputActionObject, MarvelInputSetObject *);

/* Same owned registry order, but the manager asks each set's actual
 * direction lookup. Its distinct action list and name semantics must be
 * provided by that set; do not scan its ordinary actions instead. The
 * catalog/order and actual sets stay retained and stable through queries. */
typedef struct { uint64_t value; } MarvelInputDirectionObject;
/* True fills the actual result, including zero for a known null. */
typedef bool (*MarvelInputFindDirectionInSet)(void *, MarvelInputSetObject,
    MarvelInputNameObject, MarvelInputDirectionObject *);

/* Known missing direction is true/zero; unavailable leaves out unchanged.
 * Empty registry needs no callback. Only the set objects are visited here. */
bool marvel_input_catalog_find_direction(const MarvelInputActionCatalog *,
    MarvelInputNameObject, MarvelInputFindDirectionInSet, void *, MarvelInputDirectionObject *);

#endif
