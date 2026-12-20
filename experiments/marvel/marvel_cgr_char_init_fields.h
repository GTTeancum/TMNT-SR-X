#ifndef MARVEL_CGR_CHAR_INIT_FIELDS_H
#define MARVEL_CGR_CHAR_INIT_FIELDS_H
#include "character.h"
#include "cooked_stage01_roles.h"

/* Project verified retained class fields used by Character. Use the
 * selected owned template, already decoded by the product asset owner, and
 * caller-retained class storage which no live actor has borrowed yet.
 * Does not initialize the remaining CharClass fields, resolve animations, write
 * actor HP, or construct/activate an actor. No class writes on rejection. */
bool marvel_cgr_project_char_init_fields(MarvelCookedBytes, CharClass *);

/* Also return the authored actor-local reset flag from that same template.
 * If requested, the flag and class are both written only on success.
 * Copy it to Character.faceRightOnStart before the first product reset;
 * leave the live flip to the existing reset path. */
bool marvel_cgr_project_char_init_fields_with_facing(MarvelCookedBytes,
                                                    CharClass *, bool *face_right_on_start);

#endif
