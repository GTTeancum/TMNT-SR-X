#include "player_direction.h"
#include <math.h>

static float discrete_axis(float a)
{
    return (float)ceil((double)fabsf(a))*((float)(a>0.0f)-(float)(a<0.0f));
}

static bool action_vector(MarvelMovementBinding a,float *x,float *y)
{
    if (!a.present) {
        *x=0.0f; *y=0.0f;
        return true;
    }
    if (!a.resolved_valid)
        return false;
    if (!isfinite(a.right) || !isfinite(a.left) || !isfinite(a.up) || !isfinite(a.down))
        return false;
    *x=a.right-a.left;
    *y=a.up-a.down;
    if (!isfinite(*x) || !isfinite(*y))
        return false;
    if (a.digital_action_type) {
        *x=discrete_axis(*x);
        *y=discrete_axis(*y);
    }
    return true;
}

static bool project_movement(MarvelMovementBinding analog,MarvelMovementBinding digital,
                             float *world_dx,float *world_dy)
{
    float ax,ay,dx,dy;
    if (!action_vector(analog,&ax,&ay) || !action_vector(digital,&dx,&dy))
        return false;
    const volatile float x=ax+dx;
    const volatile float y=-(ay+dy);
    if (x==0.0f && y==0.0f) {
        *world_dx=0.0f; *world_dy=0.0f;
        return true;
    }
    const volatile float xx=x*x, yy=y*y;
    const volatile float sum=xx+yy;
    if (!isfinite(sum) || sum<=0.0f)
        return false;
    const float inv=1.0f/(float)sqrt((double)sum);
    *world_dx=x*inv;
    *world_dy=y*inv;
    return true;
}

bool marvel_player_direction(MarvelPlayerDirectionInput a,float *world_dx,float *world_dy)
{
    if (!world_dx || !world_dy || !a.local_normal || a.room_exit || a.nonzero_bot_direction)
        return false;
    if (!a.has_controller || !a.has_scene || a.is_ko || a.cutscene || !a.active_hero ||
        (a.is_main_hud && a.main_hud_paused)) {
        *world_dx=0.0f; *world_dy=0.0f;
        return true;
    }
    return project_movement(a.analog,a.digital,world_dx,world_dy);
}

static bool live_move_operand(const MarvelGameplayMoveOperand *operand,
                              MarvelGameplayController controller,
                              MarvelGameplayMoveVisit visit, MarvelGameplayRefSlot role,
                              MarvelMovementBinding *value)
{
    if (!operand || operand->controller.value!=controller.value ||
        operand->visit.value!=visit.value || operand->role!=role)
        return false;
    if (operand->observation==MARVEL_MOVE_OBSERVED_ZERO) {
        *value=(MarvelMovementBinding){0};
        return true;
    }
    if (operand->observation!=MARVEL_MOVE_OBSERVED_VALUES)
        return false;
    *value=(MarvelMovementBinding){
        .present=true,.resolved_valid=true,.digital_action_type=operand->digital_action_type,
        .right=operand->right,.left=operand->left,.up=operand->up,.down=operand->down
    };
    return true;
}

bool marvel_player_direction_from_live_move(
    MarvelGameplayController actual_controller, MarvelGameplayMoveVisit actual_visit,
    const MarvelGameplayMoveOperand *analog, const MarvelGameplayMoveOperand *digital,
    float *world_dx,float *world_dy)
{
    MarvelMovementBinding ax,dx;
    if (!actual_controller.value || !actual_visit.value ||
        !world_dx || !world_dy || world_dx==world_dy ||
        !live_move_operand(analog,actual_controller,actual_visit,MARVEL_GAMEPLAY_MOVE_ANALOG,&ax) ||
        !live_move_operand(digital,actual_controller,actual_visit,MARVEL_GAMEPLAY_MOVE_DIGITAL,&dx))
        return false;
    return project_movement(ax,dx,world_dx,world_dy);
}
