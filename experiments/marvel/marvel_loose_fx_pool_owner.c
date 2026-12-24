#include "marvel_loose_fx_pool_owner.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool copy(char*out,size_t n,MarvelCookedBytes b){
 if(b.size>=n||(b.size&&(!b.data||memchr(b.data,0,b.size))))return false;
 memset(out,0,n);if(b.size)memcpy(out,b.data,b.size);return true;
}
static bool resource(const MarvelLooseFXPoolOwner*o){
 return o&&o->prepared&&!o->failed&&o->asset&&
  o->source_ops->owns_asset(o->source_ops->ctx,key(o->key),o->source.source,o->generation)&&
  o->source_ops->owns_asset(o->source_ops->ctx,o->source.animator_key,o->asset->source_data,o->asset->source_generation)&&
  marvel_retained_anim_owns(o->animations,o->asset);
}
static int clip(const AnimSet*s,MarvelCookedBytes k){
 if(!k.size)return -1;
 for(unsigned i=0;i<s->hdr->animCount;i++)if(eq(k,key(animString(s,s->anims[i].name))))return (int)i;
 return -2;
}
bool marvel_loose_fx_pool_prepare(MarvelLooseFXPoolOwner*o,MarvelRetainedAnimOwner*a,
 const MarvelLooseFXSourceOps*s,const MarvelStage01NativeAnimatedOps*ops,MarvelCookedBytes k,MarvelCookedBytes src,uint64_t gen,uint64_t*serial){
 /* Current reached ordinary source class: exact CubePickupSparks only.
  * A different loose FX needs its own source Reset/override qualification. */
 if(!o||o->prepared||o->failed||!a||!s||!ops||!s->owns_asset||!s->prepare_member_identity||
    !s->record_disposed_transition||!s->register_pool||!s->owns_pool||!s->read_disposed_time||!s->owns_admitted||!s->random_range||
    !eq(k,key("FX\\CosmicCubePickupSparks"))||!gen||!serial||*serial>UINT64_MAX-6||
    !s->owns_asset(s->ctx,k,src,gen)||!copy(o->key,sizeof o->key,k))return false;
 if(!marvel_stage01_attack_fx_input_read(src,key(o->key),&o->source))return false;
 const MarvelStage01AttackFXInput*f=&o->source;
 if(!isfinite(f->time_min)||!isfinite(f->time_max)||f->time_min>f->time_max||
    !eq(f->animator_key,key("Animations\\Pickup\\CosmicCube\\Spark\\Spark"))||
    !copy(o->carrier.animSet,sizeof o->carrier.animSet,f->animator_key)||
    !copy(o->carrier.startAnimation,sizeof o->carrier.startAnimation,f->start_animation)||
    !copy(o->carrier.renderPriority,sizeof o->carrier.renderPriority,f->prefix.render_priority))return false;
 o->asset=marvel_retained_anim_read(a,f->animator_key);
 if(!o->asset)return false;
 o->carrier.dieOnAnimationFinish=f->die_animation;o->carrier.dieOnTimeLimit=f->die_timer;
 o->carrier.timeLimitMin=f->time_min;o->carrier.timeLimitMax=f->time_max;o->carrier.persistent=f->persistent;
 o->carrier.parallaxFactor[0]=f->parallax[0];o->carrier.parallaxFactor[1]=f->parallax[1];o->carrier.faceRightOnStart=f->face_right;
 o->animations=a;o->source_ops=s;o->animated_ops=ops;o->generation=gen;o->serial=serial;o->prepared=true;
 if(resource(o))return true;o->failed=true;return false;
}
bool marvel_loose_fx_pool_owns_subject(const MarvelLooseFXPoolOwner*o,const MarvelStage01NativeAnimatedBase*base){
 if(!resource(o)||!base)return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++){
  const MarvelLooseFXBody*b=o->body+i;
  if(base!=&b->base)continue;
  return b->native.data==&o->carrier&&b->native.obj.pooled&&base->input==&b->input&&
   base->object==&b->native.obj&&base->animator==&b->native.anim&&base->ops==o->animated_ops&&
   b->input.source_descriptor==&o->source&&b->input.source_generation==o->generation&&
   b->input.source_lease==b->view.lease&&b->input.allocation_generation&&
   b->input.anim_data==&b->view.native_view&&b->view.asset==o->asset&&
   marvel_retained_anim_owns_view(o->animations,&b->view);
 }
 return false;
}
bool marvel_loose_fx_pool_owns_member(const MarvelLooseFXPoolOwner*o,const MarvelLooseFXBody*b){
 if(!resource(o)||!b)return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++)if(b==o->body+i)
  return o->members[i]==&b->native.obj&&b->native.obj.initialized&&b->native.obj.pooled&&
   b->native.data==&o->carrier&&b->base.input==&b->input&&b->base.object==&b->native.obj&&b->base.animator==&b->native.anim&&
   b->input.source_descriptor==&o->source&&b->input.anim_data==&b->view.native_view&&
   b->view.asset==o->asset&&marvel_retained_anim_owns_view(o->animations,&b->view)&&
   b->native.anim.set==&b->view.native_view&&marvel_stage01_native_animated_is_live(&b->base);
 return false;
}
bool marvel_loose_fx_pool_owns(const MarvelLooseFXPoolOwner*o){
 if(!resource(o)||!o->registered||!o->pool_generation||o->native_pool.key!=o->key||
   o->native_pool.count!=MARVEL_LOOSE_FX_POOL_SIZE||o->native_pool.objects!=o->members||
   !o->source_ops->owns_pool(o->source_ops->ctx,o,&o->native_pool,o->pool_generation,true))return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++)if(!marvel_loose_fx_pool_owns_member(o,o->body+i))return false;
 return true;
}
bool marvel_loose_fx_pool_add(MarvelLooseFXPoolOwner*o,MarvelCookedBytes k,int32_t count,bool persistent){
 if(!resource(o)||!eq(k,key(o->key))||count!=MARVEL_LOOSE_FX_POOL_SIZE||!persistent||o->add_visits==SIZE_MAX)return false;
 if(o->registered){if(!marvel_loose_fx_pool_owns(o))return false;++o->add_visits;return true;}
 if(*o->serial>UINT64_MAX-6)return false;
 const MarvelStage01AttackFXInput*f=&o->source;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++){
  MarvelLooseFXBody*b=o->body+i;LvlObject*r=&b->carrier;
  int n=snprintf(r->name,sizeof r->name,"POOLED_%s_%03u",o->key+3,(unsigned)i);
  if(n<0||(size_t)n>=sizeof r->name)goto fail;
  r->flags=LVL_OBJ_POOLED;r->startActive=f->prefix.starts_active;
  r->pos[0]=f->prefix.x;r->pos[1]=f->prefix.y;r->pos[2]=f->prefix.z;
  if(!fxInitOriginalCarrier(&b->native,&o->carrier,r)||
     !o->source_ops->prepare_member_identity(o->source_ops->ctx,o,b,i)||
     !marvel_retained_anim_create_view(o->animations,o->asset,0,0,&b->view))goto fail;
  b->input=(MarvelStage01NativeAnimatedInput){.source_descriptor=f,.source_generation=o->generation,
    .source_lease=b->view.lease,.allocation_generation=++*o->serial,.prefix=f->prefix,.animator_key=f->animator_key,
    .anim_data=&b->view.native_view,.orientation=f->orientation,.enable_messages_on_start=f->enable_messages,
    .reenable_messages_on_play=f->reenable_messages,.face_right_on_start=f->face_right};
  memcpy(b->input.rgba,f->animation_color,4);memcpy(b->input.audibility_zone,f->audibility_zone,sizeof f->audibility_zone);
  if(!marvel_stage01_native_animated_bind(&b->base,&b->native.obj,&b->native.anim,&b->input,o->animated_ops)||
     !marvel_stage01_native_animated_init(&b->base))goto fail;
  b->start_clip=clip(b->native.anim.set,f->start_animation);b->end_clip=clip(b->native.anim.set,f->end_animation);
  if(b->start_clip==-2||b->end_clip==-2)goto fail;
  b->native.obj.disposed=true;
  if(!o->source_ops->record_disposed_transition(o->source_ops->ctx,o,&b->native.obj))goto fail;
  b->native.obj.active=false;o->members[i]=&b->native.obj;
 }
 o->native_pool=(ScenePool){.key=o->key,.objects=o->members,.count=count,.sceneObject=-1,.ownsObjects=false};
 o->pool_generation=++*o->serial;
 if(!o->source_ops->register_pool(o->source_ops->ctx,o,&o->native_pool,o->pool_generation,true))goto fail;
 o->registered=true;if(!marvel_loose_fx_pool_owns(o))goto fail;
 ++o->add_visits;return true;
