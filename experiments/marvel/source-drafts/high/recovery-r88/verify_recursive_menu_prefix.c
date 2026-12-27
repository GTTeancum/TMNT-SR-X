/* Isolated host fixture for real recursive source class C operation.
   Actual approved Main/Popup typed bytes; mock actual-root authority,
   intentionally no native resource lease, so physical source fails
   exactly at first reached original typed asset setter. */
#include "marvel_recursive_menu_reader.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <zlib.h>
static MarvelRecursiveMenuReader bridge;
static MarvelOriginalMainGameMenu root;
static MarvelNativeMenuTree tree;
static MarvelProductMenuControlRuntime controls;
static MarvelProductMenuPresenterOwner presenter;
static MarvelProductFrontendDiscProvider disc;
static MarvelProductProcessCtor process;
static MarvelProductGlobalServices globals;
static uint64_t serial;
static unsigned unlinks,nine,anim,writes;
static MarvelOriginalBinaryReader readers[399];
static const MarvelOriginalBinaryReader*resolve(MarvelCookedBytes b){
 size_t n=0;const MarvelOriginalBinaryReaderSpec*s=marvel_original_binary_reader_specs(&n);
 for(size_t i=0;i<n;i++)if(marvel_cooked_string_equals(b,s[i].name)){readers[i].source=s+i;readers[i].identity=1000+i;readers[i].linked_type=(MarvelOriginalBinaryType){s[i].linked_assembly,s[i].linked_type_def};return readers+i;}return NULL;
}
/* Synthetic source router, independent test fixture. It uses the real
   recursive owner's source ownership predicate; no real R57/Main loader. */
bool marvel_original_main_gamemenu_visit(MarvelOriginalMainGameMenu*r,size_t i,const void*o,const MarvelOriginalBinaryReader**out){
 assert(r==&root&&i==r->completed&&i<r->plan.count&&out&&!*out);
 const MarvelMainMenuReadEvent*e=r->plan.events+i;const MarvelOriginalBinaryReader*x=e->tag.size?resolve(e->tag):NULL;
 assert(!e->tag.size||x);
 assert(marvel_recursive_menu_owns_event(&bridge,r,e,o,x));
 if(e->kind==MMRC_ROOT_ADD)r->object_list[r->root_count++]=o;
 r->subjects[i]=o;r->receipts[i]=x;++r->completed;*out=x;return true;
}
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
 assert(marvel_cooked_string_equals(k,"Menu\\Window\\CountdownNinePatch"));++nine;return false;
}
static bool load_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,MarvelFrontendAnimLease*l){
 (void)u;(void)x;(void)i;(void)l;assert(r==&bridge&&r->visit==MRMV_ANIMATION_PATH&&q->base_read&&q->field_count==0&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_ANIMATION_PATH,k));
 assert(marvel_cooked_string_equals(k,"Animations\\Menu\\Main\\Main"));++anim;return false;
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
static void test(const char*file,const char*name,size_t nr,size_t nd,bool popup){
 FILE*f=fopen(file,"rb");assert(f);uint8_t*raw=malloc(nr),*b=malloc(nd+1);assert(raw&&b&&fread(raw,1,nr,f)==nr&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=(uInt)nr,.next_out=b,.avail_out=(uInt)nd+1};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==nr&&z.total_out==nd&&inflateEnd(&z)==Z_OK);free(raw);
 MarvelFrontendNode*n=calloc(38,sizeof*n);MarvelFrontendField*a=calloc(512,sizeof*a);assert(n&&a);MarvelFrontendMenu typed={.nodes=n,.capacity=38,.fields=a,.field_capacity=512};
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)name,strlen(name)},(MarvelCookedBytes){b,nd},&typed));
 memset(&bridge,0,sizeof bridge);memset(&root,0,sizeof root);memset(&tree,0,sizeof tree);memset(&controls,0,sizeof controls);memset(&presenter,0,sizeof presenter);
 serial=100;unlinks=nine=anim=writes=0;globals.serial=&serial;process.paris_object_scope=1;disc.process=&process;disc.globals=&globals;
 root.disc=&disc;root.menu_object=&tree;root.locked=true;root.phase=MMG_READ;root.typed_bound=true;root.root_capacity=typed.roots;
 root.object_list=calloc(typed.roots,sizeof *root.object_list);assert(root.object_list&&marvel_main_gamemenu_build_read_plan(&root.plan,&typed));
 tree.id=1;tree.content_owner=2;tree.typed=&typed;tree.count=typed.count;tree.constructing_source=true;
 controls.tree=&tree;controls.presenter=&presenter;controls.prepared=true;controls.capacity=typed.count;controls.row=calloc(typed.count,sizeof*controls.row);
 presenter.tree=&tree;presenter.prepared=true;
 MarvelRecursiveMenuOps ops={.owns_root=owns_root,.new_guid=fixture_guid,.unlink=unlink,.load_nine=load_nine,.owns_nine=owns_nine,.load_anim=load_anim,.owns_anim=owns_anim,.init_anim_data=init_anim,.owns_write_reader=write_reader};
 assert(marvel_recursive_menu_prepare(&bridge,&ops,&root,&controls,&presenter));
 assert(!marvel_recursive_menu_run(&bridge,&root,&presenter.art)&&bridge.failed&&bridge.constructed==2&&unlinks==2&&!tree.live&&!tree.source_initialized);
 if(popup){
  assert(bridge.completed==1&&tree.source_constructed==1&&writes==1&&nine==1&&!anim&&root.root_count==1&&bridge.rows[0].end_read&&bridge.rows[1].constructed&&!bridge.rows[1].end_read);
  assert(bridge.rows[0].written==n[0].source_data_size&&!memcmp(bridge.rows[0].serialized+4,n[0].source_body.data,n[0].source_body.size));
 }else{
  assert(!bridge.completed&&!tree.source_constructed&&!writes&&!nine&&anim==1&&!root.root_count&&bridge.rows[0].constructed&&!bridge.rows[0].base_read&&!bridge.rows[0].child_count&&bridge.rows[1].base_read&&!bridge.rows[1].end_read);
 }
 printf("%s recursive physical C prefix: 2 original ctor visits, completed=%zu rootAdds=%zu first missing typed source %s; no art/Init or flat completion\n",name,bridge.completed,root.root_count,popup?"CountdownNinePatch":"Main/Main");
 for(size_t i=0;i<typed.count;i++){free(bridge.rows[i].children);free(bridge.rows[i].serialized);}free(root.object_list);free(controls.row);free(n);free(a);free(b);
}
int main(int argc,char**argv){
 assert(argc==3);test(argv[1],"Menu\\Project\\MainMenu",2814,19220,false);test(argv[2],"Menu\\Project\\Popup",1194,3452,true);return 0;
}
