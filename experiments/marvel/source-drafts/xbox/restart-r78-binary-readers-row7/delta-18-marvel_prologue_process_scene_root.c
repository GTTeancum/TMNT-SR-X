#include "marvel_prologue_process_scene_root.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
#include <limits.h>
#include "marvel_product_source_singletons.h"
static bool fail(MarvelPrologueProcessSceneRoot*r){if(r)r->failed=true;return false;}
static bool root(const MarvelPrologueProcessSceneRoot*r){
 const MarvelProductProcessCtor*p=r?r->process:NULL;
 return r&&r->prepared&&!r->failed&&p&&p->prepared&&!p->failed&&p->source&&p->boot&&p->globals==r->globals&&
 r->types&&r->types->globals==r->globals&&r->types->generation==p->generation&&r->types->serial==p->serial&&
 r->globals->generation==p->generation&&r->globals->serial==p->serial&&r->common&&!r->common->class_only&&!r->common->class_local_scene&&
 p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
static bool next_id(MarvelPrologueProcessSceneRoot*r,uint64_t*out){
 if(!root(r)||!out||*out||!marvel_product_global_services_identity_begin(r->globals))return false;
 bool ok=*r->globals->serial<UINT64_MAX;
 if(ok)*out=++*r->globals->serial;
 return marvel_product_global_services_identity_end(r->globals)&&ok;
}
static bool static_scope(const MarvelPrologueProcessSceneRoot*r){
 return root(r)&&r->static_running&&!r->static_complete&&r->process->thread==SDL_ThreadID()&&
 r->types->scene_static==&r->type_ops&&r->types->scene_static_inflight&&!r->types->scene_static_complete&&
 r->types->stores==4&&marvel_product_global_services_ctor_current(r->globals,MARVEL_CTOR_SCENE_TYPES);
}
static bool content_scope(const MarvelPrologueProcessSceneRoot*r){
 if(!root(r)||!r->static_complete||!r->content||r->content->process!=r->process||r->content->thread!=SDL_ThreadID())return false;
 const MarvelPrologueSceneContentLoad*d=r->content;
 /* Independent actual scope/lifetime predicate; R57.owns_actual_scene
    calls R80 lifetime then our owns_scene callback, so never recurse
    into owns_read here. Full source occurrence is checked elsewhere. */
 return d->entered&&!d->failed&&d->locked&&d->visit&&d->cache_item&&d->generation==r->process->generation&&
 d->ops&&d->ops->owns_actual_static_backing(d->ops->ctx,d)&&d->current.context&&
 ((d->phase==MPC_SCENE_CTOR&&r->process->paris_object_scope==2&&(!d->scene||d->scene==&r->scene))||
 (d->phase==MPC_SCENE_READ&&r->process->paris_object_scope==3&&d->scene==&r->scene));
}
static bool same_scene(const MarvelPrologueProcessSceneRoot*r,const MarvelPrologueSceneOwner*s){
 return content_scope(r)&&s==&r->scene&&s->diagnostic&&s->diagnostic_content==r->content&&!s->stage_owner&&!s->ticket&&!s->scene_id&&
 s->generation==r->process->generation&&s->context==r->content->current.context&&s->open==&r->open;
}
static bool open_process(void*u,const MarvelProductProcessCtor*p){
 MarvelPrologueProcessSceneRoot*r=u;return root(r)&&p==r->process;
}
static bool open_scene(void*u,const MarvelProductSceneOpenRef*x){
 MarvelPrologueProcessSceneRoot*r=u;const MarvelPrologueSceneOwner*s=&r->scene;
 return same_scene(r,s)&&x&&x->key.object==s&&x->key.lifetime==r->source_lifetime&&x->scene==r->native_scene&&
 x->native_lifetime==r->native_lifetime&&s->scene==r->native_scene&&s->source_lifetime==r->source_lifetime&&s->native_lifetime==r->native_lifetime;
}
static bool open_visit(void*u,const MarvelProductSceneOpenOwner*o,MarvelProductSceneOpenVisit v,const MarvelProductSceneOpenRef*x){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!root(r)||o!=&r->open)return false;
 if(v==MARVEL_SCENE_OPEN_CCTOR_LIST)return !x&&static_scope(r)&&r->static_steps==5;
 if(v==MARVEL_SCENE_OPEN_CCTOR_FORCED)return !x&&static_scope(r)&&r->static_steps==8;
 return v==MARVEL_SCENE_OPEN_CTOR&&open_scene(u,x)&&r->scene.constructing&&r->scene.ctor_step==6;
}
static bool open_list_id(void*u,uint64_t*out){
 MarvelPrologueProcessSceneRoot*r=u;return static_scope(r)&&r->static_steps==5&&next_id(r,out);
}
static bool loading_base(void*u,bool*out){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!content_scope(r)||!r->scene.constructing||r->scene.ctor_step!=6||!out)return false;
 *out=r->loading_base_scenes;return true;
}
static bool serializing(void*u,bool*out){
 MarvelPrologueProcessSceneRoot*r=u;MarvelProductContextSnapshot s={0};
 if(!content_scope(r)||!r->scene.constructing||r->scene.ctor_step!=6||!out||
 !marvel_product_context_state_read(&r->process->source_context_state,&s)||s.generation!=r->process->generation||
 s.context!=r->content->current.context||s.actual_source_object!=r->content->current.actual_source_object)return false;
 *out=s.serializing;return true;
}
static bool active_read(void*u,const MarvelProductSceneOpenOwner*o,MarvelProductSceneActiveOccurrence p,MarvelProductSceneOpenRef*out){
 /* No Clear/Find source occurrence in this diagnostic-only root.
    Later unsupported operations refuse rather than assume NULL. */
 (void)u;(void)o;(void)p;(void)out;return false;
}
static bool active_store(void*u,const MarvelProductSceneOpenOwner*o,MarvelProductSceneActiveOccurrence p,const MarvelProductSceneOpenRef*x){
 MarvelPrologueProcessSceneRoot*r=u;
 return o==&r->open&&p==MARVEL_SCENE_ACTIVE_CTOR_STORE&&open_scene(u,x)&&!r->common->active&&
 marvel_prologue_scene_store_constructor_active(&r->scene,&r->open,x);
}
static bool no_find(void*u,const MarvelProductSceneOpenOwner*o,const void*x){(void)u;(void)o;(void)x;return false;}
static bool no_info(void*u,const MarvelProductSceneOpenRef*x,const void**out){(void)u;(void)x;(void)out;return false;}
static bool no_uninit(void*u,const MarvelProductSceneOpenRef*x){(void)u;(void)x;return false;}
static bool static_initialize(void*u,MarvelProductOriginalTypeRegistry*t){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!root(r)||t!=r->types||r->static_running||r->static_complete||r->static_steps||r->common->active||r->common->room||
 !r->process->context||!r->process->paris||!r->globals->constructor_live)return false;
 r->static_running=true;
 if(!static_scope(r))return fail(r);
 /* #13252 0x0c actual NLog class logger source owner.
    Retain the actual per-class native logging identity with source name;
    actual log output/configuration is not invoked by this ctor. */
 if(!next_id(r,&r->logger.identity))return fail(r);
 r->logger.class_name="Paris.Engine.Scene.Scene2d";r->static_steps=1;
 /* Exact original static initializer order. */
 memset(r->scene_flash_off,0,4);r->static_steps=2;
 r->level_music_event_path="MUS/Levels/";r->static_steps=3;
 r->hud_views=NULL;r->static_steps=4;
 r->wipe_views=NULL;r->static_steps=5;
 if(!marvel_product_scene_open_cctor_list(&r->open))return fail(r);
 r->static_steps=6;r->scene_being_loaded="";
 r->static_steps=7;
 /* Original ParisEngine SceneInfo default TypeDef token 0x02000a1c.
    This is precisely the slot Game.exe Paris #36 setter will overwrite. */
 if(!marvel_product_original_types_scene_default(t)||!marvel_product_original_types_owns_scene_default(t)||
    !next_id(r,&r->minimap.identity))return fail(r);
 r->static_steps=8;
 if(!marvel_product_scene_open_cctor_forced(&r->open))return fail(r);
 r->static_steps=9;r->static_running=false;r->static_complete=true;
 return true;
}
static bool static_owns(void*u,const MarvelProductOriginalTypeRegistry*t){
 MarvelPrologueProcessSceneRoot*r=u;
 return root(r)&&t==r->types&&r->static_complete&&!r->static_running&&r->static_steps==9&&
 r->logger.identity&&r->logger.class_name&&!strcmp(r->logger.class_name,"Paris.Engine.Scene.Scene2d")&&
 !(r->scene_flash_off[0]||r->scene_flash_off[1]||r->scene_flash_off[2]||r->scene_flash_off[3])&&
 r->level_music_event_path&&!strcmp(r->level_music_event_path,"MUS/Levels/")&&
 r->scene_being_loaded&&r->open.list_ready&&r->open.forced_ready&&r->open.monitor&&r->open.list_identity&&
 r->minimap.identity&&r->logger.identity!=r->open.list_identity&&r->minimap.identity!=r->logger.identity&&r->minimap.identity!=r->open.list_identity;
}
bool marvel_prologue_process_scene_static_owns(const MarvelPrologueProcessSceneRoot*r){
 return r&&r->types&&r->types->scene_static_complete&&!r->types->scene_static_inflight&&static_owns((void*)r,r->types);
}
bool marvel_prologue_process_scene_root_prepare(MarvelPrologueProcessSceneRoot*r,MarvelProductProcessCtor*p,MarvelProductOriginalTypeRegistry*t,MarvelStage01ProductCommonOwner*c){
 if(!r||r->prepared||!p||!p->prepared||!p->globals||!t||!c||!t->prepared||t->stores||
 t->globals!=p->globals||t->serial!=p->serial||c->active||c->room||p->globals->constructed||p->globals->constructor_live)return false;
 *r=(MarvelPrologueProcessSceneRoot){.process=p,.globals=p->globals,.types=t,.common=c,.prepared=true};
 r->type_ops=(MarvelProductSceneTypeStaticOps){r,static_initialize,static_owns};
 r->open_ops=(MarvelProductSceneOpenOps){.ctx=r,.owns_actual_process=open_process,.owns_actual_visit=open_visit,
 .allocate_actual_list_identity=open_list_id,.owns_actual_scene=open_scene,.read_actual_loading_base_scenes=loading_base,.read_actual_serializing=serializing,
 .read_actual_active=active_read,.store_actual_active=active_store,.owns_actual_find=no_find,.read_actual_scene_info=no_info,.visit_actual_uninit=no_uninit};
 return (root(r)&&marvel_product_scene_open_prepare(&r->open,p,c,&r->open_ops)&&
 marvel_product_original_types_bind_scene_static(t,&r->type_ops))||fail(r);
}
bool marvel_prologue_process_scene_bind_empty_pixel(MarvelPrologueProcessSceneRoot*r,MarvelBootGlobalTexture2DOwner*o){
 if(!marvel_prologue_process_scene_static_owns(r)||r->global_pixel||r->empty_pixel||r->empty_pixel_identity||r->scene.prepared||r->common->active||
 !o||!o->disc||!o->render||o->process!=r->process||o->disc->process!=r->process||o->render->global_transparent_pixel!=o||!marvel_boot_global_texture_owns(o)||
 !marvel_product_boot_render_registration_owns_menu_shared(o->render,o->render->menu_shared)||o->scene_loads)return false;
 r->global_pixel=o;return true;
}
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
bool marvel_prologue_process_scene_bind_binary_readers(MarvelPrologueProcessSceneRoot*r,MarvelOriginalBinaryReaders*b){
 if(!root(r)||r->binary_readers||r->static_complete||r->static_running||!b||!b->prepared||b->constructed||b->engine_read||
    b->process!=r->process||r->globals->binary_readers!=b)return false;
 r->binary_readers=b;return true;
}
bool marvel_prologue_process_scene_read_type(void*u,MarvelPrologueSceneContentLoad*d,MarvelCookedBytes tag,const void**out){
 MarvelPrologueProcessSceneRoot*r=u;
 return marvel_prologue_process_scene_static_owns(r)&&r->content==d&&r->binary_readers&&r->globals->binary_readers==r->binary_readers&&
    marvel_original_binary_readers_scene_lookup(r->binary_readers,d,tag,out);
}
bool marvel_prologue_process_scene_owns_type(void*u,const MarvelPrologueSceneContentLoad*d,const void*x){
 MarvelPrologueProcessSceneRoot*r=u;
 return marvel_prologue_process_scene_static_owns(r)&&r->content==d&&r->binary_readers&&r->globals->binary_readers==r->binary_readers&&
    marvel_original_binary_readers_owns_scene(r->binary_readers,d,x);
}
#endif
bool marvel_prologue_process_scene_bind_content(MarvelPrologueProcessSceneRoot*r,MarvelPrologueSceneContentLoad*d){
 if(!marvel_prologue_process_scene_static_owns(r)||r->content||r->scene.prepared||r->common->active||r->common->room||!r->common->prepared||!r->common->pre_context||r->common->source_generation!=r->process->generation||
 !d||!d->prepared||!d->lock_ready||!d->scope_ready||d->entered||d->failed||d->process!=r->process||
 d->generation!=r->process->generation||!d->disc||d->disc->process!=r->process||d->disc->globals!=r->globals)return false;
 r->content=d;return true;
}
static bool scene_visit(void*u,const MarvelPrologueSceneOwner*s,MarvelPrologueSceneVisit v){
 MarvelPrologueProcessSceneRoot*r=u;
 const MarvelPrologueSceneContentLoad*d=r->content;
 return same_scene(r,s)&&((v==MPS_CTOR&&s->constructing&&d->phase==MPC_SCENE_CTOR&&marvel_prologue_scene_content_owns_constructor(d,d->file.decoded))||
 ((v==MPS_READ_EMIT||v==MPS_READ_COLLECTION)&&s->constructed&&!s->constructing&&d->phase==MPC_SCENE_READ&&marvel_prologue_scene_content_owns_read(d,s,d->file.decoded)));
}
static bool retain_scene(void*u,MarvelPrologueSceneOwner*s,Scene*n,uint64_t*source,uint64_t*nid){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!scene_visit(u,s,MPS_CTOR)||!n||n!=s->scene||r->native_scene||r->source_lifetime||r->native_lifetime||!source||*source||!nid||*nid||
 n->objectCount||n->levelCount||n->map||n->camera||n->attacks||
 !next_id(r,&r->source_lifetime)||!next_id(r,&r->native_lifetime))return false;
 r->native_scene=n;*source=r->source_lifetime;*nid=r->native_lifetime;return true;
}
static bool owns_scene(void*u,const MarvelPrologueSceneOwner*s,const Scene*n,uint64_t source,uint64_t nid){
 MarvelPrologueProcessSceneRoot*r=u;
 return same_scene(r,s)&&n&&n==s->scene&&n==r->native_scene&&source&&source==r->source_lifetime&&nid&&nid==r->native_lifetime&&source!=nid;
}
static const void*collection_pointer(const MarvelPrologueProcessSceneRoot*r,const MarvelPrologueSceneOwner*s,MarvelPrologueSceneCollectionKind k){
 switch(k){
 case MPS_GO_FOLDER:return &r->folder;
 case MPS_COLLISION_MANAGER:return &s->collision;
 case MPS_ACTIVE_RIGID:return &s->body_cache.active;
 case MPS_INVALID_RIGID:return &s->body_cache.invalidated;
 case MPS_NEED_TEST:return &s->body_cache.need_test;
 case MPS_COLLISION_TYPES:return s->type_lists;
 default:return s->collections+k;
 }
}
static bool retain_collection(void*u,MarvelPrologueSceneOwner*s,MarvelPrologueSceneCollectionKind k,const void*x,uint64_t*out){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!scene_visit(u,s,MPS_CTOR)||!k||k>MPS_COLLISION_TYPES||!x||x!=collection_pointer(r,s,k)||!out||*out||r->collection_identity[k])return false;
 if(k==MPS_GO_FOLDER){if(!r->folder.identity||s->go_folder!=&r->folder)return false;r->collection_identity[k]=r->folder.identity;}
 else if(!next_id(r,&r->collection_identity[k]))return false;
 r->collection_ptr[k]=x;*out=r->collection_identity[k];return true;
}
static bool owns_collection(void*u,const MarvelPrologueSceneOwner*s,MarvelPrologueSceneCollectionKind k,const void*x,uint64_t id){
 MarvelPrologueProcessSceneRoot*r=u;
 return same_scene(r,s)&&k>0&&k<=MPS_COLLISION_TYPES&&x&&x==collection_pointer(r,s,k)&&x==r->collection_ptr[k]&&id&&id==r->collection_identity[k];
}
static bool go_folder(void*u,MarvelPrologueSceneOwner*s,const void**out){
 MarvelPrologueProcessSceneRoot*r=u;
 /* #13022 0x6c actual ObservableCollection<GameObjectFolderItem>;
    empty collection and fresh null event subscriptions. */
 if(!scene_visit(u,s,MPS_CTOR)||s->ctor_step!=2||!out||*out||s->go_folder||r->folder.identity||
 !next_id(r,&r->folder.identity))return false;
 *out=&r->folder;return true;
}
static bool context_base(void*u,MarvelPrologueSceneOwner*s,uint64_t*out){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!scene_visit(u,s,MPS_CTOR)||s->ctor_step!=3||!out||*out||r->channel.identity||!next_id(r,&r->channel.identity))return false;
 /* #19955 constructs actual ChannelID before Object ctor. #10905
    channel255, #9166 base index=-1, then actual GetType().Name=Scene2d
    and #9163 setter: index=-1, ID backing, RaisePropertyChanged (actual
    fresh source object has no event subscribers). This is ChannelID
    allocation identity, not another Scene base object or Main channel. */
 r->channel.channel=255;r->channel.base_index=-1;r->channel.constructor_visits=1;
 r->channel.index=-1;r->channel.id="Scene2d";r->channel.id_set_visits=1;
 if(r->channel.property_changed)return false;
 r->channel.property_changed_visits=1;*out=r->channel.identity;return true;
}
static bool default_hud(void*u,MarvelPrologueSceneOwner*s,MarvelCookedBytes*out){
 MarvelPrologueProcessSceneRoot*r=u;const MarvelStage01ProductGlobalData*d=r->globals->data;
 if(!scene_visit(u,s,MPS_CTOR)||s->ctor_step!=4||!out||!d||!d->settings_ready||!r->globals->engine.data||
 !marvel_stage01_product_global_content_owns(r->globals->content,(MarvelCookedBytes){(const uint8_t*)"Global/EngineSettings",21},r->globals->engine,r->process->generation))return false;
 const MarvelSourceObjectCacheItem*item=NULL;
 if(!r->process->engine_binary_complete||!r->process->engine_create_or_load_complete||
 !marvel_source_object_cache_lookup(&r->process->typed_global,"global/enginesettings",&item)||
 !item||item!=r->process->engine_cache_item||!item->object||!item->object_identity||
 item->object_identity!=r->globals->ctor[MARVEL_CTOR_ENGINE_SETTINGS])return false;
 const MarvelCookedBootEngineSettings*e=item->object;
 if(e->default_hud.size||e->default_hud.data!=d->engine.default_hud.data||e->default_hud.size!=d->engine.default_hud.size)return false;
 *out=e->default_hud;return true; /* actual original DefaultHUD empty */
}
static bool editor(void*u,bool*out){
 MarvelPrologueProcessSceneRoot*r=u;const MarvelProductSourceSingletons*s=r->globals->source_singletons;
 return content_scope(r)&&out&&s&&s->ops&&s->ops->read_actual_editor_mode(s->ops->ctx,out);
}
static bool read_empty_pixel(void*u,const void**out,uint64_t*id){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!scene_visit(u,&r->scene,MPS_CTOR)||r->scene.ctor_step!=7||!out||!id||((*out)!=NULL)||*id||
 (!!r->empty_pixel!=!!r->empty_pixel_identity))return false;
 *out=r->empty_pixel;*id=r->empty_pixel_identity;return true;
}
static bool load_empty_pixel(void*u,MarvelCookedBytes key,bool global,bool reload,const void**out,uint64_t*id){
 MarvelPrologueProcessSceneRoot*r=u;const MarvelBootGlobalTexture2D*t=NULL;
 if(!scene_visit(u,&r->scene,MPS_CTOR)||r->scene.ctor_step!=7||!out||*out||!id||*id||!r->global_pixel||
 r->empty_pixel||r->empty_pixel_identity||!marvel_boot_global_texture_scene_hit(r->global_pixel,r->content,key,global,reload,&t,id))return false;
 /* #13022 actual separate Scene static field store only AFTER original
    explicit LoadContent returns the same actual global Texture2D. */
 r->empty_pixel=t;r->empty_pixel_identity=*id;*out=t;return true;
}
static bool owns_empty_pixel(void*u,const void*x,uint64_t id){
 MarvelPrologueProcessSceneRoot*r=u;
 return content_scope(r)&&r->global_pixel&&x&&id&&x==r->empty_pixel&&id==r->empty_pixel_identity&&
 x==&r->global_pixel->texture&&id==r->global_pixel->texture.identity&&r->global_pixel->scene_loads==1&&
 marvel_boot_global_texture_owns(r->global_pixel);
}
bool marvel_prologue_process_scene_camera_active(void*u,const MarvelPrologueDiagnosticReader*d,const MarvelProloguePhysicalCamera*c,MarvelDiagnosticCameraGetter v,const Scene**out){
 MarvelPrologueProcessSceneRoot*r=u;
 if(!content_scope(r)||r->content->phase!=MPC_SCENE_READ||d!=&r->reader||d->scene!=&r->scene||
 !d->prepared||d->failed||!c||d->camera.camera!=c||c->layer!=&d->layer||c->typed!=d->layer.constructing_row||
 d->layer.emitted!=2||d->layer.phase!=MARVEL_PROLOGUE_LAYER_EMIT||!out||
 (v!=MDC_ACTIVE_TEST&&v!=MDC_ACTIVE_LOCK&&v!=MDC_ACTIVE_PLAYFIELD)||
 !r->scene.constructor_active_writes||r->common->active!=r->native_scene||
 !marvel_product_scene_open_contains(&r->open,&r->scene.open_ref))return false;
 *out=r->common->active;return true;
}
static bool item_source(void*u,const MarvelPrologueSceneOwner*s,const MarvelPrologueLayerItem*i,MarvelPrologueSceneObjectRef*out){
 MarvelPrologueProcessSceneRoot*r=u;
 return same_scene(r,s)&&r->reader.scene==s&&marvel_prologue_diagnostic_reader_source_ref(&r->reader,i,out);
}
static bool owns_object(void*u,const MarvelPrologueSceneOwner*s,const MarvelPrologueSceneObjectRef*x){
 MarvelPrologueProcessSceneRoot*r=u;
 return same_scene(r,s)&&r->reader.scene==s&&marvel_prologue_diagnostic_reader_owns_ref(&r->reader,x);
}
static bool source_scene(void*u,const MarvelPrologueSceneObjectRef*x,const Scene**out){
 MarvelPrologueProcessSceneRoot*r=u;
 return content_scope(r)&&marvel_prologue_diagnostic_reader_source_scene(&r->reader,x,out);
}
static bool source_id(void*u,const MarvelPrologueSceneObjectRef*x,MarvelCookedGuid*out){
 MarvelPrologueProcessSceneRoot*r=u;
 return content_scope(r)&&marvel_prologue_diagnostic_reader_source_id(&r->reader,x,out);
}
bool marvel_prologue_process_scene_base_ops(MarvelPrologueProcessSceneRoot*r,MarvelPrologueSceneOwnerOps*out){
 if(!marvel_prologue_process_scene_static_owns(r)||!r->content||r->content->failed||r->scene.prepared||!out)return false;
 *out=(MarvelPrologueSceneOwnerOps){.ctx=r,.owns_visit=scene_visit,.retain_scene_allocation=retain_scene,.owns_scene_allocation=owns_scene,
 .retain_collection=retain_collection,.owns_collection=owns_collection,.construct_go_folder=go_folder,.construct_context_base=context_base,
 .read_default_hud=default_hud,.read_editor=editor,.read_static_empty_pixel=read_empty_pixel,
 .load_static_empty_pixel=r->global_pixel?load_empty_pixel:NULL,.owns_empty_pixel=r->global_pixel?owns_empty_pixel:NULL,.read_item_source=item_source,.owns_source_object=owns_object,
 .read_source_scene=source_scene,.read_source_id=source_id};
 /* Remaining actual callbacks (EmptyPixel physical source lease,
    authored HUD class, actual registry writes, etc.) intentionally
    unavailable, so R78 constructor cannot be passed incomplete ops. */
 return true;
}
#endif
