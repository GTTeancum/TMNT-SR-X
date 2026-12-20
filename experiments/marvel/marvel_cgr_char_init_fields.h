#ifndef MARVEL_CGR_CHAR_INIT_FIELDS_H
#define MARVEL_CGR_CHAR_INIT_FIELDS_H
#include "character.h"
#include "cooked_stage01_roles.h"

/* Project only fields with verified immediate charInit semantics. Use the
 * selected owned template, already decoded by the product asset owner, and
 * caller-retained class storage which no live actor has borrowed yet.
 * Does not initialize the rest of CharClass, resolve animations, write
 * actor HP, or construct/activate an actor. No class writes on rejection. */
bool marvel_cgr_project_char_init_fields(MarvelCookedBytes, CharClass *);

#endif