fail:o->failed=true;return false;
}
MarvelLooseFXBody*marvel_loose_fx_pool_pick_disposed(MarvelLooseFXPoolOwner*o){
 if(!marvel_loose_fx_pool_owns(o))return NULL;
 MarvelLooseFXBody*b=NULL;uint64_t oldest=0;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++){
  MarvelLooseFXBody*x=o->body+i;uint64_t at;
  if(!x->native.obj.disposed)continue;
  if(x->native.obj.active||!o->source_ops->read_disposed_time(o->source_ops->ctx,o,&x->native.obj,&at))return NULL;
  if(!b||at<oldest){b=x;oldest=at;}
 }
 return b;
}
bool marvel_loose_fx_pool_reset_admitted(MarvelLooseFXPoolOwner*o,MarvelLooseFXBody*b,Scene*s){
 if(!s||!marvel_loose_fx_pool_owns(o)||!marvel_loose_fx_pool_owns_member(o,b)||
    !o->source_ops->owns_admitted(o->source_ops->ctx,o,b,s))return false;
 FX*x=&b->native;SceneObject*n=&x->obj;
 if(n->disposed||!n->startActive||n->index<0||n->index>=s->objectCount||s->objects[n->index]!=n)return false;
 if(!marvel_stage01_native_animated_reset(&b->base))return false;
 bool editor;if(!o->animated_ops->read_editor||!o->animated_ops->read_editor(o->animated_ops->ctx,&editor)||editor)return false;
 /* Original noneditor FX.Reset uses CurrentAnimationID=0 for an empty
  * Start AnimationID, unlike Pickup; setting current ID does not replay. */
 unsigned id=b->start_clip<0?0u:(unsigned)b->start_clip;
 if(!animatorRequireMarvelClip(&x->anim,id))return false;
 animatorSetAnim(&x->anim,(int)id);animatorSetFrame(&x->anim,0);x->anim.paused=false;
 if(animatorMarvelMessageFault(&x->anim))return false;
 b->render_priority_override=-1;x->timer=0;x->dead=false;b->has_die_override=false;
 x->dieOnAnimationFinish=o->source.die_animation;
 if(!o->source_ops->random_range(o->source_ops->ctx,o->source.time_min,o->source.time_max,&x->timeLimit)||
    !isfinite(x->timeLimit)||x->timeLimit<o->source.time_min||x->timeLimit>o->source.time_max)return false;
 return o->source_ops->owns_admitted(o->source_ops->ctx,o,b,s)&&marvel_loose_fx_pool_owns_member(o,b)&&!n->disposed;
}
bool marvel_loose_fx_pool_retire(MarvelLooseFXPoolOwner*o,void*ctx,bool(*retired)(void*,const MarvelLooseFXPoolOwner*)){
 if(!o||!o->prepared||!retired||!retired(ctx,o))return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++)if(o->body[i].native.obj.initialized&&
    (o->body[i].native.obj.active||!o->body[i].native.obj.disposed))return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++)if(o->body[i].view.live)marvel_retained_anim_release_view(&o->body[i].view);
 memset(o,0,sizeof *o);return true;
}
