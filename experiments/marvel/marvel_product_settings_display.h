#ifndef MARVEL_PRODUCT_SETTINGS_DISPLAY_H
#define MARVEL_PRODUCT_SETTINGS_DISPLAY_H
#include "marvel_stage01_product_global_data.h"
/* Source SettingsSaveGame..cctor and original Paris ctor startup options.
 * No saved settings reconstruction. Actual source command-line ParamManager
 * and fresh native Settings.cfg absence are independently authenticated. */
typedef struct MarvelProductSettingsDisplayOps {
 void *ctx;
 bool (*read_actual_startup_params)(void*,bool *force_mode,int *mode,float *forced_scale);
 bool (*owns_actual_startup_params)(void*,bool,int,float);
} MarvelProductSettingsDisplayOps;
typedef struct MarvelProductSettingsDisplay {
 const MarvelProductSettingsDisplayOps *ops;
 MarvelStage01ProductGlobalData *globals;
 uint64_t settings,generation;
 float start_renderer_scale,forced_scale;
 int mode,filter;
 bool forced_mode,vsync,prepared,failed;
} MarvelProductSettingsDisplay;
bool marvel_product_settings_display_prepare(MarvelProductSettingsDisplay*,MarvelStage01ProductGlobalData*,const MarvelProductSettingsDisplayOps*);
bool marvel_product_settings_display_owns(const MarvelProductSettingsDisplay*);
bool marvel_product_settings_display_mode(void*,int*);
bool marvel_product_settings_display_filter(void*,int*);
bool marvel_product_settings_display_controls(void*,int*,int*,float*,bool*);
#endif
