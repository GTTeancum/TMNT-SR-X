#include "marvel_attack_fx_runtime.h"
#include "marvel_source_sha256.h"
#include <string.h>

static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
static bool hash(MarvelCookedBytes x,const uint8_t want[32]){
 uint8_t actual[32];if(!x.data||!x.size)return false;
 marvel_source_sha256(x.data,x.size,actual);return !memcmp(actual,want,32);
}
static bool equal(MarvelCookedBytes a,const char*b){return a.size==strlen(b)&&a.data&&!memcmp(a.data,b,a.size);}
static MarvelAttackFXRuntimeBody *body_from_base(MarvelAttackFXRuntime*o,const MarvelStage01NativeAnimatedBase*b){
 for(size_t i=0;i<MARVEL_ATTACK_FX_ASSET_COUNT;i++)for(size_t j=0;j<16;j++)if(&o->body[i][j].base==b)return &o->body[i][j];
 return NULL;
}
/* Pure local physical/source-sidecar join. Actual shared immutable
 * resource live proof is an additional obligation, not replaced here. */
static bool owns_base_subject(const MarvelAttackFXRuntime*o,const MarvelAttackFXRuntimeBody*x,const MarvelStage01NativeAnimatedBase*b){
 return o&&o->prepared&&!o->failed&&x&&b==&x->base&&x->fx&&x->source_bound&&x->resource&&
   b->object==&x->fx->obj&&b->animator==&x->fx->anim&&b->input==&x->input&&b->ops==&o->animated_ops&&
   x->input.source_descriptor==x->resource->input&&x->input.anim_data==x->resource->native_anim&&
   x->input.source_generation==x->resource->source_owner&&x->input.source_lease==x->resource->retained_lease;
}
static bool owns_base(void*u,const MarvelStage01NativeAnimatedBase*b){
 MarvelAttackFXRuntime*o=u;MarvelAttackFXRuntimeBody*x=body_from_base(o,b);
 return owns_base_subject(o,x,b)&&marvel_attack_fx_assets_owns_resource(&o->assets,x->resource);
}
static bool name_index(const AnimSet*s){
 if(!s||!s->hdr||!s->anims)return false;
 for(size_t i=0;i<s->hdr->animCount;i++)
   if(animFind(s,animString(s,s->anims[i].name))!=(int)i)return false;
 return true;
}
static bool visit(void*u,MarvelStage01NativeAnimatedBase*b,MarvelStage01AnimatedVisit v,float dt){
 (void)dt;
 if(!owns_base(u,b))return false;
 /* Detached ordinary FX source Init only reaches original AnimationData
  * name-index and animation Init. Retained actual native v4 parser and
  * source matching complete converter prove its data; no fake Reset/tick. */
 return v==MARVEL_ANIM_ANIMATOR_DATA_INIT&&b->animator->set==b->input->anim_data&&name_index(b->animator->set);
}
static bool gate(void*u,const MarvelStage01NativeAnimatedBase*b,bool*allowed){
 if(!allowed||!owns_base(u,b))return false;
 /* Original non-editor AnimatedGameObject handlers are subscribed even
  * while a pooled object is inactive. Detached objects cannot receive
  * active-frame events; if a native caller erroneously ticks one, fault. */
 if(!b->object->active||b->object->disposed)return false;
 *allowed=true;return true;
}
static bool message_exact(const AnimSet*s,uint32_t k,int32_t t,const char*d){
 if(!s||!s->hdr||!s->marvelMsgMeta||!d)return false;
 for(size_t i=0;i<s->hdr->msgCount;i++)if(s->msgs[i].kind==k&&s->marvelMsgMeta[i].customType==t&&
    !strcmp(animString(s,s->msgs[i].data),d))return true;
 return false;
}
static bool can_deliver(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,
    uint32_t k,int32_t t,const char*d){
 MarvelAttackFXRuntime*o=u;MarvelAttackFXRuntimeBody*x=body_from_base(o,b);
 if(!owns_base(u,b)||a!=b->animator||s!=x->resource->native_anim||!message_exact(s,k,t,d))return false;
 /* Real audio route is Wave's AudioManager adapter, only after this exact
  * native actor/source message check. No source/native audio indices guessed. */
 if(k==TANM_MSG_SOUND)return true;
 return o->message_system&&o->message_system->can_deliver&&o->message_system->deliver&&
   o->message_system->can_deliver(o->message_system->ctx,x->fx,s,k,t,d);
}
static bool deliver(void*u,MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,
    uint32_t k,int32_t t,const char*d){
 MarvelAttackFXRuntime*o=u;MarvelAttackFXRuntimeBody*x=body_from_base(o,b);
 return k!=TANM_MSG_SOUND&&can_deliver(u,b,a,s,k,t,d)&&
     o->message_system->deliver(o->message_system->ctx,x->fx,s,k,t,d);
}
static void fault(void*u,MarvelStage01NativeAnimatedBase*b,const char*why){
 (void)b;(void)why;((MarvelAttackFXRuntime*)u)->failed=true;
}
static bool read_resource(void*u,MarvelCookedBytes key,MarvelStage01AttackFXPoolResource*out){
 return marvel_attack_fx_assets_read_resource(&((MarvelAttackFXRuntime*)u)->assets,key,out);
}
static bool owns_resource(void*u,const MarvelStage01AttackFXPoolResource*r){
 return marvel_attack_fx_assets_owns_resource(&((MarvelAttackFXRuntime*)u)->assets,r);
}
static int source_clip(const AnimSet*s,MarvelCookedBytes key){
 if(!key.size)return -1;
 for(size_t i=0;i<s->hdr->animCount;i++)if(equal(key,animString(s,s->anims[i].name)))return (int)i;
 return -2;
}
static bool complete_fx(void*u,const MarvelStage01AttackFXPoolResource*r,FX*fx){
 MarvelAttackFXRuntime*o=u;
 if(!o->prepared||o->failed||!owns_resource(u,r)||!fx||o->pools.count>=MARVEL_ATTACK_FX_ASSET_COUNT)return false;
 size_t pool=o->pools.count;MarvelStage01AttackFXPool*p=o->pools.pools+pool;
 if(r!=&p->resource||!p->bodies)return false;
 size_t i;for(i=0;i<(size_t)p->allocated_count&&p->bodies+i!=fx;i++){}if(i>=(size_t)p->allocated_count)return false;
 MarvelAttackFXRuntimeBody*x=&o->body[pool][i];
 if(x->source_bound||o->next_generation==UINT64_MAX)return false;
 const MarvelStage01AttackFXInput*in=r->input;
 x->fx=fx;x->resource=r;x->source_bound=true;
 x->input=(MarvelStage01NativeAnimatedInput){.source_descriptor=in,.source_generation=r->source_owner,
    .source_lease=r->retained_lease,.allocation_generation=++o->next_generation,.prefix=in->prefix,
    .animator_key=in->animator_key,.anim_data=r->native_anim,.orientation=in->orientation,
    .enable_messages_on_start=in->enable_messages,.reenable_messages_on_play=in->reenable_messages,
    .face_right_on_start=in->face_right};
 memcpy(x->input.rgba,in->animation_color,4);memcpy(x->input.audibility_zone,in->audibility_zone,sizeof in->audibility_zone);
 if(!marvel_stage01_native_animated_bind(&x->base,&fx->obj,&fx->anim,&x->input,&o->animated_ops)||
    !marvel_stage01_native_animated_init(&x->base))return false;
 /* Source FX.Init binds Start/End AnimationID.Source. Empty remains
  * empty; nonempty must resolve actual exact authored clip. No playback. */
 x->start_clip=source_clip(r->native_anim,in->start_animation);
 x->end_clip=source_clip(r->native_anim,in->end_animation);
 if(x->start_clip==-2||x->end_clip==-2)return false;
 return fx->anim.marvelMessages==&x->base.typed_messages;
}
static bool register_pool(void*u,const MarvelStage01AttackFXPool*p,uint64_t*g){
 MarvelAttackFXRuntime*o=u;
 if(!p||!g||o->failed||!o->prepared||o->registered_count>=MARVEL_ATTACK_FX_ASSET_COUNT||p!=o->pools.pools+o->registered_count||
    p->native_pool.count!=p->allocated_count||p->allocated_count<1||p->allocated_count>16||p->native_pool.objects!=p->members||o->next_generation==UINT64_MAX)return false;
 for(size_t i=0;i<o->registered_count;i++)if(!strcmp(o->registered[i]->key,p->key))return false;
 const size_t i=o->registered_count;
 for(size_t j=0;j<(size_t)p->allocated_count;j++){
   MarvelAttackFXRuntimeBody*b=&o->body[i][j];FX*x=p->bodies+j;
   if(b->fx!=x||!b->base.initialized||!marvel_stage01_native_animated_is_live(&b->base)||
      x->obj.active||!x->obj.disposed||!x->obj.pooled||p->members[j]!=&x->obj)return false;
 }
 o->registered[i]=p;
 *g=o->registered_generation[i]=++o->next_generation;
 ++o->registered_count;return true;
}
static bool registered(void*u,const MarvelStage01AttackFXPool*p){
 MarvelAttackFXRuntime*o=u;
 if(!p||!o||o->failed||!o->prepared||o->animated_ops.ctx!=o||o->animated_ops.owns_subject!=owns_base||!p->bodies||!p->members||
    p->allocated_count<1||p->allocated_count>16||p->native_pool.count!=p->allocated_count||
    p->native_pool.objects!=p->members)return false;
 for(size_t i=0;i<o->registered_count;i++)if(o->registered[i]==p&&o->registered_generation[i]==p->pool_generation){
  const uint64_t generation=p->pool_generation;
  const int32_t count=p->allocated_count;
  const FX*bodies=p->bodies;SceneObject**members=p->members;
  const MarvelStage01AttackFXPoolResource*r=&p->resource;
  const uint64_t source=r->source_owner,lease=r->retained_lease,parsed=r->parse_generation,resource_id=r->resource;
  const MarvelStage01AttackFXInput*input=r->input;const AnimSet*anim=r->native_anim;
  /* One actual synchronous same-resource proof visit. Every body still
   * gets its independently exact physical Init/sidecar/allocation proof;
   * the SAME actual shared source/native backing is proved before and
   * after the visit, not repeatedly hashed/decoded 16 times. Public
   * individual owns_base above retains its original full live proof. */
  if(!marvel_attack_fx_assets_owns_resource(&o->assets,r))return false;
  for(size_t j=0;j<(size_t)count;j++){
    const MarvelAttackFXRuntimeBody*b=&o->body[i][j];const FX*x=bodies+j;
    if(b->resource!=r||b->fx!=x||members[j]!=&x->obj||!x->obj.initialized||!x->obj.pooled||
       x->obj.kind!=OBJ_FX||x->anim.set!=r->native_anim||!b->base.bound||!b->base.initialized||b->base.failed||
       !b->input.allocation_generation||!b->input.source_descriptor||!b->input.source_generation||!b->input.source_lease||
       !b->input.anim_data||!owns_base_subject(o,b,&b->base)||x->anim.marvelMessages!=&b->base.typed_messages)return false;
    for(size_t k=0;k<j;k++)if(o->body[i][k].input.allocation_generation==b->input.allocation_generation)return false;
  }
  return marvel_attack_fx_assets_owns_resource(&o->assets,r)&&
    !o->failed&&o->animated_ops.ctx==o&&o->animated_ops.owns_subject==owns_base&&
    o->registered[i]==p&&o->registered_generation[i]==generation&&p->pool_generation==generation&&
    r->source_owner==source&&r->retained_lease==lease&&r->parse_generation==parsed&&r->resource==resource_id&&r->input==input&&r->native_anim==anim&&
    p->allocated_count==count&&p->native_pool.count==count&&p->bodies==bodies&&p->members==members&&p->native_pool.objects==members;
 }
 return false;
}
static bool unregistered(void*u,const MarvelStage01AttackFXPool*p){
 MarvelAttackFXRuntime*o=u;
 for(size_t i=0;i<o->registered_count;i++)if(o->registered[i]==p)return false;
 return true;
}
static bool immutable_globals(const MarvelAttackFXImmutableSourceOps*ops,MarvelCookedBytes a,MarvelCookedBytes g,uint64_t gen){
 return ops&&ops->owns_immutable_decoded&&ops->owns_immutable_decoded(ops->ctx,"Attacks\\Attacks",a,gen)&&
    ops->owns_immutable_decoded(ops->ctx,"Global\\GameSettings",g,gen);
}
static bool global(void*u,MarvelCookedBytes a,MarvelCookedBytes g,uint64_t generation){
 MarvelAttackFXRuntime*o=u;
 return o->prepared&&!o->failed&&o->source_generation==generation&&
    same(a,o->attack.catalog.source)&&same(g,o->attack.settings_source)&&
    (o->immutable_source?immutable_globals(o->immutable_source,a,g,generation):(hash(a,o->attack_sha)&&hash(g,o->settings_sha)));
}
static bool add(void*u,MarvelCookedBytes k,int32_t n,bool persistent){
 MarvelAttackFXRuntime*o=u;
 if(!marvel_stage01_attack_fx_pool_add(&o->pools,k,n,persistent)){o->failed=true;return false;}
 ++o->add_visits;return true;
}
static bool owns(void*u,MarvelCookedBytes k,int32_t n,bool persistent){
 return marvel_stage01_attack_fx_pool_owns(&((MarvelAttackFXRuntime*)u)->pools,k,n,persistent);
}
bool marvel_attack_fx_runtime_prepare(MarvelAttackFXRuntime*o,MarvelCookedBytes a,
 MarvelCookedBytes settings,MarvelCookedBytes bundle,uint64_t generation,const MarvelAttackFXRuntimeMessageSystem*msg){
 if(!o||o->prepared||!generation)return false;
 if(!marvel_native_attack_owner_prepare(&o->attack,a,settings)||!marvel_attack_fx_assets_read_receipt(&o->assets,bundle))goto fail;
 marvel_source_sha256(a.data,a.size,o->attack_sha);marvel_source_sha256(settings.data,settings.size,o->settings_sha);
 o->source_generation=generation;o->message_system=msg;
 o->pool_ops=(MarvelStage01AttackFXPoolOps){.ctx=o,.read_actual_resource=read_resource,.owns_current_resource=owns_resource,
    .complete_original_fx_init=complete_fx,.register_global_pool=register_pool,.owns_registered_pool=registered,.confirmed_unregistered_pool=unregistered};
 o->pools.ops=&o->pool_ops;
 o->animated_ops=(MarvelStage01NativeAnimatedOps){.ctx=o,.owns_subject=owns_base,.visit=visit,
    .animation_gate=gate,.animation_can_deliver=can_deliver,.animation_deliver=deliver,.fault=fault};
 o->attack_ops=(MarvelNativeAttackOwnerOps){.ctx=o,.owns_original_globals=global,.add_original_fx_pool=add,.owns_registered_fx_pool=owns};
 o->prepared=true;return true;
fail:marvel_native_attack_owner_release(&o->attack);marvel_attack_fx_assets_release(&o->assets);memset(o,0,sizeof *o);return false;
}
bool marvel_attack_fx_runtime_bind_immutable_source(MarvelAttackFXRuntime*o,const MarvelAttackFXImmutableSourceOps*ops){
 if(!o||!o->prepared||o->failed||o->attack.init_complete||o->immutable_source||!ops||
    !immutable_globals(ops,o->attack.catalog.source,o->attack.settings_source,o->source_generation)||
    !hash(o->attack.catalog.source,o->attack_sha)||!hash(o->attack.settings_source,o->settings_sha)||
    !marvel_attack_fx_assets_bind_immutable_source(&o->assets,ops))return false;
 o->immutable_source=ops;return true;
}
bool marvel_attack_fx_runtime_load(MarvelAttackFXRuntime*o,MarvelCookedBytes key,
 MarvelCookedBytes actor,MarvelCookedBytes animator){
 return o&&o->prepared&&!o->failed&&
    marvel_attack_fx_assets_register_source(&o->assets,key,actor,animator,o->source_generation)&&
    marvel_attack_fx_assets_load_native(&o->assets,key);
}
bool marvel_attack_fx_runtime_init(MarvelAttackFXRuntime*o){
 if(!o||!o->prepared||o->failed)return false;
 for(size_t i=0;i<MARVEL_ATTACK_FX_EAGER_COUNT;i++)if(!o->assets.rows[i].native_live)return false;
 if(!marvel_native_attack_owner_init(&o->attack,&o->attack_ops,o->source_generation))return false;
 return o->registered_count==MARVEL_ATTACK_FX_EAGER_COUNT&&o->pools.count==MARVEL_ATTACK_FX_EAGER_COUNT&&o->add_visits==43&&marvel_attack_fx_runtime_still_live(o);
}
bool marvel_attack_fx_runtime_still_live(MarvelAttackFXRuntime*o){
 return o&&o->prepared&&!o->failed&&o->registered_count>=MARVEL_ATTACK_FX_EAGER_COUNT&&o->pools.count==o->registered_count&&
    marvel_native_attack_owner_still_live(&o->attack);
}
const MarvelNativeAttackOwner*marvel_attack_fx_runtime_attack_owner(MarvelAttackFXRuntime*o){
 return marvel_attack_fx_runtime_still_live(o)?&o->attack:NULL;
}
bool marvel_attack_fx_runtime_release_detached(MarvelAttackFXRuntime*o){
 if(!o||!o->prepared)return false;
 for(size_t i=0;i<o->registered_count;i++)for(size_t j=0;j<(size_t)o->registered[i]->allocated_count;j++)
      if(o->registered[i]->members[j]->active||!o->registered[i]->members[j]->disposed)return false;
 /* This owner never publishes the pools into a Scene. Actual global
  * deregistration precedes release; attached product needs explicit room
  * detach proof, not this eager-only API. */
 o->registered_count=0;
 memset(o->registered,0,sizeof o->registered);
 if(!marvel_stage01_attack_fx_pool_release_unregistered(&o->pools))return false;
 marvel_native_attack_owner_release(&o->attack);marvel_attack_fx_assets_release(&o->assets);
 memset(o,0,sizeof *o);return true;
}

bool marvel_attack_fx_runtime_add_character_pool(MarvelAttackFXRuntime*o,MarvelCookedBytes key,int32_t size,bool persistent){
 if(!marvel_attack_fx_runtime_still_live(o)||!equal(key,"FX\\HealthRegen")||size!=5||!persistent)return false;
 if(!marvel_stage01_attack_fx_pool_add(&o->pools,key,size,persistent))return false;
 ++o->character_add_visits;return true;
}
bool marvel_attack_fx_runtime_owns_character_pool(MarvelAttackFXRuntime*o,MarvelCookedBytes key,int32_t size,bool persistent){
 return marvel_attack_fx_runtime_still_live(o)&&equal(key,"FX\\HealthRegen")&&size==5&&persistent&&
   marvel_stage01_attack_fx_pool_owns(&o->pools,key,size,persistent);
}
