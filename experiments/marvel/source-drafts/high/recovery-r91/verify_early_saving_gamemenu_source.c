/* Host-only original early GameMenu borrowed scope fixture. Actual raw
   SavingHUD source, actual typed source cache/list, SDL Monitor and
   reader event plan; explicit mocked process/source authority, no
   native Animator lease. Stops at exact first typed source setter. */
#include "marvel_recursive_menu_reader.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <zlib.h>
#include <SDL_thread.h>
static MarvelRecursiveMenuReader bridge;
static MarvelOriginalMainGameMenu root;
static MarvelNativeMenuTree tree;
static MarvelProductMenuControlRuntime controls;
static MarvelProductMenuPresenterOwner presenter;
static MarvelProductFrontendDiscProvider disc;
static MarvelProductProcessCtor process;
static MarvelProductGlobalServices globals;
static MarvelProductProcessCtorOps process_ops;
static MarvelStage01NativeBootRuntime boot;
static MarvelStage01ProductGlobalContent content;
static MarvelOriginalBinaryReaders binary;
static MarvelSourceObjectCacheItem *cache_item,*parent_item;
static SDL_mutex *monitor;
static MarvelCookedBytes actual_source;
static bool deny_scope;

static uint64_t serial;
static unsigned unlinks,nine,anim,writes;
static MarvelOriginalBinaryReader readers[399];
static const MarvelOriginalBinaryReader*resolve(MarvelCookedBytes b){
 size_t n=0;const MarvelOriginalBinaryReaderSpec*s=marvel_original_binary_reader_specs(&n);
 for(size_t i=0;i<n;i++)if(marvel_cooked_string_equals(b,s[i].name)){readers[i].source=s+i;readers[i].identity=1000+i;readers[i].linked_type=(MarvelOriginalBinaryType){s[i].linked_assembly,s[i].linked_type_def};return readers+i;}return NULL;
}
/* Actual source reader event function linked, not replaced. This fixture
   only supplies its explicit same-source process/class/root predicates. */
const MarvelOriginalBinaryReader*marvel_original_binary_readers_retained(const MarvelOriginalBinaryReaders*b,MarvelCookedBytes tag){
 assert(b==&binary);return resolve(tag);
}
static bool owns_app(void*u,uint64_t gen,const MarvelStage01NativeBootRuntime*b){(void)u;return gen==1&&b==&boot;}
bool marvel_product_context_state_read(const MarvelProductContextState*s,MarvelProductContextSnapshot*out){assert(s==&process.source_context_state);*out=(MarvelProductContextSnapshot){.generation=1};return true;}
bool marvel_product_frontend_disc_read_context(void*u,MarvelProductContentContext*out){assert(u==&disc);*out=(MarvelProductContentContext){.manager=77,.global=true};return true;}
bool marvel_product_global_services_step_current(const MarvelProductGlobalServices*g,MarvelSourceGlobalBootStep s){return g==&globals&&s==MARVEL_GLOBAL_CONTEXT_MANAGER_INIT;}
bool marvel_product_process_content_monitor_read(const MarvelProductProcessCtor*p,SDL_mutex**out){assert(p==&process);*out=monitor;return true;}
bool marvel_stage01_product_global_content_owns(void*c,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t gen){
 return c==&content&&gen==1&&marvel_cooked_string_equals(k,"Menu/Project/SavingHUD")&&b.data==actual_source.data&&b.size==actual_source.size;
}
bool marvel_stage01_native_boot_load_on_worker(void*u,uint64_t w,const MarvelBootContextRequest*q){(void)u;(void)w;(void)q;abort();}
static bool scope(void*u,const MarvelOriginalMainGameMenu*r,MarvelProductEarlyMenuKind k,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes b,uint64_t id){
 (void)u;assert(r==&root&&k==MARVEL_EARLY_MENU_SAVING&&i==cache_item&&b.data==actual_source.data&&b.size==actual_source.size&&id==101&&SDL_ThreadID()==process.thread);
 return !deny_scope&&(process.paris_object_scope==1||process.paris_object_scope==2)&&marvel_source_object_cache_owns_item(&process.typed_global,i);
}
static bool root_event(void*u,const MarvelOriginalMainGameMenu*r,const MarvelMainMenuReadEvent*e,const void*x,const MarvelOriginalBinaryReader*b){
 (void)u;return marvel_recursive_menu_owns_event(&bridge,r,e,x,b);
}
static bool completed_menu(void*u,const MarvelOriginalMainGameMenu*r,const MarvelNativeMenuTree*t){(void)u;return marvel_recursive_menu_owns_completed(&bridge,r,t);}
static bool ordered_read(void*u,MarvelOriginalMainGameMenu*r,const MarvelNativeMenuArtOps*a){(void)u;return marvel_recursive_menu_run(&bridge,r,a);}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*g){return g==&globals;}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*g){return g==&globals;}
bool marvel_source_local_datetime_ticks(void*u,int64_t*out){(void)u;*out=638000000000000000LL+(int64_t)serial;return true;}
/* Host fixture source GUID values are distinct synthetic constructor
   receipts, not source managed Game.NewGuid execution. */
