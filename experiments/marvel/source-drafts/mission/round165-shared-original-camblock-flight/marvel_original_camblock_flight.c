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

static bool flight_lookup(const MarvelOriginalCamBlockFlightLifecycleOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalGameObject2d *obj,int32_t *hash,bool *ready,bool *contains)
{
    MarvelOriginalWaveMemberGuid id;
    const MarvelOriginalInFlightSet *list=NULL;
    *ready=false;
    if(!self)return false;
    if(!obj)return true;
    if(!o||!o->get_object_id||!o->get_object_id(ctx,obj,&id)||!o->get_object_id(ctx,obj,&id)||!o->source_guid_get_hash_code||!o->source_guid_get_hash_code(ctx,id,hash))return false;
    if(!*hash)return true;
    if(!o->get_object_id(ctx,obj,&id)||!o->source_guid_get_hash_code(ctx,id,hash)||!o->flight.get_in_flight_set||!o->flight.get_in_flight_set(ctx,self,&list)||!list||!o->list_contains||!o->list_contains(ctx,list,*hash,contains))return false;
    *ready=true;
    return true;
}
bool marvel_original_camblock_on_enemy_finished_flying(const MarvelOriginalCamBlockFlightLifecycleOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalGameObject2d *obj)
{
    int32_t hash;
    const MarvelOriginalInFlightSet *list=NULL;
    bool ready,contains,removed;
    if(!flight_lookup(o,ctx,self,obj,&hash,&ready,&contains))return false;
    if(!ready||!contains)return true;
    if(!o->flight.get_in_flight_set(ctx,self,&list)||!list||!o->list_remove||!o->list_remove(ctx,list,hash,&removed))return false;
    return true;
}
bool marvel_original_camblock_on_enemy_started_flying(const MarvelOriginalCamBlockFlightStartOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalGameObject2d *obj)
{
    int32_t hash;
    bool ready,contains;
    const MarvelOriginalInFlightSet *list=NULL;
    float max,min,timer;
    const MarvelOriginalSourceRandom *random=NULL;
    double sample;
    if(!flight_lookup(o?&o->lifecycle:NULL,ctx,self,obj,&hash,&ready,&contains))return false;
    if(!ready||contains)return true;
    if(!o->lifecycle.flight.get_in_flight_set(ctx,self,&list)||!list||!o->list_add||!o->list_add(ctx,list,hash))return false;
    if(!o->get_max_flight_delay||!o->get_max_flight_delay(ctx,self,&max)||!o->get_min_flight_delay||!o->get_min_flight_delay(ctx,self,&min))return false;
    if(max>min){
        if(!o->new_source_random||!o->new_source_random(ctx,&random)||!random||!o->source_random_next_double||!o->source_random_next_double(ctx,random,&sample)||!o->get_max_flight_delay(ctx,self,&max)||!o->get_min_flight_delay(ctx,self,&min)||!o->source_delay_scale||!o->source_delay_scale(ctx,sample,max,min,&timer))return false;
    }else{
        if(!o->get_max_flight_delay(ctx,self,&timer))return false;
    }
    return o->write_allowed_to_fly_timer&&o->write_allowed_to_fly_timer(ctx,self,timer);
}

bool marvel_original_camblock_tick(const MarvelOriginalCamBlockTickOps *o,void *ctx,MarvelOriginalCamBlock *self,float elapsed)
{
    float timer,result;
    MarvelOriginalSourceFSM *fsm=NULL;
    if(!o||!self||!o->base_game_object_tick||!o->base_game_object_tick(ctx,self,elapsed)||!o->flight.read_allowed_to_fly_timer||!o->flight.read_allowed_to_fly_timer(ctx,self,&timer))return false;
    /* IL ble.un skips decrement for <=0 or unordered; no clamping. */
    if(timer>0.0f){
        if(!o->flight.read_allowed_to_fly_timer(ctx,self,&timer)||!o->source_subtract_single_store||!o->source_subtract_single_store(ctx,timer,elapsed,&result)||!o->write_allowed_to_fly_timer||!o->write_allowed_to_fly_timer(ctx,self,result))return false;
    }
    return o->get_fsm&&o->get_fsm(ctx,self,&fsm)&&fsm&&o->fsm_tick&&o->fsm_tick(ctx,fsm,elapsed);
}
