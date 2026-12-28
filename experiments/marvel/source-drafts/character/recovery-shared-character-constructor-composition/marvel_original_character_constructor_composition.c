#include "marvel_original_character_constructor_composition.h"
bool marvel_original_character_constructor_providers_ready(const MarvelCharacterConstructorCompositionOps*o){
 if(!o||!o->prefix||!o->defaults||!o->tail||!o->final||!o->owns_root_4989||!o->admit_phase||!o->seal_completed_phase)return false;
 return o->prefix->child&&o->prefix->id&&o->prefix->shadow&&o->prefix->shadow->id==o->prefix->id&&o->defaults->id==o->prefix->id&&o->defaults->completed_prefix&&o->tail->completed_defaults&&o->tail->new_sound_id&&o->final->completed_prebase&&o->final->base&&o->final->collision&&o->final->collision->actor==o->final->base&&o->final->health&&o->final->health->common&&o->final->status;
}
static bool run_phase(const MarvelCharacterConstructorCompositionOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterCtorPhase p){
 switch(p){
 case MARVEL_CHAR_CTOR_PREFIX:return marvel_original_character_constructor_prefix(o->prefix,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_CTOR_DEFAULTS:return marvel_original_character_constructor_defaults(o->defaults,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_CTOR_TAIL:return marvel_original_character_constructor_tail(o->tail,c,a)==MARVEL_COMPONENT_COMPLETE;
 case MARVEL_CHAR_CTOR_FINAL:return marvel_original_character_constructor_final(o->final,c,a)==MARVEL_CHARACTER_CTOR_SOURCE_RETURN;
 default:return false;
 }
}
MarvelCharacterConstructorFinalResult marvel_original_character_constructor_composition(const MarvelCharacterConstructorCompositionOps*o,void*c,const MarvelOriginalAnimatedObjectCall*root){
 MarvelCharacterSourceReceiptChain chain={0};unsigned i,entry,exit;
 if(!marvel_original_character_constructor_providers_ready(o)||!marvel_original_character_ctor_chain_begin(&chain,root)||!o->owns_root_4989(c,&chain.root))return MARVEL_CHARACTER_CTOR_NOT_STARTED;
 for(i=0;i<MARVEL_CHAR_CTOR_PHASE_COUNT;++i){
  MarvelCharacterCtorPhase p=(MarvelCharacterCtorPhase)i;MarvelCharacterSourceAdmission a={0};MarvelCharacterSourceCompletion r={0};
  if(!marvel_original_character_ctor_boundary(p,&entry,&exit)||!o->admit_phase(c,&chain.root,p,entry,exit,chain.previous_completion,&a)||!marvel_original_character_source_chain_admit(&chain,&a)||!run_phase(o,c,&a.source,p)||!o->seal_completed_phase(c,&a,&r)||!marvel_original_character_source_chain_complete(&chain,&r))return MARVEL_CHARACTER_CTOR_INCOMPLETE;
 }
 return marvel_original_character_source_chain_ready(&chain)?MARVEL_CHARACTER_CTOR_SOURCE_RETURN:MARVEL_CHARACTER_CTOR_INCOMPLETE;
}
