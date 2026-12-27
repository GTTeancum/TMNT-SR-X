#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#include "marvel_prologue_scene_owner.h"
#include "marvel_product_prologue_texture.h"
#include "marvel_source_identity_time.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueDiagnosticReader MarvelPrologueDiagnosticReader;
typedef enum MarvelDiagnosticReaderFault {MDR_NONE,MDR_CLASS_UNAVAILABLE,MDR_TEXTURE_RESOURCE,MDR_SOURCE_OCCURRENCE} MarvelDiagnosticReaderFault;
typedef enum MarvelDiagnosticTextureSourceAllocation {
 MDTS_HITS=1,MDTS_PRIORITY_CTOR,MDTS_OVERRIDE_PRIORITY,MDTS_PROPERTIES_CTOR,MDTS_CHILDREN,MDTS_PROPERTIES_READ,MDTS_PRIORITY_READ
} MarvelDiagnosticTextureSourceAllocation;
typedef struct MarvelDiagnosticSourceCollection {
 uint64_t identity;
 MarvelCookedBytes values[5];
 size_t count;
} MarvelDiagnosticSourceCollection;
typedef struct MarvelDiagnosticSourcePriority {MarvelCookedBytes id;uint64_t identity;} MarvelDiagnosticSourcePriority;
typedef struct MarvelDiagnosticTextureSource {
 MarvelProloguePhysicalData*data;
 MarvelProloguePhysicalTexture*texture;
 const Scene*source_scene;const void*creator;
 MarvelCookedGuid ctor_guid,id;
 int64_t ctor_disposed_time,set_disposed_time;
 MarvelDiagnosticSourceCollection hits,ctor_properties,read_properties,children;
 MarvelDiagnosticSourcePriority ctor_priority,override_priority,read_priority;
 MarvelCookedBytes texture_path;
 float crop_pos[2],crop_size[2],origin[2],parallax[2],rotation;
 uint8_t texture_color[4],triggered_color[4];
 bool horizontal_flip,vertical_flip,translucent;
 bool source_focus,dirty,force_network_sync,send_reliable;
 unsigned saved_scope,ctor_unlinks;
 bool actor_registered,base_constructed,base_read,path_loaded;
} MarvelDiagnosticTextureSource;
typedef struct MarvelPrologueDiagnosticReaderOps {
 void*ctx;
 /* Actual R57 source reader current source manager/cache/serializer,
    exact typed reader occurrence and native source owner. */
 bool(*owns_reader)(void*,const MarvelPrologueDiagnosticReader*);
 bool(*retain_gameobjectdata)(void*,MarvelPrologueDiagnosticReader*,const MarvelStage01TypedActor*,MarvelProloguePhysicalData*,uint64_t*,uint64_t*);
 bool(*owns_gameobjectdata)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalData*);
 bool(*read_gameobjectdata_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalData*);
 bool(*retain_native_texture_actor)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalTexture*,uint64_t);
 bool(*owns_native_texture_actor)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalTexture*,uint64_t);
 bool(*owns_guid_owner)(void*,const MarvelPrologueDiagnosticReader*,const MarvelSourceNewGuidOwner*);
 bool(*retain_source_component)(void*,MarvelPrologueDiagnosticReader*,MarvelDiagnosticTextureSource*,MarvelDiagnosticTextureSourceAllocation,const void*,uint64_t*);
 bool(*owns_source_component)(void*,const MarvelPrologueDiagnosticReader*,const MarvelDiagnosticTextureSource*,MarvelDiagnosticTextureSourceAllocation,const void*,uint64_t);
 /* Actual #9718 MessageSystem.UnlinkAll and source class reader base
    BeginRead/EndRead/RenderPriority reader occurrence, no generic no-op. */
 bool(*unlink_original)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalTexture*,uint64_t);
 bool(*read_original_object_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalTexture*,const MarvelStage01TypedActor*);
 bool(*read_original_priority)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalTexture*,MarvelDiagnosticSourcePriority*,MarvelCookedBytes);
 /* Actual #17677 ShouldLoadFile and LoadContent<ReloadableTexture>.
    Real same source manager selected by source path/flags; actual
    retained native logical texture lease (not atlas sheet pretending
    to be original 2565-wide image). */
 bool(*load_original_texture)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalTexture*,MarvelCookedBytes,MarvelPrologueTextureLease*);
 bool(*owns_original_texture)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*);
 void(*fault)(void*,MarvelPrologueDiagnosticReader*);
} MarvelPrologueDiagnosticReaderOps;
struct MarvelPrologueDiagnosticReader {
 const MarvelPrologueDiagnosticReaderOps*ops;
 MarvelPrologueSceneOwner*scene;
 const MarvelPrologueSceneContentLoad*content;
 const MarvelStage01TypedCatalog*catalog;
 const MarvelCookedSceneData*source;
 MarvelSourceNewGuidOwner*guid;
 MarvelProductPrologueLayer layer;
 MarvelProductPrologueLayerOps layer_ops;
 MarvelPrologueTextureOps texture_ops;
 MarvelProloguePhysicalData*wrappers[67];
 MarvelDiagnosticTextureSource textures[2];
 unsigned wrapper_count,texture_count;
 size_t blocked_ordinal;MarvelCookedStageType blocked_type;MarvelDiagnosticReaderFault failure;
 bool prepared,entered,failed;
};
/* Genuine R57 scope3, R80 prefix already consumed. This is deliberately
   only the two actual first TextureGameObject concrete classes. Row2
   remains a source Read failure until its own actual diagnostic provider.
   Never return full Scene.Read/cache publication from this partial scope. */
bool marvel_prologue_diagnostic_reader_prepare(MarvelPrologueDiagnosticReader*,const MarvelPrologueDiagnosticReaderOps*,MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,MarvelSourceNewGuidOwner*);
bool marvel_prologue_diagnostic_reader_emit(MarvelPrologueDiagnosticReader*);
bool marvel_prologue_diagnostic_texture_source_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueLayerItem*,MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_texture_owns_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_texture_source_id(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,MarvelCookedGuid*);
bool marvel_prologue_diagnostic_texture_source_scene(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,const Scene**);
#endif
#endif
