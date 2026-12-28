#include "marvel_original_character_init_composition.h"
bool marvel_original_character_init_providers_ready(const MarvelCharacterInitCompositionOps*o){
 if(!o||!o->base||!o->overlay_registration||!o->flash||!o->binding||!o->combat||!o->shadow||!o->post_shadow||!o->foreach||!o->owns_root_5363||!o->admit_phase||!o->seal_completed_phase||!o->owns_source_return)return false;
 const MarvelOriginalAnimatedObjectInitOps*animated=o->base->animated_init;
 const MarvelTintedOverlayLifecycleOps*tinted=o->foreach->tinted;
 const MarvelOverlayLifecycleOps*overlay=o->foreach->overlay;
 return animated&&animated->animator_init&&o->flash->animated==animated&&o->binding->animated==animated&&o->combat->actor2d==o->base&&o->post_shadow->actor2d==o->base&&o->overlay_registration->component&&o->overlay_registration->component==o->foreach->component&&o->combat->service&&o->shadow->shadow&&o->shadow->shadow->animator==animated->animator_init&&overlay&&overlay->animator==animated->animator_init&&tinted&&o->post_shadow->tinted==tinted&&tinted->common&&tinted->common->overlay==overlay&&o->flash->indexed&&o->post_shadow->indexed==o->flash->indexed&&tinted->indexed==o->flash->indexed;
}
static bool run_phase(const MarvelCharacterInitCompositionOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterInitPhase p){
 switch(p){
 case MARVEL_CHAR_INIT_BASE:return marvel_original_actor2d_init(o->base,a);
 case MARVEL_CHAR_INIT_OVERLAY:return marvel_original_character_overlay_registration(o->overlay_registration,c,a,MARVEL_CHAR_OVERLAY_INIT)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_INIT_FLASH:return marvel_original_character_flash_init(o->flash,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_INIT_ANIMATION_BINDING:return marvel_original_character_animation_binding(o->binding,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_INIT_COMBAT_SERVICES:return marvel_original_character_combat_service_setup(o->combat,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_INIT_SHADOW:return marvel_original_character_shadow_lifecycle(o->shadow,c,a,MARVEL_CHARACTER_SHADOW_INIT)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_INIT_POST_SHADOW:return marvel_original_character_post_shadow(o->post_shadow,c,a,MARVEL_CHARACTER_POST_SHADOW_INIT)==MARVEL_POST_SHADOW_FOREACH_READY;
 case MARVEL_CHAR_INIT_COMPONENT_FOREACH:return marvel_original_character_component_foreach(o->foreach,c,a,MARVEL_CHAR_INIT_FOREACH)==MARVEL_COMPONENT_COMPLETE;
 default:return false;
 }
}
MarvelCharacterInitCompositionResult marvel_original_character_init_composition(const MarvelCharacterInitCompositionOps*o,void*c,const MarvelOriginalAnimatedObjectCall*root){
 MarvelCharacterInitReceiptChain chain={0};unsigned p,entry,exit;
 if(!marvel_original_character_init_providers_ready(o)||!marvel_original_character_init_chain_begin(&chain,root)||!o->owns_root_5363(c,&chain.root))return MARVEL_CHARACTER_INIT_NOT_STARTED;
 for(p=0;p<MARVEL_CHAR_INIT_PHASE_COUNT;++p){
  MarvelCharacterInitPhase phase=(MarvelCharacterInitPhase)p;MarvelCharacterInitAdmission a={0};MarvelCharacterInitCompletion r={0};
  if(!marvel_original_character_init_boundary(phase,&entry,&exit)||!o->admit_phase(c,&chain.root,phase,entry,exit,chain.previous_completion,&a)||!marvel_original_character_init_chain_admit(&chain,&a)||!run_phase(o,c,&a.source,phase)||!o->seal_completed_phase(c,&a,&r)||!marvel_original_character_init_chain_complete(&chain,&r))return MARVEL_CHARACTER_INIT_INCOMPLETE;
 }
 if(!marvel_original_character_init_chain_ready(&chain)||!o->owns_source_return(c,&chain.root,0x0476,chain.previous_completion))return MARVEL_CHARACTER_INIT_INCOMPLETE;
 return MARVEL_CHARACTER_INIT_SOURCE_RETURN;
}
