#include "marvel_stage01_noncharacter_animated_owner.h"
#include <math.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool live(const MarvelStage01NonCharacterAnimatedOwner*o){return o&&o->prepared&&!o->failed&&o->common&&o->common->prepared&&!o->common->failed&&
    o->common->room&&o->registry&&o->registry->prepared&&o->registry->room==o->common->room&&o->animations==o->common->common.animations&&o->entries&&o->count<=o->capacity;}
static bool context(const MarvelStage01NonCharacterAnimatedEntry*e,MarvelCommonContext*out){return e&&live(e->owner)&&out&&
    marvel_stage01_product_common_read_context(e->owner->common,out)&&!out->editor&&out->active_scene==e->owner->registry->room->scene&&
    out->room_generation==e->owner->registry->room->room_generation;}
static bool source_owned(const MarvelStage01NonCharacterAnimatedEntry*e)
{
    const MarvelStage01NonCharacterAnimatedOwner*o=e?e->owner:NULL;
    if(!live(o)||!e->prepared||e->failed||!e->object||!e->animator||!e->base||!e->input||!e->source||!e->join||!e->native_row||!e->asset||!e->generation||!e->incarnation)return false;
    bool owned=false;for(size_t i=0;i<o->count;i++)if(o->entries+i==e)owned=true;
    const MarvelStage01RoomOwner*r=o->registry->room;const MarvelStage01TypedCatalog*c=r->plan->catalog;
    if(!owned||e->join->emitted_index>=r->plan->join_count||e->join!=r->plan->joins+e->join->emitted_index||
      e->join->source_ordinal>=c->object_count||e->source!=c->objects+e->join->source_ordinal||
      !guid_eq(e->source->common.id,e->join->source_guid)||e->input->source_descriptor!=e->source||e->input->source_generation!=r->room_generation||
      e->input->allocation_generation!=e->generation||e->input->source_lease!=e->asset->lease||!guid_eq(e->input->prefix.id,e->source->common.id)||
      e->input->anim_data!=&e->asset->base||e->asset->source_generation!=o->common->source_generation||
      !marvel_retained_anim_owns(o->animations,e->asset)||!r->scene||!r->scene->nativeMembership||e->object->index<0||e->object->index>=r->scene->objectCount||
      r->scene->objects[e->object->index]!=e->object||e->object->pooled||e->object->kind!=e->join->native_kind)return false;
    uint64_t inc=0;if(!sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,e->object,&inc)||inc!=e->incarnation)return false;
    if(e->pickup){const MarvelStage01LivePickup*p=e->pickup;
      if(e->spawner||p->failed||!p->admitted||p->room!=r||p->join!=e->join||p->native_row!=e->native_row||p->native.scene!=r->scene||e->object!=&p->native.obj||e->animator!=&p->native.anim||e->base!=&p->base||e->input!=&p->animated||p->animated_ops!=&e->ops)return false;
    }else if(e->spawner){const MarvelStage01LiveSpawner*s=e->spawner;
      if(s->failed||!s->admitted||s->room!=r||s->join!=e->join||s->native_row!=e->native_row||e->object!=&s->obj||e->animator!=&s->animator||e->base!=&s->base||e->input!=&s->animated||s->animated_ops!=&e->ops||s->overlay_messages!=&e->overlay)return false;
    }else return false;
    /* Construct-before-Init source shell: actual native member exists,
     * source registry is populated by the source Scene.Init boundary. */
    if(o->common->active||o->registry->generation){
      const MarvelStage01SourceRegistryRow*v=NULL;SceneObject*actual=NULL;
      if(!o->registry->generation||!marvel_stage01_source_registry_find_body(o->registry,e->object,&v)||!v||v->source!=e->source||v->native_row!=e->native_row||
        v->external||v->pooled||v->pending||!v->member_id||!marvel_scene_identity_resolve(&r->identities,v->member_id,&actual)||actual!=e->object)return false;
    }
    return true;
}
static bool subject(void*u,const MarvelStage01NativeAnimatedBase*b){
    MarvelStage01NonCharacterAnimatedEntry*e=u;
    if(!e||b!=e->base||b->object!=e->object||b->animator!=e->animator||b->input!=e->input||b->ops!=&e->ops)return false;
    /* The native bridge binds during the actual shell append; capture the
     * actual incarnation once, never fabricate member identity. */
    if(!e->incarnation&&(!e->owner||!e->owner->registry||!e->owner->registry->room->scene->nativeMembership||
      !sceneNativeMembershipRead(e->owner->registry->room->scene->nativeMembership,e->owner->registry->room->scene,e->object,&e->incarnation)))return false;
    return source_owned(e);
}
static void fault(void*u,MarvelStage01NativeAnimatedBase*b,const char*why){
    (void)b;MarvelStage01NonCharacterAnimatedEntry*e=u;
    if(!e)return;e->failed=true;e->owner->failed=true;
    if(e->owner->hooks->fault)e->owner->hooks->fault(e->owner->hooks->ctx,e->object,why);
}
static bool editor(void*u,bool*out){MarvelCommonContext c;if(!context(u,&c)||!out)return false;*out=c.editor;return true;}
static bool visibility_group(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out){
    MarvelStage01NonCharacterAnimatedEntry*e=u;if(!subject(e,b)||!out)return false;
    const MarvelStage01TypedCatalog*c=e->owner->registry->room->plan->catalog;bool found=false;
    for(size_t i=0;i<c->group_count;i++){const MarvelStage01TypedGroup*g=c->groups+i;if(g->type!=3)continue;
      if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member)return false;
      for(size_t j=0;j<g->member_count;j++)if(guid_eq(c->members[g->first_member+j],e->source->common.id))found=true;
    }*out=found;return true;
}
static bool collision(void*u,bool*out){MarvelCommonContext c;if(!out||!context(u,&c))return false;*out=c.active_scene!=NULL;return true;}
static bool invalidate(void*u,SceneObject*p){MarvelStage01NonCharacterAnimatedEntry*e=u;MarvelCommonContext c;
 if(!source_owned(e)||p!=e->object||!context(e,&c))return false;
 return marvel_stage01_common_runtime_invalidate_game_object(&e->owner->common->common,p);
}
static bool active(void*u,MarvelStage01NativeAnimatedBase*b,bool value){
 MarvelStage01NonCharacterAnimatedEntry*e=u;if(!subject(e,b))return false;
 if(e->pickup&&e->pickup->body_present){MarvelStage01LivePickup*p=e->pickup;
  /* Actual Actor2d.set_Active: enabled-on-transition resets prediction,
   * always visits real RigidBody.Enabled, then GameObject2d.Active. */
  if(value&&!b->object->active&&(!e->owner->hooks->pickup_reset_prediction||!e->owner->hooks->pickup_reset_prediction(e->owner->hooks->ctx,p)))return false;
  if(!p->ops->set_body_enabled(p->ops->ctx,p,value)||p->native.bodyEnabled!=value)return false;
 }
 return marvel_stage01_native_animated_set_active(b,value);
}
static bool position(void*u,MarvelStage01NativeAnimatedBase*b,Vec3 v){
 MarvelStage01NonCharacterAnimatedEntry*e=u;
 if(!subject(e,b)||!marvel_stage01_native_animated_set_position(b,v))return false;
 if(e->pickup){MarvelStage01LivePickup*p=e->pickup;
  /* Original Pickup.set_Position -> Actor2d (source Animated position,
   * physical RigidBody position), then actual ShadowRenderer properties. */
  if(p->body_present){Vec3 body=b->object->pos;
   if(!e->owner->hooks->pickup_body_position||!e->owner->hooks->pickup_body_position(e->owner->hooks->ctx,p,body)||
      p->body_position.x!=body.x||p->body_position.y!=body.y||p->body_position.z!=body.z)return false;}
  if(p->has_shadow&&(!e->owner->hooks->pickup_shadow_position||
     !e->owner->hooks->pickup_shadow_position(e->owner->hooks->ctx,p,v,p->body_present?p->native.floorHeight:0.f)))return false;
 }
 return true;
}
static bool flipped(void*u,MarvelStage01NativeAnimatedBase*b,bool f){return subject(u,b)&&marvel_stage01_native_animated_set_flipped(b,f);}
static bool sync(void*u,MarvelStage01NativeAnimatedBase*b,bool f){if(!subject(u,b))return false;b->force_sync=f;return true;}
static bool names(const AnimSet*s){if(!s||!s->hdr||!s->anims)return false;for(size_t i=0;i<s->hdr->animCount;i++){
 const char*k=animString(s,s->anims[i].name);if(!k||!*k||animFind(s,k)!=(int)i)return false;}return true;}
