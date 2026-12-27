#ifndef MARVEL_PRODUCT_MISSION_FLOAT_OWNER_H
#define MARVEL_PRODUCT_MISSION_FLOAT_OWNER_H
#include "marvel_product_mission_init_owner.h"
#include "marvel_native_frontend_text.h"
/* Actual #14734 FloatTextControl/FloatString, exact authored Mission
 * TimeLeft ordinal91. Source values outside this Story timer scope
 * and new format/forced-string setters deliberately fail closed. */
typedef enum MarvelMissionFloatVisit {MARVEL_MISSION_FLOAT_CTOR=1,MARVEL_MISSION_FLOAT_FORMAT_LOC,MARVEL_MISSION_FLOAT_FORMAT_STRING,MARVEL_MISSION_FLOAT_READ_VALUE,MARVEL_MISSION_FLOAT_RESET,MARVEL_MISSION_FLOAT_RESET_VALUE,MARVEL_MISSION_FLOAT_RENDER,MARVEL_MISSION_FLOAT_SELECTION_ZONE} MarvelMissionFloatVisit;
typedef struct MarvelProductMissionFloatOwner MarvelProductMissionFloatOwner;
typedef struct MarvelProductMissionFloatOps {
 void*ctx;
 bool(*owns_actual_visit)(void*,const MarvelProductMissionFloatOwner*,MarvelMissionFloatVisit);
 /* Original renderer same live FontID, DisplayText and measured source
    glyph extents; second GetFontInfo is independently reached. */
 bool(*measure_actual_display)(void*,const MarvelNativeMenuControl*,MarvelCookedBytes,float xy[2]);
 bool(*read_actual_font_info)(void*,const MarvelNativeMenuControl*);
 bool(*read_actual_position)(void*,const MarvelNativeMenuControl*,float xyz[3]);
} MarvelProductMissionFloatOps;
struct MarvelProductMissionFloatOwner {
 const MarvelProductMissionFloatOps*ops;
 MarvelProductMissionInitOwner*init;
 const MarvelNativeMenuControl*control;
 uint64_t float_string;
 float value;
 char raw[3],display_cache[3];
 bool prepared,constructed,format_loc_assigned,format_assigned,read_value,reset,failed;
};
bool marvel_product_mission_float_prepare(MarvelProductMissionFloatOwner*,MarvelProductMissionInitOwner*,const MarvelProductMissionFloatOps*);
bool marvel_product_mission_float_construct(MarvelProductMissionFloatOwner*,const MarvelNativeMenuControl*);
bool marvel_product_mission_float_format_loc(MarvelProductMissionFloatOwner*);
bool marvel_product_mission_float_format_string(MarvelProductMissionFloatOwner*);
bool marvel_product_mission_float_read_value(MarvelProductMissionFloatOwner*);
bool marvel_product_mission_float_reset(MarvelProductMissionFloatOwner*);
bool marvel_product_mission_float_write_reset_value(void*,const MarvelNativeMenuControl*,float);
bool marvel_product_mission_float_read_state(void*,const MarvelNativeMenuControl*,MarvelNativeFrontendTextState*);
bool marvel_product_mission_float_selection_zone(MarvelProductMissionFloatOwner*,int32_t[4]);
#endif
