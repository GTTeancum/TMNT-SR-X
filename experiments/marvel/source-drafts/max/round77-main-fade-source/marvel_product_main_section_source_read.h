#ifndef MARVEL_PRODUCT_MAIN_SECTION_SOURCE_READ_H
#define MARVEL_PRODUCT_MAIN_SECTION_SOURCE_READ_H
#include "marvel_product_native_title_input.h"
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_eula_popup_runtime.h"
/* Read-only support gate for the ordinary already-accepted persisted Save
 * source path, not a legal setter or the unsupported Accept32 callback. */
typedef enum MarvelMainSectionSourceReadPhase {
 MARVEL_MAIN_SECTION_ALREADY_ACCEPTED_GOTO=1,
 MARVEL_MAIN_SECTION_FADE_TICK=2
} MarvelMainSectionSourceReadPhase;
typedef struct MarvelMainSectionSourceReadOps {
 void *ctx;
 bool (*owns_actual_source_occurrence)(void*,const MarvelProductNativeTitleInput*,const MarvelProductPostbootRootBinding*,MarvelMainSectionSourceReadPhase,uint64_t);
 bool (*owns_actual_persisted_accepted_save)(void*,const MarvelSourceSaveGame*);
} MarvelMainSectionSourceReadOps;
bool marvel_product_main_section_source_read_authorize(const MarvelProductNativeTitleInput*,const MarvelProductPostbootRootBinding*,const MarvelProductEulaPopupRuntime*,const MarvelMainSectionSourceReadOps*,MarvelMainSectionSourceReadPhase,uint64_t);
#endif
