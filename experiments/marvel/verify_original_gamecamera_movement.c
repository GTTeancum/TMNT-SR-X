#include "marvel_original_gamecamera_movement.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static MarvelOriginalGameCameraMotion initial(void)
{
    return(MarvelOriginalGameCameraMotion){.width=480,.height=270,.zoom=1,.min_speed=100,.max_speed=280,.accel=400,
      .follow_max=60,.follow_accel=400,.position={100,200,7},.destination={250,150,99}};
}
static bool closef(float a,float b){return fabsf(a-b)<.0001f;}
int main(void)
{
    MarvelOriginalCameraVec3 p;bool dirty;
    MarvelOriginalGameCameraMotion s=initial();s.speed=(MarvelOriginalCameraVec3){-5,5,3};
    assert(marvel_original_gamecamera_apply_movement(&s,.1f,&p));
    assert(closef(p.x,114)&&closef(p.y,186)&&p.z==7&&closef(s.speed.x,140)&&closef(s.speed.y,-140)&&s.horizontal_direction==-1);
    assert(s.previous.x==100&&s.previous.y==200&&s.speed.z==3&&s.previous.z==7);
    /* Final original horizontal backing is final axis sign, even 0. */
    s=initial();s.destination.y=s.position.y;
    assert(marvel_original_gamecamera_apply_movement(&s,.1f,&p)&&s.horizontal_direction==0);
    s=initial();s.horizontal_direction=-1;s.force_reset=true;s.speed.x=12;s.speed.y=-8;
    assert(marvel_original_gamecamera_apply_movement(&s,.1f,&p)&&p.x==250&&p.y==150&&s.speed.x==12&&s.speed.y==-8&&s.horizontal_direction==-1&&s.force_reset);
    s=initial();s.follow_destination[0]=-10;s.follow_accel=0;
    assert(marvel_original_gamecamera_apply_movement(&s,.1f,&p)&&s.follow_speed[0]==60&&s.follow_current[0]==6);
    s=initial();s.follow_speed[0]=1;s.follow_speed[1]=-1;
    assert(marvel_original_gamecamera_apply_movement(&s,.1f,&p)&&closef(s.follow_speed[0],-39)&&closef(s.follow_speed[1],39)&&s.follow_timer==0);
    s=initial();s.locked_zone=(MarvelOriginalCameraRect){50,10,200,100};s.force_reset=true;
    assert(marvel_original_gamecamera_apply_movement(&s,0,&p)&&p.x==-90&&p.y==-75);
    MarvelOriginalGameCameraBoundaries b={.has_playfield=true,.editor_lock_camera=true,.field_width=1000,.field_height=600,.offset_x=10,.offset_y=20};
    assert(marvel_original_gamecamera_position_value(&s,&b,p,&p,&dirty)&&p.x==0&&p.y==0&&p.z==0&&dirty);
    s=initial();b.camera_block=true;b.block_world_zone=(MarvelOriginalCameraRect){100,150,550,380};
    assert(marvel_original_gamecamera_position_value(&s,&b,(MarvelOriginalCameraVec3){70,350,0},&p,&dirty)&&p.x==100&&p.y==200);
    s.force_reset=true;
    assert(marvel_original_gamecamera_position_value(&s,&b,(MarvelOriginalCameraVec3){70,350,0},&p,&dirty)&&p.x==70&&p.y==350);
    s=initial();b.movement_taken_over=true;
    assert(marvel_original_gamecamera_position_value(&s,&b,(MarvelOriginalCameraVec3){600,600,99},&p,&dirty)&&p.x==540&&p.y==370&&p.z==0);
    s=initial();b.editor_lock_camera=false;b.camera_block=false;
    assert(marvel_original_gamecamera_position_value(&s,&b,s.position,&p,&dirty)&&!dirty);
    s=initial();s.zoom=NAN;assert(!marvel_original_gamecamera_apply_movement(&s,0,&p));
    puts("PASS exact release source camera axis/follow/ForceReset/lock/boundary value fixtures; no Stage actor or gameplay run.");
    return 0;
}
