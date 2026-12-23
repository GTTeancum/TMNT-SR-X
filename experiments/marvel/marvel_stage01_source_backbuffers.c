#include "marvel_stage01_source_backbuffers.h"
#include <math.h>
#include <string.h>
static bool hold(MarvelSourceBackBuffers *b,const MarvelSourceBackBufferOps *o,
    MarvelSourceBufferAction a,size_t i,float *timer,bool *forced,float dt,float duration)
{
 bool yes;
 if(!o->action(o->ctx,a,true,&yes))return false;
 if(yes){b->buffers[i]=duration;*timer+=dt;*forced=false;}
 else {
  if(!o->action(o->ctx,a,false,&yes))return false;
  if(yes&&!*forced)*timer+=dt;
  else if(*timer>0)*timer=0;
 }
 if(!o->action(o->ctx,a,false,&yes))return false;
 if(!yes)*forced=false;
 return true;
}
bool marvel_source_backbuffer_active(MarvelSourceBackBuffers *b,size_t i,bool clear,bool *out)
{
 if(!b||!b->buffers||i>=b->count||!out)return false;
 *out=b->buffers[i]>0;
 if(*out&&clear)b->buffers[i]=0;
 return true;
}
bool marvel_source_backbuffers_update(MarvelSourceBackBuffers *b,const MarvelStage01FirstLiveSettings *s,
    const MarvelSourceBackBufferOps *o,float dt)
{
 MarvelSourceBackBufferOperands p;float duration,special,rise,pause;bool yes;
 if(!b||!b->buffers||b->count<8||!o||!o->operands||!o->action||!isfinite(dt)||dt<0||
    !o->operands(o->ctx,&p))return false;
 if(p.cutscene_locked){memset(b->buffers,0,b->count*sizeof(float));return true;}
 if(!isfinite(p.freeze_frame_duration))return false;
 if(p.freeze_frame_duration<=0)for(size_t i=0;i<b->count;i++)b->buffers[i]-=dt;
 if(!p.controller_present)return true;
 if(!marvel_stage01_first_live_settings_read(s,"InputBackBufferDuration",&duration)||
    !marvel_stage01_first_live_settings_read(s,"SpecialReleaseBufferDuration",&special)||
    !marvel_stage01_first_live_settings_read(s,"AttackRisingInputBufferDuration",&rise)||
    !marvel_stage01_first_live_settings_read(s,"InputMenuPauseBackBufferDuration",&pause))return false;
 if(!hold(b,o,MARVEL_SOURCE_BUFFER_ATTACK,0,&b->attack_hold,&b->attack_force_release,dt,duration)||
    !hold(b,o,MARVEL_SOURCE_BUFFER_POWER,1,&b->power_hold,&b->power_force_release,dt,duration))return false;
 if(p.authority){
  b->special_was_held=b->special_held;
  if(!o->action(o->ctx,MARVEL_SOURCE_BUFFER_SPECIAL,false,&b->special_held))return false;
  if(p.in_special)b->special_held=false;
  if(!b->special_held&&b->special_was_held&&!b->special_released)b->buffers[2]=special;
 }
 if(!o->action(o->ctx,MARVEL_SOURCE_BUFFER_JUMP,true,&yes))return false;
 if(yes){b->buffers[3]=duration;if(p.on_ground&&!p.jumping&&!p.frozen&&p.authority)b->buffers[7]=rise;}
 if(!o->action(o->ctx,MARVEL_SOURCE_BUFFER_DEFENSE,true,&yes))return false;
 if(yes)b->buffers[4]=duration;
 if(!o->action(o->ctx,MARVEL_SOURCE_BUFFER_SWAP,true,&yes))return false;
 if(!yes&&b->buffers[5]>0&&!o->action(o->ctx,MARVEL_SOURCE_BUFFER_SWAP,false,&yes))return false;
 if(yes)b->buffers[5]=duration;
 if(!o->action(o->ctx,MARVEL_SOURCE_BUFFER_MENU_PAUSE,true,&yes))return false;
 if(yes)b->buffers[6]=pause;
 return true;
}
