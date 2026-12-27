/* Explicit host unit callback fixture. Actual original Popup and
   EngineSettings typed bytes; placeholder host receipts ONLY to exercise
   recursive call order. Refuses authored Cursor typed load and never
   completes Popup or claims native art/cache/guest readiness. */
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
static unsigned unlinks,nine,anim,writes,editor_calls,default_getters,player_getters,engine_getters,default_loads,authored_loads,parent_queries;
static MarvelStage01ProductGlobalData data;
static MarvelProductFrontendContentOwner frontend;
static MarvelProductMenuDefaultController default_controller;
static MarvelProductMenuDialogOps dialog_ops;
static MarvelProductMenuSelectionOps selection_ops;
static MarvelNativeControllerTexture mock_nine[3];
static MarvelProductMenuTextureContent mock_texture_owner;
static AnimSet mock_default_view;
static AnimMarvelMessageOps mock_messages;
static const unsigned mock_texture_objects[]={1,2,3},mock_default_source=4;
static bool allow_default;
static uint8_t*engine_bytes;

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
 (void)u;assert(r==&bridge&&r->visit==MRMV_NINE_TEXTURE&&q->base_read&&q->field_count==6&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_NINE_TEXTURE,k));
 const char*keys[]={"Menu\\Window\\CountdownNinePatch","Menu\\Window\\DarkNinePatch","Menu\\Cursor\\CursorNineSlice"};
 assert(nine<3&&marvel_cooked_string_equals(k,keys[nine]));
 if(nine==2)assert(default_loads==1&&bridge.rows[5].selection_default_loaded&&bridge.rows[5].constructed&&!bridge.rows[5].base_read&&!bridge.rows[5].child_count);
 *x=mock_texture_objects+nine;*i=100+nine;*t=mock_nine+nine;*c=&mock_texture_owner;++nine;return true;
}
static bool owns_nine(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){
 (void)u;assert(r==&bridge&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_NINE_TEXTURE,k)&&nine>0);
 return x==mock_texture_objects+nine-1&&id==100+nine-1&&t==mock_nine+nine-1&&c==&mock_texture_owner;
}
static bool load_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,MarvelFrontendAnimLease*l){
 (void)u;assert(r==&bridge&&q==bridge.rows+5&&q->type==MRM_SELECTION);
 assert(r->controls->row[5].selection->anim[0].animator.audioOff);
 if(r->visit==MRMV_SELECTION_DEFAULT){
  assert(!q->constructed&&!q->base_read&&!q->child_count&&!q->field_count&&nine==2&&r->tree->node[6].id==0&&default_getters==14&&player_getters==14);
  assert(marvel_recursive_menu_owns_asset_visit(r,q,MRMV_SELECTION_DEFAULT,k)&&marvel_cooked_string_equals(k,"Animations\\HUD\\Cursor\\Cursor"));
  ++default_loads;if(!allow_default)return false;
  *x=&mock_default_source;*i=800;*l=(MarvelFrontendAnimLease){.resource=800,.lease=801,.source_generation=2,.view=&mock_default_view};return true;
 }
 assert(r->visit==MRMV_SELECTION_CURSOR&&q->constructed&&q->base_read&&q->child_count==1&&q->children[0]==bridge.rows+6&&q->children[0]->end_read&&nine==3);
 assert(marvel_recursive_menu_owns_asset_visit(r,q,MRMV_SELECTION_CURSOR,k)&&marvel_cooked_string_equals(k,"Animations\\Menu\\Common\\Cursor\\Cursor"));
 ++authored_loads;return false;
}
static bool owns_anim(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){
 (void)u;assert(r==&bridge&&marvel_recursive_menu_owns_asset_visit(r,q,MRMV_SELECTION_DEFAULT,k));
 return x==&mock_default_source&&id==800&&l->view==&mock_default_view&&l->lease==801;
}
static bool init_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){
 (void)u;(void)r;(void)q;(void)x;(void)id;(void)l;abort();}
