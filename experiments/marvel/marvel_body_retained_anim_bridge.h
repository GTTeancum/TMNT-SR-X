#ifndef MARVEL_BODY_RETAINED_ANIM_BRIDGE_H
#define MARVEL_BODY_RETAINED_ANIM_BRIDGE_H
#include "marvel_stage01_body_native_resources.h"
#include "marvel_retained_anim_owner.h"
/* Actual asset owner half of BodyNativeRegistry proof. Original body
 * CharacterInfo/template owner and non-animation dependencies (real
 * menu/control, native AttackList) remain independent. No fake lease. */
bool marvel_body_retained_anim_owns(const MarvelRetainedAnimOwner *,
    const MarvelStage01BodyNativeResourceView *);
/* Publish the complete original animator/data/clip/palette dependency
 * subset for the actual body source descriptor and globals. Caller owns
 * stable registry and authenticates original template/globals through its
 * real proof. Discard staged registry on failure; does not mint BodyLease. */
bool marvel_body_retained_anim_publish(MarvelRetainedAnimOwner *,
    MarvelStage01BodyNativeRegistry *,const MarvelStage01BodyInput *,const MarvelStage01BodyGlobals *);
/* Actual selected HeroInfo owner must independently resolve requested
 * palette and variant before this call. Independent stable draw view,
 * not a guess from roster index; no body construction or draw. */
bool marvel_body_retained_anim_selected(MarvelRetainedAnimOwner *,
    const MarvelStage01BodySelectedRequest *,const MarvelStage01BodyNativeResourceView *primary,
    int32_t actual_source_variant,MarvelRetainedAnimView *storage,MarvelStage01BodySelectedView *);
#endif
