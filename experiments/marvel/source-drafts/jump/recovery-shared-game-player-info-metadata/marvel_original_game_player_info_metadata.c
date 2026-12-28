#include "marvel_original_game_player_info_metadata.h"
static bool own(const MOOriginalGamePlayerInfoMetadataOps*o,const MOGamePlayerInfoMetadataCall*c,unsigned method)
{return o&&c&&c->info&&c->source_visit&&o->owns_body&&o->owns_body(o->ctx,c,method);}
static bool read_int(const MOOriginalGamePlayerInfoMetadataOps*o,const MOGamePlayerInfoMetadataCall*c,unsigned m,MOGamePlayerInfoIntField field,int32_t*out)
{
 int32_t v;
 if(!out||!own(o,c,m)||!o->read_int_field||!o->read_int_field(o->ctx,c,field,&v))return false;
 *out=v;return true;
}
bool mo_original_game_player_info_get_current_hero_index(const MOOriginalGamePlayerInfoMetadataOps*o,const MOGamePlayerInfoMetadataCall*c,int32_t*out)
{return read_int(o,c,560,MO_GAME_PLAYER_CURRENT_HERO_INDEX,out);}
bool mo_original_game_player_info_get_hero_limit(const MOOriginalGamePlayerInfoMetadataOps*o,const MOGamePlayerInfoMetadataCall*c,int32_t*out)
{return read_int(o,c,564,MO_GAME_PLAYER_HERO_LIMIT,out);}
bool mo_original_game_player_info_get_just_swapped(const MOOriginalGamePlayerInfoMetadataOps*o,const MOGamePlayerInfoMetadataCall*c,bool*out)
{
 bool v;if(!out||!own(o,c,562)||!o->read_just_swapped_field||!o->read_just_swapped_field(o->ctx,c,&v))return false;
 *out=v;return true;
}
static bool player_child(const MOOriginalPlayerCurrentHeroReadOps*o,const MOPlayerLifecyclePropertyCall*p,unsigned il,unsigned method,MOPlayerLifecyclePropertyCall*c)
{
 *c=(MOPlayerLifecyclePropertyCall){0};
 return o->claim_player_child&&o->claim_player_child(o->player->ctx,p,il,method,c)&&c->actor==p->actor&&c->source_visit&&c->source_visit!=p->source_visit;
}
bool mo_original_player_get_is_current_hero(const MOOriginalPlayerCurrentHeroReadOps*o,const MOPlayerLifecyclePropertyCall*p,bool*out)
{
 if(!o||!o->player||!p||!p->actor||!p->source_visit||!out||!o->player->owns_body||!o->player->owns_body(o->player->ctx,p,9533))return false;
 MOPlayerLifecyclePropertyCall c;MOJumpPlayerInfo*info=0;
 if(!player_child(o,p,0x0001,9471,&c)||!mo_original_player_get_player_info(o->player,&c,&info))return false;
 uint64_t first_visit=c.source_visit,info_visit=0;
 int32_t value_or_default=0;bool has_value=info!=0;
 if(has_value){
  MOGamePlayerInfoMetadataCall g={0};
  if(!o->claim_game_info_child||!o->claim_game_info_child(o->player->ctx,p,info,0x0015,560,&g)||g.info!=info||!g.source_visit||g.source_visit==p->source_visit||g.source_visit==first_visit||
   !mo_original_game_player_info_get_current_hero_index(o->game,&g,&value_or_default))return false;
  info_visit=g.source_visit;
 }
 uint8_t player_index;
 if(!player_child(o,p,0x0023,9442,&c)||c.source_visit==first_visit||c.source_visit==info_visit||!mo_original_player_get_player_index(o->player,&c,&player_index))return false;
 *out=(value_or_default==(int32_t)player_index)&&has_value;return true;
}
