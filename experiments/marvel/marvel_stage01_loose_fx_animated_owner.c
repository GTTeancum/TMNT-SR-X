#include "marvel_stage01_loose_fx_animated_owner.h"
#include <math.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,sizeof a.identity);}
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool live(const MarvelLooseFXAnimatedOwner*o){return o&&o->prepared&&!o->failed&&o->common&&o->common->prepared&&!o->common->failed&&
 o->registry&&o->registry->prepared&&!o->registry->failed&&o->registry->room==o->common->room&&o->common->room&&o->pool&&o->hooks;}
static bool context(const MarvelLooseFXAnimatedOwner*o,MarvelCommonContext*c){return live(o)&&c&&
 marvel_stage01_product_common_read_context(o->common,c)&&!c->editor&&!c->network_connected&&
 c->active_scene==o->common->room->scene&&c->room_generation==o->common->room->room_generation;}
static bool index_of(const MarvelLooseFXAnimatedOwner*o,const MarvelStage01NativeAnimatedBase*b,size_t*out){
 if(!live(o)||!b||!out)return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++)if(b==&o->pool->body[i].base){*out=i;return true;}return false;
}
static bool admitted(const MarvelLooseFXAnimatedOwner*o,const MarvelLooseFXBody*b,const Scene*s){
 uint64_t incarnation=0;
 return s&&s==o->registry->room->scene&&b->native.obj.index>=0&&b->native.obj.index<s->objectCount&&
  s->objects[b->native.obj.index]==&b->native.obj&&s->nativeMembership&&
  sceneNativeMembershipRead(s->nativeMembership,s,&b->native.obj,&incarnation)&&incarnation;
}
static bool owns_body(const MarvelLooseFXAnimatedOwner*o,const MarvelLooseFXBody*b,size_t i){
 const MarvelLooseFXPoolOwner*p=o->pool;const Scene*s=NULL;
 if(!live(o)||i>=MARVEL_LOOSE_FX_POOL_SIZE||b!=p->body+i||!p->prepared||p->failed||p->animated_ops!=&o->ops||
    p->animations!=o->common->common.animations||p->generation!=o->common->source_generation||!p->source_ops||!p->asset||
    !p->source_ops->owns_asset(p->source_ops->ctx,key(p->key),p->source.source,p->generation)||
    !p->source_ops->owns_asset(p->source_ops->ctx,p->source.animator_key,p->asset->source_data,p->asset->source_generation)||
    !marvel_retained_anim_owns_view(p->animations,&b->view)||b->view.asset!=p->asset||
    b->base.object!=&b->native.obj||b->base.animator!=&b->native.anim||b->base.input!=&b->input||b->base.ops!=&o->ops||
    b->native.obj.kind!=OBJ_FX||!b->native.obj.vt||!b->native.obj.pooled||b->native.data!=&p->carrier||b->native.obj.link||
    b->input.source_descriptor!=&p->source||b->input.source_generation!=p->generation||
    b->input.source_lease!=b->view.lease||!b->input.allocation_generation||
    b->input.anim_data!=&b->view.native_view||!eq(b->input.animator_key,p->source.animator_key)||
    !guid_eq(b->input.prefix.id,p->source.prefix.id)||
    !o->hooks->read_scene(o->hooks->ctx,b,&s)||!o->hooks->owns_allocation(o->hooks->ctx,b,s!=NULL,b->input.allocation_generation))return false;
 if(o->entries[i].allocation&&o->entries[i].allocation!=b->input.allocation_generation)return false;
 if(!s)return b->native.obj.index==-1; /* genuine detached source identity */
 if(s!=o->registry->room->scene)return false;
 if(b->native.obj.index<0)return b->native.obj.index==-1; /* exact source pending proof by independent callback */
 return admitted(o,b,s);
}
static bool subject(void*u,const MarvelStage01NativeAnimatedBase*b){
 MarvelLooseFXAnimatedOwner*o=u;size_t i;
 if(!index_of(o,b,&i)||!owns_body(o,o->pool->body+i,i))return false;
 if(!o->entries[i].allocation)o->entries[i].allocation=b->input->allocation_generation;
 return true;
}
bool marvel_loose_fx_animated_owns(const MarvelLooseFXAnimatedOwner*o,const MarvelLooseFXBody*b){
 size_t i;return b&&index_of(o,&b->base,&i)&&owns_body(o,b,i);
}
static MarvelLooseFXBody*owner_body(MarvelLooseFXAnimatedOwner*o,const MarvelStage01NativeAnimatedBase*b,size_t*out){
 size_t i;if(!index_of(o,b,&i)||!subject(o,b))return NULL;if(out)*out=i;return o->pool->body+i;
}
static bool current_member(MarvelLooseFXAnimatedOwner*o,const MarvelLooseFXBody*b,const Scene**out){
 MarvelCommonContext c;const Scene*s=NULL;
 if(!context(o,&c)||!o->hooks->read_scene(o->hooks->ctx,b,&s)||s!=c.active_scene||!admitted(o,b,s))return false;
 if(out)*out=s;return true;
}
static void fault(void*u,MarvelStage01NativeAnimatedBase*b,const char*why){
 MarvelLooseFXAnimatedOwner*o=u;if(!o)return;
 const MarvelLooseFXBody*x=NULL;size_t i;if(index_of(o,b,&i))x=o->pool->body+i;
 o->failed=true;if(o->hooks&&o->hooks->fault)o->hooks->fault(o->hooks->ctx,x,why);
}
static bool editor(void*u,bool*out){MarvelCommonContext c;if(!out||!context(u,&c))return false;*out=c.editor;return true;}
static bool visibility(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out){
 MarvelLooseFXAnimatedOwner*o=u;MarvelLooseFXBody*x=owner_body(o,b,NULL);MarvelCookedGuid guid;
 if(!x||!out||!current_member(o,x,NULL)||!o->hooks->read_guid(o->hooks->ctx,x,&guid))return false;
 const MarvelStage01TypedCatalog*c=o->registry->room->plan->catalog;bool found=false;
 for(size_t i=0;i<c->group_count;i++){const MarvelStage01TypedGroup*g=c->groups+i;if(g->type!=3)continue;
  if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member)return false;
  for(size_t j=0;j<g->member_count;j++)found|=guid_eq(c->members[g->first_member+j],guid);}
 *out=found;return true;
}
static bool collision(void*u,bool*out){MarvelCommonContext c;if(!out||!context(u,&c))return false;*out=c.active_scene!=NULL;return true;}
static bool invalidate(void*u,SceneObject*n){
 MarvelLooseFXAnimatedOwner*o=u;MarvelCommonContext c;
 if(!context(o,&c)||!n)return false;
 for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;i++){
  MarvelLooseFXBody*b=o->pool->body+i;if(n!=&b->native.obj)continue;
  if(!subject(o,&b->base))return false;
  /* Original detached AddPool runs with source DisableInvalidate, no
   * fake scene member. Otherwise actual current physical owner needed. */
  if(c.collision_invalidation_disabled)return true;
  if(!current_member(o,b,NULL))return false;return marvel_stage01_common_runtime_invalidate_game_object(&o->common->common,n);
 }return false;
}
static bool active(void*u,MarvelStage01NativeAnimatedBase*b,bool value){return subject(u,b)&&marvel_stage01_native_animated_set_active(b,value);}
static bool position(void*u,MarvelStage01NativeAnimatedBase*b,Vec3 v){return subject(u,b)&&marvel_stage01_native_animated_set_position(b,v);}
static bool flip(void*u,MarvelStage01NativeAnimatedBase*b,bool f){return subject(u,b)&&marvel_stage01_native_animated_set_flipped(b,f);}
static bool sync(void*u,MarvelStage01NativeAnimatedBase*b,bool f){if(!subject(u,b))return false;b->force_sync=f;return true;}
static bool names(const AnimSet*s){
 if(!s||!s->hdr||!s->anims)return false;
 for(size_t i=0;i<s->hdr->animCount;i++){const char*k=animString(s,s->anims[i].name);if(!k||!*k||animFind(s,k)!=(int)i)return false;}return true;
}
static bool visit(void*u,MarvelStage01NativeAnimatedBase*b,MarvelStage01AnimatedVisit v,float dt){
 MarvelLooseFXAnimatedOwner*o=u;size_t i;MarvelLooseFXBody*x=owner_body(o,b,&i);
 if(!x)return false;MarvelLooseFXAnimatedEntry*e=o->entries+i;
 switch(v){
 case MARVEL_ANIM_ADD_MESSAGE_LINKS:
  if(!current_member(o,x,NULL)||!b->has_focus||!b->object->pooled||e->message18_visits==SIZE_MAX||!o->hooks->link_message18(o->hooks->ctx,x))return false;
  ++e->message18_visits;return true; /* original pooled GameObject2d only #18 */
 case MARVEL_ANIM_INIT_DEFAULT_PROPERTIES:return true; /* exact inherited empty method */
 case MARVEL_ANIM_ANIMATOR_DATA_INIT:return b->animator->set==b->input->anim_data&&names(b->animator->set);
 case MARVEL_ANIM_CLEAR_RENDER_PRIORITY:e->render_override=(MarvelCookedBytes){0};return true;
 case MARVEL_ANIM_CLEAR_HITS:e->hit_count=0;return true;
 case MARVEL_ANIM_RESET_HANDOFF:e->handoff_timer=0;e->handoff_reason=0;return true;
 case MARVEL_ANIM_SET_LINK_TYPE_NONE:e->link_type=0;x->native.linkType=0;return true;
 case MARVEL_ANIM_SET_LINK_NULL:
  if(x->native.link&&(!o->hooks->clear_link||!o->hooks->clear_link(o->hooks->ctx,x,x->native.link)))return false;
  x->native.link=NULL;return true;
 case MARVEL_ANIM_ANIMATION_FINISHED:return true; /* exact inherited base empty notification */
 case MARVEL_ANIM_TICK_HITS:return !e->hit_count&&isfinite(dt)&&dt>=0.f;
 case MARVEL_ANIM_TICK_HANDOFF:return false;
 default:return false;
 }
}
static bool gate(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out){
 MarvelLooseFXAnimatedOwner*o=u;MarvelLooseFXBody*x=owner_body(o,b,NULL);MarvelCommonContext c;
 if(!x||!out||!context(o,&c)||!current_member(o,x,NULL)||x->native.obj.disposed)return false;
 *out=!c.scene_messages_disabled;return true;
}
static bool origin(MarvelLooseFXAnimatedOwner*o,const MarvelLooseFXBody*b,const Animator*a,const AnimSet*s){
 return b&&marvel_loose_fx_animated_owns(o,b)&&a==&b->native.anim&&s&&a->set==s&&s->anims==b->input.anim_data->anims&&
 s->frames==b->input.anim_data->frames&&s->marvelMsgMeta==b->input.anim_data->marvelMsgMeta;
}
static bool exact(const AnimSet*s,uint32_t k,int32_t t,const char*d){if(!s||!s->hdr||!s->marvelMsgMeta||!d)return false;
 for(size_t i=0;i<s->hdr->msgCount;i++)if(s->msgs[i].kind==k&&s->marvelMsgMeta[i].customType==t&&!strcmp(animString(s,s->msgs[i].data),d))return true;return false;}
