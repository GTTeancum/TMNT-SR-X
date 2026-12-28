#include "marvel_original_character_post_shadow.h"
#define INC MARVEL_POST_SHADOW_INCOMPLETE
static bool animator(const MarvelCharacterPostShadowOps*o,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){const MarvelOriginalAnimatedObjectInitOps*i=o->actor2d?o->actor2d->animated_init:0;return i&&i->animator&&i->animator(i->ctx,a,r);}
static bool has_indexed(const MarvelCharacterPostShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool*b){
 const MarvelOriginalAnimatedObjectInitOps*i=o->actor2d?o->actor2d->animated_init:0;
 if(!i||!i->animator_init||!i->animator_init->lifecycle||!i->animator_init->lifecycle->setter||!i->animator_init->lifecycle->setter->play)return false;
 const MarvelOriginalAnimatorQueryOps*q=i->animator_init->lifecycle->setter->play->query;
 MarvelOriginalAnimatorRef r,data;MarvelOriginalAnimatorCall v={0};MarvelOriginalAnimationMetadataCall child={0};
 return animator(o,a,&r)&&r&&i->animator_visit&&i->animator_visit(i->ctx,a,r,16815,&v)&&v.animator==r&&v.source_visit&&v.source_visit!=a->source_visit&&marvel_original_animator_get_animation_data(q,&v,&data)&&data&&o->data_has_indexed_visit&&o->data_has_indexed_visit(c,&v,data,&child)&&child.object==data&&child.source_visit&&child.source_visit!=a->source_visit&&child.source_visit!=v.source_visit&&marvel_original_animator_data_has_indexed_shader(o->indexed,c,&child,b);
}
static bool equipment(const MarvelCharacterPostShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool init){
 unsigned slot=init?1186u:1187u,method;MarvelTintedOverlayMethod m=init?MARVEL_TINTED_OVERLAY_INIT:MARVEL_TINTED_OVERLAY_UNINIT;MarvelOriginalComponentCall v={0};
 return o->tinted&&o->equipment_visit&&o->equipment_visit(c,a,r,slot,&method,&v)&&method==(unsigned)m&&v.component==r&&v.source_visit&&v.source_visit!=a->source_visit&&marvel_original_tinted_overlay_lifecycle(o->tinted,c,&v,m)==MARVEL_COMPONENT_COMPLETE;
}
static bool pool(const MarvelCharacterPostShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned getter){
 MarvelOriginalAnimatorRef path,manager;bool empty;
 if(!o->fx_path_getter||!o->fx_path_getter(c,a,getter,&path)||!o->string_is_null_or_empty||!o->string_is_null_or_empty(c,a,path,&empty))return false;
 if(empty)return true;
 return o->pool_manager_singleton&&o->pool_manager_singleton(c,a,&manager)&&o->fx_path_getter(c,a,getter,&path)&&manager&&o->add_pool_12987&&o->add_pool_12987(c,a,manager,path,5,true);
}
MarvelCharacterPostShadowResult marvel_original_character_post_shadow(const MarvelCharacterPostShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterPostShadowPhase m){
 MarvelOriginalAnimatorRef r,source;bool editor,indexed;MarvelOriginalGameObjectCall base={0};unsigned entry,exit;
 switch(m){case MARVEL_CHARACTER_POST_SHADOW_INIT:entry=0x383;exit=0x443;break;case MARVEL_CHARACTER_POST_SHADOW_UNINIT:entry=0x6a;exit=0x99;break;default:return MARVEL_POST_SHADOW_NOT_STARTED;}
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,m,entry,exit))return MARVEL_POST_SHADOW_NOT_STARTED;
 if(m==MARVEL_CHARACTER_POST_SHADOW_UNINIT){
  if(!o->flash_field||!o->flash_field(c,a,&r)||(r&&(!o->virtual_flash_lifecycle||!o->virtual_flash_lifecycle(c,a,r,17933)))||!o->equipment_field||!o->equipment_field(c,a,&r)||(r&&!equipment(o,c,a,r,false)))return INC;
  if(!o->set_grab_target_5384||!o->set_grab_target_5384(c,a,0)||!o->actor2d||!o->base_actor_uninit_visit||!o->base_actor_uninit_visit(c,a,&base)||base.object!=a->object||!base.source_visit||base.source_visit==a->source_visit||!marvel_original_actor2d_uninit(o->actor2d,&base))return INC;
  return MARVEL_POST_SHADOW_SOURCE_RETURN;
 }
 if(!o->context_manager||!o->context_manager(c,a,&r)||!r||!o->editor_mode||!o->editor_mode(c,a,r,&editor))return INC;
 if(editor)return MARVEL_POST_SHADOW_FOREACH_READY;
 if(!o->trail_field||!o->trail_field(c,a,&r)||(r&&(!has_indexed(o,c,a,&indexed)||!o->trail_init_2349||!o->trail_init_2349(c,a,r,indexed))))return INC;
 if(!o->trail_field(c,a,&r)||(r&&(!animator(o,a,&source)||!o->trail_setup_2350||!o->trail_setup_2350(c,a,r,source))))return INC;
 if(!o->flash_field||!o->flash_field(c,a,&r)||!r||!o->virtual_flash_lifecycle||!o->virtual_flash_lifecycle(c,a,r,17932)||!o->equipment_field||!o->equipment_field(c,a,&r)||(r&&!equipment(o,c,a,r,true)))return INC;
 if(!pool(o,c,a,5061)||!pool(o,c,a,5055)||!pool(o,c,a,5160))return INC;
 return MARVEL_POST_SHADOW_FOREACH_READY;
}
#undef INC
