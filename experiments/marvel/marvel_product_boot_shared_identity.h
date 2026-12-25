#ifndef MARVEL_PRODUCT_BOOT_SHARED_IDENTITY_H
#define MARVEL_PRODUCT_BOOT_SHARED_IDENTITY_H
#include "marvel_product_context_state.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_global_services.h"
/* Native source lifetimes share a durable ordinal with all actual source
 * preload workers. Only the ordinal allocation needs the real shared
 * source identity lock; never hold it over native thread creation, a
 * source lifecycle callback, or an asset registry acquisition that would
 * reverse the lock order. Legacy isolated class/boot scopes use their
 * independent counter without pretending to own normal ContextState. */
static inline bool marvel_product_boot_next_identity(const MarvelProductContextState *state,
    uint64_t *serial,uint64_t *out)
{
 if(!serial||!out||*out)return false;
 if(!state){
    if(*serial==UINT64_MAX)return false;*out=++*serial;return true;
 }
 if(!state->globals||state->globals->serial!=serial||!state->boot||state->boot->serial!=serial||
    !marvel_product_context_state_owns_boot(state,state->boot,state->globals))return false;
 MarvelProductGlobalServices*g=(MarvelProductGlobalServices*)state->globals;
 if(!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*serial!=UINT64_MAX;if(ok)*out=++*serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
#endif
