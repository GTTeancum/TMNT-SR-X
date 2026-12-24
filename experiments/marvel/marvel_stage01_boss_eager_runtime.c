#include "marvel_stage01_boss_eager_runtime.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01BossEagerRuntime*o){if(o)o->failed=true;return false;}
static bool actual(MarvelStage01BossEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    const MarvelStage01SourceRegistryRow*r=NULL;MarvelStage01LiveCharacter*a=s?s->actor:NULL;
    if(!o||o->failed||!o->session||!o->session->prepared||o->session->failed||!o->ops||
      !s||!a||a->source->type!=MARVEL_COOKED_STAGE_BEETLE||a->join->source_ordinal!=28||
      a->pool_allocated||a->failed||s->runtime!=&o->session->subtypes||
      !a->base.initialized||!marvel_stage01_source_registry_find_body(o->session->registry,&a->native.common.obj,&r)||
      !r||r->source!=a->source||r->external||r->pooled||!r->member_id)return false;
    if(!o->source){o->source=s;o->member=r->member_id;}
    return o->source==s&&o->member==r->member_id;
}
static const MarvelCookedRoleField*nested(const MarvelStage01SubtypeActor*s,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField*out=NULL;
    for(size_t i=0;i<s->field_count;++i){const MarvelCookedRoleField*f=s->fields+i;
      if(f->depth!=1||!f->list[0]||strcmp(f->list[0],"EnragedTriggerAttack")||f->index[0]||
         strcmp(f->owner,"EnemyAttackSettings")||strcmp(f->name,name)||f->kind!=kind||f->width!=width)continue;
      if(out)return NULL;out=f;
    }return out;
}
static const MarvelCookedRoleField*field(const MarvelStage01SubtypeActor*s,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(s->actor->room->plan->catalog,s->actor->source,"Boss",name);
    return f&&f->kind==kind&&f->width==width?f:NULL;
}
static bool enraged(MarvelStage01BossEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    if(o->enraged_init)return false;
    MarvelStage01EnemyAttackSetting*v=&o->enraged;
    v->id=nested(s,"ID",MARVEL_ROLE_GUID,1);v->state=nested(s,"EnemyAttackState",MARVEL_ROLE_STRING,2);
    const MarvelCookedRoleField*n=nested(s,"AttackList",MARVEL_ROLE_LIST_COUNT,0),*dist=nested(s,"MinDistance",MARVEL_ROLE_F32,1),
      *limited=nested(s,"HasLimitedReachProjectile",MARVEL_ROLE_BOOL,1),*id=NULL;
    if(!v->id||!v->state||!n||n->value.count!=1||!dist||dist->value.floatv[0]!=10.f||!limited||limited->value.flag)return false;
    for(size_t i=0;i<s->field_count;++i){const MarvelCookedRoleField*f=s->fields+i;
      if(f->depth==2&&f->list[0]&&f->list[1]&&!strcmp(f->list[0],"EnragedTriggerAttack")&&!strcmp(f->list[1],"AttackList")&&
         !f->index[0]&&!f->index[1]&&!strcmp(f->owner,"CharacterAttackInfo")&&!strcmp(f->name,"AttackID")&&f->kind==MARVEL_ROLE_GUID&&f->width==2){
        if(id)return false;id=f;
      }}
    const MarvelNativeAttackOwner*global=o->session->enemies.global;size_t ordinal=SIZE_MAX;
    if(!id||!marvel_native_attack_owner_read(global,id,MARVEL_ATTACK_CAST_ENEMY,&ordinal,&v->first_attack)||ordinal!=220||
       !v->first_attack||!attackIsMelee(v->first_attack))return false;
    v->attack_count=1;v->index=0;v->ranged=false;v->range_category=2;v->min_dist_square=100.f;
    v->state_index=marvel_stage01_source_attack_state_index(s->type,v->state->value.text[1]);
    if(v->state_index!=9||!o->session->enemies.attack_ops.read_attack_reach(o->session->enemies.attack_ops.ctx,s->actor,v->first_attack,&v->reach,&v->depth))return false;
    const char*directions[]={"DirectionStraight","DirectionDown","DirectionUp"};
    const unsigned bits[]={2,8,4};
    for(size_t i=0;i<3;++i){const MarvelCookedRoleField*f=nested(s,directions[i],MARVEL_ROLE_BOOL,1);if(!f)return false;if(f->value.flag)v->direction|=bits[i];}
    const char*reactions[]={"ChanceGrudgeReaction","ChancePostGrudgeReaction","ChanceProximityReaction","ChanceBlockCounterReaction"};
    for(size_t i=0;i<4;++i){const MarvelCookedRoleField*f=nested(s,reactions[i],MARVEL_ROLE_I32,1);if(!f)return false;if(f->value.intv[0]>0)v->reaction|=8u<<i;}
    if(v->direction||v->reaction||!marvel_stage01_enemy_available_layers(false,false,v->reach,
      global->globals.slot_close_offset,global->globals.slot_medium_offset,global->globals.slot_far_offset,&v->available_layers))return false;
    /* Enemy.GetMeleeAttacks.Concat(RangedAttacks).FirstOrDefault with
     * actual source ChanceProximityReaction >0. */
    for(size_t i=0;i<s->field_count;++i){const MarvelCookedRoleField*f=s->fields+i;
      if(f->depth==1&&f->list[0]&&(!strcmp(f->list[0],"MeleeAttacks")||!strcmp(f->list[0],"RangedAttacks"))&&
         !strcmp(f->owner,"EnemyAttackSettings")&&!strcmp(f->name,"ChanceProximityReaction")){
          if(f->kind!=MARVEL_ROLE_I32||f->width!=1)return false;
          if(f->value.intv[0]>0)o->found_proximity_action=true;}}
    v->configured=true;o->enraged_init=true;return true;
}
static bool outro(MarvelStage01BossEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    const MarvelCookedRoleField*f=field(s,"OutroCutsceneObjectName",MARVEL_ROLE_STRING,1);
    if(o->outro_init||!f||f->value.text[0].size)return false;
    const MarvelStage01TypedCatalog*c=s->actor->room->plan->catalog;
    for(size_t i=0;i<c->object_count;++i)if(!c->objects[i].common.name.size)return false;
    const Scene*scene=s->actor->scene;
    for(int i=0;i<scene->objectCount;++i)if(!scene->objects[i]||!scene->objects[i]->name||!scene->objects[i]->name[0])return false;
    /* Exact source empty name and observed no matching actual source
     * authored/native members; no deactivation visit was reached. */
    o->outro_init=true;return true;
}
static bool beam(MarvelStage01BossEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    if(o->beam_init||!o->enraged_init||!o->outro_init||!marvel_stage01_instanced_pool_boss_ready(&o->session->instances,28))return false;
    MarvelStage01CommonRuntime*r=&o->session->common->common;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(r,&s->actor->native.common);
    if(!a||a->eager!=s->actor||!a->primary||!marvel_retained_anim_owns(r->animations,a->primary))return false;
    o->beam_asset=a->primary;
    if(!marvel_retained_anim_create_view(r->animations,o->beam_asset,0,0,&o->beam_view)||
       !marvel_retained_anim_owns_view(r->animations,&o->beam_view))return false;
    const AnimSet*set=&o->beam_view.native_view;
    if(!set->hdr||!set->hdr->animCount||strcmp(animString(set,set->anims[0].name),"Attack1")||
       set->anims[0].firstFrame>=set->hdr->frameCount)return false;
    const TanmFrame*f=set->frames+set->anims[0].firstFrame;
    if(f->msgCount!=1||f->msgFirst>=set->hdr->msgCount||set->msgs[f->msgFirst].kind!=TANM_MSG_SOUND||
       strcmp(animString(set,set->msgs[f->msgFirst].data),"SFX/Bosses/Beetle/Attack01")||
       !set->marvelMsgMeta||(set->marvelMsgMeta[f->msgFirst].flags&TANM_MARVEL_MSG_ONLY_ONCE))return false;
    /* Actual source separate beam Animator2d constructor audio disabled.
     * First frame contains sole audio message so no global audio visit.
     * Native immutable backing shared, own mutable frame/play state. */
    animatorInit(&o->beam,set);o->beam.audioOff=true;o->beam.justChangedFrame=true;
    o->beam_init=true;return true;
}
static bool reset(MarvelStage01BossEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    if(o->reset_visits!=s->actor->reset_visits||o->reset_visits==UINT64_MAX||!o->beam_init||o->active_summons||!o->ops->read_original_authority||!o->ops->read_actual_player_count||
       !o->ops->set_original_active||!o->ops->owns_actual_source_rng||!o->ops->set_original_audio_parameter)return false;
    bool authority=false;size_t players=0;Scene*scene=s->actor->scene;
    if(!o->ops->read_original_authority(o->ops->ctx,s->actor,&authority)||!authority||
       !o->ops->read_actual_player_count(o->ops->ctx,&players)||players>4||
       !o->ops->owns_actual_source_rng(o->ops->ctx,scene))return false;
    /* CleanupSpawnedObjects(false) first eager pass: actual empty
     * activeSummons and no active Projectile needing source owner. */
    for(int i=0;i<scene->objectCount;++i)if(scene->objects[i]->kind==OBJ_PROJECTILE&&scene->objects[i]->active)return false;
    const MarvelCookedRoleField*max=field(s,"SummonMaxCount",MARVEL_ROLE_I32,1),
      *gain=field(s,"SummonMaxCountGainPerAdditionalPlayer",MARVEL_ROLE_I32,1),
      *range=field(s,"InitialSummonCooldown",MARVEL_ROLE_F32,2);
    if(!max||!gain||!range||max->value.intv[0]!=6||gain->value.intv[0]!=2||range->value.floatv[0]!=2.f||range->value.floatv[1]!=3.f)return false;
    o->proximity_activate=o->proximity_clear=0;o->proximity_reaction_ready=false;o->proximity_players=0;o->reposition_hop=false;
    o->summon_options=o->summon_index=0;o->summon_hp_ratio=-1.f;
    o->summon_cooldown=sceneRandomFloat(scene,"Boss.Reset.InitialSummonCooldown",range->value.floatv[0],range->value.floatv[1]);
    o->summon_once_completed=false;o->active_summons=o->temp_objects=0;o->send_update_boss_hp=false;
    o->should_trigger_enraged=o->enraged.attack_count>0;o->replicate_max_hp=o->replicate_hop=o->force_update_network=o->should_play_ko_vo=false;
    o->summons_max_count=max->value.intv[0]+((int)players-1)*gain->value.intv[0];
    o->current_summons=s->boss_group[players==1?0:players==4?2:1];
    if(!o->current_summons)return false;
    const MarvelStage01TypedCatalog*c=s->actor->room->plan->catalog;const MarvelStage01TypedGroup*g=o->current_summons;
    for(size_t i=0;i<g->member_count;++i){SceneObject*b=NULL;
      if(!marvel_stage01_source_registry_read(o->session->registry,c->members[g->first_member+i],&b)||!b)return false;
      if(!marvel_stage01_source_registry_set_start_active(o->session->registry,b,false)||!o->ops->set_original_active(o->ops->ctx,b,false)||b->active)return false;}
    o->sent_completion_request=false;
    if(o->audio_write_in_flight||o->audio_write_visits!=o->reset_visits)return false;
    o->audio_write_in_flight=true;
    bool audio=o->ops->set_original_audio_parameter(o->ops->ctx,"BossEnraged",0.f);
    o->audio_write_in_flight=false;
    if(!audio)return false;
    o->audio_written=true;++o->audio_write_visits;
    o->beam.audioOff=false;o->reset=true;++o->reset_visits;return true;
}
bool marvel_stage01_boss_eager_prepare(MarvelStage01BossEagerRuntime*o,MarvelStage01EagerSession*s,const MarvelStage01BossEagerOps*ops)
{
    if(!o||o->session||!s||!ops)return false;
    o->session=s;o->ops=ops;return true;
}
bool marvel_stage01_boss_eager_visit(void*u,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{
    MarvelStage01BossEagerRuntime*o=u;
    if(dt!=0.f||!actual(o,s))return fail(o);
    switch(v){
    case MARVEL_SUB_BOSS_INIT_ENRAGED_ATTACK:return enraged(o,s)||fail(o);
    case MARVEL_SUB_BOSS_INIT_OUTRO:return outro(o,s)||fail(o);
    case MARVEL_SUB_BEETLE_INIT_BEAM:return beam(o,s)||fail(o);
    case MARVEL_SUB_BOSS_RESET_SUMMONS_AND_AUDIO:return reset(o,s)||fail(o);
    default:return false;}
}