static bool visit(void*u,MarvelStage01NativeAnimatedBase*b,MarvelStage01AnimatedVisit v,float dt){
 MarvelStage01NonCharacterAnimatedEntry*e=u;if(!subject(e,b))return false;
 switch(v){
 case MARVEL_ANIM_ADD_MESSAGE_LINKS: /* actual placed Pickup/Spawner inherits empty ParisObject.AddMessageLinks */
 case MARVEL_ANIM_INIT_DEFAULT_PROPERTIES:return true;
 case MARVEL_ANIM_ANIMATOR_DATA_INIT:return b->animator->set==b->input->anim_data&&names(b->animator->set);
 case MARVEL_ANIM_CLEAR_RENDER_PRIORITY:e->render_priority_override=(MarvelCookedBytes){0};return true;
 case MARVEL_ANIM_CLEAR_HITS:e->hit_count=0;return true;
 case MARVEL_ANIM_RESET_HANDOFF:e->source_handoff_timer=0;return true;
 case MARVEL_ANIM_SET_LINK_TYPE_NONE:e->source_link_type=0;return true;
 case MARVEL_ANIM_SET_LINK_NULL:
   if(b->object->link&&(!e->owner->hooks->clear_original_link||!e->owner->hooks->clear_original_link(e->owner->hooks->ctx,e,b->object->link)))return false;
   b->object->link=NULL;return true;
 case MARVEL_ANIM_ANIMATION_FINISHED:return true; /* actual classes no original AnimationFinished override */
 case MARVEL_ANIM_TICK_HITS:return !e->hit_count&&isfinite(dt)&&dt>=0; /* source empty hit list branch */
 case MARVEL_ANIM_TICK_HANDOFF:return false; /* actual offline source frequency0; no unsupported handoff */
 default:return false;
 }
}
static bool gate(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out){MarvelStage01NonCharacterAnimatedEntry*e=u;MarvelCommonContext c;
 if(!subject(e,b)||!context(e,&c)||!out)return false;*out=!c.scene_messages_disabled;return true;}
