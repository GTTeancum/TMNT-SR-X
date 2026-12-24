#ifndef MARVEL_STAGE01_NATIVE_CURVE_H
#define MARVEL_STAGE01_NATIVE_CURVE_H

#include "marvel_stage01_plain_role_base.h"
#include "level_format.h"
#include "cooked_stage01_catalog.h"
#include "cooked_cutscene_actions_live.h"
#include "marvel_scene_identity.h"

/* Actual source CurveObject for Stage01 path casts, not a synthetic
 * curve, waypoint path or stock proxy. Authored key backing remains
 * owned by the one native actor for its lifetime. */
typedef struct MarvelStage01NativeCurve {
    SceneObject obj;
    MarvelStage01PlainRoleBase original_base;
    Scene *scene;
    const MarvelStage01TypedCatalog *catalog;
    const LvlObject *native_row;
    size_t source_ordinal,key_count,key_capacity;
    MarvelCookedGuid source_id;
    MarvelNYCutCurveKey *keys;
    float end_offset,min_y,max_y;
    int32_t pre_loop,post_loop;
    bool path_in_z,admitted,original_init_done,failed;
} MarvelStage01NativeCurve;

typedef struct MarvelStage01CurveSourceMetadata {
    size_t key_count;
    float end_offset,min_y,max_y;
    int32_t pre_loop,post_loop;
    bool path_in_z;
} MarvelStage01CurveSourceMetadata;

/* Pure paired writer validator on actual source and its candidate native
 * metadata row BEFORE append. Strictly decode typed key rows into
 * caller scratch; no Scene, actor or native admission. Refusal discards
 * scratch, and out is unchanged. */
bool marvel_stage01_native_curve_source(const MarvelStage01TypedCatalog *,size_t source_ordinal,
    const LvlObject *candidate,MarvelNYCutCurveKey *keys,size_t capacity,MarvelStage01CurveSourceMetadata *);

/* At the corresponding actual native row construction visit, after
 * source occurrence -> emitted LvlObject receipt. Caller supplies exact
 * stable native backing and owned key storage, no post-reset append. */
bool marvel_stage01_native_curve_admit(MarvelStage01NativeCurve *,Scene *,
    const MarvelStage01TypedCatalog *,size_t source_ordinal,const LvlObject *native_row,
    MarvelNYCutCurveKey *keys,size_t capacity);

bool marvel_stage01_native_curve_init(MarvelStage01NativeCurve *);

bool marvel_stage01_native_curve_member(const MarvelStage01NativeCurve *,const Scene *,
    const MarvelSceneIdentityOwner *,MarvelSceneIdentity);

/* Real CurveObject.GetPositionAtRatio operands: evaluate actual retained
 * ParisCurve/FNA keys, read this object's current source Position and
 * return the original EndOffset/PathInZ. Existing typed driver performs
 * the exact source ratio -> 3D position formula (not an authored path
 * endpoint from a cast snapshot). False means unsupported or unavailable. */
bool marvel_stage01_native_curve_sample(const MarvelStage01NativeCurve *,const Scene *,
    const MarvelSceneIdentityOwner *,MarvelSceneIdentity,float ratio,MarvelNYCutCurve *);

#endif
