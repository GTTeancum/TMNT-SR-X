#ifndef MARVEL_ORIGINAL_TEXT_CONTROL_METADATA_H
#define MARVEL_ORIGINAL_TEXT_CONTROL_METADATA_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_geometry.h"
#include "marvel_original_scene_get_player.h"
typedef struct MarvelFloatStringMetadataOps {
 void *ctx;
 bool (*owns_method)(void *,MarvelOriginalRepresentativeRef,unsigned);
 bool (*value_field)(void *,MarvelOriginalRepresentativeRef,float *);
 bool (*string_field)(void *,MarvelOriginalRepresentativeRef,bool,MarvelOriginalRepresentativeRef *);
} MarvelFloatStringMetadataOps;
bool marvel_original_float_string_get_value(const MarvelFloatStringMetadataOps *,MarvelOriginalRepresentativeRef,float *);
bool marvel_original_float_string_get_string(const MarvelFloatStringMetadataOps *,MarvelOriginalRepresentativeRef,unsigned,MarvelOriginalRepresentativeRef *);
typedef struct MarvelTextControlMetadataOps {
 const MarvelFloatStringMetadataOps *float_string;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalRepresentativeRef *);
 bool (*int_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t *);
 bool (*float_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,float *);
 bool (*vec2_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector2 *);
 bool (*bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
 bool (*float_string_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef *);
 bool (*float_string_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef,unsigned,MarvelOriginalRepresentativeRef *);
 bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalRepresentativeRef);
 bool (*store_int)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t);
 bool (*store_float)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,float);
 bool (*store_vec2)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector2);
} MarvelTextControlMetadataOps;
bool marvel_original_text_control_get_ref(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalRepresentativeRef *);
bool marvel_original_text_control_get_int(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t *);
bool marvel_original_text_control_get_float(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,float *);
bool marvel_original_text_control_get_vec2(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector2 *);
bool marvel_original_text_control_get_keep_safe_frame(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_text_set_override_string(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef);
bool marvel_original_menu_text_set_int(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t);
bool marvel_original_menu_text_set_scale(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,float);
bool marvel_original_menu_text_set_shadow_offset(const MarvelTextControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2);
#endif
