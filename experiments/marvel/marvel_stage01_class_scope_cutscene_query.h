#ifndef MARVEL_STAGE01_CLASS_SCOPE_CUTSCENE_QUERY_H
#define MARVEL_STAGE01_CLASS_SCOPE_CUTSCENE_QUERY_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_native_body_materializer.h"
typedef struct MarvelStage01ClassScopeCutsceneQuery {
 const MarvelStage01ClassLocalScope *scope;
 MarvelStage01NativeBodyOwner *bodies;
 size_t original_controller_count,scope_controller_count,scope_native_objects;
 uint64_t registry_generation;
 bool queried;
} MarvelStage01ClassScopeCutsceneQuery;
bool marvel_stage01_class_scope_cutscene_query(void *,MarvelStage01DetachedBody *);
#endif
