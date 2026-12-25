#include "marvel_stage01_body_owner.h"
#include "anim.h"
#include <stdlib.h>
#include <string.h>
#define KEY(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool catalog_membership(const MarvelStage01BodyOwner*o,const MarvelStage01CharacterInfo*c){
 const MarvelSourceCharacterCatalog*k=o?o->catalog:NULL;
 if(!k||!k->sealed||k->failed||k->manager!=o->catalog_manager||!k->manager||k->content_owner!=o->generation||
    k->count!=MARVEL_BODY_OWNER_SLOTS||!c||!c->character_info||c->content_owner!=o->generation||!c->source.data||!c->source.size)return false;
 size_t found=0;
 for(size_t i=0;i<k->count;i++)if(k->rows[i]==c)++found;
 return found==1;
}
static bool owns_character(const MarvelStage01BodyOwner*o,const MarvelStage01CharacterInfo*c){
 if(!o||!o->prepared||!c)return false;
 if(o->catalog_only_origin)return catalog_membership(o,c)&&o->source&&o->source->owns_character&&
    o->source->owns_character(o->source->ctx,o->catalog,c);
 return o->players&&o->players->characters.owns_loaded_character_info&&
   o->players->characters.owns_loaded_character_info(o->players->characters.ctx,c);
}
static bool owns_original(void*u,const MarvelStage01BodyInput*d){
 MarvelStage01BodyOwnerSlot*s=u;MarvelStage01BodyOwner*o=s?s->owner:NULL;
 return o&&o->prepared&&s->source_ready&&s->character&&d==&s->input&&d->decoded&&d->fields==s->fields&&
    owns_character(o,s->character)&&
    d->source.character_info==s->character->character_info&&d->source.content_owner==s->character->content_owner&&
    eq(d->source.actor_template_key,s->character->actor_template)&&eq(d->source.character_animator_key,s->character->animator)&&
    o->source->owns_template(o->source->ctx,d->source.character_info,d->source.template_id,d->source.actor_template_key,d->source.payload,d->source.content_owner);
}
typedef struct BodyGlobalsRead {MarvelCookedBytes hud;int32_t shadow;bool got_hud,got_shadow;} BodyGlobalsRead;
static bool body_global(void*u,const MarvelCookedGlobalField*f){
 BodyGlobalsRead*g=u;
 if(f->list||strcmp(f->owner,"GameSettings"))return true;
 if(!strcmp(f->name,"ShadowType")){
  if(g->got_shadow||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;
  g->shadow=f->u.ints[0];g->got_shadow=true;
 }else if(!strcmp(f->name,"SpecialHUDAnimationSet")){
  if(g->got_hud||f->kind!=MARVEL_GLOBAL_STRING||f->width!=1)return false;
  g->hud=f->u.text[0];g->got_hud=true;
 }
 return true;
}
/* Catalog-only source CharacterManager worker may authenticate immutable
 * AttackList metadata as soon as the real original singleton is published.
 * This is not GetAttack Init or a physical full global-pool receipt. All
 * actual named getters remain distinct class lifecycle source visits.
 * After source PlayerManager attachment/selection use strict Init owner. */
static const MarvelNativeAttackOwner*metadata_attack_owner(const MarvelStage01BodyOwner*o){
 if(!o||!o->attack_fx)return NULL;
 if(o->catalog_only_origin&&!o->players)return marvel_attack_fx_runtime_published_attack_owner(o->attack_fx);
 return marvel_attack_fx_runtime_attack_owner(o->attack_fx);
}
static bool global_owner_live(const MarvelStage01BodyOwner*o,const MarvelNativeAttackOwner*a){
 return o&&o->globals_ready&&a&&a==o->globals_attack_owner&&a->source_generation==o->generation&&
    a->catalog.source.data==o->globals_attack_source.data&&a->catalog.source.size==o->globals_attack_source.size&&
    a->settings_source.data==o->globals_settings_source.data&&a->settings_source.size==o->globals_settings_source.size;
 /* Actual same immutable source mount. Catalog-only pre-attachment actor
  * metadata has distinct published authority; strict full pool closure
  * is still required after actual selected PlayerManager attachment. */
}
/* Internal helpers are used only within one synchronous, bracketed
 * complete-source ownership visit. The public callbacks still independently
 * requalify the actual CharacterInfo/ActorTemplate source each time. */
static bool get_globals_subject(MarvelStage01BodyOwnerSlot*s,const MarvelStage01BodyInput*d,MarvelStage01BodyGlobals*out){
 if(!s||!out||d!=&s->input)return false;
 MarvelStage01BodyOwner*o=s->owner;const MarvelNativeAttackOwner*a=metadata_attack_owner(o);
 if(!global_owner_live(o,a))return false;
 *out=(MarvelStage01BodyGlobals){.game_settings_owner=o->generation,.special_hud_key=o->globals_special_hud,.effective_shadow_type=d->shadow_type?d->shadow_type:o->globals_shadow,.ordinary_non_editor=true};
 return true;
}
static bool get_globals(void*u,const MarvelStage01BodyInput*d,MarvelStage01BodyGlobals*out){
 return owns_original(u,d)&&get_globals_subject(u,d,out);
}
static bool anim_proof(MarvelStage01BodyOwner*o,const MarvelStage01BodyNativeResourceView*v){
 if(!marvel_body_retained_anim_owns(o->animations,v))return false;
 for(size_t i=0;i<o->animations->count;i++){
  const MarvelRetainedAnimAsset*a=o->animations->assets+i;
  if(a->native_artifact==v->native_artifact&&a->parse_generation==v->parse_generation){
   MarvelCookedBytes k={(const uint8_t*)a->source_key,strlen(a->source_key)};
   return a->source_generation==o->generation&&o->source->owns_asset(o->source->ctx,k,a->source_data,a->source_generation)&&
      (!v->paged_metadata||(o->source_metadata&&o->source->owns_paged_body_asset&&o->source->owns_paged_body_asset(o->source->ctx,v->typed_input,a)));
  }
 }
 return false;
}
static bool named(MarvelStage01BodyOwnerSlot*s,size_t i,MarvelStage01BodyNamedAttack*out){
 MarvelStage01BodyOwner*o=s->owner;const MarvelNativeAttackOwner*a=metadata_attack_owner(o);
 if(!a||a->source_generation!=o->generation)return false;
 MarvelStage01BodyResourceRole role=i?MARVEL_BODY_RES_GRAB_DETECTION_ATTACK:MARVEL_BODY_RES_THROWN_ATTACK;
 MarvelCookedBytes key=i?KEY("PlayerGrabDetection"):KEY("PlayerThrownOnOthers");
 size_t ordinal;const AttackStats*row;
 return (o->catalog_only_origin&&!o->players?marvel_native_attack_owner_peek_named_published(a,key,&ordinal,&row):marvel_native_attack_owner_peek_named(a,key,&ordinal,&row))&&
  marvel_stage01_body_named_attack_verify(&a->catalog,&a->lineage,role,key,ordinal,row,out);
}
static bool named_live(MarvelStage01BodyOwnerSlot*s,size_t i){
 MarvelStage01BodyOwner*o=s->owner;const MarvelNativeAttackOwner*a=metadata_attack_owner(o);
 if(i>1||!global_owner_live(o,a))return false;
 const MarvelStage01BodyNamedAttack*n=s->named+i;
 /* Initial actual ordered name lookup/lineage verified before publishing.
  * Still verify the same immutable source catalog/row and exact native
  * mounted occurrence. Actual source catalog-only dependency metadata
  * does not claim source getter Init or all global FX backing. */
 if(!n->present)return i==1&&!n->source&&!n->native_attack&&n->emitted_ordinal==SIZE_MAX;
 if(!n->source||n->source->source_ordinal>=a->catalog.count||n->source!=a->catalog.occurrences+n->source->source_ordinal||
    n->emitted_ordinal>=(size_t)a->list.count||n->native_attack!=a->list.attacks+n->emitted_ordinal||
    !eq(n->source->row.name,n->requested_name))return false;
 MarvelAttackEmissionObservation e;
 return marvel_attack_lineage_verify_occurrence(&a->lineage,n->emitted_ordinal,n->native_attack,&e)==MARVEL_ATTACK_LINEAGE_OK&&
    e.source_ordinal==n->source->source_ordinal&&e.source.authored_class==n->source->row.kind&&
    !memcmp(e.source.final_id.identity,n->source->row.id.identity,sizeof e.source.final_id.identity);
}
static bool native_proof_subject(MarvelStage01BodyOwnerSlot*s,const MarvelStage01BodyNativeResourceView*v){
 if(!s||!v||v->typed_input!=&s->input)return false;
 MarvelStage01BodyOwner*o=s->owner;
 if(v->dependency.role==MARVEL_BODY_RES_GRAB_MENU||v->dependency.role==MARVEL_BODY_RES_GRAB_CONTROL){
  return marvel_grab_menu_runtime_owns_body_view(o->grab_menu,v)&&
   o->source->owns_asset(o->source->ctx,o->grab_menu->source.exact_key,o->grab_menu->source.exact_payload,o->grab_menu->generation);
 }
 if(v->dependency.role==MARVEL_BODY_RES_THROWN_ATTACK||v->dependency.role==MARVEL_BODY_RES_GRAB_DETECTION_ATTACK){
  size_t i=v->dependency.role==MARVEL_BODY_RES_GRAB_DETECTION_ATTACK;const MarvelStage01BodyNamedAttack*now=s->named+i;
  return named_live(s,i)&&v->native_object==now->native_attack&&
   v->source_artifact==o->generation&&v->native_artifact==s->attack_lease[i]&&v->parse_generation==o->generation&&
   v->dependency.resource==(now->present?s->attack_resource[i]:0)&&v->dependency.retained_lease==s->attack_lease[i]&&eq(v->dependency.requested_key,now->requested_name);
 }
 return anim_proof(o,v);
}
static bool native_proof(void*u,const MarvelStage01BodyNativeResourceView*v){
 return v&&owns_original(u,v->typed_input)&&native_proof_subject(u,v);
}
static bool complete(void*u,const MarvelStage01BodyInput*d,const MarvelStage01BodyGlobals*g,const MarvelStage01BodyDependency*deps,size_t count,uint64_t lease){
 MarvelStage01BodyOwnerSlot*s=u;MarvelStage01BodyGlobals current;
 if(!s||!s->owner)return false;
 const size_t rows=s->registry.count;
 const uint64_t revision=s->registry.revision;
 const MarvelSourcePlayerManager*players=s->owner->players;
 const MarvelSourceCharacterCatalog*catalog=s->owner->catalog;
 if(!owns_original(s,d)||!get_globals_subject(s,d,&current)||!g||!deps||!count||lease!=s->lease_id||
    g->game_settings_owner!=current.game_settings_owner||g->effective_shadow_type!=current.effective_shadow_type||
    !eq(g->special_hud_key,current.special_hud_key))return false;
 for(size_t i=0;i<rows;i++){
  const MarvelStage01BodyNativeResourceView*v=s->rows+i;if(!native_proof_subject(s,v))return false;
  bool present=false;
  for(size_t j=0;j<count;j++)if(v->dependency.role==deps[j].role&&v->dependency.resource==deps[j].resource&&
     v->dependency.retained_lease==deps[j].retained_lease&&v->dependency.parent_resource==deps[j].parent_resource&&
     eq(v->dependency.requested_key,deps[j].requested_key))present=true;
  if(!present)return false;
 }
 /* Character.Init later invokes the actual global AddPool at its source
  * boundary. Read real retained authored FX asset now, never add early. */
 if(d->type==MARVEL_BODY_TEMPLATE_ROCKET_RACOON&&
    (!s->owner->source->owns_class_resources||!s->owner->source->owns_class_resources(s->owner->source->ctx,d)))return false;
 if(d->regen_fx.size){
  MarvelStage01AttackFXPoolResource fx;
  if(!marvel_attack_fx_assets_read_resource(&s->owner->attack_fx->assets,d->regen_fx,&fx)||
     !marvel_attack_fx_assets_owns_resource(&s->owner->attack_fx->assets,&fx))return false;
 }
 /* No source/registry ownership memoization crosses this call. Every
  * resource row was independently checked live; bracket the single
  * canonical source visit and reject owner/revision mutation. */
 return s->registry.count==rows&&s->registry.revision==revision&&
    s->owner->players==players&&s->owner->catalog==catalog&&s->lease_id==lease&&owns_original(s,d);
}
static bool request_eq(const MarvelStage01BodySelectedRequest*a,const MarvelStage01BodySelectedRequest*b){
 return a->participant==b->participant&&a->hero_info==b->hero_info&&a->character_info==b->character_info&&
    a->template_id==b->template_id&&a->original_character_index==b->original_character_index&&a->original_palette_index==b->original_palette_index;
}
static bool selected(void*u,const MarvelStage01BodySelectedRequest*q,const MarvelStage01BodyNativeResourceView*primary,MarvelStage01BodySelectedView*out){
 MarvelStage01BodyOwnerSlot*s=u;if(!q||!out||!s->live||!owns_original(s,&s->input))return false;
 MarvelStage01BodyOwner*o=s->owner;
 if(!o->players||(o->catalog_only_origin&&(o->players->catalog!=o->catalog||o->players->class_empty_only)))return false;
 MarvelSourcePlayer*p=marvel_source_player(o->players,q->participant);
 if(!p||!p->live||p->hero_limit>MARVEL_SOURCE_HERO_LIMIT||q->template_id!=s->input.source.template_id||q->character_info!=s->character->character_info)return false;
 bool found=false;
 for(size_t i=0;i<p->hero_limit;i++)if(p->heroes[i].id==q->hero_info){
  const MarvelSourceHero*h=p->heroes+i;
  found=h->character_index==q->original_character_index&&h->palette_index==q->original_palette_index&&
      marvel_source_player_character(o->players,p,(unsigned)i)==s->character;break;
 }
 if(!found||!o->players->characters.owns_selected_character_info(o->players->characters.ctx,q->participant,q->hero_info,s->character))return false;
 /* Both actual independently decoded Nova/Spiderman source Animator2dData
  * have exactly one authored texture group. Original Animator2d ctor
  * leaves CurrentAnimationTextureID at CLR zero (#16808), actual Player
  * source changes shader palette independently (#5368); no texture variant
  * from CharacterIndex or HeroInfo palette is invented. */
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->animations,s->input.animator_key);
 if(!a&&o->source_metadata)a=marvel_retained_anim_read_paged(o->animations,s->input.animator_key);
 if(!a||a->variant_count!=1||!native_proof(s,primary))return false;
 if(!s->draws){s->draws=calloc(MARVEL_BODY_OWNER_DRAW_VIEWS,sizeof *s->draws);if(!s->draws)return false;}
 MarvelStage01BodyOwnerDraw*free_slot=NULL;
 for(size_t i=0;i<MARVEL_BODY_OWNER_DRAW_VIEWS;i++){
  MarvelStage01BodyOwnerDraw*v=s->draws+i;
  if(!v->used){if(!free_slot)free_slot=v;continue;}
  if(v->request.participant==q->participant&&v->request.hero_info==q->hero_info){
   if(!request_eq(&v->request,q)||!(a->paged?marvel_retained_anim_owns_paged_view(o->animations,&v->view):marvel_retained_anim_owns_view(o->animations,&v->view)))return false;
   *out=(MarvelStage01BodySelectedView){.selected=*q,.native_view=&v->view.native_view,.resource=a->resource,
      .resource_lease=a->lease,.native_artifact=a->native_artifact,.parse_generation=a->parse_generation,
      .expected_native_variant=0,.expected_native_palette_row=v->view.effective_source_palette,.paged_metadata=a->paged};return true;
  }
 }
 if(!free_slot||!marvel_body_retained_anim_selected(o->animations,q,primary,0,&free_slot->view,out))return false;
 free_slot->request=*q;free_slot->used=true;return true;
}
static bool prepare_owner(MarvelStage01BodyOwner*o,MarvelSourcePlayerManager*p,const MarvelSourceCharacterCatalog*catalog,
 MarvelRetainedAnimOwner*a,MarvelAttackFXRuntime*f,MarvelGrabMenuRuntime*m,const MarvelStage01BodyOwnerSourceOps*s,uint64_t*serial,bool catalog_only){
 const MarvelNativeAttackOwner*attack=f?(catalog_only?marvel_attack_fx_runtime_published_attack_owner(f):marvel_attack_fx_runtime_attack_owner(f)):NULL;
 if(!o||o->prepared||!a||!a->accepted_manifest||!f||!attack||!attack->source_generation||
    !m||!marvel_grab_menu_runtime_live(m,false)||!s||!s->owns_template||!s->owns_asset||!serial)return false;
 if(catalog_only){
  if(p||!catalog||!catalog->sealed||catalog->failed||!catalog->manager||catalog->manager>*serial||
     catalog->content_owner!=attack->source_generation||catalog->count!=MARVEL_BODY_OWNER_SLOTS||
     !s->owns_catalog||!s->owns_character||!s->owns_paged_body_asset||!s->owns_reached_draw||!s->owns_class_resources||
     !s->owns_catalog(s->ctx,catalog))return false;
  for(size_t i=0;i<catalog->count;i++){
   const MarvelStage01CharacterInfo*c=catalog->rows[i];
   if(!c||!c->character_info||c->content_owner!=catalog->content_owner||!c->source.data||!c->source.size||
      !s->owns_character(s->ctx,catalog,c))return false;
   for(size_t j=0;j<i;j++)if(catalog->rows[j]==c||catalog->rows[j]->character_info==c->character_info)return false;
  }
  if(!s->owns_catalog(s->ctx,catalog))return false;
 }else if(!p||!p->characters.owns_loaded_character_info||!p->characters.owns_selected_character_info)return false;
 BodyGlobalsRead g={0};MarvelCookedGameSettingsOps ops={.ctx=&g,.field=body_global};
 if(marvel_cooked_game_settings_read(attack->settings_source,&ops,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||
    !g.got_hud||!g.got_shadow||!g.hud.size)return false;
 o->slots=calloc(MARVEL_BODY_OWNER_SLOTS,sizeof *o->slots);if(!o->slots)return false;
 o->players=p;o->catalog=catalog;o->catalog_manager=catalog?catalog->manager:0;o->animations=a;o->attack_fx=f;o->grab_menu=m;o->source=s;o->serial=serial;o->generation=attack->source_generation;
 o->globals_attack_owner=attack;o->globals_attack_source=attack->catalog.source;o->globals_settings_source=attack->settings_source;
 o->globals_special_hud=g.hud;o->globals_shadow=g.shadow;o->globals_ready=true;o->catalog_only_origin=catalog_only;
 o->source_metadata=catalog_only;o->prepared=true;return true;
}
bool marvel_stage01_body_owner_prepare(MarvelStage01BodyOwner*o,MarvelSourcePlayerManager*p,MarvelRetainedAnimOwner*a,MarvelAttackFXRuntime*f,MarvelGrabMenuRuntime*m,const MarvelStage01BodyOwnerSourceOps*s,uint64_t*serial){
 return prepare_owner(o,p,p?p->catalog:NULL,a,f,m,s,serial,false);
}
bool marvel_stage01_body_owner_prepare_paged(MarvelStage01BodyOwner*o,MarvelSourcePlayerManager*p,MarvelRetainedAnimOwner*a,MarvelAttackFXRuntime*f,MarvelGrabMenuRuntime*m,const MarvelStage01BodyOwnerSourceOps*s,uint64_t*serial){
 if(!s||!s->owns_paged_body_asset||!s->owns_reached_draw||!s->owns_class_resources||!marvel_stage01_body_owner_prepare(o,p,a,f,m,s,serial))return false;
 o->source_metadata=true;return true;
}
bool marvel_stage01_body_owner_prepare_catalog_paged(MarvelStage01BodyOwner*o,const MarvelSourceCharacterCatalog*catalog,MarvelRetainedAnimOwner*a,MarvelAttackFXRuntime*f,MarvelGrabMenuRuntime*m,const MarvelStage01BodyOwnerSourceOps*s,uint64_t*serial){
 return prepare_owner(o,NULL,catalog,a,f,m,s,serial,true);
}
static bool empty_manager(const MarvelSourcePlayerManager*p,const MarvelStage01BodyOwner*o){
 if(!p||!o||p->failed||!p->id||p->serial!=o->serial||!o->serial||p->id>*o->serial||
    !p->catalog||!p->catalog->sealed||p->catalog->failed||p->catalog->content_owner!=o->generation||
    !p->catalog->manager||!p->catalog->count||p->catalog->count>MARVEL_SOURCE_MAX_CHARACTERS||
    p->count||p->last_join||!p->ops||!p->ops->owns_catalog||!p->ops->owns_catalog(p->ops->ctx,p->catalog)||
    p->characters.ctx!=p||!p->characters.owns_loaded_character_info||!p->characters.owns_selected_character_info)return false;
 for(size_t i=0;i<MARVEL_SOURCE_MAX_PLAYERS;i++){
  const MarvelSourcePlayer*r=p->rows+i;
  if(r->id||r->controller||r->save||r->join_visit||r->player_id||r->current_hero||r->hero_limit||
     r->live||r->local||r->started||r->just_swapped)return false;
  for(size_t j=0;j<MARVEL_SOURCE_HERO_LIMIT;j++)if(r->heroes[j].id||r->heroes[j].owner)return false;
 }
 for(size_t i=0;i<p->catalog->count;i++){
  const MarvelStage01CharacterInfo*c=p->catalog->rows[i];
  if(!c||!c->character_info||c->content_owner!=o->generation||!c->source.data||!c->source.size||
     !p->characters.owns_loaded_character_info(p->characters.ctx,c))return false;
 }
 return true;
}
bool marvel_stage01_body_owner_rebind_empty_manager(MarvelStage01BodyOwner*o,MarvelSourcePlayerManager*replacement,
 void*ctx,bool(*owns_transition)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*,const MarvelSourcePlayerManager*)){
 if(!o||!o->prepared||o->catalog_only_origin||!o->players||!replacement||replacement==o->players||!owns_transition)return false;
 MarvelSourcePlayerManager*old=o->players;
 if(old->id==replacement->id||old->catalog!=replacement->catalog||!empty_manager(old,o)||!empty_manager(replacement,o)||
    !owns_transition(ctx,o,old,replacement))return false;
 /* Existing real ActorTemplate resource leases survive only if both exact
  * source Managers own the identical retained canonical CharacterInfo rows.
  * Detached prereq storage and its generation are not transferred/rebuilt. */
 size_t count=0;
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++){
  const MarvelStage01BodyOwnerSlot*s=o->slots+i;
  if(!s->source_ready){if(s->live||s->fields||s->lease_id)return false;continue;}
  if(!s->live||!s->registry.revision||s->registry.revision==UINT64_MAX||
     !replacement->characters.owns_loaded_character_info(replacement->characters.ctx,s->character)||
     !marvel_stage01_body_owner_owns(o,s))return false;
  for(size_t j=0;s->draws&&j<MARVEL_BODY_OWNER_DRAW_VIEWS;j++)
   if(s->draws[j].used||s->draws[j].view.live)return false;
  ++count;
 }
 if(!count||!owns_transition(ctx,o,old,replacement))return false;
 o->players=replacement;
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)if(o->slots[i].live&&!marvel_stage01_body_owner_owns(o,o->slots+i)){
  o->players=old;return false;
 }
 /* The source owner occurrence genuinely changed; invalidate any old
  * registry batch revision rather than silently extending its authority.
  * Independent transition proof already required no open native consumer. */
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)if(o->slots[i].live)++o->slots[i].registry.revision;
 return true;
}
bool marvel_stage01_body_owner_attach_player_manager(MarvelStage01BodyOwner*o,MarvelSourcePlayerManager*p,void*ctx,
 bool(*owns_ctor)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*)){
 if(!o||!o->prepared||!o->catalog_only_origin||!o->source_metadata||!o->slots||o->players||!p||
    p->class_empty_only||p->catalog!=o->catalog||!owns_ctor||!o->source||!o->source->owns_catalog||
    !o->source->owns_catalog(o->source->ctx,o->catalog)||!empty_manager(p,o)||!owns_ctor(ctx,o,p))return false;
 /* Global source worker's actual template leases must all pre-exist and
  * still independently own the exact catalog rows. No body, pool, native
  * metadata, source CharacterInfo, or template resource is recreated. */
 size_t count=0;
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++){
  const MarvelStage01BodyOwnerSlot*s=o->slots+i;
  if(!s->source_ready||!s->live||!s->registry.revision||s->registry.revision==UINT64_MAX||
     !catalog_membership(o,s->character)||!p->characters.owns_loaded_character_info(p->characters.ctx,s->character)||
     !marvel_stage01_body_owner_owns(o,s))return false;
  for(size_t j=0;s->draws&&j<MARVEL_BODY_OWNER_DRAW_VIEWS;j++)if(s->draws[j].used||s->draws[j].view.live)return false;
  ++count;
 }
 if(count!=o->catalog->count||!o->source->owns_catalog(o->source->ctx,o->catalog)||
    !empty_manager(p,o)||!owns_ctor(ctx,o,p))return false;
 o->players=p; /* only selection authority changes; detached canonical source ownership remains independent */
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)if(!marvel_stage01_body_owner_owns(o,o->slots+i)){
  o->players=NULL;return false;
 }
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)++o->slots[i].registry.revision; /* no stale read batches span constructor */
 return true;
}
static void release_slot(MarvelStage01BodyOwnerSlot*s){
 for(size_t i=0;s->draws&&i<MARVEL_BODY_OWNER_DRAW_VIEWS;i++)if(s->draws[i].used)marvel_retained_anim_release_view(&s->draws[i].view);
 free(s->draws);free(s->fields);memset(s,0,sizeof *s);
}
bool marvel_stage01_body_owner_load(MarvelStage01BodyOwner*o,const MarvelStage01CharacterInfo*c,uint64_t id,MarvelCookedBytes payload){
 if(!o||!o->prepared||!o->slots||!c||!id||!payload.data||!payload.size||*o->serial>UINT64_MAX-5u)return false;
 if(!owns_character(o,c))return false;
 MarvelStage01BodyOwnerSlot*s=NULL;
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++){
  if(!o->slots[i].source_ready){if(!s)s=o->slots+i;continue;}
  if(o->slots[i].input.source.template_id==id||o->slots[i].character==c)return false;
 }
 if(!s)return false;
 s->owner=o;s->character=c;s->fields=calloc(512,sizeof *s->fields);if(!s->fields)goto fail;
 MarvelStage01BodySource source={c->character_info,id,c->content_owner,c->actor_template,c->animator,payload};
 if(!marvel_stage01_body_input_decode(&source,s->fields,512,&s->input))goto fail;
 /* Actual complete typed source fields borrow raw original payload bytes,
  * not their own row storage. Before publication, retain exact count. */
 if(s->input.field_count&&s->input.field_count<=512){
  void*exact=realloc(s->fields,s->input.field_count*sizeof *s->fields);
  if(exact){s->fields=exact;s->input.fields=exact;}
 }
 s->source_ready=true;s->lease_id=++*o->serial;
 if(!owns_original(s,&s->input)||!get_globals(s,&s->input,&s->globals))goto fail;
 s->proof=(MarvelStage01NativeResourceProof){s,owns_original,get_globals,native_proof,complete,selected};
 if(!(o->source_metadata?marvel_stage01_body_native_registry_init_source_metadata(&s->registry,&s->input,s->lease_id,&s->proof,s->rows,MARVEL_STAGE01_BODY_RESOURCES):marvel_stage01_body_native_registry_init(&s->registry,&s->input,s->lease_id,&s->proof,s->rows,MARVEL_STAGE01_BODY_RESOURCES))||
    !marvel_body_retained_anim_publish(o->animations,&s->registry,&s->input,&s->globals)||
    !marvel_grab_menu_runtime_body_publish(o->grab_menu,&s->registry))goto fail;
 for(size_t i=0;i<2;i++){
  if(!named(s,i,s->named+i))goto fail;
  s->attack_resource[i]=++*o->serial;s->attack_lease[i]=++*o->serial;
  MarvelStage01BodyNamedAttack*n=s->named+i;
  MarvelStage01BodyNativeResourceView v={.typed_input=&s->input,.template_id=id,
   .dependency={.role=n->role,.requested_key=n->requested_name,.resource=n->present?s->attack_resource[i]:0,.retained_lease=s->attack_lease[i]},
   .source_artifact=o->generation,.native_artifact=s->attack_lease[i],.parse_generation=o->generation,.native_object=n->native_attack};
  if(!marvel_stage01_body_native_resource_publish(&s->registry,&v))goto fail;
 }
 if(!marvel_stage01_body_input_bind_lease(&s->input,&s->registry.adapter,s->lease_id,&s->lease))goto fail;
 s->live=true;return true;
