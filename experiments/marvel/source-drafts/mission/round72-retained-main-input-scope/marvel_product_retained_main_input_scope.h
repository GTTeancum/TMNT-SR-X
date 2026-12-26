#ifndef MARVEL_PRODUCT_RETAINED_MAIN_INPUT_SCOPE_H
#define MARVEL_PRODUCT_RETAINED_MAIN_INPUT_SCOPE_H
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_native_outer_frame.h"
/* Read-only source occurrence proofs for the existing retained Main after
 * actual postboot handoff. Not physical-edge, Save, or Popup_result
 * authority. These never execute a controller or mutate a source row.
 * Full Story/other contexts are intentionally excluded. */
bool marvel_product_retained_main_input_read_current(
 const MarvelProductPostbootRootBinding*,const MarvelProductNativeOuterFrame*,
 const MarvelProductMainBootOwner*,MarvelProductPostbootRegistrySnapshot*);
bool marvel_product_retained_main_input_owns_context_tick(
 const MarvelProductPostbootRootBinding*,const MarvelProductNativeOuterFrame*,
 const MarvelProductMainBootOwner*,uint64_t,float);
bool marvel_product_retained_main_input_owns_popup_tick(
 const MarvelProductPostbootRootBinding*,const MarvelProductNativeOuterFrame*,
 const MarvelProductMainBootOwner*,uint64_t,float);
bool marvel_product_retained_main_input_owns_player_tick(
 const MarvelProductPostbootRootBinding*,const MarvelProductNativeOuterFrame*,
 const MarvelProductMainBootOwner*,uint64_t outer,uint64_t visit,float dt);
#endif
