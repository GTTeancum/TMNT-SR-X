#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#include "marvel_prologue_scene_owner.h"
#include "marvel_product_prologue_texture.h"
#include "marvel_product_prologue_camera.h"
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
typedef struct MarvelDiagnosticCameraSource {
 MarvelProloguePhysicalData*data;
 MarvelProloguePhysicalCamera*camera;
 const Scene*source_scene;const void*creator;
 MarvelCookedGuid ctor_guid,id;
 int64_t ctor_disposed_time,set_disposed_time;
 MarvelDiagnosticSourceCollection hits,ctor_properties,read_properties,children;
 MarvelDiagnosticSourcePriority ctor_priority,override_priority,read_priority;
 uint64_t components[MDTS_PRIORITY_READ+MPCC_FADER+1];
 const void*component_ptr[MDTS_PRIORITY_READ+MPCC_FADER+1];
 unsigned ctor_parts,editor_reads,renderer_reads,resolution_reads,boundary_reads,ctor_unlinks,saved_scope;
 bool actor_registered,source_focus,dirty,force_network_sync,send_reliable,base_constructed,base_read;
} MarvelDiagnosticCameraSource;
typedef enum MarvelDiagnosticCameraGetter {
 MDC_EDITOR_ZOOM=1,MDC_EDITOR_FADE,MDC_RENDERER_TEST,MDC_RENDERER_SIZE,
 MDC_RESOLUTION_X,MDC_RESOLUTION_Y,MDC_CHEAT7,MDC_ACTIVE_TEST,MDC_ACTIVE_LOCK,MDC_ACTIVE_PLAYFIELD
} MarvelDiagnosticCameraGetter;
typedef struct MarvelDiagnosticCameraRootOps {
 void*ctx;
 bool(*retain_native_camera)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamera*,uint64_t);
 bool(*owns_native_camera)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,uint64_t);
 /* 1..MDTS_PRIORITY_READ actual base source components.
    MDTS_PRIORITY_READ+MPCC_* actual derived/base camera ctor objects;
    identities independent and distinct even for embedded CLR carriers. */
 bool(*retain_component)(void*,MarvelPrologueDiagnosticReader*,MarvelDiagnosticCameraSource*,unsigned,const void*,uint64_t*);
 bool(*owns_component)(void*,const MarvelPrologueDiagnosticReader*,const MarvelDiagnosticCameraSource*,unsigned,const void*,uint64_t);
 bool(*unlink_original)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamera*,uint64_t);
 bool(*read_object_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamera*,const MarvelStage01TypedActor*);
 bool(*read_priority)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamera*,MarvelDiagnosticSourcePriority*,MarvelCookedBytes);
 /* Source getter occurrence from actual retained Main Renderer,
    EngineSettings, released CheatManager and Scene Active backing. */
 bool(*read_editor)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,bool*);
 bool(*read_renderer)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,bool*,float*,float*);
 bool(*read_resolution)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,float*,float*);
 bool(*read_cheat7)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,int*);
 bool(*read_active)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,const Scene**);
} MarvelDiagnosticCameraRootOps;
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
 const MarvelDiagnosticCameraRootOps*camera_root;
 MarvelPrologueCameraOps camera_ops;
 MarvelDiagnosticCameraSource camera;
 MarvelProloguePhysicalData*wrappers[67];
 MarvelDiagnosticTextureSource textures[2];
 unsigned wrapper_count,texture_count,camera_count;
 size_t blocked_ordinal;MarvelCookedStageType blocked_type;MarvelDiagnosticReaderFault failure;
 bool prepared,entered,failed;
};
/* Genuine R57 scope3, R80 prefix already consumed. Rows0/1 are actual
   TextureGameObjects. Optional distinct R82 camera root binds exact row2
   only after both source textures loaded/appended; row3 remains blocked.
   Never return full Scene.Read/cache publication from this partial scope. */
bool marvel_prologue_diagnostic_reader_prepare(MarvelPrologueDiagnosticReader*,const MarvelPrologueDiagnosticReaderOps*,MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,MarvelSourceNewGuidOwner*);
bool marvel_prologue_diagnostic_reader_bind_camera(MarvelPrologueDiagnosticReader*,const MarvelDiagnosticCameraRootOps*);
bool marvel_prologue_diagnostic_reader_source_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueLayerItem*,MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_reader_owns_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_reader_source_id(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,MarvelCookedGuid*);
bool marvel_prologue_diagnostic_reader_source_scene(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,const Scene**);
bool marvel_prologue_diagnostic_reader_emit(MarvelPrologueDiagnosticReader*);
bool marvel_prologue_diagnostic_texture_source_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueLayerItem*,MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_texture_owns_ref(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*);
bool marvel_prologue_diagnostic_texture_source_id(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,MarvelCookedGuid*);
bool marvel_prologue_diagnostic_texture_source_scene(const MarvelPrologueDiagnosticReader*,const MarvelPrologueSceneObjectRef*,const Scene**);
#endif
#endif