static bool can(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){
 MarvelLooseFXAnimatedOwner*o=u;MarvelLooseFXBody*x=owner_body(o,b,NULL);
 if(!x||!origin(o,x,a,s)||!exact(s,k,t,d))return false;
 if(k==TANM_MSG_SOUND)return true; /* actual native playback hook is separate */
 return o->hooks->message_can&&o->hooks->message_deliver&&o->hooks->message_can(o->hooks->ctx,x,a,s,k,t,d);
}
static bool deliver(void*u,MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d){
 MarvelLooseFXAnimatedOwner*o=u;MarvelLooseFXBody*x=owner_body(o,b,NULL);
 return x&&k!=TANM_MSG_SOUND&&can(u,b,a,s,k,t,d)&&current_member(o,x,NULL)&&o->hooks->message_deliver(o->hooks->ctx,x,a,s,k,t,d);
}
static bool sound(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,const char*d){
 MarvelLooseFXAnimatedOwner*o=u;MarvelLooseFXBody*x=owner_body(o,b,NULL);MarvelCommonContext c;
 return x&&origin(o,x,a,s)&&context(o,&c)&&gContextLoading&&d&&*d&&o->hooks->sound_qualify&&o->hooks->sound_qualify(o->hooks->ctx,x,a,s,d);
}
static bool frequency(void*u,const MarvelStage01NativeAnimatedBase*b,float*out){return subject(u,b)&&out&&(*out=0.f,true);}
static bool network(void*u,bool*out){MarvelCommonContext c;if(!out||!context(u,&c))return false;*out=c.network_connected;return true;}
static bool sector(void*u,float*x,float*y){MarvelLooseFXAnimatedOwner*o=u;if(!live(o)||!x||!y)return false;
 *x=o->common->common.settings.sector[0];*y=o->common->common.settings.sector[1];return *x>0.f&&*y>0.f;}
