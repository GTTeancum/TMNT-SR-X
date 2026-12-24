#ifndef MARVEL_COOKED_BOOT_SETTINGS_H
#define MARVEL_COOKED_BOOT_SETTINGS_H
#include "cooked_scene_read.h"

/* UI/platform/device authorization must not be inferred from a mode
 * flag. Provider paths/labels here are borrowed from the owned payload. */
typedef struct MarvelCookedBootEngineSettings {
    bool local_players_authoritative, allows_controller_hotswap_on_pc;
    bool default_3d_scenes, menu_allow_mouse, share_save_per_account;
    int32_t max_players, save_slots;
    float logical_resolution[2], default_attack_freeze_duration, input_double_tap_time;
    float camera_deadzone_horizontal[2], camera_deadzone_vertical[2];
    MarvelCookedBytes action_sets, font_list, default_hud, default_camera_template;
    MarvelCookedBytes save_filename;
} MarvelCookedBootEngineSettings;

typedef struct MarvelCookedBootMenuSettings {
    MarvelCookedBytes character_confirm, character_move, hero_and_map_music;
    MarvelCookedBytes main_menu_music, cursor_move, menu_confirm, menu_exit, palette_change;
    MarvelCookedBytes player_join[4], player_swap;
} MarvelCookedBootMenuSettings;

/* Exact original EngineSettings fields with independent source ordinal
 * and raw serialized occurrence. The same strict reader below consumes
 * the entire EngineSettings object; visitor output is provisional until
 * exact EOF and must be discarded on failure. */
typedef enum MarvelCookedEngineSharedKind {
    MARVEL_ENGINE_SHARED_F32,MARVEL_ENGINE_SHARED_VEC2,MARVEL_ENGINE_SHARED_BOOL,
    MARVEL_ENGINE_SHARED_TEXT
} MarvelCookedEngineSharedKind;
typedef struct MarvelCookedEngineSharedField {
    const char *name;
    size_t source_ordinal;
    MarvelCookedBytes raw;
    MarvelCookedEngineSharedKind kind;
    union { float vector[2]; bool flag; MarvelCookedBytes text; } value;
} MarvelCookedEngineSharedField;
typedef struct MarvelCookedEngineSharedOps {
    void *ctx;
    bool (*field)(void *,const MarvelCookedEngineSharedField *);
} MarvelCookedEngineSharedOps;
bool marvel_cooked_boot_engine_settings_visit(MarvelCookedBytes,
    const MarvelCookedEngineSharedOps *,MarvelCookedBootEngineSettings *);

/* Additional exact source UI field projection from the same full
 * original EngineSettings schema. Color rows borrow retained source ID
 * strings. Keep runtime ButtonRender.KeepInView separate from settings. */
typedef struct MarvelCookedEngineUIColor {MarvelCookedBytes name;uint8_t rgba[4];} MarvelCookedEngineUIColor;
typedef struct MarvelCookedEngineUISettings {
 MarvelCookedBytes source;
 float resolution[2],button_offset[2],button_icon_offset[2],button_text_offset[2];
 bool vertical_center,ignore_button_size;
 int32_t button_text_case;
 const MarvelCookedEngineUIColor *colors;
 size_t color_count;
} MarvelCookedEngineUISettings;
bool marvel_cooked_boot_engine_ui_settings(MarvelCookedBytes,MarvelCookedEngineUIColor *,size_t,MarvelCookedEngineUISettings *);
bool marvel_cooked_boot_engine_ui_color(const MarvelCookedEngineUISettings *,MarvelCookedBytes,uint32_t *);
/* Exact final original EngineSettings VideoVolumeFactor field; preserves
 * existing shared-field visitor count/schema and exact source occurrence. */
bool marvel_cooked_boot_engine_video_volume_factor(MarvelCookedBytes,float *,MarvelCookedBytes *actual_raw);
/* Strict full exact reads; no output modification on any error. No original
 * platform service tokens/settings are returned or used by these APIs. */
bool marvel_cooked_boot_engine_settings(MarvelCookedBytes,MarvelCookedBootEngineSettings *);
bool marvel_cooked_boot_menu_settings(MarvelCookedBytes,MarvelCookedBootMenuSettings *);
#endif
