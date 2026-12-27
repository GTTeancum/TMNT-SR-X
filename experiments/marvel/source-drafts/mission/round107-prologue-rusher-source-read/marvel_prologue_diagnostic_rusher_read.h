#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_RUSHER_READ_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_RUSHER_READ_H
#include "marvel_product_prologue_layer.h"
#include "marvel_prologue_diagnostic_enemy_ctor.h"
#include "marvel_original_binary_readers.h"
#include "marvel_cooked_animator_palette_source.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_source_object_cache.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelDiagnosticRusher MarvelDiagnosticRusher;
typedef struct MarvelDiagnosticRusherRead MarvelDiagnosticRusherRead;
typedef enum MarvelDiagnosticRusherReadPhase {
 MDRR_BEGIN=1,MDRR_PROPERTIES,MDRR_CHILDREN,MDRR_ID,MDRR_NAME,MDRR_POSITION,MDRR_PRIORITY_READER,MDRR_PRIORITY_CTOR,MDRR_PRIORITY_VALUE,MDRR_START_ACTIVE,
 MDRR_COLOR,MDRR_ANIMATION_PATH,MDRR_LOAD_RELOADABLE,MDRR_LOAD_SERIALIZING,MDRR_LOAD_TEXTURES_UNAVAILABLE
} MarvelDiagnosticRusherReadPhase;
typedef enum MarvelDiagnosticRusherReadPart {
 MDRR_SPLIT_SEPARATOR=1,MDRR_SPLIT_ARRAY,MDRR_PROPERTIES_SET,MDRR_PRIORITY_ID
} MarvelDiagnosticRusherReadPart;
typedef enum MarvelDiagnosticRusherReadContextVisit {
 MDRRC_POSITION=1,MDRRC_LOAD_ANIMATOR,MDRRC_LOAD_SERIALIZING
} MarvelDiagnosticRusherReadContextVisit;
typedef struct MarvelDiagnosticRusherPropertySet {
 MarvelCookedBytes values[7];size_t count;
} MarvelDiagnosticRusherPropertySet;
/* First actual #16991 typed metadata result ONLY, not physical movie/
 * art lease or future SetAnimationData. Same source CacheItem/object
 * from real current source manager; provider must authenticate root
 * process, original manager route, parent/cache/reader and immutable
 * original decoded source. No generic fallback owner. */
typedef struct MarvelDiagnosticRusherAnimatorData {
 const MarvelSourceObjectCache*cache;
 const MarvelSourceObjectCacheItem*item;
 const void*object;uint64_t object_identity;
 MarvelCookedBytes source;
 const MarvelCookedAnimatorPaletteSource*metadata;
} MarvelDiagnosticRusherAnimatorData;
typedef struct MarvelDiagnosticRusherReadOps {
 void*ctx;
 /* Actual original class reader lookup BEFORE allocation/constructor
    #317. Current R57 source row10 and prior row9 source proof. */
 bool(*select_actor_reader)(void*,const MarvelProductPrologueLayer*,const MarvelProloguePhysicalData*,MarvelCookedBytes,const MarvelOriginalBinaryReader**,uint64_t*);
 bool(*owns)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,MarvelDiagnosticRusherReadPhase);
 bool(*retain_part)(void*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherRead*,MarvelDiagnosticRusherReadPart,const void*,size_t,uint64_t*);
 bool(*owns_part)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,MarvelDiagnosticRusherReadPart,const void*,size_t,uint64_t);
 bool(*read_scope)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,unsigned*);
 /* Original nested #1961 BinaryContentManager.Singleton/Read exact
    RenderPriorityID reader before distinct source new object. */
 bool(*read_priority_reader)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,MarvelCookedBytes,const MarvelOriginalBinaryReader**,uint64_t*);
 bool(*read_context)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,MarvelDiagnosticRusherReadContextVisit,MarvelProductContextSnapshot*);
 bool(*read_editor)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,bool*);
 /* Original source LoadReloadableAsset<Animator2dData>(path,false)
    same real current UseGlobalContentManager, actual source nested
    manager/ContentManager cache and actual typed receiver. Missing
    callback is a true source dependency, not asset absent/default. */
 bool(*load_reloadable)(void*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherRead*,MarvelCookedBytes,bool global,bool force,MarvelDiagnosticRusherAnimatorData*);
 bool(*owns_reloadable)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,const MarvelDiagnosticRusherAnimatorData*);
} MarvelDiagnosticRusherReadOps;
struct MarvelDiagnosticRusherRead {
 const MarvelDiagnosticRusherReadOps*ops;
 MarvelDiagnosticRusherReadPhase phase,blocked;
 const MarvelOriginalBinaryReader*actor_reader,*priority_reader;
 uint64_t actor_reader_id,priority_reader_id,ids[MDRR_PRIORITY_ID+1];
 const void*parts[MDRR_PRIORITY_ID+1];size_t sizes[MDRR_PRIORITY_ID+1];
 unsigned part_count,scope,begin_reads,stored_size;
 uint16_t separator[1]; /* actual char[](',') */
 MarvelCookedBytes split[7];size_t split_count;
 MarvelDiagnosticRusherPropertySet properties;
 MarvelDiagnosticCharacterPriority priority;
 MarvelCookedGuid id,source_ctor_id;
 MarvelCookedBytes raw_name,priority_tag;
 char name[32];
 unsigned children,unregister_visits,register_visits,id_stores,name_setters,position_setters,animator_position_getters,shadow_position_setters,null_body_getters;
 unsigned priority_ctor_visits,priority_begin_visits,priority_end_visits,context_visits,editor_visits;
 unsigned color_animator_getters,animation_set_getters,audio_getters,audio_setters,path_stores;
 MarvelCookedBytes animation_path;
 MarvelProductContextSnapshot load_context,serializing_context;
 MarvelDiagnosticRusherAnimatorData typed_animation;
 bool initial_audio_enabled,base_done,color_done,load_requested,typed_loaded,failed;
};
bool marvel_prologue_diagnostic_rusher_read_base(MarvelDiagnosticRusher*);
bool marvel_prologue_diagnostic_rusher_read_color(MarvelDiagnosticRusher*,const MarvelCookedRoleField*);
bool marvel_prologue_diagnostic_rusher_read_animation_prefix(MarvelDiagnosticRusher*,const MarvelCookedRoleField*);
#endif
#endif
