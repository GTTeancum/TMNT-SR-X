#ifndef MARVEL_ORIGINAL_CUTSCENE_CAST_INSTANCE_H
#define MARVEL_ORIGINAL_CUTSCENE_CAST_INSTANCE_H
#include "marvel_original_dictionary_value_or_default.h"
typedef struct {uint64_t cutscene,source_visit;MOOriginalGenericValue guid;} MOOriginalCutsceneCastInstanceCall;
typedef struct {
 void*ctx;
 const MOOriginalDictionaryGetValueOps*dictionary;
 bool (*owns_body)(void*,const MOOriginalCutsceneCastInstanceCall*,unsigned);
 bool (*read_casting_map_field)(void*,const MOOriginalCutsceneCastInstanceCall*,uint32_t,MOOriginalDictionaryRef*);
 bool (*claim_dictionary_child)(void*,const MOOriginalCutsceneCastInstanceCall*,MOOriginalDictionaryRef,unsigned,uint32_t,uint32_t,uint32_t,MOOriginalDictionaryGetValueCall*);
} MOOriginalCutsceneCastInstanceOps;
bool mo_original_cutscene_get_cast_instance(const MOOriginalCutsceneCastInstanceOps*,const MOOriginalCutsceneCastInstanceCall*,MOOriginalGenericValue*);
#endif
