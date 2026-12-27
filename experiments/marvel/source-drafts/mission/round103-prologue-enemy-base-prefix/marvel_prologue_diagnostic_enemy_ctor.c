#include "marvel_prologue_diagnostic_rusher.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
static bool current(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPhase phase){
 if(!r||!e||e!=&r->enemy_ctor||r->failed||e->failed||!e->ops||r->phase!=RDR_ENEMY_BASE_CTOR||
  !r->derived_ctor_done||!r->allocated||r->base_ctor_done||!r->layer||!r->data||r->data->game_object||r->data->character||
  !r->layer->diagnostic||r->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||r->layer->emitted!=10||
  r->layer->constructing_row!=r->typed||r->layer->stage_owner||r->layer->stage_ticket||r->layer->scene_id||r->layer->failed||
  !r->ops||!r->ops->owns||!r->ops->owns_native||!r->data->incarnation||
  r->native.c.obj.vt||r->native.c.obj.initialized||r->native.c.scene||r->native.data||
  !r->ops->owns(r->ops->ctx,r,RDR_ENEMY_BASE_CTOR)||!r->ops->owns_native(r->ops->ctx,r,r->data->incarnation))return false;
 e->phase=phase;
 return e->ops->owns(e->ops->ctx,r,e,phase);
}
static bool stop(MarvelDiagnosticEnemyCtor*e){
 if(e&&!e->failed){e->blocked_phase=e->phase;e->failed=true;}return false;
}
static bool held(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e){
 if(e->part_count>MDEC_BURN_FLASH)return false;
 for(unsigned i=1;i<=e->part_count;++i)
  if(!e->ids[i]||!e->parts[i]||!e->sizes[i]||!e->ops->owns_part(e->ops->ctx,r,e,i,e->parts[i],e->sizes[i],e->ids[i]))return false;
 return true;
}
static bool part(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*p,size_t n){
 if(!current(r,e,e->phase)||!held(r,e)||k<=0||k>MDEC_BURN_FLASH||k!=(MarvelDiagnosticEnemyCtorPart)(e->part_count+1)||!p||!n||e->ids[k]||
  !e->ops->retain_part(e->ops->ctx,r,e,k,p,n,&e->ids[k])||!e->ids[k]||e->ids[k]==r->data->incarnation||
  !e->ops->owns_part(e->ops->ctx,r,e,k,p,n,e->ids[k]))return false;
 for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)if(e->ids[k]==r->part_ids[i]||p==r->part_ptr[i])return false;
 for(unsigned i=1;i<k;++i)if(e->ids[k]==e->ids[i]||p==e->parts[i])return false;
 if(e->ids[k]==e->settings_identity)return false;
 e->parts[k]=p;e->sizes[k]=n;++e->part_count;return true;
}
static bool get(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelEnemyCtorSettingVisit v,MarvelEnemyCtorSettingValue*out){
 const MarvelProductSettingsCtor*s=NULL;const void*obj=NULL;uint64_t id=0;
 if(!current(r,e,e->phase)||!held(r,e)||v!=(MarvelEnemyCtorSettingVisit)(e->settings_reads+1))return false;
 e->blocked_getter=v;
 if(!e->ops->read_settings_singleton||!e->ops->read_settings_singleton(e->ops->ctx,r,e,v,&s,&obj,&id)||
  !s||!obj||!id||!marvel_product_settings_ctor_enemy_value(s,obj,id,v,out))return false;
 if(!e->settings_reads){
  if(id==r->data->incarnation)return false;
  for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)if(id==r->part_ids[i]||obj==r->part_ptr[i])return false;
  for(unsigned i=1;i<=e->part_count;++i)if(id==e->ids[i]||obj==e->parts[i])return false;
  e->settings_owner=s;e->settings_object=obj;e->settings_identity=id;
 }else if(s!=e->settings_owner||obj!=e->settings_object||id!=e->settings_identity)return false;
 ++e->settings_reads;e->blocked_getter=0;return true;
}
static bool color(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelEnemyCtorSettingVisit v,uint8_t out[4]){
 MarvelEnemyCtorSettingValue x;
 if(!get(r,e,v,&x)||!x.color)return false;memcpy(out,x.rgba,4);return true;
}
static bool duration(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelEnemyCtorSettingVisit v,float*out){
 MarvelEnemyCtorSettingValue x;
 if(!get(r,e,v,&x)||x.color)return false;*out=x.seconds;return true;
}
static bool flash(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,unsigned i,MarvelDiagnosticEnemyCtorPhase array_phase,MarvelDiagnosticEnemyCtorPhase object_phase){
 MarvelDiagnosticEnemyFlash*f=e->flash+i;
 /* #17974/#17975 newarr first, original factory fills all source
    colors, then #17968 distinct actual animation object. */
 if(i!=e->flash_count||!current(r,e,array_phase)||!marvel_enemy_ctor_flash_count(&e->flash_inputs,i,&f->count)||!f->count)return false;
 f->colors=calloc(f->count,sizeof *f->colors);
 if(!f->colors||!part(r,e,MDEC_ARMOR_COLORS+2*i,f->colors,f->count*sizeof *f->colors)||
   !marvel_enemy_ctor_flash_colors(&e->flash_inputs,i,f->colors,f->count)||!current(r,e,object_phase))return false;
 f->animation=calloc(1,sizeof *f->animation);
 if(!f->animation||!part(r,e,MDEC_ARMOR_FLASH+2*i,f->animation,sizeof *f->animation))return false;
 /* Actual original TintedFlashAnimation constructor #17968 Delay,
    Mode, set_Colors. Only now original Enemy backing field store. */
 f->animation->delay=.01f;
 f->animation->mode=(uint8_t)(i==3?FLASH_MODE_ALPHA_BLEND:FLASH_MODE_FLASH);
 f->animation->count=(int)f->count;f->animation->colors=f->colors;
 e->stored_flash[i]=f->animation;++e->flash_count;return held(r,e);
}
bool marvel_prologue_diagnostic_enemy_ctor_prefix(MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,const MarvelDiagnosticEnemyCtorOps*ops){
 if(!r||!e||e->ops||e->failed||!ops||!ops->owns||!ops->retain_part||!ops->owns_part)return false;
 e->ops=ops;
 if(!current(r,e,MDEC_PREFIX))return stop(e);
 /* #7465 exact pre-base sequence. SpawnSequenceID.#8237 -> actual
    CollectionIDGuidIndexed #9160 (index=-1); FSM.#9747 constructor
    initializes three states then independently new Dictionary. */
 e->seek_failure_timeout=.2f;
 e->spawn_id.index=-1;
 if(!part(r,e,MDEC_SPAWN_SEQUENCE_ID,&e->spawn_id,sizeof e->spawn_id))return stop(e);
 e->stored_spawn_id=&e->spawn_id;
 if(!part(r,e,MDEC_SPAWN_SEQUENCE_FSM,&e->spawn_fsm,sizeof e->spawn_fsm))return stop(e);
 e->spawn_fsm.current=e->spawn_fsm.next=e->spawn_fsm.previous=255;
 if(!part(r,e,MDEC_FSM_STATES,&e->spawn_fsm.states,sizeof e->spawn_fsm.states))return stop(e);
 e->spawn_fsm.state_dictionary=&e->spawn_fsm.states;
 e->stored_spawn_fsm=&e->spawn_fsm;
 e->range_dir[0]=e->range_dir[1]=e->range_dir[2]=1.f; /* Vector3.One */
 e->dive_start[0]=e->dive_start[1]=e->dive_start[2]=0.f;
 e->hurt_return=e->move_next=7;
 if(!part(r,e,MDEC_STRAFE_HISTORY,&e->strafe_history,sizeof e->strafe_history))return stop(e);
 e->stored_strafe_history=&e->strafe_history;
 if(!part(r,e,MDEC_ATTACK_CHOICES,&e->attack_choices,sizeof e->attack_choices))return stop(e);
 e->stored_attack_choices=&e->attack_choices;
 e->prefix_complete=true;e->flash_inputs.prepared=true;
 /* First genuine source Singleton at IL0069. No synthetic GameSettings,
    no flash allocation before both real getter occurrences. */
 if(!current(r,e,MDEC_FIRST_SETTINGS)||!color(r,e,MECS_ARMOR_COLOR,e->flash_inputs.armor)||
   !duration(r,e,MECS_ARMOR_DURATION,&e->flash_inputs.armor_out)||
   !flash(r,e,0,MDEC_ARMOR_ARRAY,MDEC_ARMOR_OBJECT))return stop(e);
 if(!current(r,e,MDEC_REINFORCED_SETTINGS)||!color(r,e,MECS_REINFORCED_COLOR,e->flash_inputs.reinforced)||
   !duration(r,e,MECS_REINFORCED_DURATION,&e->flash_inputs.reinforced_out)||
   !flash(r,e,1,MDEC_REINFORCED_ARRAY,MDEC_REINFORCED_OBJECT))return stop(e);
 if(!current(r,e,MDEC_BREAK_SETTINGS)||!color(r,e,MECS_BREAK_COLOR,e->flash_inputs.reinforced_break)||
   !duration(r,e,MECS_BREAK_DURATION,&e->flash_inputs.reinforced_break_out)||
   !flash(r,e,2,MDEC_BREAK_ARRAY,MDEC_BREAK_OBJECT))return stop(e);
 uint8_t c[4];if(!current(r,e,MDEC_BURN_SETTINGS)||!color(r,e,MECS_BURN_START1,e->flash_inputs.burn_start)||
   !color(r,e,MECS_BURN_START2,c)||memcmp(c,e->flash_inputs.burn_start,4)||
   !color(r,e,MECS_BURN_END1,e->flash_inputs.burn_end)||!color(r,e,MECS_BURN_END2,c)||memcmp(c,e->flash_inputs.burn_end,4)||
   !duration(r,e,MECS_BURN_START_TIME,&e->flash_inputs.burn_start_time)||!duration(r,e,MECS_BURN_BLEND,&e->flash_inputs.burn_blend)||
   !duration(r,e,MECS_BURN_HOLD,&e->flash_inputs.burn_hold)||!duration(r,e,MECS_BURN_END_TIME,&e->flash_inputs.burn_end_time)||
   !flash(r,e,3,MDEC_BURN_ARRAY,MDEC_BURN_OBJECT))return stop(e);
 /* Exact remaining #7465 IL0154..05b5 then NPC ctor #8952 not yet
    implemented. Never call stock base or fabricate complete ctor. */
 (void)current(r,e,MDEC_REMAINDER_UNAVAILABLE);return stop(e);
}
#endif
