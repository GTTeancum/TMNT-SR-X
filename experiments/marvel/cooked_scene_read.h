#ifndef MARVEL_COOKED_SCENE_READ_H
#define MARVEL_COOKED_SCENE_READ_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct MarvelCookedBytes { const uint8_t *data; size_t size; } MarvelCookedBytes;
typedef struct MarvelCookedReader { MarvelCookedBytes bytes; size_t at; } MarvelCookedReader;
typedef struct MarvelCookedGuid { uint8_t identity[16]; } MarvelCookedGuid; /* textual GUID byte order */
typedef struct MarvelCookedObjectPrefix {
    MarvelCookedBytes reader_name,instance_properties,name,render_priority;
    MarvelCookedGuid id;
    float x,y,z;
    bool starts_active;
} MarvelCookedObjectPrefix;
typedef struct MarvelCookedSceneData {
    uint8_t rgba[4];
    MarvelCookedBytes base_scene; /* already flattened when cooked; do not load again */
    int32_t camera_type;
    size_t row_count,group_count;
    MarvelCookedBytes hud,music,music_intro,playfield;
    float offset_x,offset_y;
    bool spawner_requested_enabled;
} MarvelCookedSceneData;
typedef struct MarvelCookedTextureActor {
    float crop_x,crop_y,crop_w,crop_h,origin_x,origin_y,parallax_x,parallax_y,rotation;
    uint8_t rgba[4],triggered_rgba[4];
    MarvelCookedBytes texture_asset_path;
    bool hflip,vflip,translucent;
} MarvelCookedTextureActor;

bool marvel_cooked_read_bytes(MarvelCookedReader *,size_t,MarvelCookedBytes *);
bool marvel_cooked_i32(MarvelCookedReader *,int32_t *);
bool marvel_cooked_f32(MarvelCookedReader *,float *);
bool marvel_cooked_flag(MarvelCookedReader *,bool *);
bool marvel_cooked_string(MarvelCookedReader *,MarvelCookedBytes *);
bool marvel_cooked_string_equals(MarvelCookedBytes,const char *);
/* Exact textual 8-4-4-4-12 digits into authored text byte order. A
 * decoded all-zero GUID is valid; JSON null is not a GUID input. */
bool marvel_cooked_guid_text(MarvelCookedBytes,MarvelCookedGuid *);
bool marvel_cooked_guid(MarvelCookedReader *,MarvelCookedGuid *);
/* Read the type tag and bounded object length, then the flat shared
 * GObject2d prefix (no inline children). Outer is advanced to the end of
 * the object, and tail is positioned after the prefix. An outer wrapper
 * or trailing data is the caller's responsibility. No writes on failure. */
bool marvel_cooked_flat_object_open(MarvelCookedReader *,MarvelCookedObjectPrefix *,MarvelCookedReader *);
/* Only use on a resolved TextureGameObject reader payload, after prefix. */
bool marvel_cooked_texture_tail(MarvelCookedReader *,MarvelCookedTextureActor *);

typedef struct MarvelCookedSceneOps {
    void *ctx;
    /* Takes a bounded cursor right after the shared native GameObject2d
     * prefix. An actual type reader must consume all of the remaining row;
     * returning false is preferable to fabricating a placeholder. The type
     * container was already flattened; no inline children in this scope. */
    bool (*read_native_row)(void *,size_t,const MarvelCookedObjectPrefix *,MarvelCookedReader *);
    bool (*group_member)(void *,size_t,MarvelCookedGuid);
    bool (*group_complete)(void *,size_t,int32_t,MarvelCookedBytes,int32_t);
} MarvelCookedSceneOps;

/* Content of a privately owned, raw-deflate decompressed cooked scene.
 * Package/DEFLATE transport and asset memory life remain caller-owned;
 * neither assets nor decoded data are embedded in source. */
bool marvel_cooked_scene_read(MarvelCookedBytes,const MarvelCookedSceneOps *,MarvelCookedSceneData *);
#endif
