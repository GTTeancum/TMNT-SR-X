#include "marvel_original_camblock_flight.h"
#include <stddef.h>
bool marvel_original_camblock_can_enemy_switch_to_flying(const MarvelOriginalCamBlockFlightOps *o,void *ctx,const MarvelOriginalCamBlock *self,bool *out)
{
    float timer;
    int32_t max,count;
    const MarvelOriginalInFlightSet *set=NULL;
    if(!o||!self||!out||!o->read_allowed_to_fly_timer||!o->read_allowed_to_fly_timer(ctx,self,&timer))return false;
    if(!(timer<=0.0f)){*out=false;return true;}
    if(!o->get_max_in_flight||!o->get_max_in_flight(ctx,self,&max))return false;
    if(max<=0){*out=true;return true;}
    if(!o->get_in_flight_set||!o->get_in_flight_set(ctx,self,&set)||!set||!o->get_count||!o->get_count(ctx,set,&count)||count<0||!o->get_max_in_flight(ctx,self,&max))return false;
    *out=count<max;
    return true;
}

bool marvel_original_camblock_on_enemy_finished_flying(const MarvelOriginalCamBlockFlightLifecycleOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalGameObject2d *obj)
{
    MarvelOriginalWaveMemberGuid id;
    int32_t hash;
    const MarvelOriginalInFlightSet *list=NULL;
    bool contains,removed;
    if(!self)return false;
    if(!obj)return true;
    if(!o||!o->get_object_id||!o->get_object_id(ctx,obj,&id)||!o->get_object_id(ctx,obj,&id)||!o->source_guid_get_hash_code||!o->source_guid_get_hash_code(ctx,id,&hash))return false;
    if(!hash)return true;
    if(!o->get_object_id(ctx,obj,&id)||!o->source_guid_get_hash_code(ctx,id,&hash)||!o->flight.get_in_flight_set||!o->flight.get_in_flight_set(ctx,self,&list)||!list||!o->list_contains||!o->list_contains(ctx,list,hash,&contains))return false;
    if(!contains)return true;
    list=NULL;
    if(!o->flight.get_in_flight_set(ctx,self,&list)||!list||!o->list_remove||!o->list_remove(ctx,list,hash,&removed))return false;
    return true;
}
