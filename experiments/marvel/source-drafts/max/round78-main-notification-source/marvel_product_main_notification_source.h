#ifndef MARVEL_PRODUCT_MAIN_NOTIFICATION_SOURCE_H
#define MARVEL_PRODUCT_MAIN_NOTIFICATION_SOURCE_H
#include "marvel_product_main_section_source_read.h"
#include "marvel_original_main_notification_catalog.h"
typedef struct MarvelProductMainNotificationSource MarvelProductMainNotificationSource;
typedef struct MarvelProductMainNotificationSourceOps {
 MarvelMainSectionSourceReadOps authority;
 /* Actual #1842 reached from source Goto/State3 Enter/Story panel action.
    Source root qualifies exact synchronous call, not a remembered flag. */
 bool (*owns_actual_update)(void*,const MarvelProductMainNotificationSource*,MarvelMainSectionSourceReadPhase,uint64_t);
} MarvelProductMainNotificationSourceOps;
struct MarvelProductMainNotificationSource {
 const MarvelProductMainNotificationSourceOps *ops;
 MarvelProductNativeTitleInput *title;
 MarvelProductPostbootRootBinding *binding;
 MarvelProductEulaPopupRuntime *eula;
 MarvelOriginalMainNotificationCatalog catalog;
 MarvelProductMainMenuItem *matrix,*corps,*vault;
 uint64_t visit,last_visit;
 unsigned phase,last_phase;
 size_t last_corp_visits;
 bool prepared,updating,player_getter_live,failed;
};
bool marvel_product_main_notification_source_prepare(MarvelProductMainNotificationSource*,const MarvelProductMainNotificationSourceOps*,MarvelProductNativeTitleInput*,MarvelProductPostbootRootBinding*,MarvelProductEulaPopupRuntime*);
bool marvel_product_main_notification_source_update(MarvelProductMainNotificationSource*,MarvelMainSectionSourceReadPhase,uint64_t);
bool marvel_product_main_notification_source_owns_player_getter(const MarvelProductMainNotificationSource*);
#endif