static bool origin(const MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s){
 return source_owned(e)&&a&&s&&a->set==s&&(a==e->animator||(e->spawner&&a==&e->spawner->overlay_animator))&&
  s->anims==e->asset->base.anims&&s->frames==e->asset->base.frames&&s->marvelMsgMeta==e->asset->base.marvelMsgMeta;
}
static bool exact(const AnimSet*s,uint32_t k,int32_t t,const char*text){if(!s||!s->hdr||!s->marvelMsgMeta||!text)return false;
 for(size_t i=0;i<s->hdr->msgCount;i++)if(s->msgs[i].kind==k&&s->marvelMsgMeta[i].customType==t&&!strcmp(animString(s,s->msgs[i].data),text))return true;return false;}
static bool can(MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*text){
 if(!origin(e,a,s)||!exact(s,k,t,text))return false;
 if(k==TANM_MSG_SOUND)return true; /* actual playback is native gAudioHooks */
 return e->owner->hooks->message_can&&e->owner->hooks->message_deliver&&e->owner->hooks->message_can(e->owner->hooks->ctx,e,a,s,k,t,text);
}
static bool deliver(MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*text){
 return k!=TANM_MSG_SOUND&&can(e,a,s,k,t,text)&&e->owner->hooks->message_deliver(e->owner->hooks->ctx,e,a,s,k,t,text);}
static bool sound(MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,const char*k){MarvelCommonContext c;
 return origin(e,a,s)&&context(e,&c)&&gContextLoading&&k&&*k&&e->owner->hooks->sound_qualify&&e->owner->hooks->sound_qualify(e->owner->hooks->ctx,e,a,s,k);}
