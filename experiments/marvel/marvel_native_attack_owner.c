#include "marvel_native_attack_owner.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static bool bytes_eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(&a,&b,sizeof a);}
static bool copystr(char*dst,size_t n,MarvelCookedBytes a){
    if(a.size&&(!a.data||memchr(a.data,0,a.size)))return false;
    memset(dst,0,n);
    /* Native fixed string cannot represent all actual authored names.
     * Keep the complete original in catalog; empty native field is a
     * deliberate unrepresentable sentinel, never truncate/alias. All
     * product name/animation/projectile lookup must use typed owner. */
    if(a.size>=n)return true;
    if(a.size)memcpy(dst,a.data,a.size);
    return true;
}
static int native_class(MarvelCookedAttackClass c){
 switch(c){case MARVEL_ATTACK_PLAIN:return ATTACK_CLASS_BASE;
 case MARVEL_ATTACK_MELEE:return ATTACK_CLASS_MELEE;
 case MARVEL_ATTACK_ENEMY:return ATTACK_CLASS_ENEMY;
 case MARVEL_ATTACK_PLAYER:return ATTACK_CLASS_PLAYER;
 case MARVEL_ATTACK_PROJECTILE:return ATTACK_CLASS_PROJECTILE;default:return -1;}
}
static int native_effect(int32_t x){
 /* Original enum has extra IsArmorNoGrab=2, not native no-KO. */
 switch(x){case 0:return ATTACKER_EFFECT_NONE;case 1:return ATTACKER_EFFECT_ARMOR;
 case 3:return ATTACKER_EFFECT_ARMOR_NO_KO;case 4:return ATTACKER_EFFECT_INVINCIBLE;
 default:return INT32_MIN;}
}
static int native_direction(int32_t x){
 switch(x){case 0:return HIT_DIR_FACING;case 1:return HIT_DIR_INV_FACING;
 case 2:return HIT_DIR_RELATIVE_TO_PIVOT;case 3:return HIT_DIR_DISPLACEMENT;
 case 4:return HIT_DIR_VICTIM_BACKWARDS;case 5:return HIT_DIR_ALWAYS_LEFT;
 case 6:return HIT_DIR_ALWAYS_RIGHT;default:return INT32_MIN;}
}
/* Direct exact representable native fields only; full original type,
 * six groups, all projectile steps and remaining authored values stay in
 * the retained typed row. Unsupported stock combat operation is blocked:
 * damageType sentinel and no synthesized knockdown or next attacks. */
