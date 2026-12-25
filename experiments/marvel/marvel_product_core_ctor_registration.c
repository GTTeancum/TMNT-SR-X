#include "marvel_product_core_ctor_registration.h"
bool marvel_product_core_ctor_bind(MarvelProductGlobalProviderOps*o,MarvelProductInitialSaveOwner*s,MarvelProductInputCtor*i,MarvelProductDebugEpicCtor*d){
 if(!o||!s||!i||!d)return false;
 for(unsigned n=0;n<MARVEL_CTOR_COUNT;++n){
  MarvelProductCtorStep step=(MarvelProductCtorStep)n;MarvelProductCtorLeaf leaf={0};
  if(marvel_product_initial_save_supports(step))leaf=(MarvelProductCtorLeaf){s,marvel_product_initial_save_visit,marvel_product_initial_save_owns};
  else if(marvel_product_input_ctor_supports(step))leaf=(MarvelProductCtorLeaf){i,marvel_product_input_ctor_visit,marvel_product_input_ctor_owns};
  else if(marvel_product_debug_epic_supports(step))leaf=(MarvelProductCtorLeaf){d,marvel_product_debug_epic_visit,marvel_product_debug_epic_owns};
  else continue;
  if(o->ctor[n].ctx||o->ctor[n].visit||o->ctor[n].owns)return false;
 }
 for(unsigned n=0;n<MARVEL_CTOR_COUNT;++n){
  MarvelProductCtorStep step=(MarvelProductCtorStep)n;
  if(marvel_product_initial_save_supports(step))o->ctor[n]=(MarvelProductCtorLeaf){s,marvel_product_initial_save_visit,marvel_product_initial_save_owns};
  else if(marvel_product_input_ctor_supports(step))o->ctor[n]=(MarvelProductCtorLeaf){i,marvel_product_input_ctor_visit,marvel_product_input_ctor_owns};
  else if(marvel_product_debug_epic_supports(step))o->ctor[n]=(MarvelProductCtorLeaf){d,marvel_product_debug_epic_visit,marvel_product_debug_epic_owns};
 }
 return true;
}
