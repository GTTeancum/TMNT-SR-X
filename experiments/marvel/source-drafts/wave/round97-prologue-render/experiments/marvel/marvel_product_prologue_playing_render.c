#include "marvel_product_prologue_playing_render.h"
#include <math.h>
#include <limits.h>
static bool finite3(const float p[3]){return isfinite(p[0])&&isfinite(p[1])&&isfinite(p[2]);}
static bool valid(const MarvelProloguePlayingRenderBinding*b,const MarvelProloguePlayingRenderOps*p){
 return b&&p&&b->registry&&b->info&&b->context&&b->player&&b->cutscene&&b->renderer&&b->target&&
 b->context_id&&b->ticket&&b->generation&&b->outer&&p->owns_playing_render&&p->read_current_cutscene&&
 p->read_current_context_is_cutscene&&p->read_game_resolution&&p->read_background_color&&p->draw_source_box&&
 p->read_rendered_as_overlay&&p->read_player_position&&p->read_player_priority&&p->read_render_offset&&
 p->read_player_scene&&p->read_preview_environment&&p->read_cast_count&&p->read_cast&&p->owns_animation_cast&&
 p->read_cast_visible&&p->read_cast_animator&&p->owns_actual_animator&&p->read_cast_position&&p->read_cast_offset&&
 p->set_animator_position&&p->render_animator&&p->read_cast_flash&&p->read_action_count&&p->read_action&&
 p->read_action_started&&p->render_started_action&&p->owns_playing_render(p->ctx,b);
}
static bool no_environment(const MarvelProloguePlayingRenderOps*p){
 const void *scene=NULL,*preview=NULL;
 /* Original #18814 optional preview/environment, actual no-scene
  * branch. Refuse actual nonnull unsupported environment. */
 return p->read_player_scene(p->ctx,&scene)&&!scene&&p->read_preview_environment(p->ctx,&preview)&&!preview;
}
static bool render_cast(const MarvelProloguePlayingRenderBinding*b,const MarvelProloguePlayingRenderOps*p,
 size_t i,const void*c,const float requested[3],float priority){
 bool visible=false,flash=false;const void*a=NULL;float pos[3],offset[3],point[3];
 if(!p->owns_animation_cast(p->ctx,i,c)||!p->read_cast_visible(p->ctx,c,&visible))return false;
 if(!visible)return true; /* actual inherited IsVisible false */
 if(!p->read_cast_animator(p->ctx,c,&a))return false;
 if(!a)return true; /* actual original null Animator branch */
 if(!p->owns_actual_animator(p->ctx,c,a,b)||!p->read_cast_position(p->ctx,c,pos)||!finite3(pos)||
    !p->read_cast_offset(p->ctx,c,offset)||!finite3(offset))return false;
 /* Original Vector3 additions in IL0x2e then 0x39; preserve float
  * grouping, no source camera or source pose writes. */
 for(unsigned j=0;j<3;j++)point[j]=(pos[j]+requested[j])+offset[j];
 if(!finite3(point)||!p->set_animator_position(p->ctx,a,point))return false;
 bool ok=p->owns_playing_render(p->ctx,b)&&p->render_animator(p->ctx,a,priority,b)&&
   p->read_cast_flash(p->ctx,c,&flash)&&!flash;
 /* Initial authored four casts are flash=false; any actual reached flash
  * branch remains unsupported rather than silently omitting its draw.
  * Restore original cast position even on failed native leaf, and fail
  * whole frame; source success requires exact original restore. */
 return p->set_animator_position(p->ctx,a,pos)&&ok;
}
bool marvel_prologue_playing_render(const MarvelProloguePlayingRenderBinding*b,const MarvelProloguePlayingRenderOps*p){
 const void*scene=NULL;bool current=false,overlay=false;float resolution[2],pos[3],offset[2],priority;uint8_t color[4];size_t count=0;
 if(!valid(b,p)||!p->read_current_cutscene(p->ctx,&scene)||scene!=b->cutscene||
    !p->read_current_context_is_cutscene(p->ctx,&current)||!current||
    !p->read_game_resolution(p->ctx,resolution)||!isfinite(resolution[0])||!isfinite(resolution[1])||
    resolution[0]<1.f||resolution[1]<1.f||(double)resolution[0]>INT_MAX||(double)resolution[1]>INT_MAX||
    !p->read_background_color(p->ctx,color)||!p->draw_source_box(p->ctx,b,(int)resolution[0],(int)resolution[1],color,0.f)||
    !p->read_rendered_as_overlay(p->ctx,&overlay))return false;
 /* StatePlaying.Render actual original DrawBox before overlay predicate.
  * Distinct actual standalone Intro expects !overlay; don't promote
  * overlay path as a completed Cutscene draw. */
 if(overlay)return false;
 if(!p->read_player_position(p->ctx,pos)||!finite3(pos)||!p->read_player_priority(p->ctx,&priority)||!isfinite(priority)||
    !p->read_render_offset(p->ctx,offset)||!isfinite(offset[0])||!isfinite(offset[1]))return false;
 pos[0]+=offset[0];pos[1]+=offset[1];pos[2]+=0.f; /* actual Vector2.ToVector3 z=0 */
 if(!finite3(pos)||!no_environment(p)||!p->read_cast_count(p->ctx,&count)||count!=4)return false;
 const void*casts[4]={0};
 for(size_t i=0;i<4;i++){
   if(!p->read_cast(p->ctx,i,&casts[i])||!casts[i]||!p->owns_playing_render(p->ctx,b))return false;
   for(size_t j=0;j<i;j++)if(casts[j]==casts[i])return false;
   if(!render_cast(b,p,i,casts[i],pos,priority))return false;
 }
 if(!p->read_action_count(p->ctx,&count)||count!=14)return false;
 const void *actions[14]={0};bool started=false;
 for(size_t i=0;i<14;i++){
   if(!p->read_action(p->ctx,i,&actions[i])||!actions[i]||!p->owns_playing_render(p->ctx,b))return false;
   for(size_t j=0;j<i;j++)if(actions[j]==actions[i])return false;
   if(!p->read_action_started(p->ctx,actions[i],&started)||
      (started&&!p->render_started_action(p->ctx,i,actions[i],pos,priority,b)))return false;
 }
 return no_environment(p)&&p->owns_playing_render(p->ctx,b);
}
