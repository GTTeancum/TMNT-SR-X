#include "marvel_stage01_attack_fx_pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static bool key_equal(MarvelCookedBytes k,const char*s){return s&&k.data&&k.size==strlen(s)&&!memcmp(k.data,s,k.size);}
static bool copy(char*out,size_t n,MarvelCookedBytes a){
 if(a.size>=n||(a.size&&(!a.data||memchr(a.data,0,a.size))))return false;
 memset(out,0,n);if(a.size)memcpy(out,a.data,a.size);return true;}
static const char* known(MarvelCookedBytes k){
 const char*keys[]={"FX\\SlowFX","FX\\Webbed","FX\\CosmicHold","FX\\HealthRegen"};
 for(size_t i=0;i<4;i++)if(key_equal(k,keys[i]))return keys[i];
 return NULL;
}
static bool size_matches(MarvelCookedBytes k,int32_t n){return n==(key_equal(k,"FX\\HealthRegen")?5:16);}
static void free_pool(MarvelStage01AttackFXPool*p){
 free(p->objects);free(p->bodies);free(p->members);memset(p,0,sizeof *p);
}
static bool resource(const MarvelStage01AttackFXPoolOwner*o,const MarvelStage01AttackFXPoolResource*r){
 uint32_t bytes=0;
 return r&&r->input&&r->source_owner&&r->resource&&r->retained_lease&&r->parse_generation&&
 o->ops->owns_current_resource(o->ops->ctx,r)&&
 marvel_native_anim_backing_live(r->native_anim,r->actual_blob_bytes,r->actual_native_key,r->expected_backing,&bytes)&&bytes!=0;
}
static bool owns(const MarvelStage01AttackFXPoolOwner*o,const MarvelStage01AttackFXPool*p,int32_t n,bool persistent){
 if(!p||!p->pool_generation||p->persistent!=persistent||p->native_pool.count<n||
    !p->members||p->native_pool.objects!=p->members||p->native_pool.key!=p->key||
    !resource(o,&p->resource)||!o->ops->owns_registered_pool(o->ops->ctx,p))return false;
 for(int32_t i=0;i<p->native_pool.count;i++){
    const FX*x=p->bodies+i;
    if(p->members[i]!=&x->obj||x->obj.kind!=OBJ_FX||!x->obj.pooled||!x->obj.initialized||
       x->anim.set!=p->resource.native_anim)return false;
 }
 return true;
}
static bool valid_ops(const MarvelStage01AttackFXPoolOwner*o){
 return o&&o->ops&&o->ops->read_actual_resource&&o->ops->owns_current_resource&&
    o->ops->complete_original_fx_init&&o->ops->register_global_pool&&o->ops->owns_registered_pool;
}
bool marvel_stage01_attack_fx_pool_owns(MarvelStage01AttackFXPoolOwner*o,MarvelCookedBytes k,int32_t n,bool persistent){
 if(!valid_ops(o)||!known(k)||!size_matches(k,n)||!persistent)return false;
 for(size_t i=0;i<o->count;i++)if(key_equal(k,o->pools[i].key))return owns(o,o->pools+i,n,persistent);
 return false;
}
bool marvel_stage01_attack_fx_pool_add(MarvelStage01AttackFXPoolOwner*o,MarvelCookedBytes k,int32_t n,bool persistent){
 const char*name=known(k);if(!name||!valid_ops(o)||!size_matches(k,n)||!persistent)return false;
 for(size_t i=0;i<o->count;i++)if(key_equal(k,o->pools[i].key))return owns(o,o->pools+i,n,persistent);
 if(o->count>=4)return false;
 MarvelStage01AttackFXPool*p=o->pools+o->count;
 if(p->bodies||p->pool_generation)return false;
 if(!o->ops->read_actual_resource(o->ops->ctx,k,&p->resource)||!resource(o,&p->resource)||
    !key_equal(p->resource.input->actor_key,name))goto fail;
 const MarvelStage01AttackFXInput*f=p->resource.input;
 if(!copy(p->key,sizeof p->key,k)||!copy(p->data.animSet,sizeof p->data.animSet,f->animator_key)||
    !copy(p->data.startAnimation,sizeof p->data.startAnimation,f->start_animation)||
    !copy(p->data.renderPriority,sizeof p->data.renderPriority,f->prefix.render_priority))goto fail;
 p->data.dieOnAnimationFinish=f->die_animation;p->data.dieOnTimeLimit=f->die_timer;
 p->data.timeLimitMin=f->time_min;p->data.timeLimitMax=f->time_max;p->data.persistent=f->persistent;
 p->data.parallaxFactor[0]=f->parallax[0];p->data.parallaxFactor[1]=f->parallax[1];
 p->data.faceRightOnStart=f->face_right;
 p->persistent=persistent;p->allocated_count=n;
 p->objects=calloc((size_t)n,sizeof(*p->objects));p->bodies=calloc((size_t)n,sizeof(*p->bodies));
 p->members=calloc((size_t)n,sizeof(*p->members));
 if(!p->objects||!p->bodies||!p->members)goto fail;
 const char*base=strrchr(name,'\\');if(!base)goto fail;
 ++base;
 for(int32_t i=0;i<n;i++){
    LvlObject *row=p->objects+i;FX*x=p->bodies+i;
    int len=snprintf(row->name,sizeof row->name,"POOLED_%s_%03d",base,i);
    if(len<0||(size_t)len>=sizeof row->name)goto fail;
    row->flags=LVL_OBJ_POOLED;row->startActive=f->prefix.starts_active;
    row->pos[0]=f->prefix.x;row->pos[1]=f->prefix.y;row->pos[2]=f->prefix.z;
    if(!fxInitOriginalCarrier(x,&p->data,row))goto fail; /* no Init, Reset, SceneAdd */
    if(!o->ops->complete_original_fx_init(o->ops->ctx,&p->resource,x)||
       !x->obj.initialized||!x->obj.pooled||x->anim.set!=p->resource.native_anim)goto fail;
    /* Original AddPoolInternal sets Disposed=true and Active=false only
     * after virtual Init completes, then registers non-saveable object. */
    x->obj.disposed=true;x->obj.active=false;p->members[i]=&x->obj;
 }
 p->native_pool=(ScenePool){.key=p->key,.objects=p->members,.count=n,.sceneObject=-1,.ownsObjects=false};
 if(!o->ops->register_global_pool(o->ops->ctx,p,&p->pool_generation))goto fail;
 ++o->count; /* publication occurred; never free even if proof now fails */
 return owns(o,p,n,persistent);
fail:free_pool(p);return false;
}
bool marvel_stage01_attack_fx_pool_release_unregistered(MarvelStage01AttackFXPoolOwner*o){
 if(!valid_ops(o)||!o->ops->confirmed_unregistered_pool)return false;
 for(size_t i=0;i<o->count;i++)if(!o->ops->confirmed_unregistered_pool(o->ops->ctx,o->pools+i))return false;
 for(size_t i=0;i<o->count;i++)free_pool(o->pools+i);
 o->count=0;return true;
}