static bool main_can(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){return subject(u,b)&&can(u,a,s,k,t,d);}
static bool main_deliver(void*u,MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){return subject(u,b)&&deliver(u,a,s,k,t,d);}
static bool main_sound(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,const char*d){return subject(u,b)&&sound(u,a,s,d);}
static bool overlay_gate(void*u,const Animator*a,bool*out){MarvelStage01NonCharacterAnimatedEntry*e=u;MarvelCommonContext c;
 if(!source_owned(e)||!e->spawner||a!=&e->spawner->overlay_animator||!context(e,&c)||!out)return false;*out=!c.scene_messages_disabled;return true;}
static bool overlay_can(void*u,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){return can(u,a,s,k,t,d);}
static bool overlay_deliver(void*u,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){return deliver(u,a,s,k,t,d);}
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
static bool overlay_sound(void*u,const Animator*a,const AnimSet*s,const char*d){return sound(u,a,s,d);}
#endif
static bool frequency(void*u,const MarvelStage01NativeAnimatedBase*b,float*out){return subject(u,b)&&out&&(*out=0.f,true);}
static bool network(void*u,bool*out){MarvelCommonContext c;if(!context(u,&c)||!out)return false;*out=c.network_connected;return true;}
static bool sector(void*u,float*x,float*y){MarvelStage01NonCharacterAnimatedEntry*e=u;
 if(!source_owned(e)||!x||!y)return false;*x=e->owner->common->common.settings.sector[0];*y=e->owner->common->common.settings.sector[1];return true;}