fail:release_slot(s);return false;
}
const MarvelStage01BodyOwnerSlot*marvel_stage01_body_owner_find(const MarvelStage01BodyOwner*o,uint64_t c,uint64_t id){
 if(!o||!o->prepared||!o->slots)return NULL;
 for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++){
  const MarvelStage01BodyOwnerSlot*s=o->slots+i;
  if(s->live&&s->character->character_info==c&&s->input.source.template_id==id&&marvel_stage01_body_owner_owns(o,s))return s;
 }
 return NULL;
}
bool marvel_stage01_body_owner_owns(const MarvelStage01BodyOwner*o,const MarvelStage01BodyOwnerSlot*s){
 if(!o||!o->prepared||!o->slots||!s||!s->live||s->owner!=o)return false;
 bool member=false;for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)if(s==o->slots+i)member=true;
 return member&&marvel_stage01_body_input_lease_matches(&s->lease,&s->input,s->input.source.template_id,s->lease_id,s->input.source.actor_template_key);
}
bool marvel_stage01_body_owner_selected(MarvelStage01BodyOwner*o,const MarvelStage01BodySelectedRequest*q,MarvelStage01BodySelectedView*out){
 if(!o||!o->players||!q)return false;
 MarvelStage01BodyOwnerSlot*s=(MarvelStage01BodyOwnerSlot*)marvel_stage01_body_owner_find(o,q->character_info,q->template_id);
 return s&&marvel_stage01_body_native_selected_view(&s->registry,&s->lease,q,out);
}
bool marvel_stage01_body_owner_prepare_native_clip(MarvelStage01BodyOwner*o,const MarvelStage01BodyOwnerSlot*s,
 MarvelStage01BodyResourceRole role,MarvelCookedBytes key,const AnimSet*actual,unsigned variant,unsigned clip){
 if(!o||!actual||!marvel_stage01_body_owner_owns(o,s))return false;
 MarvelStage01BodyNativeResourceView v;
 if(!marvel_stage01_body_native_resource_view((MarvelStage01BodyNativeRegistry*)&s->registry,&s->lease,role,key,0,&v)||!v.native_anim)return false;
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->animations,key);
 if(!a&&o->source_metadata)a=marvel_retained_anim_read_paged(o->animations,key);
 if(!a||v.native_anim!=&a->base||variant>=a->variant_count||clip>=a->base.hdr->animCount||
    (o->source_metadata&&(!o->source->owns_reached_draw||!o->source->owns_reached_draw(o->source->ctx,&s->input,actual,variant,clip))))return false;
 if(actual==&a->base){
    if(!a->paged)return animRequiredVariantClipReady((AnimSet*)actual,clip,variant);
    MarvelRetainedAnimView transient={0};
    if(!marvel_retained_anim_create_paged_view(o->animations,a,0,(int32_t)variant,&transient))return false;
    bool ok=marvel_retained_anim_prepare_paged_clip(o->animations,&transient,clip);
    marvel_retained_anim_release_view(&transient);
    return ok&&marvel_retained_anim_owns_paged(o->animations,a)&&animRequiredVariantClipReady((AnimSet*)actual,clip,variant);
 }
 for(size_t i=0;s->draws&&i<MARVEL_BODY_OWNER_DRAW_VIEWS;i++){
    MarvelStage01BodyOwnerDraw*d=s->draws+i;
    if(!d->used||actual!=&d->view.native_view||d->view.asset!=a||d->view.variant!=(int32_t)variant)continue;
    return a->paged?marvel_retained_anim_prepare_paged_clip(o->animations,&d->view,clip):
       marvel_retained_anim_owns_view(o->animations,&d->view)&&animRequiredVariantClipReady((AnimSet*)actual,clip,variant);
 }
 return false;
}
void marvel_stage01_body_owner_release(MarvelStage01BodyOwner*o){
 if(!o)return;
 for(size_t i=0;o->slots&&i<MARVEL_BODY_OWNER_SLOTS;i++)release_slot(o->slots+i);
 free(o->slots);memset(o,0,sizeof *o);
}
