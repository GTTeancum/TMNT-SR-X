#include "marvel_prologue_scene_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static bool fail(MarvelPrologueSceneOwner*o){if(o)o->failed=true;return false;}
static bool root(const MarvelPrologueSceneOwner*o){
 if(!o||!o->prepared||o->failed||!o->ops||!o->context||!o->generation||!o->open||!o->open->prepared||o->open->failed||!o->open->common||o->open->common->class_only||o->open->common->class_local_scene)return false;
 if(!o->diagnostic)return o->stage_owner&&o->ticket&&o->scene_id&&!o->diagnostic_content;
 /* Actual standalone source constructor authority only inside R57
    genuine constructor callback. Never alias it to a Stage ticket. */
 const MarvelPrologueSceneContentLoad*d=o->diagnostic_content;
 if(o->stage_owner||o->ticket||o->scene_id||!d||d->visit!=o->diagnostic_visit||d->cache_item!=o->diagnostic_cache_item||d->process!=o->open->process||d->generation!=o->generation||d->current.context!=o->context)return false;
 if(o->constructing)return marvel_prologue_scene_content_owns_constructor(d,d->file.decoded);
 return o->constructed&&o->diagnostic_prefix_read&&marvel_prologue_scene_content_owns_read(d,o,d->file.decoded);
}
static bool allocated(const MarvelPrologueSceneOwner*o){
 return root(o)&&o->scene&&o->source_lifetime&&o->native_lifetime&&o->ops->owns_scene_allocation(o->ops->ctx,o,o->scene,o->source_lifetime,o->native_lifetime);
}
static bool visit(const MarvelPrologueSceneOwner*o,MarvelPrologueSceneVisit v){return allocated(o)&&o->ops->owns_visit(o->ops->ctx,o,v);}
static bool current(const MarvelPrologueSceneOwner*o,MarvelPrologueSceneVisit v){return o&&o->constructed&&!o->constructing&&(!o->diagnostic||v==MPS_READ_EMIT||v==MPS_READ_COLLECTION)&&visit(o,v);}
static bool collection(MarvelPrologueSceneOwner*o,MarvelPrologueSceneCollectionKind k,const void*actual,size_t elem){
 if(!visit(o,MPS_CTOR)||!actual||k<1||k>MPS_COLLISION_TYPES||o->collections[k].identity)return false;
 MarvelPrologueSceneList*l=o->collections+k;l->element_size=elem;
 if(!o->ops->retain_collection(o->ops->ctx,o,k,actual,&l->identity)||!l->identity)return false;
 for(unsigned j=1;j<=MPS_COLLISION_TYPES;j++)if(j!=k&&o->collections[j].identity==l->identity)return false;
 return o->ops->owns_collection(o->ops->ctx,o,k,actual,l->identity);
}
static bool owns_list(const MarvelPrologueSceneOwner*o,MarvelPrologueSceneCollectionKind k){
 const MarvelPrologueSceneList*l=o->collections+k;
 return allocated(o)&&l->identity&&o->ops->owns_collection(o->ops->ctx,o,k,l,l->identity)&&l->count<=l->capacity;
}
static bool grow(MarvelPrologueSceneList*l,size_t need){
 if(!l||!l->element_size||need>SIZE_MAX/l->element_size)return false;
 if(need<=l->capacity)return true;
 size_t n=l->capacity?l->capacity:4;
 while(n<need){if(n>SIZE_MAX/2)return false;n*=2;}
 if(n>SIZE_MAX/l->element_size)return false;
 void*p=realloc(l->rows,n*l->element_size);if(!p)return false;
 l->rows=p;l->capacity=n;return true;
}
static bool append(MarvelPrologueSceneList*l,const void*row){
 if(!row||l->count==SIZE_MAX||!grow(l,l->count+1))return false;
 memcpy((char*)l->rows+l->count*l->element_size,row,l->element_size);++l->count;return true;
}
static bool source_ref(const MarvelPrologueSceneOwner*o,const MarvelPrologueSceneObjectRef*r){
 return allocated(o)&&r&&r->object&&r->incarnation&&o->ops->owns_source_object(o->ops->ctx,o,r);
}
static bool ref_equal(MarvelPrologueSceneObjectRef a,MarvelPrologueSceneObjectRef b){return a.object==b.object&&a.native==b.native&&a.incarnation==b.incarnation;}
static bool guid_equal(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool guid_empty(MarvelCookedGuid a){return guid_equal(a,(MarvelCookedGuid){0});}
static MarvelPrologueSceneObjectRef reg_ref(MarvelPrologueSceneRegistryEntry e){return(MarvelPrologueSceneObjectRef){e.object,e.native,e.incarnation};}
static size_t lookup(const MarvelPrologueSceneList*l,MarvelCookedGuid id){
 const MarvelPrologueSceneRegistryEntry*r=l->rows;
 for(size_t i=0;i<l->count;i++)if(guid_equal(r[i].id,id))return i;
 return l->count;
}
static void remove_index(MarvelPrologueSceneList*l,size_t i){
 if(i<l->count){char*r=l->rows;memmove(r+i*l->element_size,r+(i+1)*l->element_size,(l->count-i-1)*l->element_size);--l->count;}
}
static bool hud_type(MarvelPrologueSceneOwner*o,MarvelCookedBytes type){
 if(type.size&&!type.data)return false;
 /* #13104 existing HUD.Uninit even if constructor-only, then null. */
 if(o->hud){
  if(!o->ops->owns_hud(o->ops->ctx,o,o->hud,o->hud_identity,o->hud_type)||!o->ops->uninit_hud(o->ops->ctx,o,o->hud))return false;
  o->hud=NULL;o->hud_identity=0;o->hud_type=(MarvelCookedBytes){0};
 }
 if(type.size){
  const void*h=NULL;uint64_t id=0;
  if(!o->ops->construct_hud(o->ops->ctx,o,type,&h,&id)||!h||!id||!o->ops->owns_hud(o->ops->ctx,o,h,id,type))return false;
  o->hud=h;o->hud_identity=id;o->hud_type=type;
  bool editor;
  /* Source branches to return on !EditorMode; no Serializing read,
     no early HUD.Init in ordinary noneditor Prologue. */
  if(!o->ops->read_editor(o->ops->ctx,&editor)||editor)return false;
 }
 return true;
}
static bool collision_ctor(MarvelPrologueSceneOwner*o,const MarvelSourceCollisionCacheOps*ops,size_t cap){
 /* #13562 actual ordered ListOfUnique/HashSet/etc constructors. Body
    list storage is allocated once by actual native cache owner, with
    independent source list identities and original dictionary Init later. */
 if(!collection(o,MPS_COLLISION_MANAGER,&o->collision,0)||
    !marvel_source_collision_cache_prepare(&o->body_cache,o->scene,o->generation,ops,cap)||
    !collection(o,MPS_ACTIVE_RIGID,&o->body_cache.active,0)||!collection(o,MPS_INVALID_RIGID,&o->body_cache.invalidated,0))return false;
 for(unsigned i=MPS_ATTACKER_CACHE;i<=MPS_INVALID_OBJECTS;i++)
  if(!collection(o,(MarvelPrologueSceneCollectionKind)i,o->collections+i,sizeof(MarvelPrologueSceneObjectRef)))return false;
 /* Original List victim capacity8; actual storage reserved now. No entries. */
 if(!collection(o,MPS_VICTIM_BOXES,o->collections+MPS_VICTIM_BOXES,sizeof(int32_t))||
    !grow(o->collections+MPS_VICTIM_BOXES,8)||
    !collection(o,MPS_NEED_TEST,&o->body_cache.need_test,0)||
    !collection(o,MPS_COLLISION_TYPES,o->type_lists,0))return false;
 o->collision_mutex=SDL_CreateMutex();return o->collision_mutex!=NULL;
}
static bool construct(MarvelPrologueSceneOwner*o,const MarvelPrologueSceneOwnerOps*ops,const void*stage,uint64_t context,uint64_t ticket,uint64_t sid,uint64_t generation,MarvelCookedBytes key,MarvelProductSceneOpenOwner*open,const MarvelSourceCollisionCacheOps*cache,size_t cap,const MarvelPrologueSceneContentLoad*diag){
 if(!o||o->prepared||!ops||!context||!generation||!open||!cache||!cap||
    (diag? (stage||ticket||sid||!marvel_prologue_scene_content_owns_constructor(diag,diag->file.decoded)):(!stage||!ticket||!sid))||
    !marvel_cooked_string_equals(key,"Level\\Scene2d\\LevelPrologue\\LevelPrologue")||
    !ops->owns_visit||!ops->retain_scene_allocation||!ops->owns_scene_allocation||!ops->retain_collection||!ops->owns_collection||
    !ops->construct_go_folder||!ops->construct_context_base||!ops->read_default_hud||!ops->construct_hud||!ops->owns_hud||!ops->uninit_hud||!ops->init_hud||!ops->read_editor||
    !ops->read_static_empty_pixel||!ops->load_static_empty_pixel||!ops->owns_empty_pixel||!ops->read_item_source||!ops->owns_source_object||!ops->read_source_scene||!ops->store_source_scene||!ops->read_source_id||!ops->store_source_id||!ops->read_disable_invalidate||!ops->read_can_be_treated||!ops->read_invalid_height||!ops->owns_invalid_height||!ops->retain_body_allocation||!ops->owns_body_allocation||!ops->owns_query_type||!ops->source_is_instance||!ops->retain_type_cache||!ops->owns_type_cache)return false;
 *o=(MarvelPrologueSceneOwner){.ops=ops,.stage_owner=stage,.context=context,.ticket=ticket,.scene_id=sid,.generation=generation,.source_key=key,.open=open,.prepared=true,.constructing=true,.diagnostic=diag!=NULL,.diagnostic_content=diag,.diagnostic_visit=diag?diag->visit:0,.diagnostic_cache_item=diag?diag->cache_item:0};
 /* Independent actual Stage/LoadContent reader occurrence BEFORE any
    physical allocation. Source StageID index remains unassigned. */
 if(!root(o)||!ops->owns_visit(ops->ctx,o,MPS_CTOR))return fail(o);
 o->scene=sceneObjectsAlloc(1,sizeof *o->scene);if(!o->scene)return fail(o);
 if(!ops->retain_scene_allocation(ops->ctx,o,o->scene,&o->source_lifetime,&o->native_lifetime)||!allocated(o))return fail(o);
 o->open_ref=(MarvelProductSceneOpenRef){.key={o,o->source_lifetime},.scene=o->scene,.native_lifetime=o->native_lifetime};
 Scene*s=o->scene;static const uint8_t empty[]="";
 MarvelCookedBytes blank={empty,0};
 /* #13022 actual source field initializers BEFORE base .ctor. Native
    zero allocation is real; no stock sceneInit (difficulty/map/camera).
    Separate lists keep source GameObjectData vs native Scene.objects. */
 o->ctor_step=1;o->playfield_path=blank;o->go_mutex=SDL_CreateMutex();if(!o->go_mutex)return fail(o);
 if(!collection(o,MPS_SPAWN_DISABLERS,o->collections+MPS_SPAWN_DISABLERS,sizeof(MarvelPrologueSceneObjectRef)))return fail(o);
 o->base_name=blank;s->spawnerOff=false;
 if(!collection(o,MPS_GO_LIST,o->collections+MPS_GO_LIST,sizeof(MarvelPrologueLayerItem))||
    !collection(o,MPS_PLAYERS,o->collections+MPS_PLAYERS,sizeof(void*)*2)||
    !collection(o,MPS_GET_OBJECT_CACHE,o->collections+MPS_GET_OBJECT_CACHE,sizeof(MarvelPrologueSceneTypeCache*))||
    !collection(o,MPS_SPAWN_FAILSAFE,o->collections+MPS_SPAWN_FAILSAFE,sizeof(void*)))return fail(o);
 o->ctor_step=2;
 if(!ops->construct_go_folder(ops->ctx,o,&o->go_folder)||!o->go_folder||!collection(o,MPS_GO_FOLDER,o->go_folder,0))return fail(o);
 o->editor_lock_base=o->editor_fake_perspective=o->editor_lock_camera=o->can_cleanup_removed_players=true;
 /* #17878 actual concurrent Dictionary constructor; native port
    synchronization separate from original GameObject list Monitor. */
 o->registry_mutex=SDL_CreateMutex();
 if(!o->registry_mutex||!collection(o,MPS_REGISTRY,o->collections+MPS_REGISTRY,sizeof(MarvelPrologueSceneRegistryEntry))||
    !collection(o,MPS_UNTAGGED,o->collections+MPS_UNTAGGED,sizeof(void*)))return fail(o);
 o->name=blank;o->ctor_step=3;
 if(!ops->construct_context_base(ops->ctx,o,&o->base_context_identity)||!o->base_context_identity)return fail(o);
 o->offset_x=o->offset_y=0;o->background_color[0]=6;o->background_color[1]=44;o->background_color[2]=58;o->background_color[3]=255;
 o->camera_type=0;s->started=false;
 if(!collection(o,MPS_GAME_CAMERAS,o->collections+MPS_GAME_CAMERAS,sizeof(void*)))return fail(o);
 o->ctor_step=4;MarvelCookedBytes def={0};o->hud=NULL;
 if(!ops->read_default_hud(ops->ctx,o,&def)||!hud_type(o,def))return fail(o);
 o->playfield=NULL;o->speed_ratio=1.f;
 if(!collection(o,MPS_GROUPS,o->collections+MPS_GROUPS,sizeof(void*))||!collection(o,MPS_GROUPS_BY_TYPES,o->collections+MPS_GROUPS_BY_TYPES,sizeof(void*)*2))return fail(o);
 o->ctor_step=5;
 if(!collision_ctor(o,cache,cap))return fail(o);
 o->ready=false;o->forced_tint_present=false;
 o->ctor_step=6;
 /* Original top-level reader actual LoadingBaseScenes=false and
    Serializing=false, existing R68/R69 monitor owner does the stores.
    Root invokes direct below from real in-flight active_store callback. */
 if(!visit(o,MPS_CTOR)||!marvel_product_scene_open_ctor(open,&o->open_ref)||
    !marvel_product_scene_open_contains(open,&o->open_ref)||open->common->active!=s||o->constructor_active_writes!=1)return fail(o);
 o->ctor_step=7;const void*pixel=NULL;uint64_t id=0;
 if(!ops->read_static_empty_pixel(ops->ctx,&pixel,&id))return fail(o);
 if(!pixel){
  static const uint8_t raw[]="Global\\transparentpixel";MarvelCookedBytes k={raw,sizeof raw-1};
  if(id||!ops->load_static_empty_pixel(ops->ctx,k,true,false,&pixel,&id))return fail(o);
 }
 if(!pixel||!id||!ops->owns_empty_pixel(ops->ctx,pixel,id)||!visit(o,MPS_CTOR)||s->objectCount||s->levelCount||s->map||s->camera||s->attacks)return fail(o);
 o->empty_pixel=pixel;o->empty_pixel_identity=id;o->ctor_step=8;o->constructing=false;o->constructed=true;return true;
}
bool marvel_prologue_scene_construct(MarvelPrologueSceneOwner*o,const MarvelPrologueSceneOwnerOps*ops,const void*stage,uint64_t context,uint64_t ticket,uint64_t sid,uint64_t generation,MarvelCookedBytes key,MarvelProductSceneOpenOwner*open,const MarvelSourceCollisionCacheOps*cache,size_t cap){
 return construct(o,ops,stage,context,ticket,sid,generation,key,open,cache,cap,NULL);
}
bool marvel_prologue_scene_construct_diagnostic(MarvelPrologueSceneOwner*o,const MarvelPrologueSceneOwnerOps*ops,const MarvelPrologueSceneContentLoad*d,MarvelProductSceneOpenOwner*open,const MarvelSourceCollisionCacheOps*cache,size_t cap,const void**out){
 if(!out||*out||!d||!open||d->process!=open->process||!marvel_prologue_scene_content_owns_constructor(d,d->file.decoded)||!d->current.context||!d->visit||!d->cache_item)return false;
 static const uint8_t key[]="Level\\Scene2d\\LevelPrologue\\LevelPrologue";
 if(!construct(o,ops,NULL,d->current.context,0,0,d->generation,(MarvelCookedBytes){key,sizeof key-1},open,cache,cap,d))return false;
 *out=o;return true;
}
bool marvel_prologue_scene_owns_diagnostic_lifetime(const MarvelPrologueSceneOwner*o,const MarvelPrologueSceneContentLoad*d,const void*object){
 /* Read-only actual constructor receipt for R57 callback after it sets
    source object ref. No re-entry of fresh ctor (!scene) predicate. */
 return o&&o==object&&o->diagnostic&&o->prepared&&o->constructed&&!o->constructing&&!o->failed&&!o->stage_owner&&!o->ticket&&!o->scene_id&&
   d&&o->diagnostic_content==d&&d->scene==object&&d->visit==o->diagnostic_visit&&d->cache_item==o->diagnostic_cache_item&&d->process==o->open->process&&d->generation==o->generation&&d->current.context==o->context&&
   d->locked&&d->thread==SDL_ThreadID()&&(d->phase==MPC_SCENE_CTOR||d->phase==MPC_SCENE_READ)&&d->ops->owns_actual_static_backing(d->ops->ctx,d)&&
   o->scene&&o->constructor_active_writes==1&&o->source_lifetime&&o->native_lifetime&&o->ops->owns_scene_allocation(o->ops->ctx,o,o->scene,o->source_lifetime,o->native_lifetime);
}
bool marvel_prologue_scene_owns_diagnostic_constructor(const MarvelPrologueSceneOwner*o,const MarvelPrologueSceneContentLoad*d,const void*object){
 return marvel_prologue_scene_owns_diagnostic_lifetime(o,d,object)&&!o->scene->objectCount&&!o->scene->levelCount&&!o->scene->map&&!o->scene->camera&&!o->scene->attacks;
}
bool marvel_prologue_scene_diagnostic_read_prefix(MarvelPrologueSceneOwner*o,const MarvelPrologueSceneContentLoad*d,const MarvelStage01TypedCatalog*c,const MarvelCookedSceneData*s,void*ctx,bool(*read_raw)(void*,bool*)){
 if(!o||o->diagnostic_prefix_read||!c||!s||!read_raw||!marvel_prologue_scene_owns_diagnostic_constructor(o,d,o)||
    !marvel_prologue_scene_content_owns_read(d,o,d->file.decoded)||!o->ops->owns_visit(o->ops->ctx,o,MPS_READ_EMIT)||
    c->accepted_scene.data!=d->file.decoded.data||c->accepted_scene.size!=d->file.decoded.size||
    c->object_count!=67||c->group_count!=66||c->member_count!=58||s->row_count!=c->object_count||s->group_count!=c->group_count)return false;
 /* Original reader scalar prefix before the actual serialized
    GameObjectData count/list. Retail #13038 no BaseScene store or reload. */
 memcpy(o->background_color,s->rgba,4);bool raw=true;
 if(!read_raw(ctx,&raw)||raw||o->base_name.size||s->camera_type<0||s->camera_type>UINT8_MAX)return false;
 o->camera_type=(uint8_t)s->camera_type;o->diagnostic_prefix_read=true;return true;
}
bool marvel_prologue_scene_store_constructor_active(MarvelPrologueSceneOwner*o,MarvelProductSceneOpenOwner*open,const MarvelProductSceneOpenRef*r){
 if(!visit(o,MPS_CTOR)||!o->constructing||o->ctor_step!=6||o->constructed||o->constructor_active_writes||open!=o->open||
    !r||!open->active_store_live||open->active_store_occurrence!=MARVEL_SCENE_ACTIVE_CTOR_STORE||open->active_store_thread!=SDL_ThreadID()||
    !marvel_scene_open_key_equal(r->key,o->open_ref.key)||r->scene!=o->scene||r->native_lifetime!=o->native_lifetime||
    !marvel_scene_open_key_equal(open->active_store_ref.key,r->key)||open->active_store_ref.scene!=o->scene||open->active_store_ref.native_lifetime!=r->native_lifetime)return false;
 /* Real synchronous open-list Monitor held. Existing common.active is
    one process source Scene2d.Active backing; no Stage01 RoomOwner cast. */
 bool found=false;
 for(size_t i=0;i<open->count;i++)if(marvel_scene_open_key_equal(open->rows[i].key,r->key)&&open->rows[i].scene==r->scene&&open->rows[i].native_lifetime==r->native_lifetime)found=true;
 if(!found||!open->common->prepared||open->common->failed)return false;
 open->common->active=o->scene;++o->constructor_active_writes;return true;
}
bool marvel_prologue_scene_set_hud_type(MarvelPrologueSceneOwner*o,MarvelCookedBytes t){
 return current(o,MPS_HUD_TYPE)&&hud_type(o,t)||fail(o);
}
bool marvel_prologue_scene_init_hud(MarvelPrologueSceneOwner*o){
 if(!current(o,MPS_HUD_INIT)||o->hud_init_visits)return false;
 if(o->hud&&(!o->ops->owns_hud(o->ops->ctx,o,o->hud,o->hud_identity,o->hud_type)||!o->ops->init_hud(o->ops->ctx,o,o->hud)))return fail(o);
 ++o->hud_init_visits;return true;
}
const void*marvel_prologue_scene_actual_go_list(const MarvelPrologueSceneOwner*o){return o&&o->constructed&&owns_list(o,MPS_GO_LIST)?o->collections+MPS_GO_LIST:NULL;}
bool marvel_prologue_scene_bind_layer(MarvelPrologueSceneOwner*o,MarvelProductPrologueLayer*l){
 if(!current(o,MPS_READ_EMIT)||o->layer||!l||!l->prepared||l->failed||l->diagnostic!=o->diagnostic||
    (o->diagnostic&&(l->diagnostic_content!=o->diagnostic_content||l->diagnostic_scene_object!=o))||
    l->scene!=o->scene||l->stage_owner!=o->stage_owner||
    l->context!=o->context||l->stage_ticket!=o->ticket||l->scene_id!=o->scene_id||l->scene_list!=marvel_prologue_scene_actual_go_list(o)||l->emitted)return false;
 o->layer=l;return true;
}
static bool same_layer(const MarvelPrologueSceneOwner*o,const MarvelProductPrologueLayer*l){
 return o&&l&&l==o->layer&&l->scene==o->scene&&l->scene_list==marvel_prologue_scene_actual_go_list(o)&&!l->failed;
}
bool marvel_prologue_scene_append_data(MarvelPrologueSceneOwner*o,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 if(!current(o,MPS_READ_EMIT)||!same_layer(o,l)||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!i||i->typed!=l->constructing_row||
    !i->body||i->body->index<0||i->body->index>=o->scene->objectCount||o->scene->objects[i->body->index]!=i->body)return false;
 MarvelPrologueSceneList*a=o->collections+MPS_GO_LIST;if(a->count!=l->emitted||a->count>=SCENE_MAX_OBJECTS)return false;
 MarvelPrologueSceneObjectRef r;
 if(!o->ops->read_item_source(o->ops->ctx,o,i,&r)||r.native!=i->body||r.incarnation!=i->incarnation||!source_ref(o,&r)||SDL_LockMutex(o->go_mutex))return false;
 bool ok=append(a,i);return !SDL_UnlockMutex(o->go_mutex)&&ok;
}
bool marvel_prologue_scene_read_count(const MarvelPrologueSceneOwner*o,const MarvelProductPrologueLayer*l,size_t*out){
 if(!out||!current(o,MPS_READ_COLLECTION)||!same_layer(o,l)||SDL_LockMutex(o->go_mutex))return false;
 *out=o->collections[MPS_GO_LIST].count;return !SDL_UnlockMutex(o->go_mutex);
}
bool marvel_prologue_scene_read_item(const MarvelPrologueSceneOwner*o,const MarvelProductPrologueLayer*l,size_t i,MarvelPrologueLayerItem*out){
 if(!out||!current(o,MPS_READ_COLLECTION)||!same_layer(o,l)||SDL_LockMutex(o->go_mutex))return false;
 const MarvelPrologueSceneList*a=o->collections+MPS_GO_LIST;bool ok=i<a->count;
 if(ok)*out=((const MarvelPrologueLayerItem*)a->rows)[i];return !SDL_UnlockMutex(o->go_mutex)&&ok;
}
bool marvel_prologue_scene_find_data_by_id(MarvelPrologueSceneOwner*o,MarvelCookedGuid id,MarvelPrologueLayerItem*out,bool*found){
 if(!out||!found||!current(o,MPS_READ_COLLECTION)||!owns_list(o,MPS_GO_LIST)||SDL_LockMutex(o->go_mutex))return false;
 const MarvelPrologueSceneList*l=o->collections+MPS_GO_LIST;const MarvelPrologueLayerItem*i=l->rows;bool ok=true;*found=false;
 /* Exact #13224 forward GameObjectData list under _goListMutex, original
    GameObject.Id getter at each occurrence, not registry.Resolve. */
 for(size_t k=0;k<l->count;k++){
  MarvelPrologueSceneObjectRef r;MarvelCookedGuid actual;
  if(!o->ops->read_item_source(o->ops->ctx,o,i+k,&r)||!source_ref(o,&r)||!o->ops->read_source_id(o->ops->ctx,&r,&actual)){ok=false;break;}
  if(guid_equal(actual,id)){*out=i[k];*found=true;break;}
 }
 if(!*found)*out=(MarvelPrologueLayerItem){0};
 return !SDL_UnlockMutex(o->go_mutex)&&ok;
}
bool marvel_prologue_scene_query_type(MarvelPrologueSceneOwner*o,const void*type,const MarvelPrologueSceneTypeCache**out){
 if(!out||!type||!current(o,MPS_TYPE_QUERY)||!owns_list(o,MPS_GET_OBJECT_CACHE)||!owns_list(o,MPS_GO_LIST)||!o->ops->owns_query_type(o->ops->ctx,o,type))return false;
 MarvelPrologueSceneList*l=o->collections+MPS_GET_OBJECT_CACHE;
 MarvelPrologueSceneTypeCache**rows=l->rows,*c=NULL;
 for(size_t i=0;i<l->count;i++)if(rows[i]->actual_type==type){if(c)return false;c=rows[i];}
 if(!c){
  /* #13258 ctor actual Objects List and dictionary.Add, stable source
     cache object, not rebuilt or filtered after Updated=true. */
  c=calloc(1,sizeof *c);if(!c)return false;
  c->actual_type=type;c->objects.element_size=sizeof(MarvelPrologueSceneObjectRef);
  if(!o->ops->retain_type_cache(o->ops->ctx,o,c,&c->objects.identity)||!c->objects.identity||!o->ops->owns_type_cache(o->ops->ctx,o,c))return fail(o);
  if(!append(l,&c))return fail(o);
 }
 if(!o->ops->owns_type_cache(o->ops->ctx,o,c))return false;
 if(!c->updated){
  if(c->objects.count)return fail(o);
  /* #13226 actual current GOList index, current count on each iteration;
     generic source isinst, no initialized/active filter. Root genuine
     serialized source call; original method does not take go mutex. */
  MarvelPrologueSceneList*g=o->collections+MPS_GO_LIST;
  for(size_t i=0;i<g->count;i++){
   MarvelPrologueSceneObjectRef r;bool is=false;MarvelPrologueLayerItem item=((MarvelPrologueLayerItem*)g->rows)[i];
   if(!o->ops->read_item_source(o->ops->ctx,o,&item,&r)||!source_ref(o,&r)||!o->ops->source_is_instance(o->ops->ctx,&r,type,&is))return fail(o);
   if(is&&!append(&c->objects,&r))return fail(o);
  }
  c->updated=true;
 }
 *out=c;return true;
}
bool marvel_prologue_scene_reset_type_cache(MarvelPrologueSceneOwner*o){
 if(!current(o,MPS_RESET_TYPE_CACHE)||!owns_list(o,MPS_GET_OBJECT_CACHE))return false;
 MarvelPrologueSceneList*l=o->collections+MPS_GET_OBJECT_CACHE;MarvelPrologueSceneTypeCache**rows=l->rows;
 /* #13204 each retained cache Reset #13257 Updated=false, Objects.Clear. */
 for(size_t i=0;i<l->count;i++){
  if(!o->ops->owns_type_cache(o->ops->ctx,o,rows[i]))return fail(o);
  rows[i]->updated=false;rows[i]->objects.count=0;
 }
 return true;
}
bool marvel_prologue_scene_clear_registry(MarvelPrologueSceneOwner*o){
 if(!current(o,MPS_REGISTRY_CLEAR)||!owns_list(o,MPS_REGISTRY)||o->registry_clear_visits==UINT_MAX||SDL_LockMutex(o->registry_mutex))return false;
 o->collections[MPS_REGISTRY].count=0;++o->registry_clear_visits;return !SDL_UnlockMutex(o->registry_mutex);
}
bool marvel_prologue_scene_set_scene_item(MarvelPrologueSceneOwner*o,const MarvelPrologueLayerItem*i){
 if(!i||!current(o,MPS_SET_SCENE)||!owns_list(o,MPS_REGISTRY)||!o->registry_clear_visits)return false;
 MarvelPrologueSceneObjectRef r;const Scene*old=NULL;
 if(!o->ops->read_item_source(o->ops->ctx,o,i,&r)||r.native!=i->body||r.incarnation!=i->incarnation||!source_ref(o,&r)||
    !o->ops->read_source_scene(o->ops->ctx,&r,&old)||(old&&old!=o->scene)||SDL_LockMutex(o->registry_mutex))return false;
 MarvelPrologueSceneList*l=o->collections+MPS_REGISTRY;MarvelCookedGuid id={0};bool ok=false;
 /* #9360 old Scene nonnull -> Unregister(false) (dictionary TryRemove
    by actual #9344), then source _scene store, then Register(Id).
    Do not conflate native append's Character.scene with this backing. */
 if(old){
  if(!o->ops->read_source_id(o->ops->ctx,&r,&id)||guid_empty(id))goto done;
  remove_index(l,lookup(l,id));
 }
 if(!o->ops->store_source_scene(o->ops->ctx,&r,o->scene)||!o->ops->read_source_id(o->ops->ctx,&r,&id)||guid_empty(id))goto done;
 /* #9556 direct _id store, actual #17882 Register invokes get_Id
    again. Existing same instance idempotent, true new GUID branches
    intentionally not synthesized by this authored physical owner. */
 if(!o->ops->store_source_id(o->ops->ctx,&r,id)||!o->ops->read_source_id(o->ops->ctx,&r,&id)||guid_empty(id))goto done;
 size_t pos=lookup(l,id);
 if(pos==l->count){
  MarvelPrologueSceneRegistryEntry e={r.object,r.native,r.incarnation,id};
  if(!append(l,&e))goto done;
 }else if(!ref_equal(reg_ref(((MarvelPrologueSceneRegistryEntry*)l->rows)[pos]),r))goto done;
 if(!o->ops->store_source_id(o->ops->ctx,&r,id)||!source_ref(o,&r))goto done;
 ok=true;
done: return !SDL_UnlockMutex(o->registry_mutex)&&ok||fail(o);
}
bool marvel_prologue_scene_resolve(MarvelPrologueSceneOwner*o,MarvelCookedGuid id,MarvelPrologueSceneRegistryEntry*out,bool*found){
 if(!out||!found||!current(o,MPS_READ_COLLECTION)||!owns_list(o,MPS_REGISTRY)||SDL_LockMutex(o->registry_mutex))return false;
 MarvelPrologueSceneList*l=o->collections+MPS_REGISTRY;size_t i=lookup(l,id);bool ok=true;*found=i<l->count;
 if(*found){*out=((MarvelPrologueSceneRegistryEntry*)l->rows)[i];MarvelPrologueSceneObjectRef r=reg_ref(*out);ok=source_ref(o,&r);}else *out=(MarvelPrologueSceneRegistryEntry){0};
 return !SDL_UnlockMutex(o->registry_mutex)&&ok;
}
bool marvel_prologue_scene_owns_registered_item(MarvelPrologueSceneOwner*o,const MarvelPrologueLayerItem*i){
 if(!i||!allocated(o)||!owns_list(o,MPS_REGISTRY)||SDL_LockMutex(o->registry_mutex))return false;
 MarvelPrologueSceneObjectRef r;const Scene*s=NULL;bool ok=false;
 if(o->ops->read_item_source(o->ops->ctx,o,i,&r)&&r.native==i->body&&r.incarnation==i->incarnation&&source_ref(o,&r)&&o->ops->read_source_scene(o->ops->ctx,&r,&s)&&s==o->scene){
  const MarvelPrologueSceneList*l=o->collections+MPS_REGISTRY;const MarvelPrologueSceneRegistryEntry*e=l->rows;
  for(size_t k=0;k<l->count;k++)if(ref_equal(reg_ref(e[k]),r)){if(ok){ok=false;break;}ok=true;}
 }
 return !SDL_UnlockMutex(o->registry_mutex)&&ok;
}
bool marvel_prologue_scene_register_character_body(MarvelPrologueSceneOwner*o,const MarvelProloguePhysicalCharacter*c,MarvelStage01NativeCommonActor*a){
 if(!current(o,MPS_BODY_CTOR)||!c||a!=&c->base||a->character!=&c->native.common||!a->body_present||a->initialized||
    !c->factory||c->factory->layer!=o->layer||!c->data||!c->appended||!c->constructed||!o->collision.initialized||
    !a->character->bodyEnabled||a->character->collisionType||a->character->collisionMask!=65535u||a->collide_with_tiles!=65535u)return false;
 MarvelPrologueLayerItem i;
 size_t row=0;for(;row<o->layer->catalog->object_count;row++)if(c->typed==o->layer->catalog->objects+row)break;
 if(row==o->layer->catalog->object_count||!marvel_product_prologue_factory_read_item(c->factory,row,&i)||i.body!=&c->native.common.obj||i.data!=c->data||
    !marvel_prologue_scene_owns_registered_item(o,&i))return false;
 MarvelPrologueSceneObjectRef r;
 if(!o->ops->read_item_source(o->ops->ctx,o,&i,&r)||!source_ref(o,&r)||r.native!=i.body||r.incarnation!=i.incarnation)return false;
 /* Stable pre-reserved actual native body records, never realloc behind
    a source constructor/callback. Body identity independent of actor id. */
 if(!o->bodies){
  o->body_capacity=o->body_cache.capacity;
  if(!o->body_capacity||o->body_capacity>SIZE_MAX/sizeof *o->bodies)return false;
  o->bodies=calloc(o->body_capacity,sizeof *o->bodies);if(!o->bodies)return false;
 }
 if(o->body_count>=o->body_capacity)return false;
 for(size_t k=0;k<o->body_count;k++)if(o->bodies[k].body==a||o->bodies[k].actor==c)return false;
 MarvelPrologueSceneBodyEntry*b=o->bodies+o->body_count;
 *b=(MarvelPrologueSceneBodyEntry){.actor=c,.body=a,.owner=r,.linked_children={.element_size=sizeof(MarvelSourceCollisionBodyRef)}};
 if(!o->ops->retain_body_allocation(o->ops->ctx,o,c,a,b,&b->allocation,&b->linked_children_identity)||!b->allocation||!b->linked_children_identity||b->allocation==b->linked_children_identity)return fail(o);
 b->linked_children.identity=b->linked_children_identity;
 for(size_t k=0;k<o->body_count;k++)if(o->bodies[k].allocation==b->allocation||o->bodies[k].linked_children_identity==b->linked_children_identity)return fail(o);
 if(!o->ops->owns_body_allocation(o->ops->ctx,o,b))return fail(o);
 ++o->body_count;return true;
}
bool marvel_prologue_scene_read_character_body(MarvelPrologueSceneOwner*o,const MarvelPrologueCharacterBodyDomain*d,const MarvelProloguePhysicalCharacter*c,const MarvelStage01NativeCommonActor**body,uint64_t*allocation,const Scene**scene){
 if(!o||!allocated(o)||!d||d->manager!=&o->collision||!d->factory||d->factory->layer!=o->layer||!c||!body||!allocation||!scene)return false;
 const MarvelPrologueSceneBodyEntry*b=NULL;
 for(size_t i=0;i<o->body_count;i++)if(o->bodies[i].actor==c){if(b)return false;b=o->bodies+i;}
 if(!b||b->body!=&c->base||!c->base.body_present||!b->allocation||!source_ref(o,&b->owner)||!o->ops->owns_body_allocation(o->ops->ctx,o,b)||
    !o->ops->read_source_scene(o->ops->ctx,&b->owner,scene))return false;
 *body=b->body;*allocation=b->allocation;return true;
}
static MarvelPrologueSceneBodyEntry*body_entry(MarvelPrologueSceneOwner*o,const MarvelProloguePhysicalCharacter*c){
 if(!current(o,MPS_BODY_LINK)||!c)return NULL;
 MarvelPrologueSceneBodyEntry*b=NULL;
 for(size_t k=0;k<o->body_count;k++)if(o->bodies[k].actor==c){if(b)return NULL;b=o->bodies+k;}
 return b&&b->body==&c->base&&c->base.body_present&&source_ref(o,&b->owner)&&o->ops->owns_body_allocation(o->ops->ctx,o,b)?b:NULL;
}
static MarvelSourceCollisionBodyRef body_ref(const MarvelPrologueSceneBodyEntry*b){return(MarvelSourceCollisionBodyRef){(void*)b->body,b->owner.native,b->allocation};}
static bool body_ref_equal(MarvelSourceCollisionBodyRef a,MarvelSourceCollisionBodyRef b){return a.actual_body==b.actual_body&&a.object==b.object&&a.allocation==b.allocation;}
bool marvel_prologue_scene_body_contains_link(MarvelPrologueSceneOwner*o,const MarvelProloguePhysicalCharacter*p,const MarvelProloguePhysicalCharacter*c,bool*out){
 MarvelPrologueSceneBodyEntry*b=body_entry(o,p),*child=body_entry(o,c);
 if(!b||!child||!out)return false;
 const MarvelSourceCollisionBodyRef*r=b->linked_children.rows;*out=false;
 for(size_t k=0;k<b->linked_children.count;k++)if(body_ref_equal(r[k],body_ref(child))){*out=true;break;}return true;
}
bool marvel_prologue_scene_body_attach_link(MarvelPrologueSceneOwner*o,const MarvelProloguePhysicalCharacter*p,MarvelProloguePhysicalCharacter*c){
 MarvelPrologueSceneBodyEntry*b=body_entry(o,p),*child=body_entry(o,c);bool contains;
 if(!b||!child||p==c||c->base.body_link_parent||!marvel_prologue_scene_body_contains_link(o,p,c,&contains)||contains)return false;
 MarvelSourceCollisionBodyRef r=body_ref(child);
 /* #13557 actual parent LinkedChildren.Add then child LinkParent setter. */
 if(!append(&b->linked_children,&r))return false;
 c->base.body_link_parent=&p->base;return true;
}
bool marvel_prologue_scene_body_cleanup_links(MarvelPrologueSceneOwner*o,const MarvelProloguePhysicalCharacter*p){
 MarvelPrologueSceneBodyEntry*b=body_entry(o,p);if(!b)return false;
 const MarvelSourceCollisionBodyRef*r=b->linked_children.rows;
 /* #13677 foreach real source child, Parent=null, FallthroughLink=false,
    LinkDisplacement=Zero then Clear; no synthetic empty list. */
 for(size_t k=0;k<b->linked_children.count;k++){
  MarvelPrologueSceneBodyEntry*x=NULL;
  for(size_t j=0;j<o->body_count;j++)if(body_ref_equal(r[k],body_ref(o->bodies+j))){if(x)return false;x=o->bodies+j;}
  if(!x||body_entry(o,x->actor)!=x)return false;
  MarvelStage01NativeCommonActor*a=(MarvelStage01NativeCommonActor*)x->body;
  a->body_link_parent=NULL;a->body_fallthrough_link=false;a->body_link_displacement=(Vec3){0};
 }
 b->linked_children.count=0;return true;
}
bool marvel_prologue_scene_bind_collision(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManagerOps*ops){
 return current(o,MPS_COLLISION_INIT)&&!o->collision.prepared&&
    marvel_prologue_collision_manager_prepare(&o->collision,ops,o->stage_owner,o->collections+MPS_REGISTRY,&o->collision,o->scene,o->context,o->ticket,o->scene_id,o->generation,o->collision_mutex,&o->body_cache)&&
    marvel_prologue_collision_manager_init(&o->collision);
}
bool marvel_prologue_scene_clear_type_dictionary(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m){
 if(!current(o,MPS_COLLISION_INIT)||m!=&o->collision||!o->ops->owns_collection(o->ops->ctx,o,MPS_COLLISION_TYPES,o->type_lists,o->collections[MPS_COLLISION_TYPES].identity))return false;
 o->type_count=0;return true;
}
bool marvel_prologue_scene_add_type_list(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m,uint16_t key,MarvelSourceCollisionList*l){
 if(!current(o,MPS_COLLISION_INIT)||m!=&o->collision||!l||o->type_count>=13||l->count)return false;
 for(size_t i=0;i<o->type_count;i++)if(o->type_keys[i]==key||o->type_lists[i]==l)return false;
 o->type_keys[o->type_count]=key;o->type_lists[o->type_count++]=l;return true;
}
bool marvel_prologue_scene_owns_type_dictionary(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m,const uint16_t*k,MarvelSourceCollisionList*const*l,size_t n){
 if(!allocated(o)||m!=&o->collision||!k||!l||n!=13||o->type_count!=n||
    !o->ops->owns_collection(o->ops->ctx,o,MPS_COLLISION_TYPES,o->type_lists,o->collections[MPS_COLLISION_TYPES].identity))return false;
 for(size_t i=0;i<n;i++)if(k[i]!=o->type_keys[i]||l[i]!=o->type_lists[i])return false;
 return true;
}
bool marvel_prologue_scene_invalidate_object(MarvelPrologueSceneOwner*o,const MarvelPrologueSceneObjectRef*r){
 if(!current(o,MPS_INVALIDATE_OBJECT))return false;
 bool disabled=false,can=false;if(!o->ops->read_disable_invalidate(o->ops->ctx,&disabled))return false;
 if(disabled)return true; /* #13541 actual global flag before virtual getter */
 if(!source_ref(o,r)||!o->ops->read_can_be_treated(o->ops->ctx,r,&can))return false;
 if(!can)return true;
 MarvelPrologueSceneList*l=o->collections+MPS_INVALID_OBJECTS;
 if(!owns_list(o,MPS_INVALID_OBJECTS)||SDL_LockMutex(o->collision_mutex))return false;
 bool ok=true,found=false;const MarvelPrologueSceneObjectRef*rows=l->rows;
 for(size_t i=0;i<l->count;i++)if(ref_equal(rows[i],*r)){found=true;break;}
 if(!found)ok=append(l,r);
 return !SDL_UnlockMutex(o->collision_mutex)&&ok;
}
bool marvel_prologue_scene_read_logical_pending(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m,size_t*out){
 if(!out||!current(o,MPS_COLLISION_LOGICAL_RESET)||m!=&o->collision||!owns_list(o,MPS_INVALID_OBJECTS)||SDL_LockMutex(o->collision_mutex))return false;
 *out=o->collections[MPS_INVALID_OBJECTS].count;return !SDL_UnlockMutex(o->collision_mutex);
}
bool marvel_prologue_scene_clear_logical_list(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m,MarvelPrologueLogicalList list){
 if(!current(o,MPS_COLLISION_LOGICAL_RESET)||m!=&o->collision||(unsigned)list>3||!owns_list(o,(MarvelPrologueSceneCollectionKind)(MPS_ATTACKER_CACHE+list)))return false;
 o->collections[MPS_ATTACKER_CACHE+list].count=0;return true;
}
bool marvel_prologue_scene_owns_cleared_logical_list(MarvelPrologueSceneOwner*o,const MarvelPrologueCollisionManager*m,MarvelPrologueLogicalList list){
 return current(o,MPS_COLLISION_LOGICAL_RESET)&&m==&o->collision&&(unsigned)list<=3&&owns_list(o,(MarvelPrologueSceneCollectionKind)(MPS_ATTACKER_CACHE+list))&&!o->collections[MPS_ATTACKER_CACHE+list].count;
}
bool marvel_prologue_scene_bind_map(MarvelPrologueSceneOwner*o,MarvelProloguePlayfieldRuntime*p,MarvelPrologueNativeMapOwner*m){
 if(!current(o,MPS_MAP_BIND)||o->playfield||o->map_owner||!p||!m||!m->prepared||m->playfield!=p||p->scene!=o->scene||p->actual_registry!=o->collections+MPS_REGISTRY||
    !marvel_prologue_collision_manager_bind_playfield(&o->collision,p))return false;
 o->playfield=p;o->map_owner=m;return true;
}
bool marvel_prologue_scene_read_invalid_height(MarvelPrologueSceneOwner*o,MarvelCookedHeight*out){
 /* #16554 source HeightmapInfo.Invalid before #16550; actual root
    independent visit proves Is3D/collision layer/heightmap null branch.
    No fabricated heightmap, source static identity is mandatory. */
 if(!out||!current(o,MPS_INVALID_HEIGHT)||!o->playfield||o->scene->map||o->playfield->heightmap_generation_visits)return false;
 const void*invalid=NULL;MarvelCookedHeight h;
 if(!o->ops->read_invalid_height(o->ops->ctx,&invalid,&h)||!invalid||!o->ops->owns_invalid_height(o->ops->ctx,invalid)||h.height||h.flag||h.pit_detection_height||h.screen_space_height)return false;
 *out=h;return true;
}
#endif