bool marvel_loose_fx_animated_prepare(MarvelLooseFXAnimatedOwner*o,MarvelStage01ProductCommonOwner*c,
 MarvelStage01SourceRegistry*r,MarvelLooseFXPoolOwner*p,const MarvelLooseFXAnimatedHooks*h){
 if(!o||o->prepared||!c||!c->prepared||!c->room||!r||!r->prepared||r->room!=c->room||!p||p->prepared||!h||
  !h->ctx||!h->owns_allocation||!h->read_scene||!h->read_guid||!h->link_message18||!h->fault)return false;
 *o=(MarvelLooseFXAnimatedOwner){.common=c,.registry=r,.pool=p,.hooks=h,.prepared=true};
 o->ops=(MarvelStage01NativeAnimatedOps){.ctx=o,.owns_subject=subject,.set_active=active,.set_position=position,.set_flipped=flip,
 .set_force_sync=sync,.read_editor=editor,.read_visibility_group=visibility,.active_collision_manager=collision,.invalidate_game_object=invalidate,
 .visit=visit,.animation_gate=gate,.animation_can_deliver=can,.animation_deliver=deliver,.animation_qualify_sound=sound,
 .read_network_frequency=frequency,.read_network_connected=network,.read_sector_size=sector,.fault=fault};
 return live(o);
}
const MarvelStage01NativeAnimatedOps *marvel_loose_fx_animated_ops(MarvelLooseFXAnimatedOwner*o){return live(o)?&o->ops:NULL;}
