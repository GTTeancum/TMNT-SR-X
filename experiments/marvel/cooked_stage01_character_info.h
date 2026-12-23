#ifndef COOKED_STAGE01_CHARACTER_INFO_H
#define COOKED_STAGE01_CHARACTER_INFO_H
#include "cooked_stage01_roles.h"

/* Full original CharacterInfo root (ParisSerializer #911), including typed
 * nested ordered lists, exact ID wrappers and all swap definitions. Only
 * exact EOF commits source bytes. Visitor rows emitted before EOF are staging
 * only. No player selection, native mapping or AttackList claims. */
bool marvel_cooked_character_info_read(MarvelCookedBytes,MarvelCookedRoleFieldFn,void *);
#endif
