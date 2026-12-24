#ifndef MARVEL_STAGE01_AUTHORED_SCENE_REFRESH_H
#define MARVEL_STAGE01_AUTHORED_SCENE_REFRESH_H
#include "marvel_stage01_class_local_scope.h"
/* Exact same-scene source re-registration before original Saveable
 * authored object virtual Reset. Native physical Scene and member
 * incarnation remain unchanged; no extra native append. */
bool marvel_stage01_source_registry_refresh_authored(MarvelStage01SourceRegistry*,SceneObject*,size_t *source_ordinal);
bool marvel_stage01_source_registry_refresh_texture(MarvelStage01SourceRegistry*,size_t source_ordinal);
bool marvel_stage01_class_local_scope_refresh_texture(MarvelStage01ClassLocalScope*,size_t source_ordinal);
bool marvel_stage01_class_local_scope_refresh_before_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
#endif
