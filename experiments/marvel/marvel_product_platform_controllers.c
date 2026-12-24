#include "marvel_product_platform_controllers.h"
static const char*const alias[8]={"playermoveanalogup","playermoveanalogdown","playermoveanalogleft","playermoveanalogright","playermovedigitalup","playermovedigitaldown","playermovedigitalleft","playermovedigitalright"};
static const char*const target="playermoveanalog";
static bool fail(MarvelProductPlatformController*c){if(c)c->failed=true;return false;}
static bool live(const MarvelProductPlatformController*c){return c&&c->prepared&&!c->failed&&c->ops&&c->paris&&c->ops->owns_source_paris(c->ops->ctx,c->paris);}
bool marvel_product_platform_controller_prepare(MarvelProductPlatformController*c,const MarvelProductPlatformControllerOps*o,uint64_t paris){
 if(!c||c->prepared||c->failed||!paris||!o||!o->owns_source_paris||!o->owns_reached_call||!o->read_input_manager_ready||
    !o->read_plugged_controller||!o->read_local_player_count||!o->add_original_player||!o->owns_added_player||
    !o->add_source_action_modifier||!o->owns_source_action_modifier||!o->owns_source_paris(o->ctx,paris))return false;
 *c=(MarvelProductPlatformController){.ops=o,.paris=paris,.input_retry=80,.initial_type=-1,.prepared=true};return true;
}
bool marvel_product_platform_controller_visit(MarvelProductPlatformController*c,MarvelPlatformControllerCaller caller,uint64_t visit){
 if(!live(c)||!visit||visit<=c->last_visit||caller>MARVEL_PLATFORM_UPDATE||!c->ops->owns_reached_call(c->ops->ctx,caller,visit))return fail(c);
 c->last_visit=visit;
 /* Source early return when _controllersInitialized or InputManager not Ready. */
 if(c->initialized)return true;
 bool ready;if(!c->ops->read_input_manager_ready(c->ops->ctx,&ready))return fail(c);if(!ready)return true;
 int32_t type;uint64_t instance=0;size_t local=0;
 if(!c->ops->read_plugged_controller(c->ops->ctx,&type,&instance))return fail(c);
 if(type<0){
    if(!c->ops->read_local_player_count(c->ops->ctx,&local))return fail(c);
    if(!local){
        if(c->input_retry>0){--c->input_retry;return true;}
        type=6;instance=0; /* original keyboard-only initial controller */
    }
 }
 if(type>=0){
    if(!c->ops->add_original_player(c->ops->ctx,type,instance,true,&c->initial_player)||!c->initial_player||
       !c->ops->owns_added_player(c->ops->ctx,c->initial_player,type,instance))return fail(c);
    c->initial_type=type;c->initial_instance=instance;
 }
 for(size_t i=0;i<8;i++){
    if(!c->ops->add_source_action_modifier(c->ops->ctx,alias[i],target)||!c->ops->owns_source_action_modifier(c->ops->ctx,alias[i],target))return fail(c);
    ++c->modifiers;
 }
 c->initialized=true;return true;
}
bool marvel_product_platform_controller_ready(const MarvelProductPlatformController*c){
 /* Initial participant may later be authentically removed by MainMenu title
  * source input; retain the original registration receipt, not require it
  * to be the current gameplay participant. Global modifier dictionary stays. */
 if(!live(c)||!c->initialized||c->modifiers!=8)return false;
 for(size_t i=0;i<8;i++)if(!c->ops->owns_source_action_modifier(c->ops->ctx,alias[i],target))return false;
 return true;
}
