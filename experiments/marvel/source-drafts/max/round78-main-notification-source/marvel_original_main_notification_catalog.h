#ifndef MARVEL_ORIGINAL_MAIN_NOTIFICATION_CATALOG_H
#define MARVEL_ORIGINAL_MAIN_NOTIFICATION_CATALOG_H
#include "marvel_corps_catalog_project.h"
typedef struct MarvelOriginalMainNotificationCatalog {
 MarvelCookedBytes source;
 int32_t rewards[128],xp[128];
 SaveGuid corps[128],unlocking_vault[128];
 size_t team_count,vault_count,corps_count;
 bool ready;
} MarvelOriginalMainNotificationCatalog;
bool marvel_original_main_notification_catalog_read(MarvelCookedBytes,MarvelOriginalMainNotificationCatalog*);
bool marvel_original_main_notification_unspent(const MarvelOriginalMainNotificationCatalog*,int32_t team_xp,size_t cubes,size_t spent,bool cheat60,size_t*);
#endif
