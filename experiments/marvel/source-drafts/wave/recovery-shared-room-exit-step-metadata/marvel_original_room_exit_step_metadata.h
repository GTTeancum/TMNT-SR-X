#ifndef MARVEL_ORIGINAL_ROOM_EXIT_STEP_METADATA_H
#define MARVEL_ORIGINAL_ROOM_EXIT_STEP_METADATA_H
#include "marvel_original_geometry.h"
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalRoomExitStepField{MARVEL_ORIGINAL_EXIT_STEP_ACTION=0x1a5c,MARVEL_ORIGINAL_EXIT_STEP_X=0x1a5d,MARVEL_ORIGINAL_EXIT_STEP_Y=0x1a5e,MARVEL_ORIGINAL_EXIT_STEP_WIDTH=0x1a5f,MARVEL_ORIGINAL_EXIT_STEP_HEIGHT=0x1a60} MarvelOriginalRoomExitStepField;
typedef struct MarvelOriginalRoomExitStepOps{void*ctx;bool (*owns_step)(void*,MarvelOriginalRepresentativeRef);bool (*read_int)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRoomExitStepField,int32_t*);bool (*read_keep_previous_y)(void*,MarvelOriginalRepresentativeRef,bool*);bool (*write_action)(void*,MarvelOriginalRepresentativeRef,int32_t);bool (*base_object_ctor)(void*,MarvelOriginalRepresentativeRef);const MarvelOriginalGeometryOps*geometry;} MarvelOriginalRoomExitStepOps;
static inline bool marvel_original_room_exit_step_owned(MarvelOriginalRepresentativeRef step,const MarvelOriginalRoomExitStepOps*o){return o&&o->owns_step&&marvel_original_representative_valid(step)&&o->owns_step(o->ctx,step);}
#define MRES_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_room_exit_step_owned(step,o))
static inline MarvelOriginalRepresentativeResult marvel_original_room_exit_step_get_int(MarvelOriginalRepresentativeRef step,const MarvelOriginalRoomExitStepOps*o,MarvelOriginalRoomExitStepField k,int32_t*out){if(!out||!marvel_original_room_exit_step_owned(step,o)||k<MARVEL_ORIGINAL_EXIT_STEP_ACTION||k>MARVEL_ORIGINAL_EXIT_STEP_HEIGHT)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;int32_t x;if(!MRES_CALL(read_int,step,k,&x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;*out=x;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
static inline MarvelOriginalRepresentativeResult marvel_original_room_exit_step_get_keep_y(MarvelOriginalRepresentativeRef step,const MarvelOriginalRoomExitStepOps*o,bool*out){if(!out||!marvel_original_room_exit_step_owned(step,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;bool x;if(!MRES_CALL(read_keep_previous_y,step,&x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;*out=x;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
static inline MarvelOriginalRepresentativeResult marvel_original_room_exit_step_get_zone(MarvelOriginalRepresentativeRef step,const MarvelOriginalRoomExitStepOps*o,MarvelOriginalRectangle*out){
 if(!out||!marvel_original_room_exit_step_owned(step,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 int32_t x,y,w,h;MarvelOriginalRectangle r;
 if(marvel_original_room_exit_step_get_int(step,o,MARVEL_ORIGINAL_EXIT_STEP_X,&x)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||marvel_original_room_exit_step_get_int(step,o,MARVEL_ORIGINAL_EXIT_STEP_Y,&y)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||marvel_original_room_exit_step_get_int(step,o,MARVEL_ORIGINAL_EXIT_STEP_WIDTH,&w)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||marvel_original_room_exit_step_get_int(step,o,MARVEL_ORIGINAL_EXIT_STEP_HEIGHT,&h)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->geometry||!o->geometry->source_rectangle_ctor||!o->geometry->source_rectangle_ctor(o->ctx,x,y,w,h,&r)||!marvel_original_room_exit_step_owned(step,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 *out=r;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_room_exit_step_ctor(MarvelOriginalRepresentativeRef step,const MarvelOriginalRoomExitStepOps*o){if(!marvel_original_room_exit_step_owned(step,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;return MRES_CALL(write_action,step,1)&&MRES_CALL(base_object_ctor,step)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
#undef MRES_CALL
#endif
