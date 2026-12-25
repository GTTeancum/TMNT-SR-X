#ifndef MARVEL_PRODUCT_CORE_CTOR_REGISTRATION_H
#define MARVEL_PRODUCT_CORE_CTOR_REGISTRATION_H
#include "marvel_product_global_provider.h"
#include "marvel_product_input_ctor.h"
#include "marvel_product_initial_save_owner.h"
#include "marvel_product_debug_epic_ctor.h"
/* Bind concrete independent source leaf owners before GlobalServices.prepare.
 * Prepare those exact retained owners after GlobalServices.prepare and before
 * original construct; no source operation or success receipt here. */
bool marvel_product_core_ctor_bind(MarvelProductGlobalProviderOps*,MarvelProductInitialSaveOwner*,MarvelProductInputCtor*,MarvelProductDebugEpicCtor*);
#endif