static const MarvelCookedRoleField*field(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,const char*k,MarvelCookedRoleValueKind t){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject",k);return f&&f->kind==t?f:NULL;}
static bool bind(MarvelStage01NonCharacterAnimatedOwner*o,MarvelStage01LivePickup*p,MarvelStage01LiveSpawner*s){
 if(!live(o)||!!p==!!s||o->count>=o->capacity||!o->serial||*o->serial==UINT64_MAX)return false;
 const MarvelStage01ActorJoin*j=p?p->join:s->join;const MarvelStage01RoomOwner*r=o->registry->room;
 const LvlObject*row=p?p->native_row:s->native_row;const MarvelStage01TypedCatalog*c=r->plan->catalog;
 if(!j||!row||(p?p->room:s->room)!=r||j->emitted_index>=r->plan->join_count||j!=r->plan->joins+j->emitted_index||
   j->source_ordinal>=c->object_count||row->kind!=LVL_OBJ_OTHER||row->data!=-1)return false;
 const MarvelStage01TypedActor*a=c->objects+j->source_ordinal;
 if(p?(j->native_kind!=OBJ_PICKUP||p->source.ordinal!=j->source_ordinal||p->source.type!=a->type||
   !guid_eq(p->source.guid,a->common.id)||(a->type!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&a->type!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&a->type!=MARVEL_COOKED_STAGE_CUBE_PICKUP)):
   (s->obj.kind!=j->native_kind||a->type!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER||s->source.ordinal!=j->source_ordinal||!guid_eq(s->source.guid,a->common.id)))return false;
 for(size_t i=0;i<o->count;i++)if(o->entries[i].source==a||o->entries[i].object==(p?&p->native.obj:&s->obj))return false;
 const MarvelCookedRoleField*key=field(c,a,"AnimationSet",MARVEL_ROLE_STRING),*rgba=field(c,a,"AnimationColor",MARVEL_ROLE_RGBA),
  *orientation=field(c,a,"AnimatorOrientation",MARVEL_ROLE_I32),*zone=field(c,a,"AudibilityZone",MARVEL_ROLE_I32),
  *msg=field(c,a,"EnableAnimationMessagesOnStart",MARVEL_ROLE_BOOL),*reenable=field(c,a,"ReenableAnimationMessagesOnPlayAnimation",MARVEL_ROLE_BOOL),
  *right=field(c,a,"FaceRightOnStart",MARVEL_ROLE_BOOL);
 if(!key||key->width!=1||!eq(key->value.text[0],p?p->source.animator:s->source.animator)||!rgba||!orientation||orientation->width!=1||!zone||zone->width!=4||!msg||!reenable||!right)return false;
 const MarvelRetainedAnimAsset*asset=marvel_retained_anim_read(o->animations,key->value.text[0]);
 if(!asset||asset->source_generation!=o->common->source_generation||!marvel_retained_anim_owns(o->animations,asset))return false;
 MarvelStage01NonCharacterAnimatedEntry*e=o->entries+o->count++;
 *e=(MarvelStage01NonCharacterAnimatedEntry){.owner=o,.pickup=p,.spawner=s,.source=a,.join=j,.native_row=row,.object=p?&p->native.obj:&s->obj,
   .animator=p?&p->native.anim:&s->animator,.base=p?&p->base:&s->base,.input=p?&p->animated:&s->animated,.asset=asset,.generation=++*o->serial,.prepared=true};
 *e->input=(MarvelStage01NativeAnimatedInput){.source_descriptor=a,.source_generation=r->room_generation,.source_lease=asset->lease,.allocation_generation=e->generation,
   .prefix=a->common,.animator_key=key->value.text[0],.anim_data=&asset->base,.orientation=orientation->value.intv[0],
   .enable_messages_on_start=msg->value.flag,.reenable_messages_on_play=reenable->value.flag,.face_right_on_start=right->value.flag};
 memcpy(e->input->rgba,rgba->value.rgba,4);memcpy(e->input->audibility_zone,zone->value.intv,sizeof e->input->audibility_zone);
 e->ops=(MarvelStage01NativeAnimatedOps){.ctx=e,.owns_subject=subject,.set_active=active,.set_position=position,.set_flipped=flipped,.set_force_sync=sync,
  .read_editor=editor,.read_visibility_group=visibility_group,.active_collision_manager=collision,.invalidate_game_object=invalidate,.visit=visit,
  .animation_gate=gate,.animation_can_deliver=main_can,.animation_deliver=main_deliver,.animation_qualify_sound=main_sound,
  .read_network_frequency=frequency,.read_network_connected=network,.read_sector_size=sector,.fault=fault};
 e->overlay=(AnimMarvelMessageOps){.ctx=e,.gate=overlay_gate,.canDeliver=overlay_can,.deliver=overlay_deliver
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
  ,.qualifySoundId=overlay_sound
#endif
 };
 if(p)p->animated_ops=&e->ops;else{s->animated_ops=&e->ops;s->overlay_messages=&e->overlay;}
 return true;
}
bool marvel_stage01_noncharacter_animated_prepare(MarvelStage01NonCharacterAnimatedOwner*o,MarvelStage01ProductCommonOwner*c,
 MarvelStage01SourceRegistry*r,MarvelRetainedAnimOwner*a,MarvelStage01NonCharacterAnimatedEntry*entries,size_t cap,uint64_t*serial,const MarvelStage01NonCharacterAnimatedHooks*h){
 if(!o||o->prepared||!c||!c->prepared||!r||!r->prepared||r->room!=c->room||!a||a!=c->common.animations||!entries||!cap||!serial||!h||!h->ctx||!h->fault)return false;
 for(size_t i=0;i<cap;i++)if(entries[i].prepared||entries[i].object)return false;
 *o=(MarvelStage01NonCharacterAnimatedOwner){.common=c,.registry=r,.animations=a,.entries=entries,.capacity=cap,.serial=serial,.hooks=h,.prepared=true};return live(o);
}
bool marvel_stage01_noncharacter_bind_pickup(MarvelStage01NonCharacterAnimatedOwner*o,MarvelStage01LivePickup*p){return bind(o,p,NULL);}
bool marvel_stage01_noncharacter_bind_spawner(MarvelStage01NonCharacterAnimatedOwner*o,MarvelStage01LiveSpawner*s){return bind(o,NULL,s);}
bool marvel_stage01_noncharacter_owns_pickup(const MarvelStage01NonCharacterAnimatedOwner*o,const MarvelStage01LivePickup*p){
 if(!live(o)||!p)return false;for(size_t i=0;i<o->count;i++)if(o->entries[i].pickup==p)return source_owned(o->entries+i);return false;}
bool marvel_stage01_noncharacter_owns_spawner(const MarvelStage01NonCharacterAnimatedOwner*o,const MarvelStage01LiveSpawner*s){
 if(!live(o)||!s)return false;for(size_t i=0;i<o->count;i++)if(o->entries[i].spawner==s)return source_owned(o->entries+i);return false;}
