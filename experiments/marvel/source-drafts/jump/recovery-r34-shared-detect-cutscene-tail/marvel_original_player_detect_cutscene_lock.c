#include "marvel_original_player_detect_cutscene_lock.h"
#define CALL(name,...) (o->name&&o->name(o->ctx,__VA_ARGS__))
bool marvel_original_player_detect_cutscene_lock(const MOOriginalPlayerDetectCutsceneOps*o,MOJumpActor*a,const MOPlayerDetectCutsceneOccurrence*p)
{
 if(!o||!a||!p||!o->cache||!CALL(owns_detect,a,p))return false;
 MarvelOriginalRepresentativeRef scene={0},handle={0},list={0};MarvelOriginalSceneCacheRef cr={0};
 if(!CALL(active_scene,&scene)||!marvel_original_representative_valid(scene)||
  !CALL(claim_type_cache,a,p,scene,0x2b000072u,&cr,&handle)||cr.scene.object!=scene.object||cr.scene.lifetime!=scene.lifetime||
  marvel_original_scene_get_objects_of_type(&cr,o->cache,handle,&list)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_representative_valid(list)||!o->dispose)return false;
 MOPlayerCutsceneEnumerator*e=0;if(!CALL(get_enumerator,list,&e)||!e)return false;
 bool found=false,complete=false;
 for(;;){
  bool more;if(!CALL(move_next,e,&more))break;
  if(!more){complete=true;break;}
  MarvelOriginalRepresentativeRef item={0},obj={0};MOJumpCutscene*c=0;bool yes;
  if(!CALL(get_current,e,&item)||!marvel_original_representative_nullable(item)||!CALL(cast_cutscene_controller,item,&c)||!c||
   !CALL(get_game_object,c,&obj)||!marvel_original_representative_valid(obj)||!CALL(game_object_active,obj,&yes))break;
  if(!yes)continue;
  if(!CALL(is_playing,c,&yes))break;
  if(!yes)continue;
  if(!CALL(can_send_cutscene_lock,c,&yes))break;
  if(!yes)continue;
  if(!CALL(write_current_cutscene,a,c))break;
  found=true;complete=true;break;
 }
 if(!o->dispose(o->ctx,e)||!complete)return false;
 return found||CALL(write_current_cutscene,a,0);
}
#undef CALL
