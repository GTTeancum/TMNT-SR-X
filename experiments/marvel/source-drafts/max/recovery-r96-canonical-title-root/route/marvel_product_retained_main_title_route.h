#ifndef MARVEL_PRODUCT_RETAINED_MAIN_TITLE_ROUTE_H
#define MARVEL_PRODUCT_RETAINED_MAIN_TITLE_ROUTE_H
#include "marvel_product_retained_main_input_scope.h"
#include "marvel_product_native_title_input.h"
#include "marvel_product_paris_runtime_owner.h"
#include "marvel_product_port_save_owner.h"
#include "marvel_product_stage_save_read_owner.h"
/* Exact future physical title route, not an input transport or an EULA
 * owner. Bind only with the real registered source Main and a genuine
 * already prepared native port writer. No activation in no-input/passive
 * root; existing diagnostic title_join remains fail-closed. */
typedef struct MarvelProductRetainedMainTitleRoute {
 const MarvelProductPostbootRootBinding *binding;
 MarvelProductNativeTitleInput *title;
 MarvelProductParisRuntimeOwner *runtime;
 MarvelOriginalProductMessageSystem *messages;
 MarvelProductPortSaveOwner *save;
 const MarvelProductStageSaveReadOwner *progress;
 MarvelProductPortSaveFirstTitleOps save_first_ops;
 MarvelFrontendTitlePress preflight_press;
 const MarvelSourcePlayer *preflight_old;
 bool prepared,preflight_live;
} MarvelProductRetainedMainTitleRoute;
bool marvel_product_retained_main_title_route_prepare(MarvelProductRetainedMainTitleRoute*,
 const MarvelProductPostbootRootBinding*,MarvelProductNativeTitleInput*,
 MarvelProductParisRuntimeOwner*,MarvelOriginalProductMessageSystem*,MarvelProductPortSaveOwner*,
 const MarvelProductStageSaveReadOwner*);
/* Call from actual NativeApp first-route callback; performs only direct
 * source/readback checks, not Remove5, Add3 or a Save write. */
bool marvel_product_retained_main_title_route_owns_first(MarvelProductRetainedMainTitleRoute*,
 const MarvelProductNativeTitleInput*,const MarvelFrontendTitlePress*,const MarvelSourcePlayer*);
/* Exact independent callback for High's real first-title Save capability
 * while this direct root route is proving it. No recursive Save check. */
bool marvel_product_retained_main_title_route_owns_canonical(const MarvelProductRetainedMainTitleRoute*,
 const MarvelProductNativeTitleInput*,const MarvelSourceInputRegistry*,MarvelCanonicalTitleJoinPhase);
bool marvel_product_retained_main_title_route_owns_save_visit(const MarvelProductRetainedMainTitleRoute*,
 const MarvelProductPortSaveOwner*,const MarvelSourceSaveGame*,const MarvelSourcePlayer*,uint64_t*);
 /* Actual source TitleInput root dispatch only after raw current source
 * press, original #1869. NativeTitleInput owns the ordered mutations. */
bool marvel_product_retained_main_title_route_join(MarvelProductRetainedMainTitleRoute*,
 const MarvelFrontendTitlePress*,unsigned*,uint64_t*,uint64_t*);
/* Original SaveSystemBase.Tick #13442 source Loading getter per actual
 * row. Separate from R70 Network.Tick; root may dispatch only exact
 * current source SAVE_TICK to this getter. */
bool marvel_product_retained_main_save_loading(const MarvelProductRetainedMainTitleRoute*,
 const MarvelProductLateSaveWorker*,bool*);
#endif
