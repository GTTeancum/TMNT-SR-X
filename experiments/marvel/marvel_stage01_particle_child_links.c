#include "marvel_stage01_particle_child_links.h"
#include <math.h>
#include <string.h>
static bool finite3(Vec3 x){return isfinite(x.x)&&isfinite(x.y)&&isfinite(x.z);}
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(&a,&b,sizeof(a));}
static bool live(const MarvelParticleChildLinks*o){
 return o&&o->prepared&&!o->failed&&o->common&&o->common->prepared&&!o->common->failed&&
  o->registry&&o->registry->prepared&&!o->registry->failed&&o->registry->room==o->common->room&&
  o->common->room&&o->common->room->room_generation==o->room_generation&&
  marvel_stage01_source_registry_active_scene(o->registry,o->common->room->scene);
}
static bool parent_row(const MarvelParticleChildLinks*o,const MarvelStage01CommonRuntimeActor*p,const MarvelStage01SourceRegistryRow**v){
 return live(o)&&p&&p->runtime==o->common&&p->registered&&!p->failed&&p->character&&p->allocation_generation&&
  p==marvel_stage01_common_runtime_actor(o->common,p->character)&&p->common&&
  marvel_stage01_common_actor_is_live(p->common)&&p->character->scene==o->common->room->scene&&
  marvel_stage01_source_registry_find_body(o->registry,&p->character->obj,v);
}
static bool child_row(const MarvelParticleChildLinks*o,const MarvelParticleFXNative*c,MarvelSceneIdentity m,uint64_t a,
 const MarvelStage01SourceRegistryRow**v){
 return live(o)&&c&&m&&a&&c->native.obj.kind==OBJ_PARTICLEFX&&marvel_particle_fx_native_is_live(c)&&
  o->owns_child(o->child_ctx,c,m,a)&&marvel_stage01_source_registry_find_body(o->registry,&c->native.obj,v)&&(*v)->member_id==m;
}
static bool row_live(const MarvelParticleChildLinks*o,const MarvelParticleChildLink*r){
 const MarvelStage01SourceRegistryRow*p,*c;
 return parent_row(o,r->parent,&p)&&child_row(o,r->child,r->child_member,r->child_allocation,&c)&&
  r->parent_allocation==r->parent->allocation_generation&&p->member_id==r->parent_member&&
  eq(p->id,r->parent_guid)&&eq(c->id,r->child_guid)&&r->child->native.link==&r->parent->character->obj;
}
static bool position(const MarvelStage01CommonRuntimeActor*p,const MarvelParticleFXNative*c,Vec3*out){
 /* Original base GetChildAttachmentPoint returns virtual Position.
  * Actual Character Position is the retained SceneObject Position
  * (not its rigidbody's separate pending displacement). */
 Vec3 v=p->character->obj.pos,a=c->native.linkAttachmentOffset;
 *out=(Vec3){v.x+a.x,v.y+a.y,v.z+a.z};return finite3(*out);
}
static size_t find(const MarvelParticleChildLinks*o,const MarvelParticleFXNative*c){
 for(size_t i=0;i<o->count;i++)if(o->rows[i].child==c)return i;return SIZE_MAX;
}
bool marvel_particle_child_links_prepare(MarvelParticleChildLinks*o,MarvelStage01CommonRuntime*r,
 MarvelStage01SourceRegistry*g,MarvelParticleChildLink*rows,size_t cap,void*ctx,
 bool(*owns)(void*,const MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t)){
 if(!o||o->prepared||!r||!r->prepared||r->failed||!r->room||!g||!g->prepared||g->failed||g->room!=r->room||
    !rows||!cap||cap>SIZE_MAX/sizeof(*rows)||!owns)return false;
 memset(rows,0,cap*sizeof(*rows));*o=(MarvelParticleChildLinks){.common=r,.registry=g,.rows=rows,.capacity=cap,
 .room_generation=r->room->room_generation,.child_ctx=ctx,.owns_child=owns,.prepared=true};return true;
}
bool marvel_particle_child_link_set(MarvelParticleChildLinks*o,MarvelStage01CommonRuntimeActor*p,
 MarvelParticleFXNative*c,MarvelSceneIdentity m,uint64_t a,int32_t type,Vec3 offset,Vec3*out){
 const MarvelStage01SourceRegistryRow*pr,*cr;
 if(!out||type!=0||!finite3(offset)||!parent_row(o,p,&pr)||!child_row(o,c,m,a,&cr))return false;
 ParticleFX*n=&c->native;SceneObject*parent=&p->character->obj;
 /* The original assertion tests _link != _link.Link (not a general
  * ancestry scan). Current supported Character parent isn't self-linked. */
 if(parent==&n->obj||parent->link==parent||n->obj.link)return false;
 size_t i=find(o,c);
 if(i!=SIZE_MAX&&(!row_live(o,o->rows+i)||o->rows[i].child_member!=m||o->rows[i].child_allocation!=a))return false;
 if((i==SIZE_MAX&&n->link)||(i==SIZE_MAX&&o->count==o->capacity))return false;
 n->linkType=type;n->linkAttachmentOffset=offset;
 if(n->link!=parent){
  if(i!=SIZE_MAX){memmove(o->rows+i,o->rows+i+1,(o->count-i-1)*sizeof(*o->rows));--o->count;}
  n->link=parent;
  o->rows[o->count++]=(MarvelParticleChildLink){.parent=p,.child=c,.parent_member=pr->member_id,.child_member=m,
    .parent_allocation=p->allocation_generation,.child_allocation=a,.parent_guid=pr->id,.child_guid=cr->id};
 }
 /* ResetLinkPosition is called on every nonnull setter, even same link. */
 if(!position(p,c,&n->linkPrevious)){o->failed=true;return false;}
 *out=n->linkPrevious;return true;
}
bool marvel_particle_child_link_clear(MarvelParticleChildLinks*o,MarvelParticleFXNative*c,MarvelSceneIdentity m,uint64_t a){
 const MarvelStage01SourceRegistryRow*v;
 if(!child_row(o,c,m,a,&v))return false;
 size_t i=find(o,c);if(i==SIZE_MAX)return !c->native.link;
 if(!row_live(o,o->rows+i)||o->rows[i].child_member!=m||o->rows[i].child_allocation!=a)return false;
 memmove(o->rows+i,o->rows+i+1,(o->count-i-1)*sizeof(*o->rows));--o->count;
 memset(o->rows+o->count,0,sizeof(*o->rows));c->native.link=NULL;
 /* Original null set_Link does not reset previous position/type/offset. */
 return true;
}
bool marvel_particle_child_link_position(const MarvelParticleChildLinks*o,const MarvelParticleFXNative*c,
 MarvelSceneIdentity m,uint64_t a,Vec3*out){
 if(!live(o)||!c||!out)return false;size_t i=find(o,c);
 return i!=SIZE_MAX&&o->rows[i].child_member==m&&o->rows[i].child_allocation==a&&row_live(o,o->rows+i)&&
     position(o->rows[i].parent,c,out);
}
bool marvel_particle_child_links_count(const MarvelParticleChildLinks*o,const MarvelStage01CommonRuntimeActor*p,size_t*out){
 const MarvelStage01SourceRegistryRow*v;if(!out||!parent_row(o,p,&v))return false;*out=0;
 for(size_t i=0;i<o->count;i++){if(!row_live(o,o->rows+i))return false;if(o->rows[i].parent==p)++*out;}return true;
}
bool marvel_particle_child_link_at(const MarvelParticleChildLinks*o,const MarvelStage01CommonRuntimeActor*p,size_t n,const MarvelParticleChildLink**out){
 size_t count;if(!out||!marvel_particle_child_links_count(o,p,&count)||n>=count)return false;
 for(size_t i=0;i<o->count;i++)if(o->rows[i].parent==p){if(!n--){*out=o->rows+i;return true;}}return false;
}
