#ifndef MARVEL_NATIVE_FONT_FRAME_PIN_H
#define MARVEL_NATIVE_FONT_FRAME_PIN_H
#include "marvel_native_font_manager.h"
/* Metadata-only exact source planning. Caller supplies source layout's actual
 * drawn codepoints/layers, not guessed text, and scratch for unique native
 * tile ordinals. This never loads a texture or claims a rendered frame. */
enum {
 MARVEL_FONT_PLAN_MAIN=1u<<MARVEL_FONT_MAIN,
 MARVEL_FONT_PLAN_OUTLINE=1u<<MARVEL_FONT_OUTLINE,
 MARVEL_FONT_PLAN_GRADIENT=1u<<MARVEL_FONT_GRADIENT
};
typedef struct MarvelNativeFontPinPlan {
 const MarvelNativePagedFont *font;
 uint8_t *seen;
 size_t scratch_bytes,tile_count,selected,logical_bytes,glyph_visits;
 uint64_t generation,resource,lease,clock;
 bool live,failed;
} MarvelNativeFontPinPlan;
typedef struct MarvelNativeFontPinRequirement {
 size_t tile_count,logical_bytes,already_resident_tiles,already_resident_bytes,
        missing_tiles,missing_bytes,glyph_visits,cache_budget;
 bool fits_logical_budget;
} MarvelNativeFontPinRequirement;
size_t marvel_native_font_pin_plan_scratch(const MarvelNativePagedFont *);
bool marvel_native_font_pin_plan_begin(MarvelNativeFontPinPlan *,const MarvelNativePagedFont *,uint8_t *scratch,size_t);
bool marvel_native_font_pin_plan_glyph(MarvelNativeFontPinPlan *,int32_t actual_source_draw_codepoint,unsigned actual_layer_mask);
bool marvel_native_font_pin_plan_result(const MarvelNativeFontPinPlan *,MarvelNativeFontPinRequirement *);
/* Independent actual residency sample after genuine GPU draw, before font
 * frame_end clears real per-tile pins. Verify native backing, not simulated
 * draw visits. Logical slice bytes are not physical Xbox RAM. */
typedef struct MarvelNativeFontFramePinSnapshot {
 size_t fonts,resident_tiles,resident_bytes,pinned_tiles,pinned_bytes,cache_budget;
 uint64_t generation;
 bool frame_open;
} MarvelNativeFontFramePinSnapshot;
bool marvel_native_font_frame_pin_snapshot(const MarvelNativePagedFont *,MarvelNativeFontFramePinSnapshot *);
bool marvel_native_font_manager_frame_pin_snapshot(const MarvelNativeFontManager *,MarvelNativeFontFramePinSnapshot *);
#endif
