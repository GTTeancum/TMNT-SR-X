#include "marvel_stage01_native_hero_subclass.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
static MarvelCookedBytes text(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static const MarvelCookedRoleField*field(const MarvelStage01DetachedBody*b,const char*owner,const char*name)
{
 const MarvelStage01BodyInput*d=b->plan->lease->input;const MarvelCookedRoleField*f=NULL;
 for(size_t i=0;i<d->field_count;i++){const MarvelCookedRoleField*x=d->fields+i;
  if(!x->depth&&!strcmp(x->owner,owner)&&!strcmp(x->name,name)){if(f)return NULL;f=x;}}
 return f;
}
static bool named(MarvelNativeHeroSubclass*s,const char*f,const char*n,const MarvelOriginalAttackGetterOps*reached)
{
 if(s->id_count>=sizeof s->ids/sizeof s->ids[0]||(reached?!marvel_native_attack_owner_published_live(s->attacks):!marvel_native_attack_owner_still_live(s->attacks)))return false;
 MarvelNativeHeroCtorAttack*x=s->ids+s->id_count;const AttackStats*row=NULL;size_t ordinal=SIZE_MAX;
 if(!(reached?marvel_native_attack_owner_read_named_reached(s->attacks,text(n),reached,&ordinal,&row):marvel_native_attack_owner_read_named(s->attacks,text(n),&ordinal,&row)))return false;
 x->field=f;x->name=n;x->actual_row=row;x->native_ordinal=ordinal;
 if(row){
  const MarvelCookedAttackOccurrence*occ=NULL;
  for(size_t i=0;i<s->attacks->catalog.count;i++)if(marvel_cooked_string_equals(s->attacks->catalog.occurrences[i].row.name,n)){occ=&s->attacks->catalog.occurrences[i];break;}
  if(!occ)return false;x->constructor_id=occ->row.id;
 }else if(ordinal!=SIZE_MAX)return false; /* actual no name result stores original default empty GUID */
 x->initialized=true;++s->id_count;return true;
}
static bool list(MarvelNativeHeroSubclass*s,const char*n,bool serialized)
{
 if(s->list_count>=sizeof s->lists/sizeof s->lists[0])return false;
 MarvelNativeHeroCtorList*l=s->lists+s->list_count;l->field=n;l->constructed=true;
 if(serialized){l->authored=field(s->body,s->source->actual_type,n);if(!l->authored||l->authored->kind!=MARVEL_ROLE_LIST_COUNT)return false;
  /* Original empty List ctor then actual typed reader overwrites contents.
   * Authored immutable nested source rows retained separately; runtime list
   * starts with distinct owner before source constructor/deserializer. */

 }
 ++s->list_count;return true;
}
#define N(f,n) if(!named(s,f,n,reached))return false
#define L(f,a) if(!list(s,f,a))return false
static bool ctor(MarvelNativeHeroSubclass*s,MarvelStage01DetachedBody*b,const MarvelNativeAttackOwner*a,const MarvelOriginalAttackGetterOps*reached)
{
 const MarvelNativeHeroClassSpec*k=b?b->source_class:NULL;
 if(!s||s->ctor_complete||!b||!k||k!=marvel_native_hero_class_spec(b->plan->lease->input)||!a||(reached?!marvel_native_attack_owner_published_live(a):!marvel_native_attack_owner_still_live(a)))return false;
 s->body=b;s->source=k;s->attacks=a;s->rising_clip=-1;
 switch(k->kind){
 case MARVEL_NATIVE_HERO_NOVA:L("_novaForceAttacks",false);L("NovaForceAttacks",true);break;
 case MARVEL_NATIVE_HERO_SPIDERMAN:L("_comboTargetHistory",false);N("WebPullDeliveredAttack","PlayerWebPullDeliveredAttack");break;
 case MARVEL_NATIVE_HERO_BETARAYBILL:
  s->hammer_constructed=true;N("_tackleAttackHammer","BetaRayBillTackleAttackHammer");N("_attack1Hammer","BetaRayBillAttack1Hammer");
  N("_attack2Hammer","BetaRayBillAttack2Hammer");N("_attack3Hammer","BetaRayBillAttack3Hammer");N("_airAttackHammer","BetaRayBillAirAttackHammer");
  N("_attackFinisherHammer","BetaRayBillAttackFinisherHammer");L("_hammerCombo",false);break;
 case MARVEL_NATIVE_HERO_COSMICGHOSTRIDER:
  N("_powerHoldAttack","CosmicGhostRiderPowerHoldAttack");N("_attackRisingFollowUp","CosmicGhostRiderAttackRisingFollowUp");
  s->rope_constructed=s->tip_constructed=s->ray_constructed=s->distortion_list_constructed=true;s->priority_offset=-.00005f;
  s->slice_thickness=1;s->distortion_intensity=1.f;
  N("WebPullCapturedAttack","PlayerWebPullCapturedAttack");N("WebPullGrazedAttack","PlayerWebPullGrazedAttack");N("WebPullDeliveredAttack","PlayerWebPullDeliveredAttack");break;
 case MARVEL_NATIVE_HERO_PHOENIX:N("_powerMashAttack","PhoenixMashAttack");N("_fireModeTackleAttack","PhoenixFireTackle");N("_fireModeAirAttack","PhoenixFireAirAttack");break;
 case MARVEL_NATIVE_HERO_PHYLAVELL:N("_followUpPowerAttack","PhylaVellPowerAttack2");N("_powerAttack3","PhylaVellPowerAttack3");break;
 case MARVEL_NATIVE_HERO_ROCKET:s->rocket_max_repeats=1;s->rocket_history_size=3;L("_grenadeHistory",false);L("Grenades",true);break;
 case MARVEL_NATIVE_HERO_SHEHULK:L("_comboTargetHistory",false);break;
 case MARVEL_NATIVE_HERO_SILVERSURFER:s->surf_constructed=true;L("_comboTargetHistory",false);L("CosmicAwarenessParryAttack",true);break;
 case MARVEL_NATIVE_HERO_STORM:{const uint8_t c[3][4]={{99,212,229,255},{48,155,255,255},{60,98,223,255}};memcpy(s->storm_trail_colors,c,sizeof c);break;}
 case MARVEL_NATIVE_HERO_VENOM:N("_stompAttack","VenomStompAttack");N("_tackleAttackPassive","VenomPassiveTackle");N("_throwAttackPassive","VenomPassivePowerThrow1");N("_swingingKickAttackPassive","VenomPassiveSwingingKickAttack");L("_comboTargetHistory",false);break;
 case MARVEL_NATIVE_HERO_WOLVERINE:
  N("_powerMashAttack","PhoenixMashAttack");N("_blockChargeAttack","PlayerBlockChargedAttack");N("_wolverineSpecial","WolverineSpecialAttack");N("_wolverineSpecialFinisher","WolverineSpecialAttackFinisher");
  s->block_flash_constructed=true;memset(s->block_flash_colors[0],255,4);s->block_flash_alpha=.9f;s->block_flash_duration=.2f;
  s->passive_health_regen_amount=2;s->passive_health_regen_delay=1.f;break;
 case MARVEL_NATIVE_HERO_BLACKPANTHER:case MARVEL_NATIVE_HERO_CAPTAINAMERICA:case MARVEL_NATIVE_HERO_IRONMAN:break;
 default:return false;
 }
 if(k->init_kind==MARVEL_NATIVE_HERO_INIT_WEB){
  /* Actual concrete C# field constructors above, then WebUsingPlayer.ctor. */
  s->rope_constructed=s->tip_constructed=s->ray_constructed=s->distortion_list_constructed=true;s->priority_offset=-.00005f;s->slice_thickness=1;s->distortion_intensity=1.f;
  N("WebUsingPlayer.WebPullCapturedAttack","PlayerWebPullCapturedAttack");N("WebUsingPlayer.WebPullGrazedAttack","PlayerWebPullGrazedAttack");
 }
 s->ctor_complete=true;return true;
}
#undef N
#undef L
bool marvel_native_hero_subclass_ctor(MarvelNativeHeroSubclass*s,MarvelStage01DetachedBody*b,const MarvelNativeAttackOwner*a)
{return ctor(s,b,a,NULL);}
bool marvel_native_hero_subclass_ctor_reached(MarvelNativeHeroSubclass*s,MarvelStage01DetachedBody*b,const MarvelNativeAttackOwner*a,const MarvelOriginalAttackGetterOps*reached)
{return reached&&reached->owns_reached_name&&ctor(s,b,a,reached);}
bool marvel_native_hero_subclass_before_player_init(MarvelNativeHeroSubclass*s)
{
 if(!s||!s->ctor_complete||s->preinit_complete||!s->body)return false;
 MarvelStage01DetachedBody*b=s->body;const MarvelStage01BodyInput*d=b->plan->lease->input;
 /* Actual cooked source replaces initial empty serialized lists after
  * source constructors. Native per-body retained exact typed list rows. */
 for(size_t n=0;n<s->list_count;n++){
  MarvelNativeHeroCtorList*l=s->lists+n;if(!l->authored)continue;
  l->count=l->authored->value.count;l->capacity=l->count;
  for(size_t i=0;i<d->field_count;i++){const MarvelCookedRoleField*f=d->fields+i;if(f->depth&&!strcmp(f->list[0],l->field))++l->field_count;}
  if(l->field_count){l->items=calloc(l->field_count,sizeof *l->items);if(!l->items)return false;
    size_t j=0;for(size_t i=0;i<d->field_count;i++){const MarvelCookedRoleField*f=d->fields+i;if(f->depth&&!strcmp(f->list[0],l->field))l->items[j++]=*f;}}
  if(l->count&&!l->field_count)return false;
 }
 if(s->source->init_kind==MARVEL_NATIVE_HERO_INIT_SURF){
  const MarvelCookedRoleField*f=field(b,"SilverSurfer","RisingAttackAnim");char key[128];
  if(!s->surf_constructed||!f||f->kind!=MARVEL_ROLE_STRING||!f->value.text[0].data||!f->value.text[0].size||f->value.text[0].size>=sizeof key||!b->primary_view.native_anim)return false;
  memcpy(key,f->value.text[0].data,f->value.text[0].size);key[f->value.text[0].size]=0;
  s->rising_clip=animFind(b->primary_view.native_anim,key);if(s->rising_clip<0)return false;
  s->rising_source=&b->player.c.anim; /* actual BaseAnimationCollectionID.set_Source before Player.Init */
 }
 s->preinit_complete=true;return true;
}
bool marvel_native_hero_subclass_after_player_init(MarvelNativeHeroSubclass*s,MarvelStage01CommonRuntimeActor*a,const MarvelNativeHeroSubclassOps*ops)
{
 if(!s||!s->preinit_complete||s->init_complete||!s->body||!a||a->hero!=s->body)return false;
 MarvelStage01DetachedBody*b=s->body;const MarvelStage01BodyInput*d=b->plan->lease->input;
 switch(s->source->init_kind){
 case MARVEL_NATIVE_HERO_INIT_HAMMER:
  /* Actual BetaRayBill.Init: Overlay.Init(empty source Animator), CanTrackOwner=false,
   * AnimationSetPath=actual same primary asset, AddComponent. Native
   * animatorInit requires real set; empty source constructor retained by zeroed carrier. */
  if(!s->hammer_constructed||!b->primary_view.native_anim)return false;
  animatorInit(&s->extra_overlay,b->primary_view.native_anim);s->track_owner=false;s->extra_overlay_visible=s->extra_overlay.visible;
  if(!marvel_stage01_common_runtime_add_component(a,s))return false;s->extra_overlay_initialized=true;break;
 case MARVEL_NATIVE_HERO_INIT_CHAIN:{
  /* Actual CGR does NOT inherit WebUsingPlayer/WebSwing. Distinct chain
   * component, typed WebPullMaxLength converted to distortion max length,
   * source renderer ScreenSize is independently owned at reached call. */
  const MarvelCookedRoleField*f=field(b,"CosmicGhostRider","WebPullMaxLength");
  if(!s->rope_constructed||!s->tip_constructed||!s->ray_constructed||!s->distortion_list_constructed||!d->web_pull_can_activate||
     !f||f->kind!=MARVEL_ROLE_I32||f->width!=1||f->value.intv[0]<=0||f->value.intv[0]>32768||!b->web_view.native_anim||
     b->web_idle_clip<0||b->web_grazed_clip<0||!ops||!ops->read_original_renderer_size)return false;
  s->rope_max_length=(float)f->value.intv[0];s->distortion_axis=1;s->distortion_count=(size_t)f->value.intv[0];
  s->distortion_displacements=calloc(s->distortion_count,sizeof *s->distortion_displacements);if(!s->distortion_displacements)return false;
  animatorInit(&s->extra_overlay,b->web_view.native_anim);s->extra_overlay.visible=false;s->extra_overlay_visible=false;
  if(!marvel_stage01_common_runtime_add_component(a,s))return false;
  animatorInit(&b->web_tip,b->web_view.native_anim);s->extra_overlay_initialized=true;
  if(!ops->read_original_renderer_size(ops->ctx,b,&s->screen_width,&s->screen_height)||!isfinite(s->screen_width)||!isfinite(s->screen_height)||s->screen_width<=0||s->screen_height<=0)return false;
  break;}
 case MARVEL_NATIVE_HERO_INIT_ROCKET:
  /* Original RocketRacoon.Init exactly two persistent AddPool(8,true) in order. */
  if(!ops||!ops->add_original_rocket_pool||!ops->owns_original_rocket_pool||!d->rocket_attached_fx.size||!d->rocket_detached_fx.size||s->rocket_add_active||s->rocket_add_visits)return false;
  {const MarvelCookedBytes keys[]={d->rocket_attached_fx,d->rocket_detached_fx};
    for(size_t i=0;i<2;i++){
      s->rocket_add_active=true;s->reached_rocket_key=keys[i];
      bool ok=ops->add_original_rocket_pool(ops->ctx,b,keys[i],8,true)&&ops->owns_original_rocket_pool(ops->ctx,b,keys[i],8,true);
      s->rocket_add_active=false;s->reached_rocket_key=(MarvelCookedBytes){0};if(!ok)return false;++s->rocket_add_visits;
    }}break;
 case MARVEL_NATIVE_HERO_INIT_SURF:if(s->rising_source!=&b->player.c.anim||s->rising_clip<0) return false;break;
 case MARVEL_NATIVE_HERO_INIT_WEB:{
  if(!b->has_web||b->web_tip.set!=b->web_view.native_anim||!a->runtime)return false;
  float w=a->runtime->settings.engine_typed.logical_resolution[0];if(!isfinite(w)||w<1||w>32768)return false;
  s->distortion_count=(size_t)w;s->distortion_displacements=calloc(s->distortion_count,sizeof *s->distortion_displacements);if(!s->distortion_displacements)return false;
  s->distortion_axis=1;s->rope_max_length=(float)s->distortion_count;break;}
 case MARVEL_NATIVE_HERO_INIT_BASE:break; /* actual no override or exact Player.Init call only (Phoenix/Wolverine) */
 default:return false;
 }
 s->init_complete=true;return true;
}

void marvel_native_hero_subclass_release(MarvelNativeHeroSubclass*s){if(s){for(size_t i=0;i<s->list_count;i++)free(s->lists[i].items);free(s->distortion_displacements);memset(s,0,sizeof *s);}}