static bool read_editor(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,bool*out){
 (void)u;assert(r==&bridge&&(q==bridge.rows+3||q==bridge.rows+4));
 assert(marvel_recursive_menu_owns_dialog_visit(r,q,q->dialog_reset_phase)&&(q->dialog_reset_phase==1||q->dialog_reset_phase==3));
 ++editor_calls;*out=false;return true;
}
static bool owns_parent(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 (void)u;assert(r==&bridge&&marvel_recursive_menu_owns_dialog_visit(r,q,4));++parent_queries;return true;
}
static bool read_engine(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes*out){
 (void)u;assert(r==&bridge&&q==bridge.rows+5&&marvel_recursive_menu_owns_default_cursor_getter(r,q));
 MarvelCookedBytes raw={0};++engine_getters;return marvel_cooked_boot_engine_cursor(globals.engine,out,&raw);
}
bool marvel_product_menu_default_get(MarvelProductMenuDefaultController*d,MarvelProductGlobalServices*g,uint64_t*out){
 assert(d==&default_controller&&g==&globals&&bridge.current&&marvel_recursive_menu_owns_dialog_visit(&bridge,bridge.current,2));++default_getters;*out=999;return true;
}
bool marvel_product_global_services_player_singleton(MarvelProductGlobalServices*g){
 assert(g==&globals&&bridge.current&&marvel_recursive_menu_owns_dialog_visit(&bridge,bridge.current,2));++player_getters;return true;
}
bool marvel_product_frontend_anim_owns(void*p,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){
 return p==&frontend&&marvel_cooked_string_equals(k,"Animations\\HUD\\Cursor\\Cursor")&&l->view==&mock_default_view&&l->lease==801;
}
bool marvel_product_frontend_anim_release(void*p,const MarvelFrontendAnimLease*l){(void)p;(void)l;abort();}
static const AnimMarvelMessageOps*message_ops(void*u,const MarvelNativeMenuControl*c,const MarvelFrontendAnimLease*l,const Animator*a){
 (void)u;assert(c==tree.node+5&&l->view==&mock_default_view&&a==&controls.row[5].selection->anim[0].animator);return &mock_messages;
}
static bool write_reader(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelOriginalBinaryReader*x){
 (void)u;assert(r==&bridge&&r->visit==MRMV_END_WRITE&&q->reader==x&&q->read_complete);++writes;return true;}
