#ifndef MARVEL_PRODUCT_SOURCE_REFLECTION_CACHE_H
#define MARVEL_PRODUCT_SOURCE_REFLECTION_CACHE_H
#include "cooked_scene_read.h"
typedef struct MarvelSourceReflectionRow {
    MarvelCookedBytes type_name;
    uint32_t source_type_def;
    uint8_t assembly;
} MarvelSourceReflectionRow;
typedef struct MarvelProductSourceReflectionCache {
    MarvelCookedBytes manifest;
    MarvelSourceReflectionRow rows[168];
    uint64_t generation,source_dictionary_id;
    size_t count,visited,dictionary_count;
    uint8_t manifest_sha[32];
    void *ctx;
    bool (*owns_source_manifest)(void*,MarvelCookedBytes,uint64_t);
    bool prepared,failed,complete;
} MarvelProductSourceReflectionCache;
/* Original GetAssemblyList Engine then Game; actual source TypeDef census
 * all GameObject2d subclasses, release RawDataMode literal false. */
bool marvel_product_source_reflection_prepare(MarvelProductSourceReflectionCache*,MarvelCookedBytes actual,
    const uint8_t expected_sha[32],uint64_t generation,uint64_t actual_dictionary_id,
    void*,bool(*owns_source_manifest)(void*,MarvelCookedBytes,uint64_t));
bool marvel_product_source_reflection_visit(MarvelProductSourceReflectionCache*,size_t ordinal,uint64_t*);
bool marvel_product_source_reflection_finish(MarvelProductSourceReflectionCache*,uint64_t*);
bool marvel_product_source_reflection_owns(const MarvelProductSourceReflectionCache*,size_t ordinal,bool completed,uint64_t);
#endif
