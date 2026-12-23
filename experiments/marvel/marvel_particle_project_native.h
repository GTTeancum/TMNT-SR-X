#ifndef MARVEL_PARTICLE_PROJECT_NATIVE_H
#define MARVEL_PARTICLE_PROJECT_NATIVE_H
#include "particles.h"
#include "cooked_scene_read.h"
#include "marvel_native_anim_backing.h"
typedef enum MarvelParticleProjectWire {
 MARVEL_PARTICLE_BOOL,MARVEL_PARTICLE_INT,MARVEL_PARTICLE_FLOAT,
 MARVEL_PARTICLE_STRING,MARVEL_PARTICLE_ANIMATION_ID,MARVEL_PARTICLE_PRIORITY_ID
} MarvelParticleProjectWire;
typedef struct MarvelParticleProjectField {
 const char *owner,*name;
 size_t ordinal,parent_ordinal,width;
 MarvelParticleProjectWire wire;
 union {int32_t i;float f[3];MarvelCookedBytes text;} value;
} MarvelParticleProjectField;
typedef struct MarvelParticleNativePatternSource {
 MarvelCookedBytes animation_path,start,idle,end;
 const AnimSet *native_view;
 const char *actual_native_key;
 const MarvelNativeAnimBackingExpected *backing;
 size_t blob_bytes;
 uint64_t resource,lease,generation;
} MarvelParticleNativePatternSource;
typedef struct MarvelParticleNativeProject {
 MarvelCookedBytes source;
 LvlParticleProject project;
 LvlEmitterInstance *emitters;
 LvlEmitterPattern *emitter_patterns;
 LvlParticleInstance *instances;
 LvlParticlePattern *patterns;
 const AnimSet **pattern_sets;
 MarvelParticleNativePatternSource *pattern_source;
 MarvelParticleProjectField *fields;
 size_t field_count,field_capacity,instance_count,instance_capacity;
 ParticleLibrary library;
 bool exact_decoded,resources_bound,omitted_behavior_neutral;
} MarvelParticleNativeProject;
/* Full direct typed ParticleSystemProject original read; actual field
 * names/wire/order incl all omitted stock fields retained. Native rows
 * project representable fields only; no stock particle Tick claim. */
bool marvel_particle_native_project_read(MarvelCookedBytes,MarvelParticleNativeProject *);
void marvel_particle_native_project_free(MarvelParticleNativeProject *);
typedef struct MarvelParticleNativeResource {
 const AnimSet *view;
 const char *native_key;
 const MarvelNativeAnimBackingExpected *backing;
 size_t blob_bytes;
 uint64_t resource,lease,generation;
} MarvelParticleNativeResource;
typedef struct MarvelParticleNativeProjectOps {
 void *ctx;
 bool (*owns_source)(void *,const MarvelParticleNativeProject *);
 /* Real original Animator2dData.Load visit for each matching authored
  * nonempty AnimationPath, retaining actual native owner and artifact. */
 bool (*load_original_animator)(void *,const MarvelParticleNativeProject *,size_t,
                                 MarvelCookedBytes,MarvelParticleNativeResource *);
 bool (*owns_animator)(void *,const MarvelParticleNativeProject *,size_t,
                       MarvelCookedBytes,const MarvelParticleNativeResource *);
} MarvelParticleNativeProjectOps;
/* Original LoadAnimations binds all nonempty pattern paths in source
 * order, even disabled patterns. Only actual native owner/backing. */
bool marvel_particle_native_project_bind(MarvelParticleNativeProject *,const MarvelParticleNativeProjectOps *);
/* Original repeated ParticleSystem.Init/LoadAnimations visits exact
 * same source resource owner, not guessed/reopened native indices. */
bool marvel_particle_native_project_revisit(MarvelParticleNativeProject *,const MarvelParticleNativeProjectOps *);
bool marvel_particle_native_project_still_live(const MarvelParticleNativeProject *,const MarvelParticleNativeProjectOps *);
#endif
