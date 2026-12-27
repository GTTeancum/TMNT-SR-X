
#include "marvel_product_render_priority_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
#include "marvel_product_native_platform_ctor.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_prologue_camera_pass.h"
#include "marvel_source_sha256.h"
#include <math.h>
#include <string.h>
#define MPSP_KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){
 return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);
}
static bool valid(MarvelCookedBytes a){return a.data||!a.size;}
static bool bad(MarvelProductPrioritySource*m){if(m)m->failed=true;return false;}
static bool refbad(MarvelProductPriorityRef*r){if(r)r->failed=true;return false;}
/* Explicit source constructor called from actual MARVEL_CTOR_RENDERER_CREATE,
 * before the physical GraphicsDeviceManager/scanout construction. */
bool marvel_product_priority_source_ctor(MarvelProductPrioritySource*m,MarvelProductNativePlatformCtor*p){
 if(!m||!p||m!=&p->priority_source||m->constructed||m->failed||!p->prepared||p->failed||
 !p->globals||!p->serial||p->serial!=p->globals->serial||p->generation!=p->globals->generation||
 !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_RENDERER_CREATE)||
 p->renderer||*p->serial>UINT64_MAX-3)return false;
 *m=(MarvelProductPrioritySource){.platform=p,.generation=p->generation,.identity=++*p->serial};
 /* Original #18626 new Dictionary then new List, distinct embedded native storage. */
 m->dictionary_identity=++*p->serial;m->list_identity=++*p->serial;m->constructed=true;return true;
}
bool marvel_product_priority_source_owns_ctor(const MarvelProductPrioritySource*m,const MarvelProductNativePlatformCtor*p){
 return m&&p&&m==&p->priority_source&&m->constructed&&!m->failed&&m->platform==p&&p->prepared&&!p->failed&&
 p->globals&&p->generation==p->globals->generation&&m->generation==p->generation&&m->identity&&
 m->identity<m->dictionary_identity&&m->dictionary_identity<m->list_identity&&p->serial&&*p->serial>=m->list_identity;
}
bool marvel_product_priority_source_bind(MarvelProductPrioritySource*m,MarvelProductBootRenderer*r,const MarvelProductPrioritySourceOps*o){
 MarvelProductNativePlatformCtor*p=m?m->platform:NULL;
 if(!marvel_product_priority_source_owns_ctor(m,p)||m->bound||!o||!o->owns_load_current||!o->read_loaded_list||!o->owns_loaded_list||!r||!r->prepared||r->failed||r->prefix_ready||
 r->priority_source||r->generation!=m->generation||r->services!=p->globals||!p->globals->constructed||
 !p->renderer||p->renderer!=p->globals->ctor[MARVEL_CTOR_RENDERER_CREATE]||
 !marvel_product_native_platform_ctor_owns(p,MARVEL_CTOR_RENDERER_CREATE,p->renderer))return false;
 m->ops=o;m->renderer=r;m->renderer_identity=p->renderer;r->priority_source=m;m->bound=true;return true;
}
static bool bound(const MarvelProductPrioritySource*m){
 const MarvelProductNativePlatformCtor*p=m?m->platform:NULL;const MarvelProductBootRenderer*r=m?m->renderer:NULL;
 return marvel_product_priority_source_owns_ctor(m,p)&&m->bound&&m->ops&&r&&r->prepared&&!r->failed&&r->priority_source==m&&
 r->services==p->globals&&r->generation==m->generation&&m->renderer_identity==p->renderer&&
 p->globals->ctor[MARVEL_CTOR_RENDERER_CREATE]==p->renderer&&r->ops&&
 r->ops->owns_actual_epoch(r->ops->ctx,r->generation,r->engine);
}
bool marvel_product_priority_source_load_current(MarvelProductPrioritySource*m){
 if(!bound(m)||m->load_current_seen||m->ready||!m->renderer->prefix_ready||m->renderer->tail_ready||
 !m->renderer->ops->owns_actual_renderer_visit(m->renderer->ops->ctx,m->renderer->services)||
 !m->ops->owns_load_current(m->ops->ctx,m))return bad(m);
 m->load_current_seen=true;return true;
}
static const MarvelProductBootRendererPriority*lookup(const MarvelProductPrioritySource*m,MarvelCookedBytes id){
 if(!id.data)return NULL;
 for(size_t i=0;i<m->dict_count;i++)if(same(m->dictionary[i]->name,id))return m->dictionary[i];
 return NULL;
}
static bool value(const MarvelProductPrioritySource*m,const MarvelProductBootRendererPriority*i,float*out){
 if(!out)return false;
 if(!i){*out=0;return true;}
 for(size_t n=0;n<m->count;n++)if(m->list[n]==i){*out=m->values[n];return isfinite(*out);}
 return false;
}
typedef struct ShadowField {MarvelCookedBytes id;unsigned visits;} ShadowField;
static bool shadow_field(void*u,const MarvelCookedEngineSharedField*f){
 ShadowField*s=u;
 if(!strcmp(f->name,"ShadowPriority")){
  if(s->visits||f->kind!=MARVEL_ENGINE_SHARED_TEXT||!f->value.text.data||!f->value.text.size)return false;
  s->id=f->value.text;++s->visits;
 }
 return true;
}
bool marvel_product_priority_source_init(MarvelProductPrioritySource*m,MarvelCookedBytes b){
 static const uint8_t expected[32]={0xd1,0x50,0x1f,0xf7,0x94,0x6c,0xee,0xf9,0x51,0xdf,0x80,0xdc,0x47,0x1a,0xab,0x27,0x65,0xca,0x86,0x96,0x97,0xd8,0x29,0xa2,0x1b,0xca,0xe9,0x45,0x24,0x8c,0x77,0x41};
 if(!bound(m)||!m->load_current_seen||m->ready||m->count||m->dict_count||m->assignments||!b.data||b.size!=2886)return bad(m);
 MarvelProductBootRenderer*r=m->renderer;uint8_t digest[32];
 if(!r->prefix_ready||r->tail_ready||r->priorities_source.data!=b.data||r->priorities_source.size!=b.size||
 r->priority_count!=26||!r->ops->owns_actual_renderer_visit(r->ops->ctx,r->services)||
 !r->ops->owns_actual_priorities(r->ops->ctx,b,m->generation))return bad(m);
 marvel_source_sha256(b.data,b.size,digest);if(memcmp(digest,expected,32))return bad(m);
 m->source=b;
 if(!m->ops->read_loaded_list(m->ops->ctx,m,b,&m->typed_list,&m->cache_item)||!m->typed_list||!m->cache_item||
 !m->ops->owns_loaded_list(m->ops->ctx,m,m->typed_list,m->cache_item,b,r->priorities,r->priority_count))return bad(m);
 /* Strict original typed #18628 source list Add, then dictionary Add for each actual row. */
 for(size_t j=0;j<r->priority_count;j++){
  const MarvelProductBootRendererPriority*q=r->priorities+j;
  if(!q->name.data||!q->name.size||lookup(m,q->name))return bad(m);
  m->list[m->count++]=q;m->dictionary[m->dict_count++]=q;
 }
 m->step=m->count?1.f/(float)m->count:0.f;
 /* Newly deserialized source RenderPriorityInfo objects: actual property setter
    stores PriorityValue and invokes original null PropertyChanged branch. */
 for(size_t j=0;j<m->count;j++){
  const float rank=(float)j*m->step;
  float v=1.f-rank;if(v<0.f)v=0.f;if(v>1.f)v=1.f;
  m->values[j]=v;++m->assignments;
 }
 m->default_info=lookup(m,MPSP_KEY("Default"));
 /* Support actual named EngineSettings field via its strict retained typed reader;
    this is validation of the existing source object, not another resource Load. */
 ShadowField k={0};MarvelCookedEngineSharedOps o={&k,shadow_field};MarvelCookedBootEngineSettings es;
 if(!m->default_info||!marvel_cooked_boot_engine_settings_visit(r->engine,&o,&es)||k.visits!=1)return bad(m);
 m->engine_shadow=k.id;m->ready=true;
 return marvel_product_priority_source_ready(m)||bad(m);
}
bool marvel_product_priority_source_ready(const MarvelProductPrioritySource*m){
 if(!bound(m)||!m->ready||!m->load_current_seen||!m->typed_list||!m->cache_item||m->count!=26||m->dict_count!=m->count||m->assignments!=m->count||
 m->source.data!=m->renderer->priorities_source.data||m->source.size!=m->renderer->priorities_source.size||
 m->renderer->priority_count!=m->count||m->step!=1.f/(float)m->count||
 m->default_info!=lookup(m,MPSP_KEY("Default"))||!m->default_info||!m->engine_shadow.data||
 !m->renderer->ops->owns_actual_priorities(m->renderer->ops->ctx,m->source,m->generation)||
 !m->ops->owns_loaded_list(m->ops->ctx,m,m->typed_list,m->cache_item,m->source,m->renderer->priorities,m->count))return false;
 for(size_t j=0;j<m->count;j++){
  const float rank=(float)j*m->step;float expected=1.f-rank;
  if(expected<0.f)expected=0.f;if(expected>1.f)expected=1.f;
  if(m->list[j]!=m->renderer->priorities+j||m->dictionary[j]!=m->list[j]||m->values[j]!=expected)return false;
 }
 return true;
}
bool marvel_product_priority_ref_ctor(MarvelProductPriorityRef*r,const MarvelProductPriorityRefOps*o,
 const MarvelProductPrioritySource*m,const void*owner,uint64_t incarnation,uint64_t identity,MarvelCookedBytes id){
 if(!r||r->constructed||r->failed||!o||!o->owns_visit||!o->publish_id||!m||!owner||!incarnation||!identity||!valid(id))return false;
 *r=(MarvelProductPriorityRef){.ops=o,.owner=owner,.manager=m,.id=id,.incarnation=incarnation,.identity=identity,.constructed=true};
 return o->owns_visit(o->ctx,r,MPSP_REF_CTOR)||refbad(r);
}
bool marvel_product_priority_ref_set_id(MarvelProductPriorityRef*r,MarvelCookedBytes id){
 if(!r||!r->constructed||r->failed||!r->ops||!valid(id)||!r->ops->owns_visit(r->ops->ctx,r,MPSP_REF_SET_ID))return false;
 r->cached=false;r->info=NULL; /* actual #18610 order before ID store */
 r->id=id.data?id:MPSP_KEY("");
 return (r->ops->publish_id(r->ops->ctx,r,id)&&!r->cached&&!r->info&&valid(r->id)&&
 r->id.size==id.size&&r->id.data&&(!id.size||same(r->id,id)))||refbad(r);
}
static bool query_live(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q){
 if(!marvel_product_priority_source_ready(m)||!m->renderer->tail_ready||!o||!q||!q->list||!o->owns_query||!o->manager_getter||
 q->kind<MPSP_ACTOR_NORMAL||q->kind>MPSP_SHADOW)return false;
 const MarvelPrologueRenderList*l=q->list;
 if(!l->prepared||l->failed||!l->locked||!l->camera||l->camera->renderer!=m->renderer||
 l->outer!=l->camera->outer||l->camera->phase!=MPCP_WORLD_OPEN||!l->playfield||
 !l->camera->life||!l->camera->life->scene||
 l->camera->life->playfield!=l->playfield||l->playfield->scene!=l->camera->life->scene->scene)return false;
 if(q->kind==MPSP_SHADOW){if(q->owner||q->incarnation||l->visit!=MPRL_COLLECT)return false;}
 else{
  if(!q->owner||!q->incarnation||(l->visit!=MPRL_COLLECT&&
    (l->visit!=MPRL_NORMAL||!l->rendering||!l->current||l->current->sublayer!=q->owner||l->current->incarnation!=q->incarnation)))return false;
  if((q->kind==MPSP_TILE_NORMAL||q->kind==MPSP_TILE_FLAT)&&q->owner!=l->playfield->layers[1])return false;
 }
 return o->owns_query(o->ctx,m,q);
}
static bool getter(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q){
 const MarvelProductPrioritySource*a=NULL;
 return o->manager_getter(o->ctx,q,&a)&&a==m&&marvel_product_priority_source_ready(m);
}
static bool ref_current(MarvelProductPrioritySource*m,const MarvelProductPriorityQuery*q,const MarvelProductPriorityRef*r){
 return r&&r->constructed&&!r->failed&&r->manager==m&&r->owner==q->owner&&r->incarnation==q->incarnation&&
 r->identity&&r->ops&&valid(r->id);
}
static bool get_info(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q,
 MarvelProductPriorityRef*r,const MarvelProductBootRendererPriority**out){
 if(!out||!ref_current(m,q,r)||!getter(m,o,q)||!r->ops->owns_visit(r->ops->ctx,r,MPSP_REF_GET_INFO))return false;
 *out=NULL;
 if(!r->id.size)return true; /* #18611 IsEmpty before cache read */
 if(!r->cached&&!r->info){r->cached=true;r->info=lookup(m,r->id);}
 if(r->info){if(r->info!=lookup(m,r->id))return false;*out=r->info;}
 return true;
}
static bool actor_get(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q,
 bool over,MarvelProductPriorityRef**r){
 return o->actor_priority&&o->actor_priority(o->ctx,q,over,r)&&(*r?ref_current(m,q,*r):over);
}
static bool get_base(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q,
 const MarvelProductBootRendererPriority**out){
 MarvelProductPriorityRef*a=NULL,*b=NULL;
 if(!actor_get(m,o,q,true,&a))return false;
 if(a){if(!actor_get(m,o,q,true,&b)||b!=a)return false;
  if(a->id.size){if(!actor_get(m,o,q,true,&b)||b!=a)return false;return get_info(m,o,q,a,out);}}
 if(!actor_get(m,o,q,false,&a))return false;
 if(a->id.size){if(!actor_get(m,o,q,false,&b)||b!=a)return false;return get_info(m,o,q,a,out);}
 if(!getter(m,o,q))return false;*out=m->default_info;return true;
}
static bool game_info(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q,
 const MarvelProductBootRendererPriority**out){
 if(!get_base(m,o,q,out)||!o->inside_pit)return false;
 bool pit;
 if(!o->inside_pit(o->ctx,q,&pit))return false;
 if(pit){const Scene*a=NULL,*b=NULL;
  if(!o->active_scene||!o->active_scene(o->ctx,q,&a))return false;
  if(a){bool disable;
   if(!o->active_scene(o->ctx,q,&b)||b!=a||a!=q->list->playfield->scene||!o->disable_pit||
    !o->disable_pit(o->ctx,q,a,&disable))return false;
   if(!disable){if(!getter(m,o,q))return false;
    const MarvelProductBootRendererPriority*i=lookup(m,MPSP_KEY("PitObjects"));
    if(i&&*out&&!(*out)->background){float x,y;
     if(!value(m,i,&x)||!value(m,*out,&y))return false;
     if(x>y)*out=i;
    }
   }
  }
 }
 return true;
}
static bool actor_rank(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,const MarvelProductPriorityQuery*q,float*out){
 const MarvelProductBootRendererPriority*i=NULL;
 if(!game_info(m,o,q,&i)||!o->actor_scene)return false;
 const bool background=i&&i->background;
 float rank;
 if(i){if(!value(m,i,&rank))return false;}
 else{if(!getter(m,o,q)||!value(m,m->default_info,&rank))return false;}
 const Scene*a=NULL,*b=NULL;
 if(!o->actor_scene(o->ctx,q,&a))return false;
 if(a){bool is3d;
  if(!o->actor_scene(o->ctx,q,&b)||b!=a||a!=q->list->playfield->scene||!o->scene_is3d||
   !o->scene_is3d(o->ctx,q,a,&is3d))return false;
  if(is3d&&!background){
   float y,h;
   if(!o->render_y||!o->render_y(o->ctx,q,&y)||!o->actor_scene(o->ctx,q,&b)||b!=a||
    !o->playfield_height||!o->playfield_height(o->ctx,q,b,&h)||!isfinite(y)||!isfinite(h)||h<=0||
    !getter(m,o,q))return false;
   float ratio=y/h;if(ratio<0.f)ratio=0.f;if(ratio>1.f)ratio=1.f;
   const float delta=(q->kind==MPSP_ACTOR_FLAT?1.f:.5f)-ratio/2.f;
   const float weighted=delta*m->step;rank=rank+weighted;
  }
 }
 *out=rank;return isfinite(rank);
}
bool marvel_product_priority_query(MarvelProductPrioritySource*m,const MarvelProductPriorityQueryOps*o,
 const MarvelProductPriorityQuery*q,float*out){
 if(!out||!query_live(m,o,q))return false;
 float rank;
 if(q->kind==MPSP_SHADOW){MarvelCookedBytes key={0};
  if(!getter(m,o,q)||!o->shadow_key||!o->shadow_key(o->ctx,q,&key)||!same(key,m->engine_shadow)||
   !value(m,lookup(m,key),&rank))return false;
 }else if(q->kind==MPSP_TILE_NORMAL||q->kind==MPSP_TILE_FLAT){
  MarvelProductPriorityRef*r=NULL;const MarvelProductBootRendererPriority*i=NULL;
  if(!o->tile_priority||!o->tile_priority(o->ctx,q,&r)||!ref_current(m,q,r)||!getter(m,o,q)||
   !get_info(m,o,q,r,&i)||!value(m,r->info?r->info:m->default_info,&rank))return false;
 }else if(!actor_rank(m,o,q,&rank))return false;
 if(!query_live(m,o,q))return false;
 *out=rank;return true;
}
#undef MPSP_KEY
#endif
