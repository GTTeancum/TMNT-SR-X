#ifndef MARVEL_PROLOGUE_PROCESS_SCENE_ROOT_H
#define MARVEL_PROLOGUE_PROCESS_SCENE_ROOT_H
#include "marvel_prologue_diagnostic_reader.h"
#include "marvel_product_original_type_registry.h"
#include "marvel_boot_global_texture2d.h"
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
#include "marvel_original_binary_readers.h"
#endif
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueProcessSceneRoot MarvelPrologueProcessSceneRoot;
/* Actual retained source metadata/collection objects. The logger has a
   concrete process-private class identity; no arbitrary log dispatch or
   invented NLog configuration is claimed. */
typedef struct MarvelPrologueSceneLogger {const char*class_name;uint64_t identity;} MarvelPrologueSceneLogger;
typedef struct MarvelPrologueSceneMinimapList {void*rows;size_t count,capacity;uint64_t identity;} MarvelPrologueSceneMinimapList;
typedef struct MarvelPrologueSceneGOFolder {
 void*rows;size_t count,capacity;const void*property_changed,*collection_changed;uint64_t identity;
} MarvelPrologueSceneGOFolder;
typedef struct MarvelPrologueSceneChannel {
 const char*id;int index,base_index;unsigned channel;const void*property_changed;uint64_t identity;
 unsigned constructor_visits,id_set_visits,property_changed_visits;
} MarvelPrologueSceneChannel;
struct MarvelPrologueProcessSceneRoot {
 MarvelProductProcessCtor*process;
 MarvelProductGlobalServices*globals;
 MarvelProductOriginalTypeRegistry*types;
 MarvelStage01ProductCommonOwner*common;
 MarvelProductSceneTypeStaticOps type_ops;
 MarvelProductSceneOpenOwner open;
 MarvelProductSceneOpenOps open_ops;
 MarvelPrologueSceneLogger logger;
 MarvelPrologueSceneMinimapList minimap;
 const char*level_music_event_path,*scene_being_loaded;
 const void*hud_views,*wipe_views,*empty_pixel;
 uint8_t scene_flash_off[4];
 uint64_t empty_pixel_identity;
 MarvelBootGlobalTexture2DOwner*global_pixel;
 unsigned static_steps;
 bool prepared,static_running,static_complete,loading_base_scenes,failed;
 /* Native root storage registered only; no source diagnostic admission
    until real R57 manager/cache and all actual provider callbacks. */
 MarvelPrologueSceneContentLoad*content;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
 MarvelOriginalBinaryReaders *binary_readers;
#endif
 MarvelPrologueSceneOwner scene;
 MarvelPrologueDiagnosticReader reader;
 MarvelPrologueSceneGOFolder folder;
 MarvelPrologueSceneChannel channel;
 Scene*native_scene;
 uint64_t source_lifetime,native_lifetime,collection_identity[MPS_COLLISION_TYPES+1];
 const void*collection_ptr[MPS_COLLISION_TYPES+1];
};
/* Register exact existing process/common before original Paris #36
   setter. Actual .cctor triggered inside original SCENE_TYPES visit. */
bool marvel_prologue_process_scene_root_prepare(MarvelPrologueProcessSceneRoot*,MarvelProductProcessCtor*,MarvelProductOriginalTypeRegistry*,MarvelStage01ProductCommonOwner*);
bool marvel_prologue_process_scene_static_owns(const MarvelPrologueProcessSceneRoot*);
/* Registration only; actual ContentManager owner must independently
   prove all real R57 prerequisites and execute its source occurrence. */
/* Only the actually retained earlier #13895 global plain Texture2D
   source cache object can bind here. Never adopt a native-only lease
   late after the original MenuContext source occurrence. */
bool marvel_prologue_process_scene_bind_empty_pixel(MarvelPrologueProcessSceneRoot*,MarvelBootGlobalTexture2DOwner*);
bool marvel_prologue_process_scene_bind_content(MarvelPrologueProcessSceneRoot*,MarvelPrologueSceneContentLoad*);
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
/* Bind before original first EngineSettings read (no late reader adoption).
   Exact direct callbacks for R57 same process source root, not tag-only. */
bool marvel_prologue_process_scene_bind_binary_readers(MarvelPrologueProcessSceneRoot*,MarvelOriginalBinaryReaders*);
bool marvel_prologue_process_scene_read_type(void*,MarvelPrologueSceneContentLoad*,MarvelCookedBytes,const void**);
bool marvel_prologue_process_scene_owns_type(void*,const MarvelPrologueSceneContentLoad*,const void*);
#endif
/* Populate only currently implemented concrete original R78 leaves.
   Unbound actual source asset/other lifetime leaves remain NULL.
   Never pass incomplete ops to actual Scene constructor. Root's later
   independent providers compose into same ops.ctx, not fake callbacks. */
bool marvel_prologue_process_scene_base_ops(MarvelPrologueProcessSceneRoot*,MarvelPrologueSceneOwnerOps*);
/* Same actual source Scene2d.Active backing for the exact diagnostic
   row2 camera constructor's original ClampPositionToBoundaries reads. */
bool marvel_prologue_process_scene_camera_active(void*,const MarvelPrologueDiagnosticReader*,const MarvelProloguePhysicalCamera*,MarvelDiagnosticCameraGetter,const Scene**);
#endif
#endif