static bool project(const MarvelCookedAttackRow*a,LvlAttack*b){
 memset(b,0,sizeof *b);
 b->cls=native_class(a->kind);if(b->cls<0||!copystr(b->name,sizeof b->name,a->name))return false;
 b->attackerEffect=native_effect(a->attacker_effect);b->hitDirectionType=native_direction(a->hit_direction);
 b->damageType=INT32_MIN;b->nextMovingAttack=b->nextStationaryAttack=b->projectileAttack=-1;
 b->attackerVerticalImpulseOnHit=a->attacker_vimpulse_on_hit;b->attackerHorizontalSpeedFactorOnHit=a->attacker_hspeed_on_hit;
 b->damage=a->damage;b->damagePlayer=a->damage_player;b->damageProperties=a->damage_properties;
 b->multiHitCount=a->multi_hit_count;b->multiHitDelay=a->multi_hit_delay;
 b->depth=(Range){a->depth[0],a->depth[1]};b->cameraShakeIntensity[0]=a->shake_xy[0];
 b->cameraShakeIntensity[1]=a->shake_xy[1];b->cameraShakeDuration=a->shake_seconds;
 b->multiHitInfinite=a->multi_hit_infinite;b->multiHitBossOnly=a->multi_hit_boss_only;
 if(a->kind==MARVEL_ATTACK_MELEE||a->kind==MARVEL_ATTACK_PLAYER||a->kind==MARVEL_ATTACK_ENEMY){
    const MarvelCookedAttackGroup*g=&a->group[MARVEL_ATTACK_NORMAL];
    if(!copystr(b->anim,sizeof b->anim,g->start)||!copystr(b->animLoop,sizeof b->animLoop,g->loop)||
       !copystr(b->animRecovery,sizeof b->animRecovery,g->recovery))return false;
    b->homingRadius=a->homing_radius;b->homingLength=a->homing_length;
    b->displacement=(Impulse){a->horizontal_impulse[0],a->horizontal_impulse[1]};
    b->keepCurrentSpeedDuringAntic=a->keep_antic_speed;b->displacementStopOnImpact=a->stop_displacement_on_impact;
 }
 if(a->kind==MARVEL_ATTACK_ENEMY){
  b->canInitiateGrab=a->tail.enemy.can_initiate_grab;b->shouldChangeTargetOnStart=a->tail.enemy.retarget;
  b->shouldFaceTarget=a->tail.enemy.face;
 }else if(a->kind==MARVEL_ATTACK_PLAYER){
  b->isCancelable=a->tail.player.cancelable;b->isJumpCancellable=a->tail.player.jump_cancelable;
  b->vacuumForce=a->tail.player.vacuum_force;b->vacuumRadius=a->tail.player.vacuum_radius;
 }else if(a->kind==MARVEL_ATTACK_PROJECTILE){
  if(!copystr(b->projectilePath,sizeof b->projectilePath,a->tail.projectile.path))return false;
  memcpy(b->projAcceleration,a->tail.projectile.acceleration,sizeof b->projAcceleration);
  memcpy(b->projSpeed,a->tail.projectile.speed,sizeof b->projSpeed);
  memcpy(b->projMaxSpeed,a->tail.projectile.max_speed,sizeof b->projMaxSpeed);
  b->applyGameGravityAndMaxSpeed=a->tail.projectile.apply_game_gravity;
  b->isProjectileDirFromMaxSpeed=a->tail.projectile.direction_from_max_speed;
  b->canFriendlyFire=a->tail.projectile.can_friendly_fire;b->canHurtOwner=a->tail.projectile.can_hurt_owner;
 }
 return true;
}
static void le32(uint8_t*p,uint32_t v){for(size_t i=0;i<4;i++)p[i]=(uint8_t)(v>>(8*i));}
static bool damage(void*u,size_t i,const MarvelCookedDamageType*d){
 MarvelNativeAttackOwner*o=u;
 if(i!=o->damage_count||i>=4096)return false;
 o->damages[o->damage_count++]=*d;return true;
}
static bool knockdown(void*u,size_t i,const MarvelCookedKnockdownType*d){
 MarvelNativeAttackOwner*o=u;
 if(i!=o->knockdown_count||i>=4096)return false;
 o->knockdowns[o->knockdown_count++]=*d;return true;
}
static bool emitted_pack(void*u,const void*p,MarvelCookedBytes*b,const void**c){
 MarvelNativeAttackOwner*o=u;if(p!=o||!o->emitted)return false;*b=(MarvelCookedBytes){o->emitted,o->bytes};*c=&o->catalog;return true;}
static bool mounted_pack(void*u,const void*p,MarvelCookedBytes*b,size_t*n){
 MarvelNativeAttackOwner*o=u;if(p!=&o->list||!o->mounted||o->list.attacks!=(const AttackStats*)(o->mounted+12))return false;
 *b=(MarvelCookedBytes){o->mounted,o->bytes};*n=(size_t)o->list.count;return true;}
static bool count(void*u,const void*p,size_t*n){MarvelNativeAttackOwner*o=u;if(p!=&o->catalog)return false;*n=o->catalog.count;return true;}
static bool source_row(void*u,const void*p,size_t i,MarvelAttackLineageKey*k){
 MarvelNativeAttackOwner*o=u;if(p!=&o->catalog||i>=o->catalog.count||o->rows[i].source_ordinal!=i)return false;
 *k=(MarvelAttackLineageKey){o->rows[i].row.id,o->rows[i].row.kind};return true;}
static bool resolve_source(void*u,const void*p,MarvelCookedGuid id,size_t*first,bool*unique){
 MarvelNativeAttackOwner*o=u;if(p!=&o->catalog)return false;
 size_t matches=0;for(size_t i=0;i<o->catalog.count;i++)if(guid_eq(id,o->rows[i].row.id)){
  if(!matches)*first=i;
  matches++;
 }
 *unique=matches==1;return matches!=0;}
static bool emitted_row(void*u,const void*p,size_t i,MarvelAttackEmissionObservation*a){
 MarvelNativeAttackOwner*o=u;if(p!=o||i>=o->catalog.count)return false;*a=o->append[i];return true;}