static bool fixture_guid(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedGuid*out){
 (void)u;assert(r==&bridge&&r->visit==MRMV_CTOR&&q==r->current);
 uint64_t i=++serial;memset(out,0,sizeof*out);memcpy(out->identity,&i,8);out->identity[6]=0x40;out->identity[8]=0x80;return true;
}
static bool owns_root(void*u,const MarvelRecursiveMenuReader*r){(void)u;return r==&bridge;}
static bool unlink(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q){(void)u;assert(r==&bridge&&r->visit==MRMV_UNLINK&&q->disposed&&!q->scene&&!q->creator);++unlinks;return true;}
static bool load_nine(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,const MarvelNativeControllerTexture**t,MarvelProductMenuTextureContent**c){
 (void)u;(void)x;(void)i;(void)t;(void)c;assert(r==&bridge&&r->visit==MRMV_NINE_TEXTURE&&q->base_read&&q->field_count==6&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_NINE_TEXTURE,k));
 assert(0&&"SavingHUD must not load a NinePatch");++nine;return false;
}
static bool load_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,MarvelFrontendAnimLease*l){
 (void)u;(void)x;(void)i;(void)l;assert(r==&bridge&&r->visit==MRMV_ANIMATION_PATH&&q->base_read&&q->field_count==0&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_ANIMATION_PATH,k));
 assert(marvel_cooked_string_equals(k,"Animations\\Menu\\Saving\\Saving")&&q->control->ordinal==0&&marvel_cooked_string_equals(q->name,"SaveIcon"));++anim;return false;
}
static bool owns_nine(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){
 (void)u;(void)r;(void)q;(void)k;(void)x;(void)id;(void)t;(void)c;abort();}
static bool owns_anim(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){
 (void)u;(void)r;(void)q;(void)k;(void)x;(void)id;(void)l;abort();}
static bool init_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){
 (void)u;(void)r;(void)q;(void)x;(void)id;(void)l;abort();}
static bool write_reader(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelOriginalBinaryReader*x){
 (void)u;assert(r==&bridge&&r->visit==MRMV_END_WRITE&&q->reader==x&&q->read_complete);++writes;return true;}
/* Native presenter storage only; actual art never reached in fixture. */
bool marvel_frontend_presenter_ordered_begin(MarvelFrontendPresenter*p,MarvelNativeMenuTree*t,const MarvelFrontendPresenterOps*o){
 assert(p==&presenter.presenter&&t==&tree);p->tree=t;p->ops=o;p->ordered_source=true;return true;
}
void animatorInit(Animator*a,const AnimSet*s){(void)a;(void)s;abort();}
bool animatorRequireMarvelClip(const Animator*a,unsigned i){(void)a;(void)i;abort();}
void animatorSetData(Animator*a,const AnimSet*s){(void)a;(void)s;abort();}
bool animatorMarvelMessageFault(const Animator*a){(void)a;abort();}
/* R90 nonempty/legal and R89 Selection source providers are never
   reached by this actual source SavingHUD first control. */
