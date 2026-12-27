#ifndef MARVEL_PRODUCT_PROLOGUE_PLAYING_RENDER_H
#define MARVEL_PRODUCT_PROLOGUE_PLAYING_RENDER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {
 const void *registry,*info,*context,*player,*cutscene,*renderer,*target;
 uint64_t context_id,ticket,generation,outer;
} MarvelProloguePlayingRenderBinding;
typedef struct {
 void *ctx;
 /* Actual source #19792 StatePlaying.Render invocation and actual same
  * registered Prologue context, current live native renderer/target.
  * Owns exact original typed Intro path and actual four/14 program. */
 bool(*owns_playing_render)(void*,const MarvelProloguePlayingRenderBinding*);
 bool(*read_current_cutscene)(void*,const void**);
 bool(*read_current_context_is_cutscene)(void*,bool*);
 bool(*read_game_resolution)(void*,float[2]);
 bool(*read_background_color)(void*,uint8_t[4]);
 bool(*draw_source_box)(void*,const MarvelProloguePlayingRenderBinding*,int,int,const uint8_t[4],float);
 bool(*read_rendered_as_overlay)(void*,bool*);
 bool(*read_player_position)(void*,float[3]);
 bool(*read_player_priority)(void*,float*);
 bool(*read_render_offset)(void*,float[2]);
 /* Original Cutscene.Render itself reads CutscenePlayer.Scene, not
  * guessed global camera. This source scope requires actual no Scene
  * and actual PreviewEnvironment null both original occurrences. */
 bool(*read_player_scene)(void*,const void**);
 bool(*read_preview_environment)(void*,const void**);
 bool(*read_cast_count)(void*,size_t*);
 bool(*read_cast)(void*,size_t,const void**);
 bool(*owns_animation_cast)(void*,size_t,const void*);
 bool(*read_cast_visible)(void*,const void*,bool*);
 bool(*read_cast_animator)(void*,const void*,const void**);
 bool(*owns_actual_animator)(void*,const void*,const void*,const MarvelProloguePlayingRenderBinding*);
 bool(*read_cast_position)(void*,const void*,float[3]);
 bool(*read_cast_offset)(void*,const void*,float[3]);
 bool(*set_animator_position)(void*,const void*,const float[3]);
 bool(*render_animator)(void*,const void*,float,const MarvelProloguePlayingRenderBinding*);
 bool(*read_cast_flash)(void*,const void*,bool*);
 bool(*read_action_count)(void*,size_t*);
 bool(*read_action)(void*,size_t,const void**);
 bool(*read_action_started)(void*,const void*,bool*);
 /* Real original action.Render virtual, including literal inherited
  * return where independently proved. No fabricated generic draw. */
 bool(*render_started_action)(void*,size_t,const void*,const float[3],float,const MarvelProloguePlayingRenderBinding*);
} MarvelProloguePlayingRenderOps;
/* Source scope only, not CutscenePlayer.Render/FadeFX or MenuContext.Render.
 * Caller must retain original order around this FSM virtual visit. */
bool marvel_prologue_playing_render(const MarvelProloguePlayingRenderBinding*,const MarvelProloguePlayingRenderOps*);
#endif
