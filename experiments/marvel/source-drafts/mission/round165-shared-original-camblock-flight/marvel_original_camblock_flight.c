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