bool marvel_product_menu_default_get(MarvelProductMenuDefaultController*d,MarvelProductGlobalServices*g,uint64_t*out){(void)d;(void)g;(void)out;abort();}
bool marvel_product_global_services_player_singleton(MarvelProductGlobalServices*g){(void)g;abort();}
bool marvel_product_frontend_loc_owns(const MarvelProductFrontendContentOwner*f,uint64_t id){(void)f;(void)id;abort();}
bool marvel_product_frontend_fonts_owns(const MarvelProductFrontendContentOwner*f,uint64_t id){(void)f;(void)id;abort();}
int marvel_original_loc_index(const MarvelOriginalLocOwner*f,MarvelCookedBytes b){(void)f;(void)b;abort();}
size_t marvel_native_font_manager_index(const MarvelNativeFontManager*f,MarvelCookedBytes b){(void)f;(void)b;abort();}
bool marvel_native_paged_font_live(const MarvelNativePagedFont*f){(void)f;abort();}
bool marvel_native_font_measure_line(MarvelNativePagedFont*f,MarvelCookedBytes b,bool n,bool y,MarvelNativeFontLineMeasure*m){(void)f;(void)b;(void)n;(void)y;(void)m;abort();}
bool marvel_native_dialog_ordinary_parse_bound(MarvelNativeDialogOrdinary*d,MarvelCookedBytes b,float w,unsigned c,void*u,MarvelDialogSourceMeasure m){(void)d;(void)b;(void)w;(void)c;(void)u;(void)m;abort();}
void marvel_native_dialog_ordinary_release(MarvelNativeDialogOrdinary*d){(void)d;abort();}
bool marvel_product_frontend_anim_owns(void*u,MarvelCookedBytes b,const MarvelFrontendAnimLease*l){(void)u;(void)b;(void)l;abort();}
bool marvel_product_frontend_anim_release(void*u,const MarvelFrontendAnimLease*l){(void)u;(void)l;abort();}
bool animatorBindMarvelMessages(Animator*a,const AnimMarvelMessageOps*m){(void)a;(void)m;abort();}
static MarvelCookedBytes decode(const char*file,size_t nr,size_t nd){
 FILE*f=fopen(file,"rb");assert(f);uint8_t*raw=malloc(nr),*b=malloc(nd+1);assert(raw&&b&&fread(raw,1,nr,f)==nr&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=(uInt)nr,.next_out=b,.avail_out=(uInt)nd+1};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==nr&&z.total_out==nd&&inflateEnd(&z)==Z_OK);free(raw);return(MarvelCookedBytes){b,nd};
}
static void test(const char*file,bool deny){
 actual_source=decode(file,285,470);deny_scope=deny;
 const char*name="Menu\\Project\\SavingHUD";MarvelFrontendNode*n=calloc(1,sizeof*n);MarvelFrontendField*a=calloc(9,sizeof*a);assert(n&&a);
 MarvelFrontendMenu typed={.nodes=n,.capacity=1,.fields=a,.field_capacity=9};
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)name,strlen(name)},actual_source,&typed)&&typed.count==1&&typed.field_count==9);
 assert(!marvel_cooked_frontend_field(&typed,0,"StartAnim")->value.text.size);
 memset(&bridge,0,sizeof bridge);memset(&root,0,sizeof root);memset(&tree,0,sizeof tree);memset(&controls,0,sizeof controls);memset(&presenter,0,sizeof presenter);
 memset(&process,0,sizeof process);memset(&disc,0,sizeof disc);memset(&binary,0,sizeof binary);cache_item=parent_item=NULL;
 serial=100;unlinks=nine=anim=writes=0;globals.serial=&serial;
 monitor=SDL_CreateMutex();assert(monitor&&!SDL_LockMutex(monitor));
 process_ops.owns_application=owns_app;process.source=&process_ops;process.prepared=true;process.thread=SDL_ThreadID();process.generation=1;process.paris_object_scope=2;process.globals=&globals;process.boot=&boot;process.content=&content;
 disc.prepared=disc.global_active=true;disc.global_manager=77;disc.generation=1;disc.process=&process;disc.globals=&globals;disc.boot=&boot;
 disc.early_menu[0]=(MarvelProductEarlyMenuRead){.source=actual_source,.typed=&typed,.identity=101,.manager=77};
 binary.prepared=binary.registered=binary.engine_read=true;binary.process=&process;binary.generation=1;binary.monitor=monitor;
 assert(marvel_source_object_cache_construct(&process.typed_global,77,1));
 /* Explicit fixture prior item only; no claim actual complete prior
    source startup history. Source root checks the real append shape. */
 assert(marvel_source_object_cache_begin(&process.typed_global,"global/enginesettings","EngineSettings",1,&parent_item));
 assert(marvel_source_object_cache_publish(&process.typed_global,parent_item,&globals,100,2));
 assert(marvel_source_object_cache_begin(&process.typed_global,"menu/project/savinghud","SavingHUD",3,&cache_item));
 controls.tree=&tree;controls.presenter=&presenter;controls.prepared=true;controls.capacity=1;controls.row=calloc(1,sizeof*controls.row);
 presenter.tree=&tree;presenter.prepared=true;
 MarvelOriginalMainGameMenuOps mops={.owns_reached_event=root_event,.owns_completed_menu=completed_menu,.read_ordered_physical=ordered_read};
 MarvelOriginalEarlyGameMenuScope sops={.owns_actual_read=scope};
 assert(marvel_original_early_gamemenu_prepare(&root,&disc,&binary,&mops,&sops,MARVEL_EARLY_MENU_SAVING,&tree,&typed));
 bool entered=marvel_original_early_gamemenu_enter(&root,cache_item,actual_source,101);
 if(deny){assert(!entered&&root.failed&&process.paris_object_scope==2&&!tree.id&&!cache_item->object);puts("Explicit fixture denied actual process read authority: no GameMenu ctor or typed event.");}
 else{
  assert(entered&&root.root_capacity==1&&process.paris_object_scope==1&&tree.id&&tree.content_owner==101&&tree.constructing_source&&!tree.live);
  assert(marvel_original_main_gamemenu_bind_typed(&root,&typed)&&root.plan.count==9);
  MarvelRecursiveMenuOps ops={.owns_root=owns_root,.new_guid=fixture_guid,.unlink=unlink,.load_nine=load_nine,.owns_nine=owns_nine,.load_anim=load_anim,.owns_anim=owns_anim,.init_anim_data=init_anim,.owns_write_reader=write_reader};
  assert(marvel_recursive_menu_prepare(&bridge,&ops,&root,&controls,&presenter));
  assert(!marvel_original_main_gamemenu_run_ordered(&root,&presenter.art)&&bridge.failed&&bridge.constructed==1&&bridge.rows[0].base_read&&anim==1&&!writes&&!tree.live&&!tree.source_initialized);
  assert(root.root_count==0&&root.completed==3&&root.cache->stack.count==2&&!cache_item->object&&!cache_item->elapsed_ms&&cache_item->parent==parent_item&&parent_item->children.count==1);
  assert(marvel_original_main_gamemenu_abort(&root)&&process.paris_object_scope==1);
  assert(!marvel_original_early_gamemenu_owns_return(&root,MARVEL_EARLY_MENU_SAVING,cache_item,actual_source,101));
  puts("Actual raw SavingHUD source 1 node/9 fields/9 read events, borrowed Scope2->1, true GameMenu/List and one concrete SaveIcon ctor; refused exact Saving Animator source lease before EndRead/Add. GameMenu cache Obj/Time absent; no synthetic scope restore.");
 }
 assert(process.typed_global.loaded.count==1&&process.typed_global.stack.count==2&&!cache_item->object&&!cache_item->object_identity&&!cache_item->elapsed_ms);
 /* Caller fixture alone releases actual host Monitor on failed source. */
 assert(!SDL_UnlockMutex(monitor));SDL_DestroyMutex(monitor);free(cache_item);free(parent_item->children.rows);free(parent_item);free(process.typed_global.loaded.rows);free(process.typed_global.stack.rows);
 free(root.object_list);free(controls.row);free(n);free(a);free((void*)actual_source.data);
}
int main(int argc,char**argv){
 assert(argc==3);test(argv[1],true);test(argv[1],false);
 MarvelCookedBytes b=decode(argv[2],1194,3452);MarvelFrontendMenu m={.nodes=calloc(7,sizeof *m.nodes),.fields=calloc(114,sizeof *m.fields),.capacity=7,.field_capacity=114};
 const char*k="Menu\\Project\\Popup";assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},b,&m));
 MarvelMainMenuReadPlan*plan=calloc(1,sizeof *plan);assert(plan&&marvel_main_gamemenu_build_read_plan(plan,&m)&&plan->count==55&&plan->roots==6);
 puts("Actual Popup typed source 7 controls/114 fields/55 events; process Popup admission not tested or claimed.");
 free(plan);free(m.nodes);free(m.fields);free((void*)b.data);return 0;
}
