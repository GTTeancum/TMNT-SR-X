#ifndef MARVEL_ORIGINAL_PLAYER_SHOULD_JUMP_H
#define MARVEL_ORIGINAL_PLAYER_SHOULD_JUMP_H
#include <stdbool.h>
#include <stdint.h>
/* All callbacks return availability, not original predicate value. Actual
 * current source object identity and reached occurrence required. */
typedef enum {MOSJ_UNAVAILABLE=-1,MOSJ_FALSE=0,MOSJ_TRUE=1} MOSJResult;
typedef bool (*MOSJBool)(void*,const void*,bool*);
typedef bool (*MOSJInt)(void*,const void*,int32_t*);
typedef bool (*MOSJRef)(void*,const void*,const void**);
typedef struct {
 bool (*owns_occurrence)(void*,const void*,const void*);
 MOSJBool has_control_virtual,is_flying,is_doing_room_exit;
 bool (*room_exit_start_timer)(void*,const void*,float*);
 MOSJInt room_exit_step;
 MOSJRef current_room_exit,room_exit_steps;
 MOSJInt room_exit_count;
 bool (*room_exit_item)(void*,const void*,int32_t,const void**);
 MOSJInt room_exit_action;
 MOSJBool has_authority,is_ko;
 bool (*is_back_buffer_active)(void*,const void*,int32_t,bool,bool*);
} MOSJOps;
MOSJResult marvel_original_player_should_jump(const MOSJOps*,void*,const void*,const void*);
#endif
