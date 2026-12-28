#include "marvel_original_character_reset_continuation.h"
#include <stddef.h>
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
MarvelComponentStatus marvel_original_tinted_overlay_reset(const MarvelTintedOverlayResetOps*o,void*c,const MarvelOriginalComponentCall*a){
 MarvelOriginalComponentCall base={0};MarvelOriginalAnimatorRef manager,fx;bool editor;
 if(!o||!a||!a->component||!a->source_visit||!o->owns_body||!o->owns_body(c,a))return NS;
 if(!o->overlay||!o->base_reset_visit||!o->base_reset_visit(c,a,&base)||base.component!=a->component||!base.source_visit||base.source_visit==a->source_visit||marvel_original_overlay_lifecycle(o->overlay,c,&base,MARVEL_OVERLAY_RESET,false)!=DONE)return INC;
 if(!o->context_manager_singleton||!o->context_manager_singleton(c,a,&manager)||!manager||!o->editor_mode||!o->editor_mode(c,a,manager,&editor))return INC;
 if(editor)return DONE;
 if(!o->tinted_flash_field||!o->tinted_flash_field(c,a,&fx))return INC;
 if(!fx)return DONE;
 return o->virtual_flash_reset&&o->virtual_flash_reset(c,a,fx)?DONE:INC;
}
static bool visit(const MarvelCharacterResetContinuationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned slot,unsigned expected,MarvelOriginalComponentCall*v){
 unsigned method=0;*v=(MarvelOriginalComponentCall){0};return r&&o->component_visit&&o->component_visit(c,a,r,slot,&method,v)&&method==expected&&v->component==r&&v->source_visit&&v->source_visit!=a->source_visit;
}
static bool stop(const MarvelCharacterResetContinuationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){
 MarvelOriginalComponentCall child={0};return o->tinted&&o->tinted->overlay&&visit(o,c,a,r,1268,1268,&child)&&marvel_original_overlay_lifecycle(o->tinted->overlay,c,&child,MARVEL_OVERLAY_STOP,false)==DONE;
}
MarvelCharacterResetContinuationResult marvel_original_character_reset_continuation(const MarvelCharacterResetContinuationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 MarvelOriginalStatusList*list=NULL;MarvelOriginalAnimatorRef r;bool initialized;MarvelOriginalComponentCall child={0};
 if(!o||!a||!a->object||!a->source_visit||!o->owns_continuation||!o->owns_continuation(c,a))return MARVEL_CHAR_RESET_NOT_STARTED;
 if(!o->clear_nullable_camera_collision||!o->clear_nullable_camera_collision(c,a)||!o->status||!o->status_field||!o->status_field(c,a,&list)||!list||marvel_original_status_list_reset(o->status,c,list)!=MARVEL_STATUS_LIST_COMPLETE)return MARVEL_CHAR_RESET_INCOMPLETE;
 if(!o->trail_field||!o->trail_field(c,a,&r)||(r&&(!o->trail_reset_2351||!o->trail_reset_2351(c,a,r))))return MARVEL_CHAR_RESET_INCOMPLETE;
 if(!o->initialized||!o->initialized(c,a,&initialized))return MARVEL_CHAR_RESET_INCOMPLETE;
 if(!initialized)return MARVEL_CHAR_RESET_SOURCE_RETURN;
 if(!o->overlay_field||!o->overlay_field(c,a,&r))return MARVEL_CHAR_RESET_INCOMPLETE;
 if(r&&(!o->overlay_field(c,a,&r)||!stop(o,c,a,r)))return MARVEL_CHAR_RESET_INCOMPLETE;
 if(!o->equipment_overlay_field||!o->equipment_overlay_field(c,a,&r))return MARVEL_CHAR_RESET_INCOMPLETE;
 if(r){
  if(!o->equipment_overlay_field(c,a,&r)||!o->tinted||!visit(o,c,a,r,1188,1275,&child)||marvel_original_tinted_overlay_reset(o->tinted,c,&child)!=DONE)return MARVEL_CHAR_RESET_INCOMPLETE;
  if(!o->equipment_overlay_field(c,a,&r)||!stop(o,c,a,r))return MARVEL_CHAR_RESET_INCOMPLETE;
 }
 if(!o->set_equipment_vulnerable||!o->set_equipment_vulnerable(c,a,true)||!o->set_can_currently_be_frozen||!o->set_can_currently_be_frozen(c,a,true))return MARVEL_CHAR_RESET_INCOMPLETE;
 return MARVEL_CHAR_RESET_TAIL_READY;
}
#undef NS
#undef INC
#undef DONE
