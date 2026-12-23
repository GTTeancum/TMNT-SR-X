#ifndef MARVEL_CONTROLLER_SOURCE_PATHS_H
#define MARVEL_CONTROLLER_SOURCE_PATHS_H
#include <stdbool.h>
#include <stddef.h>
/* Original ButtonRender static constructor #16059, exact source ID and
 * family ordinals; actual normal Xbox GUIDs resolve family0, not family4.
 * Keep repeated source aliases and intentional empty strings. */
enum { MARVEL_CONTROLLER_BUTTON_COUNT=28,MARVEL_CONTROLLER_FAMILY_COUNT=9 };
const char *marvel_controller_source_key(int button,int family,bool flashing);
typedef bool (*MarvelControllerSourceVisit)(void *ctx,const char *exact_original_key,bool normal);
bool marvel_controller_source_init_visit(MarvelControllerSourceVisit,void *);
#endif
