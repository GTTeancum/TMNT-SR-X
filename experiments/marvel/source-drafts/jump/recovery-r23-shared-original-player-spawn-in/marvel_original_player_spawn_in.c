#include "marvel_original_player_spawn_in.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_player_spawn_in(const MOOriginalPlayerSpawnInOps*p,MOJumpActor*a,const MOSpawnInOccurrence*q,MOEnginePlayerInfo*player_info,bool spawn_at_start,bool forced){
 if(!p||!p->wait||!p->wait->select||!a||!q)return false;
 const MOOriginalPlayerStartStateOps*s=p->wait->select;const MOOriginalJumpOps*o=s->shared;
 if(!o||!s->fsm||s->fsm->shared!=o)return false;
 void*ctx=o->ctx;
 GET(p,owns_spawn_in,a,q,player_info,spawn_at_start,forced);
 MOStartScene*scene;MOSpawnPlayfield*field;MOJumpVec2 pos2;MOSpawnHeightmapInfo*heightmap;
 GET(p->wait,active_scene,&scene);if(!scene)return false;
 GET(p,playfield,scene,&field);
 GET(p,position2d,a,&pos2);if(!field)return false;GET(p,height_at_pos,field,pos2,&heightmap);
 bool dropping=!forced;
 if(spawn_at_start){MOJumpVec3 pos;int16_t height;
  GET(o,position,a,&pos);if(!heightmap)return false;GET(p,height,heightmap,&height);
  if(!(pos.z>(float)height))dropping=false;
 }
 GET(p,write_spawn_dropping_in,a,dropping);
 MOJumpPlayerInfo*i;GET(p,cast_game_player_info,player_info,&i);
 if(i)GET(p,set_player_info_virtual,a,i);
 MOJumpCharacterInfo*ci;GET(o,current_character_info,a,&ci);
 if(ci){GET(p,read_spawn_dropping_in,a,&dropping);if(dropping){
  MOJumpHeroInfo*current,*hero;
  if(!i)return false;
  GET(p,player_info_current_hero,i,&current);GET(p,hero_info_field,a,&hero);
  if(current==hero&&!forced){MOSpawnAudioManager*audio;MOSpawnSoundID*sound;
   GET(p,audio_manager_singleton,&audio);
   GET(o,current_character_info,a,&ci);if(!ci)return false;
   GET(p,spawn_sound,ci,&sound);if(!audio)return false;
   GET(p,play_sound_virtual,audio,sound,-1);
  }
 }}
 const MOStartStateOccurrence*child;GET(p,claim_select_start_state,a,q,&child);if(!child)return false;
 return marvel_original_player_select_start_state(s,a,child,false);
}
#undef GET
