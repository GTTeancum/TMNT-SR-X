#ifndef MARVEL_STAGE01_PRODUCT_ATTACK_JOIN_H
#define MARVEL_STAGE01_PRODUCT_ATTACK_JOIN_H
#include "marvel_stage_data_catalog_owner.h"
#include "marvel_native_attack_owner.h"
#include "viewers.h"

/* At the actual entered Story Stage context, borrow only the exact
 * initialized global native AttackList whose source GameSettings span
 * equals the Story's successful typed read. A mounted-but-uninitialized
 * native identity projection does not authorize gameplay. Does not mark
 * owner Init, perform combat, bind a participant or enter a context. */
bool marvel_stage01_product_attack_attach(const MarvelStageDataCatalogOwner *,
    const MarvelNativeAttackOwner *,GameRunProductLaunchView *);
bool marvel_stage01_product_attack_still_owned(const MarvelStageDataCatalogOwner *,
    const MarvelNativeAttackOwner *,const GameRunProductLaunchView *);
#endif
