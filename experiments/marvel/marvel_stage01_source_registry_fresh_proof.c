#include "marvel_stage01_source_registry_fresh_proof.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static size_t power2(size_t n){size_t p=1;while(p<n){if(p>SIZE_MAX/2)return 0;p*=2;}return p;}
static size_t body_hash(const SceneObject*p,size_t mask){
 /* Raw pointer only indexes a temporary current native lookup table;
  * it is NEVER used as an original GUID or native lifetime token. */
 uintptr_t u=(uintptr_t)p;u>>=3;u^=u>>9;u*=UINT32_C(2654435761);u^=u>>11;return (size_t)u&mask;
}
static size_t guid_hash(MarvelCookedGuid g,size_t mask){
 uint32_t h=UINT32_C(2166136261);for(size_t i=0;i<16;i++){h^=g.identity[i];h*=UINT32_C(16777619);}return h&mask;
}
typedef struct Fresh {
 const MarvelStage01SourceRegistry*r;const MarvelStage01ClassAdmissionProof*p;
 const Scene*s;SceneNativeMembership*m;const MarvelSceneIdentityOwner*ids;
 const MarvelStage01SourceRegistryRow*rows;MarvelStage01SourceRegistryRow*registry_copy;
 SceneNativeMember*native_copy;
 uint16_t *body_table,*guid_table;
 size_t body_mask,guid_mask,count,physical;
 uint64_t registry_gen,native_serial,identity_serial;
 const uint64_t*native_serial_ptr,*identity_serial_ptr,*registry_serial_ptr;
 const MarvelSceneIdentitySlot*identity_slots;
 size_t identity_capacity;
} Fresh;
static size_t native_index(const Fresh*f,const SceneObject*body){
 if(!body)return SIZE_MAX;
 size_t i=body_hash(body,f->body_mask);
 while(f->body_table[i]){
  size_t n=(size_t)f->body_table[i]-1;
  if(f->native_copy[n].body==body)return n;
  i=(i+1)&f->body_mask;
 }
 return SIZE_MAX;
}
static bool capture_native(Fresh*f){
 if(f->m->count!=f->physical||f->m->scene!=f->s||f->s->nativeMembership!=f->m||f->m->fault||!f->m->serial||
    f->s->objectCount<0||f->s->objectCount>SCENE_MAX_OBJECTS||(size_t)f->s->objectCount!=f->physical)return false;
 for(size_t n=0;n<f->physical;n++){
  SceneNativeMember row=f->m->rows[n];
  if(!row.body||!row.incarnation||row.body!=f->s->objects[n]){
   f->m->fault=true;return false;
  }
  /* The native sidecar and actual list both authenticate this address.
   * Match actual current index and reject duplicate native admission. */
  if(row.body->index!=(int)n){f->m->fault=true;return false;}
  size_t i=body_hash(row.body,f->body_mask);
  while(f->body_table[i]){
    if(f->native_copy[f->body_table[i]-1].body==row.body){f->m->fault=true;return false;}
    i=(i+1)&f->body_mask;
  }
  f->native_copy[n]=row;f->body_table[i]=(uint16_t)(n+1);
 }
 return true;
}
static bool add_guid(Fresh*f,size_t n){
 MarvelCookedGuid g=f->registry_copy[n].id;
 if(eq(g,(MarvelCookedGuid){0}))return false;
 size_t i=guid_hash(g,f->guid_mask);
 while(f->guid_table[i]){
  if(eq(f->registry_copy[f->guid_table[i]-1].id,g))return false;
  i=(i+1)&f->guid_mask;
 }
 f->guid_table[i]=(uint16_t)(n+1);return true;
}
static bool current_member(const Fresh*f,const MarvelStage01SourceRegistryRow*r,SceneObject**out){
 if(!r||!r->body||!r->member_id||r->registration_generation!=f->registry_gen||r->texture||r->pending)return false;
 const size_t n=native_index(f,r->body);if(n==SIZE_MAX)return false;
 const uint32_t slot=(uint32_t)r->member_id;
 if(!slot||slot>f->identity_capacity)return false;
 const MarvelSceneIdentitySlot*v=f->identity_slots+slot-1;
 const SceneNativeMember*m=f->native_copy+n;
 /* Address was authenticated by complete current native membership
  * map. Exact original identity slot, owner lifetime and live index. */
 if(v->id!=r->member_id||v->body!=r->body||!v->owner_lifetime||v->owner_lifetime!=m->incarnation||
    f->s->objects[n]!=r->body||f->m->rows[n].body!=r->body||f->m->rows[n].incarnation!=m->incarnation||
    r->body->index!=(int)n)return false;
 if(out)*out=r->body;return true;
}
static bool source_ordinal(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,size_t*out){
 if(!c||!c->objects||!a||!out||c->object_count>SIZE_MAX/sizeof(*a))return false;
 const uintptr_t base=(uintptr_t)c->objects,v=(uintptr_t)a;
 if(v<base||(v-base)%sizeof(*a)||(v-base)/sizeof(*a)>=c->object_count)return false;
 *out=(v-base)/sizeof(*a);return true;
}
static bool emitted_ordinal(const MarvelStage01ClassAdmissionProof*p,const LvlObject*r,size_t*out){
 if(!p||!p->profile.header||!r||!out)return false;
 const uintptr_t base=(uintptr_t)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset),v=(uintptr_t)r;
 if(v<base||(v-base)%sizeof(*r)||(v-base)/sizeof(*r)>=412)return false;
 *out=(v-base)/sizeof(*r);return true;
}
static bool proof_authored(const Fresh*f,const MarvelStage01SourceRegistryRow*v,size_t*emitted,size_t*ordinal){
 SceneObject*actual=NULL;size_t i,j;
 if(v->external||v->pooled||!current_member(f,v,&actual)||!emitted_ordinal(f->p,v->native_row,&i)||
    !source_ordinal(f->p->plan.catalog,v->source,&j))return false;
 const MarvelStage01ActorJoin*join=f->p->joins+i;
 const MarvelStage01ActorReceipt*rp=f->p->receipts+i,*r=f->r->room->storage.receipts+i;
 const LvlObject*exact=(const LvlObject*)((const uint8_t*)f->p->profile.header+f->p->profile.header->objectsOffset)+i;
 if(!rp->actor_id||r->actor_id!=rp->actor_id||r->admitted_row!=rp->admitted_row||v->member_id!=rp->actor_id||
    join->source_ordinal!=j||!eq(join->source_guid,v->id)||!eq(v->source->common.id,v->id)||
    v->source->is_texture||v->native_row!=exact||rp->admitted_row!=exact||
    actual->kind!=join->native_kind||actual->pooled||actual->transient||!actual->name||
    !marvel_cooked_string_equals(v->source->common.name,actual->name)||
    exact->startActive!=v->source->common.starts_active||exact->pos[0]!=v->source->common.x||
    exact->pos[1]!=v->source->common.y||exact->pos[2]!=v->source->common.z||
    actual->startActive!=v->source_start_active||
    actual->initialPos.x!=v->source_initial_position.x||actual->initialPos.y!=v->source_initial_position.y||
    actual->initialPos.z!=v->source_initial_position.z)return false;
 *emitted=i;*ordinal=j;return true;
}
static bool snapshot_unchanged(const Fresh*f){
 /* Actual source callback reads may not swap the registry/physical
  * owner. Full exact contents compared before publishing this one
  * synchronous source proof; no digest or persistent cache. */
 if(!marvel_stage01_source_registry_active_scene(f->r,f->s)||f->r->rows!=f->rows||
    f->r->count!=f->count||f->r->generation!=f->registry_gen||f->r->serial!=f->registry_serial_ptr||
    f->s->nativeMembership!=f->m||f->m->fault||f->m->scene!=f->s||f->m->count!=f->physical||
    f->s->objectCount<0||(size_t)f->s->objectCount!=f->physical||f->m->serial!=f->native_serial_ptr||
    *f->native_serial_ptr!=f->native_serial||f->ids->serial!=f->identity_serial_ptr||
    *f->identity_serial_ptr!=f->identity_serial||f->ids->slots!=f->identity_slots||f->ids->capacity!=f->identity_capacity||
    f->ids->scene!=f->s||f->ids->ctx!=f->m||f->ids->read_lifetime!=sceneNativeMembershipRead||
    memcmp(f->rows,f->registry_copy,f->count*sizeof(*f->rows)))return false;
 for(size_t n=0;n<f->physical;n++){
  const SceneNativeMember*r=f->native_copy+n,*m=f->m->rows+n;
  if(m->body!=r->body||m->incarnation!=r->incarnation||f->s->objects[n]!=r->body||r->body->index!=(int)n)return false;
 }
 for(size_t i=0;i<f->count;i++)if(!f->registry_copy[i].texture&&!current_member(f,f->registry_copy+i,NULL))return false;
 return true;
}
bool marvel_stage01_source_registry_class_ready_fresh(const MarvelStage01SourceRegistry*r,MarvelStage01FreshRegistryReceipt*out){
 MarvelStage01FreshRegistryReceipt local={0};if(!out)out=&local;*out=(MarvelStage01FreshRegistryReceipt){0};
 if(!r||!r->class_proof||!r->room||!r->room->scene||!r->generation||
    !marvel_stage01_source_registry_active_scene(r,r->room->scene))return false;
 const MarvelStage01ClassAdmissionProof*p=r->class_proof;const Scene*s=r->room->scene;
 SceneNativeMembership*m=s->nativeMembership;const MarvelSceneIdentityOwner*ids=&r->room->identities;
 /* Preserve the exact generic owner read for any alternative native
  * lifetime callback instead of treating it as our installed sidecar. */
 if(!m||ids->read_lifetime!=sceneNativeMembershipRead||ids->ctx!=m){
  return out->accepted=marvel_stage01_source_registry_class_ready(r);
 }
 if(m!=&r->room->membership||ids->scene!=s||!ids->slots||!ids->capacity||!ids->serial||!m->serial||
    !p->plan.catalog||p->plan.catalog->object_count!=417||r->room->plan!=&p->plan||
    p->plan.joins!=p->joins||!r->room->storage.receipts||!p->profile.header||
    !r->rows||!r->serial||r->count>r->capacity||r->count>UINT16_MAX-1||
    s->objectCount<0||s->objectCount>SCENE_MAX_OBJECTS)return false;
 const size_t physical=(size_t)s->objectCount,count=r->count,bt=power2(2*(physical+1)),gt=power2(2*(count+1));
 if(!bt||!gt||count>SIZE_MAX/sizeof(MarvelStage01SourceRegistryRow))return false;
 Fresh f={.r=r,.p=p,.s=s,.m=m,.ids=ids,.rows=r->rows,.count=count,.physical=physical,
    .registry_gen=r->generation,.native_serial=*m->serial,.identity_serial=*ids->serial,.native_serial_ptr=m->serial,
    .identity_serial_ptr=ids->serial,.registry_serial_ptr=r->serial,.identity_slots=ids->slots,.identity_capacity=ids->capacity,
    .body_mask=bt-1,.guid_mask=gt-1};
 f.native_copy=calloc(physical?physical:1,sizeof(*f.native_copy));f.registry_copy=calloc(count?count:1,sizeof(*f.registry_copy));
 f.body_table=calloc(bt,sizeof(*f.body_table));f.guid_table=calloc(gt,sizeof(*f.guid_table));
 bool ok=false;
 if(!f.native_copy||!f.registry_copy||!f.body_table||!f.guid_table){
  /* Fresh proof optimization is optional under actual memory pressure.
   * Generic exact class ownership path remains available unchanged. */
  goto fallback;
 }
 out->specialized=true;out->current_rows=count;out->physical=physical;
 memcpy(f.registry_copy,r->rows,count*sizeof(*r->rows));
 ++out->native_passes;if(!capture_native(&f))goto done;
 bool seen[412]={0},textures[417]={0};
 for(size_t i=0;i<count;i++){
  const MarvelStage01SourceRegistryRow*v=f.registry_copy+i;size_t ordinal,emit;
  if(!add_guid(&f,i)||v->registration_generation!=f.registry_gen)goto done;
  if(v->texture){
   const MarvelStage01TypedActor*a=v->source;
   if(!source_ordinal(p->plan.catalog,a,&ordinal)||textures[ordinal]||!a->is_texture||
      !eq(a->common.id,v->id)||v->body||v->member_id||v->external||v->pooled||v->pending||
      !r->owns_static_texture||!r->owns_static_texture(r->texture_ctx,r->room,ordinal,a))goto done;
   textures[ordinal]=true;++out->textures;
  }else if(v->external||v->pooled){
   SceneObject*actual=NULL;if(!current_member(&f,v,&actual))goto done;
   if(v->external){if(!v->external_owner||!v->owns_external||!v->owns_external(v->external_owner,actual,v->id,v->member_id))goto done;}
   else if(!actual->pooled||!actual->transient)goto done;
   ++out->dynamic;
  }else{
   if(!proof_authored(&f,v,&emit,&ordinal)||seen[emit])goto done;
   seen[emit]=true;++out->authored;
  }
 }
 for(size_t i=0;i<412;i++)if(seen[i]!=(p->receipts[i].actor_id!=0))goto done;
 for(size_t i=0;i<417;i++)if(textures[i]!=p->plan.catalog->objects[i].is_texture)goto done;
 if(out->authored!=p->constructed||out->textures!=5||count!=out->authored+out->textures+out->dynamic||
    physical!=out->authored+out->dynamic)goto done;
 ++out->native_passes;ok=snapshot_unchanged(&f);
 goto done;
fallback:
 ok=marvel_stage01_source_registry_class_ready(r);
done:
 free(f.native_copy);free(f.registry_copy);free(f.body_table);free(f.guid_table);out->accepted=ok;return ok;
}
