#ifndef MARVEL_STAGE01_SOURCE_REGISTRY_FRESH_PROOF_H
#define MARVEL_STAGE01_SOURCE_REGISTRY_FRESH_PROOF_H
#include "marvel_stage01_source_registry.h"
/* Fresh, synchronous full source class registry verification. Specialized
 * only for the exact original SceneNativeMembership reader and current
 * mutable authored source rows. One current complete native membership
 * map instead of repeating the same full native list scan for each
 * individual source identity. Dynamic/static owners still called; no
 * result or map survives an individual lookup, body, or frame. */
typedef struct MarvelStage01FreshRegistryReceipt {
 size_t physical,authored,textures,dynamic,current_rows,native_passes;
 bool specialized,accepted;
} MarvelStage01FreshRegistryReceipt;
bool marvel_stage01_source_registry_class_ready_fresh(const MarvelStage01SourceRegistry*,MarvelStage01FreshRegistryReceipt*);
#endif
