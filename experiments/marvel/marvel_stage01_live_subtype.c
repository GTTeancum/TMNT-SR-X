#include "marvel_stage01_live_subtype.h"
#include <math.h>
#include <limits.h>
#include <string.h>
static MarvelStage01SubtypeActor *find(MarvelStage01SubtypeRuntime *r,const MarvelStage01LiveCharacter *a)
{ if(!r||!r->configured||r->failed||!a)return NULL;for(size_t i=0;i<r->capacity;++i)if(r->actors[i].actor==a)return r->actors+i;return NULL; }
static bool fail(MarvelStage01SubtypeActor *s)
{ if(s){s->failed=true;s->runtime->failed=true;s->runtime->ops->fault(s->runtime->ops->ctx,s);}return false; }
static bool visit(MarvelStage01SubtypeActor *s,MarvelStage01SubtypeVisit v,float dt)
{ return (s&&!s->failed&&s->runtime->ops->visit(s->runtime->ops->ctx,s,v,dt))||fail(s); }
static bool enemy(const MarvelStage01SubtypeActor *s){return s->actor->join->native_kind==OBJ_ENEMY;}
static const MarvelCookedRoleField *field(const MarvelStage01SubtypeActor *s,const char *owner,const char *name,
    MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(s->actor->room->plan->catalog,s->actor->source,owner,name);
    return f&&f->kind==kind&&f->width==width?f:NULL;
}
static bool flag(const MarvelStage01SubtypeActor *s,const char *owner,const char *name,bool *out)
{ const MarvelCookedRoleField*f=field(s,owner,name,MARVEL_ROLE_BOOL,1);if(!f)return false;*out=f->value.flag;return true; }
static bool scalar(const MarvelStage01SubtypeActor *s,const char *owner,const char *name,float *out)
{ const MarvelCookedRoleField*f=field(s,owner,name,MARVEL_ROLE_F32,1);if(!f)return false;*out=f->value.floatv[0];return isfinite(*out); }
static bool integer(const MarvelStage01SubtypeActor *s,const char *owner,const char *name,int *out)
{ const MarvelCookedRoleField*f=field(s,owner,name,MARVEL_ROLE_I32,1);if(!f)return false;*out=f->value.intv[0];return true; }
static bool bind_clip(MarvelStage01SubtypeActor *s,const char *owner,const char *name)
{
    const MarvelCookedRoleField *f=field(s,owner,name,MARVEL_ROLE_STRING,1);
    if(!f||s->clip_count>=20)return false;
    MarvelCookedBytes key=f->value.text[0];int index=-1;const AnimSet *set=s->actor->native.common.anim.set;
    if(key.size){
        if(!set||!set->hdr)return false;
        for(size_t i=0;i<set->hdr->animCount;++i){const char *n=animString(set,set->anims[i].name);
            if(n&&strlen(n)==key.size&&!memcmp(n,key.data,key.size)){index=(int)i;break;}}
    }
    /* Original BaseAnimationCollectionID.set_Source does not demand an
     * available clip; an authored missing nonempty ID remains retained and
     * its original IsValid/GetAnimID behavior is owned when reached. */
    s->clip_keys[s->clip_count]=key;s->clips[s->clip_count++]=index;return true;
}
static bool max_hp(MarvelStage01SubtypeActor *s)
{
    bool tougher=false;int multiplier=0;Character *c=&s->actor->native.common;
    if(s->original_max_hp<0||!s->runtime->ops->read_tougher_enemies(s->runtime->ops->ctx,s,&tougher,&multiplier))return false;
    c->maxHP=s->original_max_hp;
    if(tougher&&c->maxHP>1){if(multiplier<=0||c->maxHP>INT_MAX/multiplier)return false;c->maxHP*=multiplier;}
    if(c->hp>c->maxHP)c->hp=c->maxHP;
    return true;
}
static bool prepare_actual(void *opaque,MarvelStage01LiveCharacter *a)
{
    MarvelStage01SubtypeRuntime *r=opaque;
    if(!r||!r->configured||r->failed||!a||find(r,a)||!a->source||!a->room||a->room!=r->factory->room||
       !marvel_native_attack_owner_still_live(r->attacks)||a->scene->attacks!=&r->attacks->list)return false;
    MarvelStage01SubtypeActor *s=NULL;
    for(size_t i=0;i<r->capacity;++i)if(!r->actors[i].actor){s=r->actors+i;break;}
    if(!s)return false;
    s->runtime=r;s->actor=a;s->type=a->source->type;
    s->fields=a->room->plan->catalog->fields+a->source->first_field;s->field_count=a->source->field_count;
    if(!r->ops->effective_inputs(r->ops->ctx,s,&s->inputs)||
       !r->ops->owns_effective_source_class(r->ops->ctx,s)||
       !marvel_stage01_common_runtime_prepare_eager(r->common,a,r->common_class_ops,&s->inputs))return fail(s);
    s->class_prepared=true;return true;
}
static bool owns_actual(void *opaque,const MarvelStage01LiveCharacter *a)
{
    MarvelStage01SubtypeActor*s=find(opaque,a);
    return s&&s->class_prepared&&!s->failed&&s->type==a->source->type&&
        s->runtime->ops->owns_effective_source_class(s->runtime->ops->ctx,s)&&
        marvel_native_attack_owner_still_live(s->runtime->attacks);
}
static bool before_init(void *opaque,MarvelStage01LiveCharacter *a)
{
    MarvelStage01SubtypeActor*s=find(opaque,a);
    return s&&(enemy(s)?visit(s,MARVEL_SUB_ENEMY_MOVEMENT_CONSTRUCT,0):true);
}
static bool boss_pools(MarvelStage01SubtypeActor *s)
{
    int m,g;
    if(!integer(s,"Boss","SummonMaxCount",&m)||!integer(s,"Boss","SummonMaxCountGainPerAdditionalPlayer",&g)||
       m<0||g<0||g>(INT_MAX-m)/3)return false;
    const char *lists[]={"Summons1p","Summons2p","Summons4p"};
    const int factors[]={0,2,3};
    const MarvelStage01TypedCatalog*c=s->actor->room->plan->catalog;
    for(size_t t=0;t<3;++t){
        const MarvelCookedRoleField *l=field(s,"Boss",lists[t],MARVEL_ROLE_LIST_COUNT,0);
        if(!l||l->value.count!=1)return false;
        const MarvelCookedRoleField *f=NULL;
        for(size_t i=0;i<s->field_count;++i){const MarvelCookedRoleField *v=s->fields+i;
            if(v->depth==1&&v->list[0]&&!strcmp(v->list[0],lists[t])&&!v->index[0]&&
               !strcmp(v->owner,"BossSummonInfo")&&!strcmp(v->name,"SpawnGroup"))f=v;}
        if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
        for(size_t i=0;i<c->group_count;++i){const MarvelStage01TypedGroup *v=c->groups+i;
            if(v->name.size==f->value.text[0].size&&!memcmp(v->name.data,f->value.text[0].data,v->name.size)){
                if(s->boss_group[t])return false;
                s->boss_group[t]=v;
            }}
        if(!s->boss_group[t])return false;
        s->boss_group_size[t]=m+factors[t]*g;
        if(!s->runtime->ops->add_group_pool(s->runtime->ops->ctx,s,s->boss_group[t],s->boss_group_size[t])||
           !s->runtime->ops->owns_group_pool(s->runtime->ops->ctx,s,s->boss_group[t],s->boss_group_size[t]))return false;
    }
    return true;
}
static bool after_init(void *opaque,MarvelStage01LiveCharacter *a)
{
    MarvelStage01SubtypeActor*s=find(opaque,a);
    if(!s||s->init_complete||!a->native.common.obj.initialized)return fail(s);
    Character*c=&a->native.common;const MarvelNativeAttackOwner*att=s->runtime->attacks;size_t ordinal=0;
    if(enemy(s)){
        if(!visit(s,MARVEL_SUB_ENEMY_SPAWN_FSM_INIT,0)||!visit(s,MARVEL_SUB_ENEMY_LOAD_ATTACK_INSTANCES,0)||
           !integer(s,"Character","MaxHP",&s->original_max_hp)||!max_hp(s))return fail(s);
        const char* names[]={"HeldAnim","BlockAnim","BlockAnimFlying","GrabReactionPushAwayAnim","ThrownAnim",
            "RunAnimFlying","IdleAnimFlying"};
        for(size_t i=0;i<sizeof names/sizeof names[0];++i)if(!bind_clip(s,"Enemy",names[i]))return fail(s);
        if(!bind_clip(s,"Character","JumpAnticAnim")||!bind_clip(s,"Enemy","DeathExplosionAnimation")||
           !bind_clip(s,"Enemy","SpawnSequenceCustomAnimation")||!visit(s,MARVEL_SUB_ENEMY_SETUP_SPAWN_SEQUENCE,0)||
           !visit(s,MARVEL_SUB_ENEMY_REGISTER_RELOADABLES,0))return fail(s);
        float dist;if(!scalar(s,"Enemy","AlwaysFaceTargetDist",&dist))return fail(s);
        a->native.enemy.alwaysFaceTargetDistSqr=dist*dist;
        const MarvelCookedBytes key={(const uint8_t *)"EnemyThrownOnOthers",19};
        if(!visit(s,MARVEL_SUB_ENEMY_ATTACK_ACTION_FLAGS,0)||
           !marvel_native_attack_owner_read_named(att,key,&ordinal,&c->thrownAttack)||
           !c->thrownAttack||c->thrownAttack->cls!=ATTACK_CLASS_ENEMY)return fail(s);
        if(s->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
            const char *k[]={"RushAttack","ExplodeAttack","CloseRangeAttack","CounterAttack"};
            for(size_t i=0;i<4;++i){
                const MarvelCookedRoleField*f=field(s,"EnemyRusher",k[i],MARVEL_ROLE_GUID,3);
                if(!f||!marvel_native_attack_owner_read(att,f,i==1?MARVEL_ATTACK_CAST_MELEE:MARVEL_ATTACK_CAST_ENEMY,&ordinal,s->rusher_attacks+i))return fail(s);
            }
            const MarvelCookedRoleField*rider=field(s,"EnemyRusher","RiderPath",MARVEL_ROLE_STRING,1);
            if(!rider||rider->value.text[0].size||!visit(s,MARVEL_SUB_RUSHER_INIT_ATTACKS,0))return fail(s);
        }
        if(s->type==MARVEL_COOKED_STAGE_BEETLE){
            const char *k[]={"KOFallAnim","RunStartAnim","RunEndAnim","BlockStartAnim","BlockEndAnim"};
            for(size_t i=0;i<5;++i)if(!bind_clip(s,"Boss",k[i]))return fail(s);
            if(!visit(s,MARVEL_SUB_BOSS_INIT_ENRAGED_ATTACK,0)||!visit(s,MARVEL_SUB_BOSS_INIT_OUTRO,0)||
               !boss_pools(s)||!visit(s,MARVEL_SUB_BEETLE_INIT_BEAM,0))return fail(s);
        }
    }else{
        c->canBePushedBack=false;
        const char*k[]={"SpawnAnim","PreDeathAnimation","DeathAnimation","PostDeathAnimation","CooldownAnimation",
            "BumpAnimation","TriggerAnim","FallAnim","LandingAnim"};
        if(!bind_clip(s,"Character","IdleAnim"))return fail(s);
        for(size_t i=0;i<9;++i)if(!bind_clip(s,"Breakable",k[i]))return fail(s);
        const char*ak[]={"AttackOnDeath","AttackOnDeath2"};const AttackStats**dst[]={&a->native.breakable.attackOnDeath,&a->native.breakable.attackOnDeath2};
        for(size_t i=0;i<2;++i){const MarvelCookedRoleField*f=field(s,"Breakable",ak[i],MARVEL_ROLE_GUID,2);
            if(!f||!marvel_native_attack_owner_read(att,f,MARVEL_ATTACK_CAST_BASE,&ordinal,dst[i]))return fail(s);
            if(*dst[i]&&(*dst[i])->cls==ATTACK_CLASS_BASE)*dst[i]=NULL; /* source neither Melee nor Projectile */
        }
        const MarvelCookedRoleField *fx=field(s,"Breakable","PostDeathFXPath",MARVEL_ROLE_STRING,1),
           *pickup=field(s,"Breakable","PickupPath",MARVEL_ROLE_STRING,1);
        if(!fx||!pickup||fx->value.text[0].size||pickup->value.text[0].size||!visit(s,MARVEL_SUB_BREAKABLE_HURT_FLASH,0))return fail(s);
    }
    s->init_complete=true;return true;
}
static bool before_reset(void *opaque,MarvelStage01LiveCharacter *a)
{MarvelStage01SubtypeActor*s=find(opaque,a);return s&&s->init_complete&&(!enemy(s)||max_hp(s));}
static bool npc_recipient(MarvelStage01SubtypeActor *s,const char *name,bool pickup)
{
    const uint8_t zero[16]={0};
    const MarvelCookedRoleField*f=field(s,"NonPlayerCharacter",name,MARVEL_ROLE_GUID,1);
    if(!f)return false;
    MarvelCookedGuid key=f->value.guid[0];
    if(!memcmp(key.identity,zero,16))return true;
    MarvelStage01RoomOwner *r=(MarvelStage01RoomOwner *)s->actor->room;
    const MarvelStage01TypedActor *source=marvel_stage01_typed_actor(r->plan->catalog,key);
    SceneObject *actual=NULL;
    if(!s->runtime->ops->read_registry_handle(s->runtime->ops->ctx,s,key,&actual))return false;
    if(!source)return actual==NULL; /* original real dangling source handles */
    if(source->is_texture)return false;
    size_t source_ordinal=(size_t)(source-r->plan->catalog->objects);
    for(size_t i=0;i<(r->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF?r->plan->join_count:r->receipt_count);++i){
        const MarvelStage01ActorJoin*j=r->plan->joins+i;
        if(j->source_ordinal!=source_ordinal)continue;
        SceneObject *member=NULL;const MarvelStage01ActorReceipt *row=r->storage.receipts+i;
        if(!row->actor_id||!row->admitted_row||!marvel_scene_identity_resolve(&r->identities,row->actor_id,&member)||
           !member||member!=actual||member->kind!=j->native_kind)return false;
        if(r->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF&&
           !marvel_stage01_room_verify_actor_join(r,r->scene,i,row->admitted_row,member))return false;
        /* Original generic GetObject<Pickup> returns null for
         * genuinely wrong typed actual source body. TriggerHandle
         * reads GameObject2d directly. */
        if(pickup&&member->kind!=OBJ_PICKUP)return true;
        return s->runtime->ops->send_registry_message&&s->runtime->ops->send_registry_message(s->runtime->ops->ctx,s,member,10);
    }
    return false;
}
static bool setup_enemy_spawner(MarvelStage01SubtypeActor*s)
{
    s->source_spawner=NULL;
    const MarvelCookedRoleField*f=field(s,"Enemy","SpawnerHandle",MARVEL_ROLE_GUID,1);
    if(!f)return false;
    const MarvelCookedGuid id=f->value.guid[0];if(!memcmp(id.identity,(MarvelCookedGuid){0}.identity,16))return true;
    SceneObject*actual=NULL;
    if(!s->runtime->ops->read_registry_handle(s->runtime->ops->ctx,s,id,&actual))return false;
    const MarvelStage01TypedActor*a=marvel_stage01_typed_actor(s->actor->room->plan->catalog,id);
    /* Original Enemy.SetupSpawner nulls field then tests actual
     * source object is AnimatedEnemySpawner. Five positively absent
     * handles and two actual Breakable targets exist in original.
     * Actual missing scoped row is refused by registry reader above. */
    if(!a)return !actual;
    if(!actual)return false;
    if(a->type!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER)return actual->kind!=OBJ_MARVEL_ENEMY_SPAWNER;
    if(actual->kind!=OBJ_MARVEL_ENEMY_SPAWNER)return false;
    if(!marvel_stage01_live_factory_setup_enemy_spawner(s->runtime->factory,s->actor))return false;
    MarvelStage01LiveFactoryOwner*factory=s->runtime->factory;
    for(size_t i=0;i<factory->spawner_count;++i)if(&factory->spawners[i].obj==actual){
      MarvelStage01LiveSpawner*v=factory->spawners+i;
      if(v->enemy!=s->actor||!marvel_stage01_live_spawner_matches(v,actual))return false;
      s->source_spawner=v;return true;}
    return false;
}
static bool after_reset(void *opaque,MarvelStage01LiveCharacter *a)
{
    MarvelStage01SubtypeActor*s=find(opaque,a);if(!s||!s->init_complete)return fail(s);
    s->npc_death_fx=NULL;s->npc_fall_in_hole_sound_played=false;
    if(!npc_recipient(s,"PickupToDropHandle",true)||!npc_recipient(s,"TriggerHandle",false))return fail(s);
    Character*c=&a->native.common;
    if(enemy(s)){
        Enemy *e=&a->native.enemy;s->debug_text_offset_y=-96;e->koInstigator=NULL;
        if(!setup_enemy_spawner(s)||
           !visit(s,MARVEL_SUB_ENEMY_RESET_CURRENT_ATTACK_STEP,0))return fail(s);
        e->hasEnteredCombat=false;
        if(a->base.body_present){
            c->collisionType=4;c->collisionMask=1;
            if(!s->runtime->ops->read_enemy_passive_speed(s->runtime->ops->ctx,s,&c->affectedByPassiveSpeed))return fail(s);
        }
        if(!visit(s,MARVEL_SUB_ENEMY_SETUP_ATTACKS_AND_RESET_INSTANCES,0))return fail(s);
        e->isActiveInWave=true;e->combatRingUpdateTimer=e->attackCooldownTimer=0;e->slot=NULL;e->target=NULL;
        e->wantsToReleaseCurrentSlot=e->preferGrabSlot=false;
        if(!scalar(s,"Enemy","BlockPreventiveTimer",&s->block_timer))return fail(s);
        s->next_attack_delay=0;s->grudge_reaction_active=false;
        bool reinforce=false;
        if(!flag(s,"Enemy","ReinforcedArmorStartActive",&reinforce))return fail(s);
        if(reinforce){
            if(!integer(s,"Enemy","ReinforcedArmorStartMaxHP",&a->base.reinforced_max_hp)||
               !integer(s,"Enemy","ReinforcedArmorStartRepairDamageThreshold",&a->base.reinforced_repair_threshold)||
               !scalar(s,"Enemy","ReinforcedArmorStartRepairTimeLimit",&a->base.reinforced_repair_limit))return fail(s);
            a->base.reinforced_hp=a->base.reinforced_max_hp;
        }
        if(!visit(s,MARVEL_SUB_ENEMY_RESET_MOVEMENT_AND_FLYING,0))return fail(s);
        s->proximity_timer=s->seek_failure_timer=s->movement_cooldown_timer=0;s->death_blink_started=false;
        if(!visit(s,MARVEL_SUB_ENEMY_RESET_ROAM_TIMER,0))return fail(s);
        s->burn_detonated=false;s->burn_recovery=s->burn_detonation=0;
        if(s->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
            float first,maximum;const MarvelCookedRoleField *f=field(s,"EnemyRusher","CooldownSpeedFactorRange",MARVEL_ROLE_F32,2);
            if(!f||!scalar(s,"EnemyRusher","ExtraAttackSpeedStart",&first)||!scalar(s,"EnemyRusher","ExtraAttackSpeedMax",&maximum))return fail(s);
            s->rusher_first_attack=true;s->rusher_flipped=c->obj.flipped;s->rusher_extra_speed=fminf(first,maximum);
            s->rusher_cooldown_factor=f->value.floatv[0];s->rusher_spawn_delay=0;s->rusher_current_drop_count=0;
            /* Actual source Character.StopAnimation (primary+overlay)
             * belongs to ResetShadow visit, not an extra native stop. */
            if(!visit(s,MARVEL_SUB_RUSHER_RESET_SHADOW,0)||!marvel_stage01_common_actor_set_body_enabled(&a->base,false))return fail(s);
            c->collideWithBoundaryX=c->collideWithBoundaryY=false;
        }else if(s->type==MARVEL_COOKED_STAGE_BEETLE){
            if(a->base.body_present)c->collisionMask|=1024u;
            c->cameraMarginOverrideX=0;
            if(!visit(s,MARVEL_SUB_BOSS_RESET_SUMMONS_AND_AUDIO,0))return fail(s);
            c->collideWithCameraTop=false;s->beam_starting=s->beam_recovering=false;
        }
    }else{
        Breakable*b=&a->native.breakable;
        if(!s->runtime->ops->read_autoscroll_level(s->runtime->ops->ctx,s,&s->is_autoscroll))return fail(s);
        b->deathInstigator=NULL;
        if(a->base.body_present){
            bool playfield=false,use_gravity=false;
            if(!flag(s,"Breakable","IsPlayfield",&playfield)||!flag(s,"Breakable","UseGravity",&use_gravity))return fail(s);
            c->collisionType=playfield?129:128;c->collisionMask=playfield?0:1;
            if(playfield)c->affectedByPassiveSpeed=false;
            c->accel=(Vec3){0,0,use_gravity?c->cls->gravityAcceleration:0};
            c->maxSpeed=(Vec3){0,0,use_gravity?c->cls->gravityMaxSpeed:0};c->speed=(Vec3){0,0,0};
        }
        const MarvelCookedRoleField*f=field(s,"Breakable","ManualAnimationOffset",MARVEL_ROLE_F32,3);
        if(!f)return fail(s);
        a->base.animated.animation_offset=(Vec3){f->value.floatv[0],f->value.floatv[1],f->value.floatv[2]};
        b->bumpBounceCounter=b->bumpBounceMaxCount=0;b->bumpBlinkAwayDelay=b->bumpBounceAngleOffset=b->bumpCooldown=0;
        b->bumpBaseSpeed[0]=b->bumpBaseSpeed[1]=b->bumpDirection[0]=b->bumpDirection[1]=0;
        b->destroyOnLanding=b->hasLanded=false;s->death_blink_started=false;
        if(!visit(s,MARVEL_SUB_BREAKABLE_RESET_SPAWNER_AND_STATE,0))return fail(s);
        if(s->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE&&!visit(s,MARVEL_SUB_BREAKABLE_RESET_CUBE_SAVE,0))return fail(s);
    }
    return true;
}
static bool post_reset(void *o,MarvelStage01LiveCharacter*a){return visit(find(o,a),MARVEL_SUB_POST_RESET,0);}
static bool pre(void *o,MarvelStage01LiveCharacter*a){return visit(find(o,a),MARVEL_SUB_PRE_TICK,0);}
static bool tick(void *o,MarvelStage01LiveCharacter*a,float dt){return visit(find(o,a),MARVEL_SUB_TICK,dt);}
static bool post(void *o,MarvelStage01LiveCharacter*a,float dt){return visit(find(o,a),MARVEL_SUB_POST_TICK,dt);}
static bool message(void *o,MarvelStage01LiveCharacter*a,SceneObject*sender,int type,const void*param)
{MarvelStage01SubtypeActor*s=find(o,a);return s&&s->runtime->ops->message(s->runtime->ops->ctx,s,sender,type,param);}
static void fault(void *o,MarvelStage01LiveCharacter*a){MarvelStage01SubtypeActor*s=find(o,a);if(s)fail(s);else if(o)((MarvelStage01SubtypeRuntime*)o)->failed=true;}
bool marvel_stage01_subtype_runtime_configure(MarvelStage01SubtypeRuntime *r,MarvelStage01CommonRuntime *common,
    const MarvelCommonRuntimeClassOps *co,MarvelStage01LiveFactoryOwner *factory,MarvelNativeAttackOwner *att,
    const MarvelStage01SubtypeOps *ops,MarvelStage01SubtypeActor *actors,size_t n)
{
    if(!r||r->configured||!common||!co||!factory||!att||!ops||!ops->ctx||
       !ops->effective_inputs||!ops->owns_effective_source_class||!ops->visit||!ops->read_tougher_enemies||
       !ops->read_enemy_passive_speed||!ops->read_autoscroll_level||!ops->read_registry_handle||!ops->add_group_pool||!ops->owns_group_pool||
       !ops->message||!ops->fault||!ops->send_registry_message||!actors||!factory->room||
       (factory->room->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF?n<factory->character_count:n<224)||
       !marvel_native_attack_owner_still_live(att))return false;
    for(size_t i=0;i<n;++i)if(actors[i].actor)return false;
    r->common=common;r->common_class_ops=co;r->factory=factory;r->attacks=att;r->ops=ops;r->actors=actors;r->capacity=n;
    r->live_ops=(MarvelStage01LiveCharacterOps){.ctx=r,.prepare_actual=prepare_actual,.owns_actual=owns_actual,
        .before_init=before_init,.after_init=after_init,.before_reset=before_reset,.after_reset=after_reset,.after_post_reset=post_reset,
        .pre_tick=pre,.tick=tick,.post_tick=post,.message=message,.fault=fault};
    r->configured=true;return true;
}
