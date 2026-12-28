#include "marvel_original_camblock_end.h"
#include <stddef.h>
static bool visit_member(const MarvelOriginalCamBlockEndOps*o,void*ctx,const MarvelOriginalCamBlock*self,const MarvelOriginalScene2d*scene,MarvelOriginalMemberEnumerator*e)
{
 const MarvelOriginalMemberPair*pair=NULL;MarvelOriginalWaveMemberGuid key;
 const MarvelOriginalGameObjectData*data=NULL;const MarvelOriginalMessageSystem*messaging=NULL;const MarvelOriginalGameObject2d*recipient=NULL;
 if(!o->current_member||!o->current_member(ctx,e,&pair)||!pair||!o->get_key||!o->get_key(ctx,pair,&key))return false;
 if(!scene||!o->get_game_object_data_by_id||!o->get_game_object_data_by_id(ctx,scene,key,&data))return false;
 if(!data)return true;
 if(!o->get_message_system||!o->get_message_system(ctx,&messaging)||!o->get_game_object||!o->get_game_object(ctx,data,&recipient))return false;
 return messaging&&o->send_message_to&&o->send_message_to(ctx,messaging,self,recipient,37,NULL,false,false);
}
static bool visit_wave(const MarvelOriginalCamBlockEndOps*o,void*ctx,const MarvelOriginalCamBlock*self,const MarvelOriginalScene2d*scene,MarvelOriginalWaveEnumerator*w)
{
 const MarvelOriginalWaveInfo*wave=NULL;const MarvelOriginalGroupId*id=NULL;const MarvelOriginalGameObjectGroup*group=NULL;
 const MarvelOriginalGroupMembers*members=NULL;MarvelOriginalMemberEnumerator*e=NULL;bool ok=true,more;
 if(!o->current_wave||!o->current_wave(ctx,w,&wave)||!wave||!o->get_group_id||!o->get_group_id(ctx,wave,&id)||!id||
    !o->get_group||!o->get_group(ctx,id,&group)||!group||!o->get_members||!o->get_members(ctx,group,&members)||!members||
    !o->open_members||!o->dispose_members||!o->open_members(ctx,members,&e)||!e)return false;
 for(;;){
  if(!o->move_member||!o->move_member(ctx,e,&more)){ok=false;break;}
  if(!more)break;
  if(!visit_member(o,ctx,self,scene,e)){ok=false;break;}
 }
 if(!o->dispose_members(ctx,e))ok=false;
 return ok;
}
bool marvel_original_camblock_send_end(const MarvelOriginalCamBlockEndOps*o,void*ctx,const MarvelOriginalCamBlock*self)
{
 const MarvelOriginalScene2d*scene=NULL;const MarvelOriginalWaveList*waves=NULL;MarvelOriginalWaveEnumerator*w=NULL;bool ok=true,more;
 if(!o||!self||!o->get_active_scene||!o->get_active_scene(ctx,&scene)||!o->get_waves||!o->get_waves(ctx,self,&waves)||!waves||
    !o->open_waves||!o->dispose_waves||!o->open_waves(ctx,waves,&w)||!w)return false;
 for(;;){
  if(!o->move_wave||!o->move_wave(ctx,w,&more)){ok=false;break;}
  if(!more)break;
  if(!visit_wave(o,ctx,self,scene,w)){ok=false;break;}
 }
 if(!o->dispose_waves(ctx,w))ok=false;
 return ok;
}
