#ifndef MARVEL_SCENE_OPEN_LIST_ORDER_H
#define MARVEL_SCENE_OPEN_LIST_ORDER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Source managed reference identity needs lifetime, not a path, native
 * list index, or a reused allocation address. */
typedef struct MarvelSceneOpenKey {const void *object;uint64_t lifetime;} MarvelSceneOpenKey;
static inline bool marvel_scene_open_key_equal(MarvelSceneOpenKey a,MarvelSceneOpenKey b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool marvel_scene_open_key_null(MarvelSceneOpenKey k)
{return !k.object&&!k.lifetime;}
/* #13170 re-reads last element, never indexes the decreasing loop counter.
 * A nonmatching tail blocks older matching entries from removal. */
static inline bool marvel_scene_open_tail_remove(MarvelSceneOpenKey tail,MarvelSceneOpenKey current)
{return marvel_scene_open_key_null(tail)||marvel_scene_open_key_equal(tail,current);}
#endif
