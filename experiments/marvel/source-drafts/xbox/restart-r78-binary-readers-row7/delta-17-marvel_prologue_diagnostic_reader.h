#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_READER_H
#include "marvel_prologue_scene_owner.h"
#include "marvel_product_prologue_texture.h"
#include "marvel_product_prologue_camera.h"
#include "marvel_product_prologue_camblock.h"
#include "marvel_source_identity_time.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueDiagnosticReader MarvelPrologueDiagnosticReader;
typedef enum MarvelDiagnosticReaderFault {MDR_NONE,MDR_CLASS_UNAVAILABLE,MDR_TEXTURE_RESOURCE,MDR_SOURCE_OCCURRENCE,MDR_TRIGGER_SOURCE} MarvelDiagnosticReaderFault;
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
typedef enum MarvelDiagnosticPathComponent {
 MDP_SEGMENT_LIST=MDTS_PRIORITY_READ+1,MDP_WAYPOINT_LIST,MDP_WAYPOINT0,MDP_WAYPOINT1
} MarvelDiagnosticPathComponent;
typedef struct MarvelDiagnosticPathSource {
 MarvelProloguePhysicalData*data;
 MarvelProloguePathActor*path;
 const Scene*source_scene;const void*creator;
 MarvelCookedGuid ctor_guid,id;
 int64_t ctor_disposed_time,set_disposed_time;
 MarvelDiagnosticSourceCollection hits,ctor_properties,read_properties,children;
 MarvelDiagnosticSourcePriority ctor_priority,override_priority,read_priority;
 uint64_t components[MDP_WAYPOINT1+1];const void*component_ptr[MDP_WAYPOINT1+1];
 const MarvelPrologueWaypointInfo*waypoint_objects[2];
 unsigned ctor_lists,waypoint_reads,waypoint_adds,ctor_unlinks,saved_scope;
 bool actor_registered,source_focus,dirty,force_network_sync,send_reliable,base_constructed,base_read;
} MarvelDiagnosticPathSource;
typedef struct MarvelDiagnosticPathRootOps {
 void*ctx;
 bool(*retain_native_path)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,uint64_t);
 bool(*owns_native_path)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePathActor*,uint64_t);
 bool(*retain_component)(void*,MarvelPrologueDiagnosticReader*,MarvelDiagnosticPathSource*,unsigned,const void*,uint64_t*);
 bool(*owns_component)(void*,const MarvelPrologueDiagnosticReader*,const MarvelDiagnosticPathSource*,unsigned,const void*,uint64_t);
 bool(*unlink_original)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,uint64_t);
 bool(*read_object_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,const MarvelStage01TypedActor*);
 bool(*read_priority)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,MarvelDiagnosticSourcePriority*,MarvelCookedBytes);
 /* Exact #1787 BinaryContentManager.Singleton/Read then nested
    #1793 typed WaypointInfo constructor/base read and #1787 get_Waypoints.
    Source objects and list are retained independently. */
 bool(*read_waypoint_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,size_t,MarvelPrologueWaypointInfo*,const MarvelCookedRoleField*,const MarvelCookedRoleField*);
 bool(*read_waypoints)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePathActor*,size_t,const MarvelPrologueWaypointInfo*,const MarvelProloguePathSourceList*);
} MarvelDiagnosticPathRootOps;
typedef enum MarvelDiagnosticBlockComponent {
 MDB_FSM=MDTS_PRIORITY_READ+MPBC_FSM,MDB_CAMEO_CTOR=MDTS_PRIORITY_READ+MPBC_CAMEO,
 MDB_CAMEO_READ,MDB_WAVE0,MDB_WAVE0_GROUP_CTOR,MDB_WAVE0_GROUP_READ,
 MDB_WAVE1,MDB_WAVE1_GROUP_CTOR,MDB_WAVE1_GROUP_READ,
 MDB_WAVE2,MDB_WAVE2_GROUP_CTOR,MDB_WAVE2_GROUP_READ,
 MDB_WAVE3,MDB_WAVE3_GROUP_CTOR,MDB_WAVE3_GROUP_READ,
 MDB_WAVE4,MDB_WAVE4_GROUP_CTOR,MDB_WAVE4_GROUP_READ,
 MDB_WAVE5,MDB_WAVE5_GROUP_CTOR,MDB_WAVE5_GROUP_READ
} MarvelDiagnosticBlockComponent;
typedef struct MarvelDiagnosticBlockSource {
 MarvelProloguePhysicalData*data;MarvelProloguePhysicalCamBlock*block;
 const Scene*source_scene;const void*creator;MarvelCookedGuid ctor_guid,id;
 int64_t ctor_disposed_time,set_disposed_time;
 MarvelDiagnosticSourceCollection hits,ctor_properties,read_properties,children;
 MarvelDiagnosticSourcePriority ctor_priority,override_priority,read_priority;
 uint64_t components[MDB_WAVE5_GROUP_READ+1];const void*component_ptr[MDB_WAVE5_GROUP_READ+1];
 unsigned ctor_parts,ctor_unlinks,saved_scope,wave_part[6];
 unsigned name_editor_reads,trigger_serializing_reads,trigger_active_reads,trigger_queries,trigger_resolution_reads;
 const Scene*trigger_scene;const void*trigger_type;const MarvelPrologueSceneTypeCache*trigger_cache;
 bool actor_registered,source_focus,dirty,force_network_sync,send_reliable,base_constructed,base_read,cameo_read;
} MarvelDiagnosticBlockSource;
typedef struct MarvelDiagnosticBlockRootOps {
 void*ctx;
 bool(*retain_native_block)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,uint64_t);
 bool(*owns_native_block)(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamBlock*,uint64_t);
 bool(*retain_component)(void*,MarvelPrologueDiagnosticReader*,MarvelDiagnosticBlockSource*,unsigned,const void*,uint64_t*);
 bool(*owns_component)(void*,const MarvelPrologueDiagnosticReader*,const MarvelDiagnosticBlockSource*,unsigned,const void*,uint64_t);
 bool(*unlink_original)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,uint64_t);
 bool(*read_object_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,const MarvelStage01TypedActor*);
 bool(*read_priority)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,MarvelDiagnosticSourcePriority*,MarvelCookedBytes);
 /* #1187 new GameObjectHandle from read Guid, distinct from ctor handle. */
 bool(*read_cameo)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,MarvelCookedGuid*,const MarvelCookedRoleField*);
 /* #1223 base reader and separate #1895 GroupID nested source read;
    #1187 get_Waves/Add visits exact separate source wave object. */
 bool(*read_wave_base)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,size_t,MarvelPrologueDiagnosticWave*);
 bool(*read_group)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,size_t,MarvelPrologueGroupId*,const MarvelCookedRoleField*);
 bool(*add_wave)(void*,MarvelPrologueDiagnosticReader*,MarvelProloguePhysicalCamBlock*,size_t,MarvelPrologueDiagnosticWave*,const MarvelPrologueCameraList*);
 /* Actual #693 setter -> #734 source getter occurrences. Optional
    until genuine root available; absence fails AT reached setter,
    before any remaining source Read or native append. */
 bool(*read_trigger_serializing)(void*,MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*read_trigger_active)(void*,MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamBlock*,unsigned,const Scene**);
 bool(*query_trigger_waypoint)(void*,MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamBlock*,const Scene*,const void**,const MarvelPrologueSceneTypeCache**);
 bool(*read_trigger_resolution)(void*,MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamBlock*,unsigned,float*,float*);
} MarvelDiagnosticBlockRootOps;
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
 const MarvelDiagnosticPathRootOps*path_root;
 MarvelProloguePathOps path_ops;
 MarvelDiagnosticPathSource paths[2];
 const MarvelDiagnosticBlockRootOps*block_root;
 MarvelPrologueCamBlockOps block_ops;
 MarvelDiagnosticBlockSource block,block_001,block_002;
 unsigned block_count;
 MarvelProloguePhysicalData*wrappers[67];
 MarvelDiagnosticTextureSource textures[2];
 unsigned wrapper_count,texture_count,camera_count,path_count;
 size_t blocked_ordinal;MarvelCookedStageType blocked_type;MarvelDiagnosticReaderFault failure;
 bool prepared,entered,failed,spawnpoint_enabled,camblock_001_enabled,camblock_002_enabled;
};
/* Genuine R57 scope3, R80 prefix already consumed. Rows0/1 are actual
   TextureGameObjects. Optional distinct R82 camera root binds exact row2
   only after both source textures loaded/appended. Optional R83 path
   root exact row3 after row2, optional row4 and row5 only after
   explicit source-specific binding. R98 separately enables row6;
   R99 separately enables row7; row8 remains blocked.
   Never return full Scene.Read/cache publication from this partial scope. */
bool marvel_prologue_diagnostic_reader_prepare(MarvelPrologueDiagnosticReader*,const MarvelPrologueDiagnosticReaderOps*,MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,MarvelSourceNewGuidOwner*);
bool marvel_prologue_diagnostic_reader_bind_camera(MarvelPrologueDiagnosticReader*,const MarvelDiagnosticCameraRootOps*);
bool marvel_prologue_diagnostic_reader_bind_path(MarvelPrologueDiagnosticReader*,const MarvelDiagnosticPathRootOps*);
/* Explicit optional reader scope only: no Init or player index assignment. */
bool marvel_prologue_diagnostic_reader_enable_spawnpoint(MarvelPrologueDiagnosticReader*);
bool marvel_prologue_diagnostic_reader_bind_camblock(MarvelPrologueDiagnosticReader*,const MarvelDiagnosticBlockRootOps*);
/* Row6 separately enabled only after actual first block root bound. */
bool marvel_prologue_diagnostic_reader_enable_camblock_001(MarvelPrologueDiagnosticReader*);
bool marvel_prologue_diagnostic_reader_enable_camblock_002(MarvelPrologueDiagnosticReader*);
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