static bool reverse(void*u,const void*p,size_t source,size_t*ord,bool*unique){
 MarvelNativeAttackOwner*o=u;if(p!=o)return false;
 size_t n=0;for(size_t i=0;i<o->catalog.count;i++)if(o->append[i].source_ordinal==source){if(!n)*ord=i;n++;}
 *unique=n==1;return n!=0;}
static bool class_matches(void*u,const void*p,MarvelCookedAttackClass c,bool*ok){
 MarvelNativeAttackOwner*o=u;const AttackStats*a=p;
 if(!o->mounted||!a)return false;
 *ok=(a->cls==native_class(c));return true;}
void marvel_native_attack_owner_release(MarvelNativeAttackOwner*o){
 if(!o)return;
 free(o->emitted);free(o->mounted);free(o->append);free(o->rows);free(o->damages);free(o->knockdowns);free(o->fx_requirements);free(o->setup_steps);
 memset(o,0,sizeof *o);
}
static bool build_requirements(MarvelNativeAttackOwner*o);
static bool build_setup_steps(MarvelNativeAttackOwner*o)
{
 size_t total=0;
 for(size_t i=0;i<o->catalog.count;i++){
  const MarvelCookedAttackRow*r=&o->rows[i].row;
  if(r->projectile_count>SIZE_MAX-total)return false;
  total+=r->projectile_count;
 }
 if(total>SIZE_MAX/sizeof *o->setup_steps)return false;
 o->setup_steps=calloc(total?total:1,sizeof *o->setup_steps);if(!o->setup_steps)return false;
 size_t at=0;
 for(size_t i=0;i<o->catalog.count;i++){
  const MarvelCookedAttackRow*r=&o->rows[i].row;
  MarvelCookedReader rd={r->projectile_steps,0};
  for(size_t j=0;j<r->projectile_count;j++){
   MarvelCookedProjectileStep step;size_t begin=rd.at;
   if(!marvel_cooked_attack_projectile_step(&rd,&step))return false;
   o->setup_steps[at++]=(MarvelOriginalProjectileSetupStep){.source_row=i,.source_step=j,
       .exact_source={rd.bytes.data+begin,rd.at-begin},.final_id=step.derived_id,.found_ordinal=SIZE_MAX};
  }
  if(rd.at!=rd.bytes.size)return false;
 }
 o->setup_step_count=at;return at==total;
}
bool marvel_native_attack_owner_prepare(MarvelNativeAttackOwner*o,MarvelCookedBytes a,MarvelCookedBytes g){
 if(!o||o->rows||o->mounted||!a.data||!g.data)return false;
 o->rows=calloc(4096,sizeof *o->rows);o->damages=calloc(4096,sizeof *o->damages);o->knockdowns=calloc(4096,sizeof *o->knockdowns);
 if(!o->rows||!o->damages||!o->knockdowns||!marvel_cooked_attack_catalog_read(a,o->rows,4096,&o->catalog))goto fail;
 MarvelCookedGameSettingsOps gs={.ctx=o,.damage=damage,.knockdown=knockdown};
 if(marvel_cooked_game_settings_read(g,&gs,&o->globals,NULL)!=MARVEL_GAME_SETTINGS_OK||
    o->globals.damage_count!=o->damage_count||o->globals.knockdown_count!=o->knockdown_count)goto fail;
 o->settings_source=g;
 size_t n=o->catalog.count;
 if(n>INT32_MAX||n>(SIZE_MAX-12)/sizeof(LvlAttack))goto fail;
 o->bytes=12+n*sizeof(LvlAttack);o->emitted=malloc(o->bytes);o->mounted=malloc(o->bytes);
 o->append=calloc(n,sizeof *o->append);
 if(!o->emitted||!o->mounted||!o->append)goto fail;
 le32(o->emitted,0x4b544154);le32(o->emitted+4,1);le32(o->emitted+8,(uint32_t)n);
 size_t write=12,ord=0;
 for(size_t i=0;i<n;i++){
  LvlAttack row;
  if(!project(&o->rows[i].row,&row))goto fail;
  memcpy(o->emitted+write,&row,sizeof row);
  o->append[ord]=(MarvelAttackEmissionObservation){i,ord,{o->rows[i].row.id,o->rows[i].row.kind}};
  write+=sizeof row;ord++;
 }
 if(write!=o->bytes||ord!=n)goto fail;
 memcpy(o->mounted,o->emitted,o->bytes);
 o->list=(AttackList){(const AttackStats*)(o->mounted+12),(int)n};
 o->lineage_ops=(MarvelAttackLineageOps){o,emitted_pack,mounted_pack,count,source_row,resolve_source,emitted_row,reverse,class_matches};
 if(marvel_attack_lineage_mount(MARVEL_ATTACK_LINEAGE_SELECTED_TYPED,o,&o->list,&o->lineage_ops,&o->lineage)!=MARVEL_ATTACK_LINEAGE_OK)goto fail;
 for(size_t i=0;i<n;i++){
  MarvelAttackEmissionObservation edge;
  if(marvel_attack_lineage_verify_occurrence(&o->lineage,i,&o->list.attacks[i],&edge)!=MARVEL_ATTACK_LINEAGE_OK)goto fail;
 }
 if(!build_requirements(o)||!build_setup_steps(o))goto fail;
 o->mounted_exact=true;return true;
fail:marvel_native_attack_owner_release(o);return false;
}
static const MarvelCookedDamageType*damage_type(const MarvelNativeAttackOwner*o,MarvelCookedBytes key){
 if(!key.size)return NULL;
 const MarvelCookedDamageType*match=NULL;
 for(size_t i=0;i<o->damage_count;i++)if(bytes_eq(key,o->damages[i].name))match=o->damages+i;
 return match;
}
static bool init_row_count(const MarvelNativeAttackOwner*o,const MarvelCookedAttackOccurrence*a,size_t*visits){
 const MarvelCookedDamageType*d=damage_type(o,a->row.damage_type);
 if(!d)return true; /* Original empty or missing type returns null. */
 if(d->slowed_fx.size){if(!o->ops->add_original_fx_pool(o->ops->ctx,d->slowed_fx,d->slowed_fx_pool,true))return false;if(visits)++*visits;}
 if(d->cosmic_hold_fx.size){if(!o->ops->add_original_fx_pool(o->ops->ctx,d->cosmic_hold_fx,d->cosmic_hold_fx_pool,true))return false;if(visits)++*visits;}
 return true;
}
static bool require_pool(MarvelNativeAttackOwner*o,MarvelCookedBytes key,int32_t size){
 if(!key.size)return true;
 for(size_t i=0;i<o->fx_requirement_count;i++){
  const MarvelAttackFXRequirement*r=o->fx_requirements+i;
  if(r->size==size&&r->persistent&&bytes_eq(r->key,key))return true;
 }
 if(o->fx_requirement_count>=o->fx_requirement_capacity)return false;
 o->fx_requirements[o->fx_requirement_count++]=(MarvelAttackFXRequirement){key,size,true};return true;
}
static bool build_requirements(MarvelNativeAttackOwner*o){
 if(o->damage_count>SIZE_MAX/2||o->damage_count*2>SIZE_MAX/sizeof *o->fx_requirements)return false;
 o->fx_requirement_capacity=o->damage_count*2;
 o->fx_requirements=calloc(o->fx_requirement_capacity?o->fx_requirement_capacity:1,sizeof *o->fx_requirements);
 if(!o->fx_requirements)return false;
 for(size_t i=0;i<o->catalog.count;i++){
  const MarvelCookedDamageType*d=damage_type(o,o->rows[i].row.damage_type);
  if(d&&(!require_pool(o,d->slowed_fx,d->slowed_fx_pool)||!require_pool(o,d->cosmic_hold_fx,d->cosmic_hold_fx_pool)))return false;
 }
 return true;
}
bool marvel_native_attack_owner_published_live(const MarvelNativeAttackOwner*o){
 return o&&o->mounted_exact&&o->ops&&o->source_generation&&
  o->ops->owns_original_globals(o->ops->ctx,o->catalog.source,o->settings_source,o->source_generation);
}
bool marvel_native_attack_owner_publish_source(MarvelNativeAttackOwner*o,const MarvelNativeAttackOwnerOps*ops,uint64_t g){
 if(!o||!o->mounted_exact||o->ops||!g||!ops||!ops->owns_original_globals||
    !ops->add_original_fx_pool||!ops->owns_registered_fx_pool||
    !ops->owns_original_globals(ops->ctx,o->catalog.source,o->settings_source,g)||
    !o->fx_requirements||o->fx_requirement_count>o->fx_requirement_capacity||!o->setup_steps)return false;
 o->ops=ops;o->source_generation=g;return true;
}
bool marvel_native_attack_owner_init(MarvelNativeAttackOwner*o,const MarvelNativeAttackOwnerOps*ops,uint64_t g){
 if(!o||o->init_started)return false;
 if(!o->ops&&!marvel_native_attack_owner_publish_source(o,ops,g))return false;
 if(o->ops!=ops||o->source_generation!=g||!marvel_native_attack_owner_published_live(o))return false;
 /* Original Load.Init and independently reachable Setup may interleave.
  * Visit proof belongs to this pass, not every shared AddPool callback. */
 o->init_started=true;
 for(size_t i=0;i<o->catalog.count;i++)if(!init_row_count(o,o->rows+i,&o->load_init_pool_visits))return false;
 o->init_complete=true;
 if(!marvel_native_attack_owner_still_live(o)){o->init_complete=false;return false;}
 return true;
}
bool marvel_native_attack_owner_still_live(const MarvelNativeAttackOwner*o){
 if(!o||!o->mounted_exact||!o->init_complete||!o->ops||!o->source_generation||
    !o->ops->owns_original_globals(o->ops->ctx,o->catalog.source,o->settings_source,o->source_generation))return false;
 if(!o->fx_requirements||o->fx_requirement_count>o->fx_requirement_capacity)return false;
 for(size_t i=0;i<o->fx_requirement_count;i++){
    const MarvelAttackFXRequirement*r=o->fx_requirements+i;
    if(!o->ops->owns_registered_fx_pool(o->ops->ctx,r->key,r->size,r->persistent))return false;
 }
 return true;
}
static bool peek_occurrence(const MarvelNativeAttackOwner*o,const MarvelCookedAttackOccurrence*a,size_t*ord,const AttackStats**row){
 size_t i;bool unique;
 if(!reverse((void*)o,o,a->source_ordinal,&i,&unique)||!unique||i>=(size_t)o->list.count)return false;
 const AttackStats*p=&o->list.attacks[i];MarvelAttackEmissionObservation edge;
 if(marvel_attack_lineage_verify_occurrence(&o->lineage,i,p,&edge)!=MARVEL_ATTACK_LINEAGE_OK||
   edge.source_ordinal!=a->source_ordinal)return false;
 *ord=i;*row=p;return true;
}
static bool get_occurrence(const MarvelNativeAttackOwner*o,const MarvelCookedAttackOccurrence*a,size_t*ord,const AttackStats**row){
 return peek_occurrence(o,a,ord,row)&&init_row_count(o,a,NULL);
}
static bool empty_guid(MarvelCookedGuid id){MarvelCookedGuid z={{0}};return guid_eq(id,z);}
static const MarvelCookedAttackOccurrence*setup_target(const MarvelNativeAttackOwner*o,MarvelCookedGuid id){
 if(empty_guid(id))return NULL;
 for(size_t i=0;i<o->catalog.count;i++)if(guid_eq(id,o->rows[i].row.id))return o->rows+i;
 return NULL;
}
static bool melee(const MarvelCookedAttackRow*r){
 return r->kind==MARVEL_ATTACK_MELEE||r->kind==MARVEL_ATTACK_ENEMY||r->kind==MARVEL_ATTACK_PLAYER;
}
bool marvel_native_attack_owner_setup_live(const MarvelNativeAttackOwner*o,const MarvelOriginalAttackSetupReceipt*r){
 if(!marvel_native_attack_owner_published_live(o)||!o->setup_loaded||r!=&o->setup_receipt||r->owner!=o||r->source_generation!=o->source_generation||
    r->row_visits!=o->catalog.count||r->step_visits!=o->setup_step_count)return false;
 size_t at=0,melees=0,nonempty=0,resolved=0,pools=0;
 for(size_t i=0;i<o->catalog.count;i++){
  const MarvelCookedAttackRow*a=&o->rows[i].row;
  if(melee(a))melees++;
  if(a->projectile_count)nonempty++;
  MarvelCookedReader rd={a->projectile_steps,0};
  for(size_t j=0;j<a->projectile_count;j++){
   if(at>=o->setup_step_count)return false;
   const MarvelOriginalProjectileSetupStep*s=o->setup_steps+at++;
   size_t begin=rd.at;MarvelCookedProjectileStep step;
   if(!marvel_cooked_attack_projectile_step(&rd,&step)||!s->setup_visited||s->source_row!=i||s->source_step!=j||
      s->exact_source.data!=rd.bytes.data+begin||s->exact_source.size!=rd.at-begin||!guid_eq(s->final_id,step.derived_id))return false;
   const MarvelCookedAttackOccurrence*t=setup_target(o,step.derived_id);
   size_t ord=SIZE_MAX;const AttackStats*p=NULL;
   if(t){
    if(!peek_occurrence(o,t,&ord,&p))return false;
    const MarvelCookedDamageType*d=damage_type(o,t->row.damage_type);
    if(d){if(d->slowed_fx.size){pools++;if(!o->ops->owns_registered_fx_pool(o->ops->ctx,d->slowed_fx,d->slowed_fx_pool,true))return false;}
      if(d->cosmic_hold_fx.size){pools++;if(!o->ops->owns_registered_fx_pool(o->ops->ctx,d->cosmic_hold_fx,d->cosmic_hold_fx_pool,true))return false;}}
    if(t->row.kind!=MARVEL_ATTACK_PROJECTILE)p=NULL;
   }
   if(s->found_ordinal!=ord||s->projectile!=p)return false;
   if(p)resolved++;
  }
  if(rd.at!=rd.bytes.size)return false;
 }
 return at==o->setup_step_count&&r->melee_rows==melees&&r->nonempty_rows==nonempty&&r->resolved==resolved&&r->pool_visits==pools;
}
bool marvel_native_attack_owner_setup(MarvelNativeAttackOwner*o,const MarvelOriginalAttackSetupOps*ops,bool force,const MarvelOriginalAttackSetupReceipt**out){
 if(!out||!marvel_native_attack_owner_published_live(o)||!ops||!ops->owns_reached_setup||force||
    !ops->owns_reached_setup(ops->ctx,o,force))return false;
 if(o->setup_loaded){
  if(o->setup_ops!=ops||!marvel_native_attack_owner_setup_live(o,&o->setup_receipt))return false;
  *out=&o->setup_receipt;return true;
 }
 if(o->setup_started)return false;
 o->setup_started=true;o->setup_ops=ops;
 MarvelOriginalAttackSetupReceipt r={.owner=o,.source_generation=o->source_generation};
 /* Actual base AttackStats.Setup is empty, Melee/Enemy/Player
  * enumerate projectile children. The exact typed wrapper is already
  * present. GetAttack first GUID executes Init, then original isinst. */
 size_t at=0;
 for(size_t i=0;i<o->catalog.count;i++){
  const MarvelCookedAttackRow*a=&o->rows[i].row;r.row_visits++;
  if(!melee(a)&&a->projectile_count)return false;
  if(melee(a))r.melee_rows++;
  if(a->projectile_count)r.nonempty_rows++;
  for(size_t j=0;j<a->projectile_count;j++){
   if(at>=o->setup_step_count)return false;
   MarvelOriginalProjectileSetupStep*s=o->setup_steps+at++;
   if(s->source_row!=i||s->source_step!=j||s->setup_visited)return false;
   const MarvelCookedAttackOccurrence*t=setup_target(o,s->final_id);
   if(t){const AttackStats*p=NULL;size_t ord;
    if(!peek_occurrence(o,t,&ord,&p)||!init_row_count(o,t,&r.pool_visits))return false;
    s->found_ordinal=ord;
    if(t->row.kind==MARVEL_ATTACK_PROJECTILE){s->projectile=p;r.resolved++;}
   }
   s->setup_visited=true;r.step_visits++;
  }
 }
 if(at!=o->setup_step_count)return false;
 o->setup_receipt=r;o->setup_loaded=true;
 if(!marvel_native_attack_owner_setup_live(o,&o->setup_receipt)){o->setup_loaded=false;return false;}
 *out=&o->setup_receipt;return true;
}
static bool peek_named(const MarvelNativeAttackOwner*o,MarvelCookedBytes name,size_t*ord,const AttackStats**row){
 if(!ord||!row)return false;
 for(size_t i=0;i<o->catalog.count;i++)if(bytes_eq(o->rows[i].row.name,name))return peek_occurrence(o,o->rows+i,ord,row);
 *ord=SIZE_MAX;*row=NULL;return true;
}
bool marvel_native_attack_owner_peek_named_published(const MarvelNativeAttackOwner*o,MarvelCookedBytes name,size_t*ord,const AttackStats**row){
 return marvel_native_attack_owner_published_live(o)&&peek_named(o,name,ord,row);
}
bool marvel_native_attack_owner_peek_named(const MarvelNativeAttackOwner*o,MarvelCookedBytes name,size_t*ord,const AttackStats**row){
 return marvel_native_attack_owner_still_live(o)&&peek_named(o,name,ord,row);
}
static bool read_reference(const MarvelNativeAttackOwner*o,const MarvelCookedRoleField*f,
 MarvelStage01GlobalAttackCast cast,size_t*ord,const AttackStats**row){
 if(!ord||!row)return false;
 MarvelStage01GuidAttackSource s;
 MarvelStage01GuidAttackResult r=marvel_stage01_guid_attack_source(&o->catalog,f,cast,&s);
 if(r==MARVEL_GUID_ATTACK_EMPTY||r==MARVEL_GUID_ATTACK_MISSING){*ord=SIZE_MAX;*row=NULL;return true;}
 if(r==MARVEL_GUID_ATTACK_WRONG_CLASS){
  /* Original performs Init before cast. The unsupported native typed
   * cast is still a failed product proof, not an invented lookup. */
  if(!f||!f->width||f->width>3)return false;
  MarvelCookedGuid id=f->value.guid[f->width-1];
  for(size_t i=0;i<o->catalog.count;i++)if(guid_eq(id,o->rows[i].row.id)){
    size_t ignored;const AttackStats*p;(void)get_occurrence(o,o->rows+i,&ignored,&p);break;
  }
  return false;
 }
 return r==MARVEL_GUID_ATTACK_FOUND&&get_occurrence(o,s.occurrence,ord,row);
}
static bool read_named(const MarvelNativeAttackOwner*o,MarvelCookedBytes name,size_t*ord,const AttackStats**row){
 if(!ord||!row)return false;
 for(size_t i=0;i<o->catalog.count;i++)if(bytes_eq(o->rows[i].row.name,name))return get_occurrence(o,o->rows+i,ord,row);
 *ord=SIZE_MAX;*row=NULL;return true;
}
bool marvel_native_attack_owner_read(const MarvelNativeAttackOwner*o,const MarvelCookedRoleField*f,
 MarvelStage01GlobalAttackCast cast,size_t*ord,const AttackStats**row){
 return marvel_native_attack_owner_still_live(o)&&read_reference(o,f,cast,ord,row);
}
bool marvel_native_attack_owner_read_named(const MarvelNativeAttackOwner*o,MarvelCookedBytes name,size_t*ord,const AttackStats**row){
 return marvel_native_attack_owner_still_live(o)&&read_named(o,name,ord,row);
}
bool marvel_native_attack_owner_read_reached(const MarvelNativeAttackOwner*o,const MarvelCookedRoleField*f,
 MarvelStage01GlobalAttackCast cast,const MarvelOriginalAttackGetterOps*ops,size_t*ord,const AttackStats**row){
 if(!ord||!row||!marvel_native_attack_owner_published_live(o)||!ops||!ops->owns_reached_reference||
    !ops->owns_reached_reference(ops->ctx,o,f,cast))return false;
 size_t i;const AttackStats*p=NULL;
 if(!read_reference(o,f,cast,&i,&p)||!marvel_native_attack_owner_published_live(o)||
    !ops->owns_reached_reference(ops->ctx,o,f,cast))return false;
 *ord=i;*row=p;return true;
}
bool marvel_native_attack_owner_read_named_reached(const MarvelNativeAttackOwner*o,MarvelCookedBytes n,
 const MarvelOriginalAttackGetterOps*ops,size_t*ord,const AttackStats**row){
 if(!ord||!row||!marvel_native_attack_owner_published_live(o)||!ops||!ops->owns_reached_name||
    !ops->owns_reached_name(ops->ctx,o,n))return false;
 size_t i;const AttackStats*p=NULL;
 if(!read_named(o,n,&i,&p)||!marvel_native_attack_owner_published_live(o)||
    !ops->owns_reached_name(ops->ctx,o,n))return false;
 *ord=i;*row=p;return true;
}
