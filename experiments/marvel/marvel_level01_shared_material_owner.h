#ifndef MARVEL_LEVEL01_SHARED_MATERIAL_OWNER_H
#define MARVEL_LEVEL01_SHARED_MATERIAL_OWNER_H
#include "marvel_level01_visual_package.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_stage01_class_admission_proof.h"
/* Native exact visual material/master join. The accepted source
 * VisualPackage retains independently decoded native metadata. Asset's
 * retained source animator owner is the only native texture master.
 * Stable per-actor tracked views pin that same owner before shell Init.
 * No duplicate material load, diagnostic fallback, or paged-clip claim. */
typedef struct {
    const MarvelLevel01VisualPackage*visual;
    MarvelRetainedAnimOwner*master;
    const MarvelRetainedAnimAsset*materials[16],*shadow;
    MarvelRetainedAnimView views[60],shadow_view;
    const BasicAnim*consumers[60];
    uint64_t source_generation;
    size_t material_count,view_count,shadow_extent;
    uint32_t stage,index; /* actual reached material/actor qualification */
    bool prepared,failed;
} MarvelLevel01SharedMaterialOwner;
bool marvel_level01_shared_material_prepare(MarvelLevel01SharedMaterialOwner*,const MarvelLevel01VisualPackage*,MarvelRetainedAnimOwner*,uint64_t,
    bool(*actual_sheet)(void*,const MarvelNativeArtifactManifest*,const char*),void*);
bool marvel_level01_shared_material_bind(MarvelLevel01SharedMaterialOwner*,const MarvelStage01BasicReceipt*,const BasicAnim*pending,
    const AnimSet**,AnimSet**,AnimSet**);
bool marvel_level01_shared_material_owns(const MarvelLevel01SharedMaterialOwner*,const MarvelStage01BasicReceipt*,const BasicAnim*,
    const AnimSet*,const AnimSet*,const AnimSet*);
bool marvel_level01_shared_material_retire(MarvelLevel01SharedMaterialOwner*,const Scene*,const MarvelStage01ClassAdmissionProof*,bool actual_render_retired);
#endif
