
#include "marvel_prologue_priority_slots.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
#include "marvel_prologue_camera_pass.h"
#include <string.h>
#define MPSPS_KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){
 return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);
}
static bool bad(MarvelProloguePrioritySlots*s){if(s)s->failed=true;return false;}
static bool live(const MarvelProloguePrioritySlots*s){
 return s&&s->ops&&s->manager&&s->owner&&s->incarnation&&!s->failed&&
 marvel_product_priority_source_ready(s->manager)&&s->ops->owns_slots(s->ops->ctx,s);
}
static bool scope(const MarvelProloguePrioritySlots*s){
 return live(s)&&s->phase!=MPSPS_NONE&&s->last_visit&&
 s->ops->owns_visit(s->ops->ctx,s,s->phase,s->last_visit);
}
static bool begin(MarvelProloguePrioritySlots*s,MarvelProloguePrioritySlotsVisit v,uint64_t id){
 if(!live(s)||s->phase!=MPSPS_NONE||!id||id<=s->last_visit||s->current_ref||s->query_live)return false;
 s->phase=v;s->last_visit=id;return scope(s)||bad(s);
}
static bool end(MarvelProloguePrioritySlots*s,bool ok){
 if(!scope(s))ok=false;
 s->phase=MPSPS_NONE;s->current_ref=NULL;s->query=NULL;s->query_live=false;
 return ok||bad(s);
}
static int ref_index(const MarvelProloguePrioritySlots*s,const MarvelProductPriorityRef*r){
 for(int i=0;i<3;i++)if(r==s->refs+i)return i;
 return -1;
}
static bool owns_ref(const MarvelProloguePrioritySlots*s,const MarvelProductPriorityRef*r){
 const int i=ref_index(s,r);
 return i>=0&&s->ids[i]&&r->identity==s->ids[i]&&r->owner==s->owner&&r->incarnation==s->incarnation&&
 r->manager==s->manager&&r->ops==&s->ref_ops&&r->constructed&&!r->failed&&
 s->ops->owns_ref(s->ops->ctx,s,(MarvelProloguePrioritySlotIndex)i,r,s->ids[i]);
}
static bool ref_visit(void*u,const MarvelProductPriorityRef*r,MarvelPriorityRefVisit v){
 MarvelProloguePrioritySlots*s=u;
 if(!scope(s)||!owns_ref(s,r))return false;
 if(v==MPSP_REF_GET_INFO)return s->phase==MPSPS_QUERY&&s->query_live&&s->query&&
  (r==s->primary||r==s->override);
 if(v==MPSP_REF_CTOR||v==MPSP_REF_SET_ID)return s->phase!=MPSPS_QUERY&&r==s->current_ref;
 return false;
}
static bool publish_id(void*u,MarvelProductPriorityRef*r,MarvelCookedBytes raw){
 MarvelProloguePrioritySlots*s=u;
 if(!scope(s)||r!=s->current_ref||!owns_ref(s,r)||s->phase==MPSPS_QUERY||
 !raw.data||!same(raw,r->id)||r->cached||r->info||s->property_step||
 s->setters==UINT64_MAX||s->property_visits>UINT64_MAX-3)return false;
 /* Source nonnull string branch only. CollectionID<string>.set_ID #9673
    calls RaisePropertyChanged ID, IsEmpty; derived #18610 then ID again.
    CollectionIDString #9158 reads ID nonnull on ID events and inherited
    #9682 calls actual #9683 OnPropertyChanged literal-ret. */
 const MarvelProloguePriorityProperty p[3]={MPSPS_PROPERTY_ID,MPSPS_PROPERTY_EMPTY,MPSPS_PROPERTY_ID};
 for(unsigned n=0;n<3;n++){
  s->property_step=n+1;
  if(!s->ops->owns_property_leaf(s->ops->ctx,s,r,p[n],s->property_step)||
   !scope(s)||!owns_ref(s,r)||!same(raw,r->id)||r->cached||r->info)return false;
  ++s->property_visits;
 }
 s->property_step=0;++s->setters;return true;
}
static bool init(MarvelProloguePrioritySlots*s,const MarvelProloguePrioritySlotsOps*o,
 MarvelProductPrioritySource*m,const void*owner,uint64_t incarnation,MarvelProloguePrioritySlotsKind kind){
 if(!s||s->ops||s->constructed||s->failed||!o||!o->owns_slots||!o->owns_visit||!o->retain_ref||!o->owns_ref||
 !o->owns_store||!o->owns_property_leaf||!m||!owner||!incarnation||
 (kind==MPSPS_TILE?!o->read_tile_id:!o->read_actor_id))return false;
 *s=(MarvelProloguePrioritySlots){.ops=o,.manager=m,.owner=owner,.incarnation=incarnation,.kind=kind};
 s->ref_ops=(MarvelProductPriorityRefOps){s,ref_visit,publish_id};
 return live(s)||bad(s);
}
static bool set_id(MarvelProloguePrioritySlots*s,MarvelProductPriorityRef*r,MarvelCookedBytes id){
 if(!scope(s)||s->current_ref||s->property_step||!id.data||!owns_ref(s,r))return false;
 s->current_ref=r;
 const uint64_t before=s->setters,notices=s->property_visits;
 bool ok=marvel_product_priority_ref_set_id(r,id)&&scope(s)&&
 s->setters==before+1&&s->property_visits==notices+3&&!s->property_step&&same(r->id,id);
 s->current_ref=NULL;return ok;
}
static bool new_ref(MarvelProloguePrioritySlots*s,MarvelProloguePrioritySlotIndex slot,MarvelCookedBytes initial){
 if(!scope(s)||s->current_ref||slot> MPSPS_READ_PRIMARY||s->ids[slot]||!initial.data)return false;
 MarvelProductPriorityRef*r=s->refs+slot;uint64_t id=0;
 if(!s->ops->retain_ref(s->ops->ctx,s,slot,r,&id)||!id)return false;
 for(unsigned j=0;j<3;j++)if(s->ids[j]==id)return false;
 s->ids[slot]=id;s->current_ref=r;
 /* Actual CLR backing initially null; base CollectionID ctor #9677 Clear
    or #9678 string argument performs the virtual #18610 setter once. */
 const bool ok=marvel_product_priority_ref_ctor(r,&s->ref_ops,s->manager,s->owner,s->incarnation,id,(MarvelCookedBytes){0});
 s->current_ref=NULL;
 return ok&&owns_ref(s,r)&&!r->id.data&&!r->id.size&&set_id(s,r,initial);
}
static bool store_slot(MarvelProloguePrioritySlots*s,bool over,MarvelProductPriorityRef*r){
 if(!scope(s)||!owns_ref(s,r))return false;
 if(over)s->override=r;else s->primary=r;
 return s->ops->owns_store(s->ops->ctx,s,over,r);
}
bool marvel_prologue_priority_slots_actor_ctor(MarvelProloguePrioritySlots*s,const MarvelProloguePrioritySlotsOps*o,
 MarvelProductPrioritySource*m,const void*owner,uint64_t incarnation,MarvelProloguePrioritySlotsKind kind,uint64_t visit){
 if((kind!=MPSPS_CAMERA&&kind!=MPSPS_TEXTURE)||!init(s,o,m,owner,incarnation,kind)||!begin(s,MPSPS_BASE_CTOR,visit))return false;
 /* #9330 new RenderPriorityID() then direct RenderPriority backing store;
    separate new RenderPriorityID() then OverrideRenderPriority backing store.
    Both default ID empty, NOT the renderer Default row's name. */
 bool ok=new_ref(s,MPSPS_CTOR_PRIMARY,MPSPS_KEY(""))&&store_slot(s,false,s->refs+MPSPS_CTOR_PRIMARY)&&
 new_ref(s,MPSPS_CTOR_OVERRIDE,MPSPS_KEY(""))&&store_slot(s,true,s->refs+MPSPS_CTOR_OVERRIDE);
 if(ok)s->constructed=true;
 return end(s,ok);
}
bool marvel_prologue_priority_slots_texture_background(MarvelProloguePrioritySlots*s,uint64_t visit){
 if(!s||s->kind!=MPSPS_TEXTURE||!s->constructed||s->read_done||s->background_set||
 s->primary!=s->refs+MPSPS_CTOR_PRIMARY||!begin(s,MPSPS_TEXTURE_BACKGROUND,visit))return false;
 /* Derived #17671 after base ctor: get same RenderPriority then SetID("Background"). */
 bool ok=set_id(s,s->primary,MPSPS_KEY("Background"));
 if(ok)s->background_set=true;
 return end(s,ok);
}
bool marvel_prologue_priority_slots_actor_read(MarvelProloguePrioritySlots*s,const MarvelStage01TypedActor*a,uint64_t visit){
 if(!s||!a||!s->constructed||s->kind==MPSPS_TILE||s->read_done||s->primary!=s->refs+MPSPS_CTOR_PRIMARY||
 s->override!=s->refs+MPSPS_CTOR_OVERRIDE||(s->kind==MPSPS_TEXTURE)!=a->is_texture||
 (s->kind==MPSPS_TEXTURE&&(!s->background_set||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.TextureGameObjectReadWriter")))||
 (s->kind==MPSPS_CAMERA&&!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter"))||
 !begin(s,MPSPS_ACTOR_READ,visit))return false;
 MarvelCookedBytes id={0};
 /* #1715 new default RenderPriorityID, base Read, actual ReadString and
    set_ID; #1961 then set_RenderPriority swaps backing to this distinct ref. */
 bool ok=new_ref(s,MPSPS_READ_PRIMARY,MPSPS_KEY(""))&&
 s->ops->read_actor_id(s->ops->ctx,s,a,&id)&&same(id,a->common.render_priority)&&
 set_id(s,s->refs+MPSPS_READ_PRIMARY,id)&&store_slot(s,false,s->refs+MPSPS_READ_PRIMARY);
 if(ok)s->read_done=true;
 /* Original ctor primary reference is retired from field, no explicit Dispose/Uninit. */
 return end(s,ok);
}
bool marvel_prologue_priority_slots_actor_reset(MarvelProloguePrioritySlots*s,uint64_t visit){
 if(!s||!s->constructed||!s->read_done||s->kind==MPSPS_TILE||s->primary!=s->refs+MPSPS_READ_PRIMARY||
 s->override!=s->refs+MPSPS_CTOR_OVERRIDE||s->resets==UINT64_MAX||!begin(s,MPSPS_ACTOR_RESET,visit))return false;
 /* Exact #9457 0x6b after LinkType store, before HitsProcessed.Clear:
    same OverrideRenderPriority.Clear #9679 -> default empty actual virtual setter. */
 bool ok=set_id(s,s->override,MPSPS_KEY(""));
 if(ok)++s->resets;
 return end(s,ok);
}
bool marvel_prologue_priority_slots_tile_ctor(MarvelProloguePrioritySlots*s,const MarvelProloguePrioritySlotsOps*o,
 MarvelProductPrioritySource*m,const void*owner,uint64_t incarnation,uint64_t visit){
 if(!init(s,o,m,owner,incarnation,MPSPS_TILE)||!begin(s,MPSPS_TILE_CTOR,visit))return false;
 /* #16601/#16602 new RenderPriorityID("Background") before base Layer ctor. */
 bool ok=new_ref(s,MPSPS_CTOR_PRIMARY,MPSPS_KEY("Background"))&&store_slot(s,false,s->refs+MPSPS_CTOR_PRIMARY);
 if(ok)s->constructed=true;
 return end(s,ok);
}
bool marvel_prologue_priority_slots_tile_read(MarvelProloguePrioritySlots*s,const MarvelCookedTileLayer*t,uint64_t visit){
 if(!s||!t||s->kind!=MPSPS_TILE||!s->constructed||s->read_done||s->primary!=s->refs+MPSPS_CTOR_PRIMARY||
 s->override||t->version<3||!t->has_priority||!begin(s,MPSPS_TILE_READ,visit))return false;
 MarvelCookedBytes id={0};
 /* Exact source #16678 version>=3: get same Priority then ReadString and
    SetID. No new RenderPriorityID and no SetPriority property replacement. */
 bool ok=s->ops->read_tile_id(s->ops->ctx,s,t,&id)&&same(id,t->priority)&&set_id(s,s->primary,id);
 if(ok)s->read_done=true;
 return end(s,ok);
}
static bool query_owns(const MarvelProloguePrioritySlots*s,const MarvelProductPriorityQuery*q){
 return scope(s)&&s->constructed&&s->read_done&&s->phase==MPSPS_QUERY&&s->query_live&&s->query==q&&q&&
 q->owner==s->owner&&q->incarnation==s->incarnation&&q->kind!=MPSP_SHADOW&&
 q->list&&q->list->camera&&q->list->camera->renderer==s->manager->renderer;
}
bool marvel_prologue_priority_slots_get_actor(MarvelProloguePrioritySlots*s,const MarvelProductPriorityQuery*q,bool over,MarvelProductPriorityRef**out){
 if(!out||!query_owns(s,q)||s->kind==MPSPS_TILE||
 (q->kind!=MPSP_ACTOR_NORMAL&&q->kind!=MPSP_ACTOR_FLAT))return false;
 MarvelProductPriorityRef*r=over?s->override:s->primary;
 if(!owns_ref(s,r)||!s->ops->owns_store(s->ops->ctx,s,over,r))return false;
 *out=r;return true; /* #9404/#9406 original backing getter */
}
bool marvel_prologue_priority_slots_get_tile(MarvelProloguePrioritySlots*s,const MarvelProductPriorityQuery*q,MarvelProductPriorityRef**out){
 if(!out||!query_owns(s,q)||s->kind!=MPSPS_TILE||
 (q->kind!=MPSP_TILE_NORMAL&&q->kind!=MPSP_TILE_FLAT)||!owns_ref(s,s->primary)||
 !s->ops->owns_store(s->ops->ctx,s,false,s->primary))return false;
 *out=s->primary;return true; /* #16635 original backing getter */
}
bool marvel_prologue_priority_slots_query(MarvelProloguePrioritySlots*s,const MarvelProductPriorityQueryOps*o,
 const MarvelProductPriorityQuery*q,uint64_t visit,float*out){
 if(!s||!o||!q||!out||!s->constructed||!s->read_done||q->owner!=s->owner||q->incarnation!=s->incarnation||
 q->kind==MPSP_SHADOW||s->query_live||!begin(s,MPSPS_QUERY,visit))return false;
 s->query=q;s->query_live=true;
 /* Root query callbacks must delegate actual getter requests to the same slots.
    Existing manager performs original branch and cache writes synchronously. */
 float rank=0;bool ok=query_owns(s,q)&&marvel_product_priority_query(s->manager,o,q,&rank)&&query_owns(s,q);
 if(!end(s,ok))return false;
 *out=rank;return true;
}
#undef MPSPS_KEY
#endif