/* Native presenter storage only; actual art never reached in fixture. */
bool marvel_frontend_presenter_ordered_begin(MarvelFrontendPresenter*p,MarvelNativeMenuTree*t,const MarvelFrontendPresenterOps*o){
 assert(p==&presenter.presenter&&t==&tree);p->tree=t;p->ops=o;p->ordered_source=true;return true;
}
void animatorInit(Animator*a,const AnimSet*s){assert(s==&mock_default_view);a->set=s;a->visible=true;}
bool animatorRequireMarvelClip(const Animator*a,unsigned i){return a->set==&mock_default_view&&i==0;}
bool animatorBindMarvelMessages(Animator*a,const AnimMarvelMessageOps*m){return a->set==&mock_default_view&&m==&mock_messages;}
void animatorSetData(Animator*a,const AnimSet*s){assert(s==&mock_default_view&&a->set==s&&a->audioOff);}
bool animatorMarvelMessageFault(const Animator*a){assert(a->set==&mock_default_view);return false;}
static void test(const char*file,const char*name,size_t nr,size_t nd,bool enable_default){
 FILE*f=fopen(file,"rb");assert(f);uint8_t*raw=malloc(nr),*b=malloc(nd+1);assert(raw&&b&&fread(raw,1,nr,f)==nr&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=(uInt)nr,.next_out=b,.avail_out=(uInt)nd+1};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==nr&&z.total_out==nd&&inflateEnd(&z)==Z_OK);free(raw);
 MarvelFrontendNode*n=calloc(38,sizeof*n);MarvelFrontendField*a=calloc(512,sizeof*a);assert(n&&a);MarvelFrontendMenu typed={.nodes=n,.capacity=38,.fields=a,.field_capacity=512};
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)name,strlen(name)},(MarvelCookedBytes){b,nd},&typed));
 memset(&bridge,0,sizeof bridge);memset(&root,0,sizeof root);memset(&tree,0,sizeof tree);memset(&controls,0,sizeof controls);memset(&presenter,0,sizeof presenter);
 serial=100;allow_default=enable_default;unlinks=nine=anim=writes=editor_calls=default_getters=player_getters=engine_getters=default_loads=authored_loads=parent_queries=0;
 globals.serial=&serial;globals.data=&data;globals.frontend=&frontend;globals.engine=(MarvelCookedBytes){engine_bytes,1457};
 controls.globals=&globals;controls.default_controller=&default_controller;controls.dialog_ops=&dialog_ops;controls.selection_ops=&selection_ops;
 selection_ops.animator_messages=message_ops;process.paris_object_scope=1;disc.process=&process;disc.globals=&globals;
 root.disc=&disc;root.menu_object=&tree;root.locked=true;root.phase=MMG_READ;root.typed_bound=true;root.root_capacity=typed.roots;
 root.object_list=calloc(typed.roots,sizeof *root.object_list);assert(root.object_list&&marvel_main_gamemenu_build_read_plan(&root.plan,&typed));
 tree.id=1;tree.content_owner=2;tree.typed=&typed;tree.count=typed.count;tree.constructing_source=true;
 controls.tree=&tree;controls.presenter=&presenter;controls.prepared=true;controls.capacity=typed.count;controls.row=calloc(typed.count,sizeof*controls.row);
 presenter.tree=&tree;presenter.prepared=true;
 MarvelRecursiveMenuOps ops={.owns_root=owns_root,.new_guid=fixture_guid,.unlink=unlink,.load_nine=load_nine,.owns_nine=owns_nine,.load_anim=load_anim,.owns_anim=owns_anim,.init_anim_data=init_anim,.owns_write_reader=write_reader,.read_dialog_editor=read_editor,.owns_dialog_parent_query=owns_parent,.read_default_cursor=read_engine};
 assert(marvel_recursive_menu_prepare(&bridge,&ops,&root,&controls,&presenter));
 assert(!marvel_recursive_menu_run(&bridge,&root,&presenter.art)&&bridge.failed&&!tree.live&&!tree.source_initialized);
 assert(default_getters==14&&player_getters==14&&editor_calls==14+parent_queries&&engine_getters==1&&default_loads==1);
 for(size_t j=3;j<=4;j++){
  MarvelRecursiveMenuRow*q=bridge.rows+j;MarvelProductMenuDialogOwner*d=controls.row[j].dialog;
  assert(q->end_read&&q->dialog_cleared&&d&&d->source_constructed&&d->constructor_reset_visits==7&&d->done&&!d->played&&!d->initialized);
  assert(q->written==n[j].source_data_size&&!memcmp(q->serialized+4,n[j].source_body.data,n[j].source_body.size));
 }
 assert(root.root_count==5);
 if(enable_default){
  assert(bridge.completed==6&&writes==6&&nine==3&&authored_loads==1&&bridge.rows[5].constructed&&bridge.rows[5].base_read&&!bridge.rows[5].end_read&&bridge.rows[6].end_read);
 }else{
  assert(bridge.completed==5&&writes==5&&nine==2&&!authored_loads&&!bridge.rows[5].constructed&&!bridge.rows[6].typed);
 }
 printf("Host callback fixture only: Dialog ResetText14, engine default1, child NinePatch%u, authored Cursor%u blocked. Source complete rows%zu, rootAdds%zu, no complete menu/art.\n",enable_default?1:0,authored_loads,bridge.completed,root.root_count);
 for(size_t i=0;i<typed.count;i++){free(bridge.rows[i].children);free(bridge.rows[i].serialized);free(controls.row[i].dialog);free(controls.row[i].selection);}free(root.object_list);free(controls.row);free(n);free(a);free(b);
}
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t raw[687];engine_bytes=malloc(1458);
 assert(engine_bytes&&fread(raw,1,sizeof raw,f)==sizeof raw&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=sizeof raw,.next_out=engine_bytes,.avail_out=1458};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==sizeof raw&&z.total_out==1457&&inflateEnd(&z)==Z_OK);
 test(argv[2],"Menu\\Project\\Popup",1194,3452,false);
 test(argv[2],"Menu\\Project\\Popup",1194,3452,true);
 free(engine_bytes);return 0;
}
