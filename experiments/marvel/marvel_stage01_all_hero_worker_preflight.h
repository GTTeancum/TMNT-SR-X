#ifndef MARVEL_STAGE01_ALL_HERO_WORKER_PREFLIGHT_H
#define MARVEL_STAGE01_ALL_HERO_WORKER_PREFLIGHT_H
#include "marvel_stage01_product_hero_preload_session.h"
#include "marvel_source_identity_time.h"
/* Explicit standalone native original CharacterManagerPreload source worker
 * qualification. Actual original global ContentManager / source settings /
 * canonical CharacterInfo inventory / native dictionary and physical peers.
 * No normal Boot publication, selected player, legal acceptance or scene.
 * One actual source SDL thread executes original Setup (all 15×4). */
typedef struct MarvelAllHeroWorkerNativeOps {
 void *ctx;uint64_t storage;
 /* Actual original platform native storage binding (no SaveGame read/write).
  * Real initialized Renderer physical logical target size. */
 bool (*owns_native_storage)(void*,uint64_t);
 bool (*read_original_renderer_size)(void*,float*,float*);
 /* Role-qualified GPU/native asset loading path on this actual worker.
  * A real native backend must permit its actual allocation; no fake sheet. */
 bool (*owns_native_load)(void*,bool paged);
 void (*fault)(void*,const char*);
} MarvelAllHeroWorkerNativeOps;
typedef struct MarvelAllHeroWorkerPreflight MarvelAllHeroWorkerPreflight;
/* Heap-owned live scope; caller must preserve until guest teardown. Native
 * source file SHA manifest from actual independently verified product v6.
 * progress optional words [outer stage, nested session step/class/body...]. */
MarvelAllHeroWorkerPreflight *marvel_all_hero_worker_create(const MarvelAllHeroWorkerNativeOps*,volatile uint32_t*);
bool marvel_all_hero_worker_run(MarvelAllHeroWorkerPreflight*,MarvelProductHeroPreloadReceipt*);
#endif
